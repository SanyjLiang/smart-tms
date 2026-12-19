<template>
  <!--
    订单创建页（正式路由 /order/create）
    页面只维护一份 model，四个区块通过 props 共享；保存时统一组装 payload。
    路由出口：保存 / 取消成功后回 name=OrderList（/order/list）；
    DEV 预览 /sample/order-create 下只派发事件、不跳转。
  -->
  <section class="order-create">
    <base-info-section
      ref="baseSection"
      :model="model"
      :contact-list="shipperDetail?.contactList ?? []"
      :contact-loading="shipperDetailLoading"
      :shipper-option="shipperFallback"
      @create-shipper="handleCreateShipper"
      @shipper-change="handleShipperChange"
    />
    <route-info-section
      ref="routeSection"
      :model="model"
      :address-list="shipperDetail?.mailAddressList ?? []"
      :address-loading="shipperDetailLoading"
      @map-pick="handleMapPick"
    />
    <cargo-section ref="goodsSection" :model="model" />
    <freight-section ref="priceSection" :model="model" />

    <footer class="order-create__footer">
      <section class="order-create__left">
        <el-button @click="handleCancel">取消</el-button>
        <!-- 清空只在新增态提供：编辑态误点会丢掉已入库订单的其他字段，用「取消」放弃修改即可 -->
        <el-button v-if="!editId" @click="handleClear">清空</el-button>
      </section>
      <section class="order-create__actions">
        <el-button type="primary" :loading="saving" @click="handleSave('save')">保存</el-button>
        <el-button v-if="!editId" type="primary" :loading="saving" @click="handleSave('again')">
          保存并继续创建
        </el-button>
        <el-button type="primary" :loading="saving" @click="handleSave('assign')">
          保存并分配司机
        </el-button>
      </section>
    </footer>
    <el-dialog v-model="mapVisible" title="地图选点" width="min(760px, 94vw)" append-to-body destroy-on-close @closed="mapRow = undefined">
      <AmapLightMap
        mode="picker"
        height="440px"
        :picker-options="{ center: mapCenter }"
        @select="applyMapPoint"
        @error="handleMapError"
      />
    </el-dialog>
  </section>
</template>

<script setup lang="ts">
import { computed, nextTick, onBeforeUnmount, onMounted, reactive, ref, watch } from 'vue'
import { onBeforeRouteLeave, useRoute, useRouter } from 'vue-router'
import { ElMessage, ElMessageBox } from 'element-plus'
import AmapLightMap from '@/components/amap/AmapLightMap.vue'
import type { PickerResult } from '@/components/amap/type'
import { createOrder, updateOrder } from '@/apis/order'
import { readQuery, writeQuery } from '../list-query'
import { useUserStore } from '@/stores/user'
import { TRANSPORT_TYPE } from '@/apis/order/constants'
import type { OrderAddDTO } from '@/apis/order/type'
import { getShipperDetail } from '@/apis/shipper'
import type { ShipperDetailVO, ShipperOptionVO } from '@/apis/shipper/type'
import BaseInfoSection from './components/BaseInfoSection.vue'
import RouteInfoSection from './components/RouteInfoSection.vue'
import CargoSection from './components/CargoSection.vue'
import FreightSection from './components/FreightSection.vue'
import {
  createOrderForm,
  draftStorageKey,
  toGoodsDTO,
  type OrderCreateSavedPayload,
  type OrderFormModel,
  type OrderPathForm
} from './type'

const props = defineProps<{ initial?: Partial<OrderAddDTO>; editId?: string; shipperName?: string }>()
const user = useUserStore()

/** 保存方式 */
type SaveMode = 'save' | 'again' | 'assign'

/** 组件事件：页面同时负责正式路由跳转（示例预览页只派发事件，不跳转） */
const emit = defineEmits<{
  /** 保存成功 */
  (event: 'saved', payload: OrderCreateSavedPayload): void
  /** 点「保存」成功后应返回订单列表 */
  (event: 'back-to-list', orderId: number | string): void
  /** 点「保存并分配司机」成功后进入分配流程 */
  (event: 'assign', orderId: number | string): void
  /** 取消创建 */
  (event: 'cancel'): void
}>()

const route = useRoute()
const router = useRouter()

/**
 * 只有从正式路由 /order/create（新增）或 /order/edit/:orderId（编辑）进入时才自动跳列表。
 * 预览页 /sample/order-create 或被其他页面当组件嵌入时，只派发事件，把跳转交给外层，
 * 避免被全局登录守卫拦截，也避免嵌入场景莫名跳走。
 */
const isOrderCreateRoute = computed(
  () => route.name === 'OrderCreate' || route.name === 'OrderEdit'
)

/** 表单模型：单一数据源，四个区块共享同一份对象 */
const model = reactive<OrderFormModel>({
  ...createOrderForm(),
  ...JSON.parse(JSON.stringify(props.initial ?? {}))
})

/** 当前货主详情（联系人 + 可用地址），货主变化时统一加载一次 */
const shipperDetail = ref<ShipperDetailVO | null>(null)
/** 货主详情加载中 */
const shipperDetailLoading = ref(false)
/** 编辑回显：当前货主不在下拉前 N 条时用于显示名称 */
const shipperFallback = ref<ShipperOptionVO | null>(null)
/** 货主详情请求序号，防止快速切换货主时旧响应覆盖新数据 */
let shipperDetailSeq = 0

/** 四个区块实例，用于校验与滚动定位 */
const baseSection = ref<any>(null)
const routeSection = ref<any>(null)
const goodsSection = ref<any>(null)
const priceSection = ref<any>(null)

/** 是否正在保存，防止重复提交 */
const saving = ref(false)

/** 是否集装箱运输 */
const isContainer = computed(() => model.businessTypeCode === TRANSPORT_TYPE.CONTAINER)

/** 初始快照，用于「取消」时判断是否有未保存修改 */
let snapshot = JSON.stringify(model)

/**
 * 草稿 key：新增与每张编辑单分开存，避免 A 单草稿污染新增页
 * （key 规则集中在 type.ts 的 draftStorageKey）
 */
const draftKey = draftStorageKey(
  props.editId ? 'edit' : 'create',
  props.editId ? Number(props.editId) : undefined
)

/**
 * 只有正式路由 /order/create、/order/edit/:orderId 才启用草稿与离开保护，
 * 预览页 /sample/order-create、被其他页面嵌入时都不落盘，避免污染本地存储。
 */
const draftEnabled = computed(() => route.name === 'OrderCreate' || route.name === 'OrderEdit')

/** 草稿是否已处理完（恢复询问结束前不写盘，防止把空表单覆盖到旧草稿上） */
let draftReady = false
/** 草稿防抖定时器 */
let draftTimer: ReturnType<typeof setTimeout> | undefined

/** 读取本地草稿，损坏数据直接丢弃 */
function readDraft(): Partial<OrderFormModel> | null {
  try {
    const raw = localStorage.getItem(draftKey)
    if (!raw) return null
    const parsed: unknown = JSON.parse(raw)
    return parsed && typeof parsed === 'object' ? (parsed as Partial<OrderFormModel>) : null
  } catch {
    return null
  }
}

/** 写草稿：表单每次改动后防抖 800ms 落盘 */
function writeDraft() {
  try {
    localStorage.setItem(draftKey, JSON.stringify(model))
  } catch {
    // 隐私模式或超配额时静默失败，不影响主流程
  }
}

/** 清除草稿（保存成功、放弃草稿、取消、清空时调用） */
function clearDraft() {
  if (draftTimer) {
    clearTimeout(draftTimer)
    draftTimer = undefined
  }
  try {
    localStorage.removeItem(draftKey)
  } catch {
    // 忽略
  }
}

/** 是否有未保存修改：与初始快照比对整份模型 */
function hasUnsavedChanges() {
  return JSON.stringify(model) !== snapshot
}

// 深度监听表单：改动后防抖写草稿
watch(
  model,
  () => {
    if (!draftEnabled.value || !draftReady || saving.value) return
    // 与快照一致说明刚保存/清空过，没必要再写一份一模一样的草稿
    if (!hasUnsavedChanges()) return
    if (draftTimer) clearTimeout(draftTimer)
    draftTimer = setTimeout(writeDraft, 800)
  },
  { deep: true }
)

/** 进入页面：有草稿先问用户是否恢复 */
onMounted(async () => {
  if (!draftEnabled.value) return
  const draft = readDraft()
  if (draft) {
    try {
      await ElMessageBox.confirm('检测到上次未提交的内容，是否恢复？', '恢复草稿', {
        confirmButtonText: '恢复草稿',
        cancelButtonText: '放弃草稿',
        type: 'info'
      })
      Object.assign(model, draft)
      ElMessage.success('已恢复上次填写的内容')
    } catch {
      clearDraft()
    }
  }
  draftReady = true
})

/** 关闭/刷新标签页：有未保存修改时让浏览器弹原生确认，并先落一份草稿 */
function handleBeforeUnload(event: BeforeUnloadEvent) {
  if (!draftEnabled.value || !hasUnsavedChanges()) return
  writeDraft()
  event.preventDefault()
  event.returnValue = ''
}

onMounted(() => window.addEventListener('beforeunload', handleBeforeUnload))
onBeforeUnmount(() => {
  window.removeEventListener('beforeunload', handleBeforeUnload)
  if (draftTimer) clearTimeout(draftTimer)
})

/**
 * 路由离开保护：点侧边菜单、浏览器后退都会触发
 * 保存成功后 snapshot 已同步，因此主动跳转不会弹框
 */
onBeforeRouteLeave(() => {
  if (!draftEnabled.value || !hasUnsavedChanges()) return true
  writeDraft()
  return ElMessageBox.confirm('当前内容尚未保存，确定离开？', '提示', {
    confirmButtonText: '确定离开',
    cancelButtonText: '继续编辑',
    type: 'warning'
  })
    .then(() => true)
    .catch(() => false)
})

/**
 * 运输类型变化时的联动：
 * 1. 普货运输不需要业务类型和柜型，清空已选值
 * 2. 路线名称列表按运输类型过滤，旧路线不再有效，一并清空
 */
watch(
  () => model.businessTypeCode,
  () => {
    model.containerBusinessTypeId = undefined
    model.cabinetId = undefined
    model.transportRouteId = undefined
    model.distance = undefined
  }
)

/** 当前运输类型是否为集装箱，供子组件之外判断（保留导出便于测试） */
defineExpose({ isContainer })

/** 新建货主：货主维护属于往来单位模块，先给出明确提示 */
function handleCreateShipper() {
  ElMessage.info('新建货主请前往「往来单位 - 货主管理」维护，本页暂不提供快捷新建')
}

/**
 * 加载货主详情（联系人与可用地址）
 * @param shipperId 货主 ID
 * @param silent 静默模式：编辑回显时不弹「已停用」等提示
 */
async function loadShipperDetail(shipperId: number, silent = false) {
  const seq = ++shipperDetailSeq
  shipperDetailLoading.value = true
  shipperDetail.value = null
  try {
    const detail = await getShipperDetail(shipperId)
    if (seq !== shipperDetailSeq) return
    shipperDetail.value = detail

    // 回显名称兜底：详情返回后补全简称，避免下拉里只显示全称
    if (shipperFallback.value?.shipperId === shipperId) {
      shipperFallback.value = {
        shipperId,
        shipperName: detail.shipperName,
        shortName: detail.shortName
      }
    }

    if (!silent && detail.disableFlag === 1) {
      ElMessage.warning(
        `货主「${detail.shortName || detail.shipperName}」已停用，请重新选择其他货主`
      )
    }
  } catch (error) {
    if (seq !== shipperDetailSeq) return
    shipperDetail.value = null
    if (!silent) {
      const message = error instanceof Error ? error.message : '获取货主联系人/地址失败'
      ElMessage.error(message)
    }
  } finally {
    if (seq === shipperDetailSeq) {
      shipperDetailLoading.value = false
    }
  }
}

/**
 * 货主变化：清空旧联系人/地址，并加载新货主的联系人与可用地址
 * @param shipperId 新货主 ID
 * @param option 选中的货主
 */
function handleShipperChange(shipperId: number | null, option: ShipperOptionVO | null) {
  shipperFallback.value = option
  // 联系人属于旧货主，切换后必须清空，避免带着失效值提交
  model.shipperContact = undefined
  shipperDetail.value = null

  if (!shipperId) {
    shipperDetailSeq += 1
    shipperDetailLoading.value = false
    return
  }
  loadShipperDetail(shipperId)
}

const mapVisible = ref(false)
const mapRow = ref<OrderPathForm>()
const mapCenter = ref<string>()

function handleMapPick(row: OrderPathForm) {
  mapRow.value = row
  mapCenter.value = row.longitude != null && row.latitude != null
    ? `${Number(row.longitude).toFixed(6)},${Number(row.latitude).toFixed(6)}`
    : undefined
  mapVisible.value = true
}

function handleMapError(message: string) {
  mapVisible.value = false
  ElMessage.error(message)
}

function applyMapPoint(point: PickerResult) {
  const row = mapRow.value
  if (!row || !mapVisible.value) return
  const parts = String(point.location).split(',')
  const longitude = Number(parts[0])
  const latitude = Number(parts[1])
  if (parts.length !== 2 || parts.some(part => !part.trim()) ||
      !Number.isFinite(longitude) || Math.abs(longitude) > 180 ||
      !Number.isFinite(latitude) || Math.abs(latitude) > 90) {
    ElMessage.warning('未获取到有效坐标，请重新选点')
    return
  }
  row.longitude = longitude
  row.latitude = latitude
  const address = point.address?.trim() || point.name?.trim()
  if (address) row.address = address
  else ElMessage.info('已更新坐标，请核对详细地址')
  mapVisible.value = false
}

// OrderFormPage 已根据当前账号读取订单，初始化时补全货主选项与联系人。
if (props.editId && model.shipperId) {
  shipperFallback.value = {
    shipperId: model.shipperId,
    shipperName: props.shipperName || String(model.shipperId),
    shortName: null
  }
  void loadShipperDetail(model.shipperId, true)
}

/**
 * 汇总校验：字段级交给 MyForm，跨字段规则由各区块自己负责
 * @returns 失败的区块 key 与提示文案
 */
async function validateAll(): Promise<{ failed: string[]; messages: string[] }> {
  const failed: string[] = []
  const messages: string[] = []

  const baseOk = (await baseSection.value?.validate?.()) ?? true
  if (!baseOk) {
    failed.push('base')
    messages.push('请检查基础信息中的必填项')
  }

  const priceOk = (await priceSection.value?.validate?.()) ?? true
  if (!priceOk) {
    failed.push('price')
    messages.push('请填写单趟应收、应付运价')
  }

  const routeMessages: string[] = routeSection.value?.validate?.() ?? []
  if (routeMessages.length) {
    failed.push('route')
    messages.push(routeMessages[0] ?? '路线信息不完整')
  }

  const goodsMessages: string[] = goodsSection.value?.validate?.() ?? []
  if (goodsMessages.length) {
    failed.push('goods')
    messages.push(goodsMessages[0] ?? '货物信息不完整')
  }

  return { failed, messages }
}

/**
 * 滚动到第一个校验失败的区块
 * @param failed 失败区块 key
 */
function scrollToFirstError(failed: string[]) {
  const refs: Record<string, any> = {
    base: baseSection.value,
    route: routeSection.value,
    goods: goodsSection.value,
    price: priceSection.value
  }
  const firstFailed = failed[0]
  const target = firstFailed ? refs[firstFailed] : undefined
  nextTick(() => {
    const el = target?.$el as HTMLElement | undefined
    el?.scrollIntoView({ behavior: 'smooth', block: 'center' })
  })
}

/**
 * 组装提交数据：去掉空地点行，补齐严格 DTO 的必填字段
 * 说明：能走到这里说明必填校验已通过，因此这里使用断言收敛类型
 */
function buildPayload(): OrderAddDTO {
  const pathList = model.pathList
    .filter((row) => row.province || row.address || row.contactName || row.contactPhone)
    .map((row) => ({
      // 编辑回填时带上地点主键，update 才知道这一行是「改」而不是「新增」
      orderPathId: row.orderPathId,
      type: row.type,
      province: row.province,
      provinceName: row.provinceName,
      city: row.city,
      cityName: row.cityName,
      district: row.district,
      districtName: row.districtName,
      address: row.address,
      contactName: row.contactName,
      contactPhone: row.contactPhone,
      longitude: row.longitude,
      latitude: row.latitude
    }))

  return {
    shipperId: Number(model.shipperId),
    scheduleId: Number(model.scheduleId),
    businessTypeCode: model.businessTypeCode,
    // 普货运输不提交业务类型与柜型，避免后端收到无意义的 ID
    containerBusinessTypeId: isContainer.value ? model.containerBusinessTypeId : undefined,
    cabinetId: isContainer.value ? model.cabinetId : undefined,
    orderType: 1,
    splitTransportFlag: model.splitTransportFlag,
    areaId: model.areaId,
    distance: model.distance,
    taxPoint: model.taxPoint,
    loadTime: model.loadTime ?? '',
    unloadTime: model.unloadTime ?? '',
    latestPackingTime: model.latestPackingTime,
    shipperContact: model.shipperContact,
    shipperOrderNumber: model.shipperOrderNumber,
    singleTripReceiveAmount: Number(model.singleTripReceiveAmount),
    singleTripFreightAmount: Number(model.singleTripFreightAmount),
    remark: model.remark,
    transportRouteId: model.transportRouteId,
    goodsList: model.goodsList.map(toGoodsDTO),
    pathList
  }
}

/**
 * 保存并继续创建：保留货主、调度员、运输类型、区域、税点、客户联系人，
 * 其余（时间、路线、地点、货物、运价、备注）全部清空
 */
function resetForNextOrder() {
  const kept = {
    shipperId: model.shipperId,
    scheduleId: model.scheduleId,
    businessTypeCode: model.businessTypeCode,
    containerBusinessTypeId: model.containerBusinessTypeId,
    cabinetId: model.cabinetId,
    areaId: model.areaId,
    taxPoint: model.taxPoint,
    shipperContact: model.shipperContact
  }
  Object.assign(model, createOrderForm(), kept)
  baseSection.value?.clearValidate?.()
  routeSection.value?.clearValidate?.()
  goodsSection.value?.clearValidate?.()
  priceSection.value?.clearValidate?.()
  snapshot = JSON.stringify(model)
}

/**
 * 回到订单列表
 * 仅在正式路由下执行；预览页 / 组件嵌入场景不跳转，由外层接事件处理
 */
function goOrderList() {
  if (!isOrderCreateRoute.value) return
  router.push(
    props.editId
      ? {
          name: 'OrderDetail',
          query: { ...writeQuery(readQuery(route.query)), orderId: props.editId }
        }
      : { name: 'OrderList' }
  )
}

/**
 * 保存
 * @param mode 保存方式：保存 / 保存并继续创建 / 保存并分配司机
 */
async function handleSave(mode: SaveMode) {
  if (saving.value) return
  saving.value = true
  try {
    const { failed, messages } = await validateAll()
    if (failed.length) {
      ElMessage.error(messages[0] ?? '请完善表单后再提交')
      scrollToFirstError(failed)
      return
    }

    const payload = buildPayload()
    if (!user.user?.id) throw new Error('请重新登录后保存')
    const orderId = props.editId || (await createOrder(payload))
    if (props.editId) await updateOrder({ ...payload, orderId: Number(props.editId) })
    ElMessage.success(`订单已保存，订单ID：${orderId}`)
    snapshot = JSON.stringify(model)
    // 已落库的内容不再需要草稿，避免下次进来重复恢复
    clearDraft()
    emit('saved', { orderId, payload })

    if (mode === 'again') {
      resetForNextOrder()
      ElMessage.info('已保留基础信息，可继续创建下一单')
      return
    }
    if (mode === 'assign') {
      emit('assign', orderId)
      if (isOrderCreateRoute.value) {
        await router.push({
          name: 'OrderDetail',
          query: { ...writeQuery(readQuery(route.query)), orderId, assign: '1' }
        })
      }
      return
    }
    emit('back-to-list', orderId)
    goOrderList()
  } catch (err) {
    ElMessage.error((err as Error).message || '保存失败，请稍后重试')
  } finally {
    saving.value = false
  }
}

/** 取消：有未保存修改时二次确认 */
async function handleCancel() {
  if (saving.value) return
  const changed = hasUnsavedChanges()
  if (!changed) {
    clearDraft()
    emit('cancel')
    goOrderList()
    return
  }
  try {
    await ElMessageBox.confirm('当前内容尚未保存，确定取消创建？', '提示', {
      confirmButtonText: '确定取消',
      cancelButtonText: '继续编辑',
      type: 'warning'
    })
    clearDraft()
    emit('cancel')
    goOrderList()
  } catch {
    // 用户选择继续编辑，停留当前页面
  }
}

/**
 * 清空（仅新增态）：把表单恢复成空白，同时清掉草稿与校验提示
 * 编辑态不提供该按钮，避免误清空已入库订单
 */
async function handleClear() {
  if (saving.value) return
  try {
    await ElMessageBox.confirm('清空后本次填写的内容不可恢复，确定清空？', '清空表单', {
      confirmButtonText: '确定清空',
      cancelButtonText: '取消',
      type: 'warning'
    })
  } catch {
    return
  }
  Object.assign(model, createOrderForm())
  shipperDetail.value = null
  shipperFallback.value = null
  baseSection.value?.clearValidate?.()
  routeSection.value?.clearValidate?.()
  goodsSection.value?.clearValidate?.()
  priceSection.value?.clearValidate?.()
  clearDraft()
  snapshot = JSON.stringify(model)
  ElMessage.success('已清空')
}
</script>

<style scoped>
.order-create {
  display: flex;
  flex-direction: column;
  gap: 12px;
}

.order-create__footer {
  display: flex;
  align-items: center;
  justify-content: space-between;
  gap: 12px;
  padding: 10px 14px;
  background-color: #fff;
  border-radius: 5px;
}

.order-create__left,
.order-create__actions {
  display: flex;
  align-items: center;
  gap: 10px;
}
</style>
