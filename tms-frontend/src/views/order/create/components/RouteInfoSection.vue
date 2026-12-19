<template>
  <section-card title="路线信息">
    <template #extra> 运输距离：{{ form.distance ?? 0 }} 公里 </template>

    <table class="route-table">
      <tbody>
        <!-- 运输路线：选择后自动回填四类地点和里程 -->
        <tr>
          <th class="route-table__label">运输路线</th>
          <td class="route-table__route" colspan="5">
            <entity-select
              v-model="form.transportRouteId"
              class="route-table__route-select"
              value-key="id"
              label-key="routeName"
              :load-options="loadRouteNames"
              :params="{ routeType: form.businessTypeCode }"
              placeholder="请选择"
              width="240px"
              @change="handleRouteChange"
            />
            <el-link
              type="primary"
              underline="never"
              :href="routeMaintenanceUrl"
              target="_blank"
              rel="noopener"
            >添加路线</el-link>
            <el-link type="primary" underline="never" @click="addPath(PATH_TYPE.LOAD)">
              添加装货地址
            </el-link>
            <el-link type="primary" underline="never" @click="addPath(PATH_TYPE.UNLOAD)">
              添加卸货地址
            </el-link>
          </td>
        </tr>

        <!-- 货主可用地址：选中后填入装货地址，切换货主时自动清理 -->
        <tr>
          <th class="route-table__label">货主地址</th>
          <td class="route-table__route" colspan="5">
            <el-select
              v-model="selectedAddressId"
              class="route-table__address-select"
              :placeholder="addressPlaceholder"
              :disabled="!form.shipperId || addressOptions.length === 0"
              :loading="addressLoading"
              clearable
              filterable
              @change="handleAddressSelect"
            >
              <el-option
                v-for="item in addressOptions"
                :key="String(item.mailAddressId)"
                :label="formatAddressOption(item)"
                :value="item.mailAddressId"
              />
            </el-select>
            <span class="route-table__hint">
              {{
                form.shipperId
                  ? addressOptions.length
                    ? '选择后自动填入装货地址的省市区、详细地址和联系人'
                    : '该货主暂无可用地址，可手工填写'
                  : '请先选择货主'
              }}
            </span>
          </td>
        </tr>

        <!-- 四类地点，装货/卸货可增行 -->
        <template v-for="group in groups" :key="group.type">
          <tr v-for="(row, index) in group.rows" :key="rowKey(row)">
            <th v-if="index === 0" class="route-table__label" :rowspan="group.rows.length">
              {{ group.label }}
            </th>
            <td class="route-table__area" :class="{ 'is-error': isError(row) }">
              <area-cascader
                :model-value="areaCodeOf(row)"
                :path="pathCodes(row)"
                placeholder="请选择地区"
                @select="handleAreaSelect(row, $event)"
              />
            </td>
            <td :class="{ 'is-error': isError(row) }">
              <el-input v-model="row.address" placeholder="请输入详细地址" clearable />
            </td>
            <td>
              <el-input v-model="row.contactName" placeholder="请输入联系人" clearable />
            </td>
            <td>
              <el-input v-model="row.contactPhone" placeholder="请输入联系电话" clearable />
            </td>
            <td class="route-table__actions">
              <el-link type="primary" underline="never" @click="emit('map-pick', row)">
                地图选点
              </el-link>
              <el-link
                v-if="canRemove(group.type)"
                type="primary"
                underline="never"
                @click="removeRow(row)"
              >
                移除
              </el-link>
            </td>
          </tr>
        </template>
      </tbody>
    </table>
  </section-card>
</template>

<script setup lang="ts">
import { computed, ref, watch } from 'vue'
import { useRouter } from 'vue-router'
import { BUSINESS_PATHS } from '@/config/business'
import { ElMessage } from 'element-plus'
import EntitySelect from '@/components/entity-select/EntitySelect.vue'
import { getRouteDetail, queryRouteNames } from '@/apis/order'
import { PATH_TYPE, PATH_TYPE_LABEL, TRANSPORT_TYPE } from '@/apis/order/constants'
import type { TransportRouteDetailVO, OrderPathType } from '@/apis/order/type'
import type { ShipperAddressVO } from '@/apis/shipper/type'
import SectionCard from './SectionCard.vue'
import AreaCascader from './AreaCascader.vue'
import { createPath, type AreaSelectPayload, type OrderFormModel, type OrderPathForm } from '../type'

/** 组件属性 */
const props = defineProps<{
  model: OrderFormModel
  /** 当前货主的可用地址，由页面在货主变化时统一加载 */
  addressList?: ShipperAddressVO[]
  /** 地址选项是否加载中 */
  addressLoading?: boolean
}>()

/** 共享模型别名，四个区块改的是页面上的同一份对象 */
const form = props.model
const routeMaintenanceUrl = useRouter().resolve(BUSINESS_PATHS.transportRoutes).href

/** 组件事件 */
const emit = defineEmits<{
  /** 点击地图选点，交由页面接入地图组件 */
  (event: 'map-pick', row: OrderPathForm): void
}>()

/** 校验错误标记：key 为行在 pathList 中的下标 */
const errorMap = ref<Record<string, boolean>>({})

/**
 * 当前运输类型下需要展示的地点类型：
 * - 集装箱：提箱 / 装货 / 卸货 / 还箱（涉及集装箱提还）
 * - 普货：只保留装货 / 卸货（普货无箱，提箱、还箱不展示也不提交）
 */
const visibleTypes = computed<number[]>(() =>
  form.businessTypeCode === TRANSPORT_TYPE.CONTAINER
    ? [PATH_TYPE.PICKUP, PATH_TYPE.LOAD, PATH_TYPE.UNLOAD, PATH_TYPE.RETURN]
    : [PATH_TYPE.LOAD, PATH_TYPE.UNLOAD]
)

/** 四类地点的分组结构，用于表格 rowspan 渲染；普货时提箱/还箱分组不出现 */
const groups = computed(() =>
  visibleTypes.value.map((type) => ({
    type,
    label: PATH_TYPE_LABEL[type],
    rows: form.pathList.filter((row) => row.type === type)
  }))
)

/**
 * 运输类型切换联动：
 * - 切到普货：移除提箱/还箱行，避免隐藏的旧值被提交；
 * - 切回集装箱：补齐空的提箱/还箱行，保证界面结构完整。
 * 校验错误同步清除，防止隐藏字段残留红字。
 */
watch(
  () => form.businessTypeCode,
  (code) => {
    if (code === TRANSPORT_TYPE.GENERAL) {
      for (let i = form.pathList.length - 1; i >= 0; i--) {
        const row = form.pathList[i]
        if (!row) continue
        const type = row.type
        if (type === PATH_TYPE.PICKUP || type === PATH_TYPE.RETURN) {
          form.pathList.splice(i, 1)
        }
      }
    } else if (code === TRANSPORT_TYPE.CONTAINER) {
      ensureTypeRow(PATH_TYPE.PICKUP)
      ensureTypeRow(PATH_TYPE.RETURN)
    }
    clearValidate()
  }
)

/** 货主地址下拉选中值（仅前端状态，不提交） */
const selectedAddressId = ref<number | null>(null)

/** 可选的货主地址：过滤掉没有 ID 的脏数据，保证下拉值可用 */
const addressOptions = computed(() =>
  (props.addressList ?? []).filter(
    (item): item is ShipperAddressVO & { mailAddressId: number } => item.mailAddressId != null
  )
)

/** 货主地址下拉占位文案 */
const addressPlaceholder = computed(() => {
  if (!form.shipperId) return '请先选择货主'
  if (props.addressLoading) return '地址加载中…'
  if (!addressOptions.value.length) return '该货主暂无可用地址'
  return '请选择货主地址'
})

/**
 * 地址选项展示：默认地址加前缀，附收件人与电话
 */
function formatAddressOption(item: ShipperAddressVO): string {
  const region = [item.receiveProvinceName, item.receiveCityName, item.receiveDistrictName]
    .filter((part): part is string => Boolean(part))
    .join('')
  const person = item.receivePerson ? `（${item.receivePerson}）` : ''
  const prefix = item.defaultFlag === 1 ? '[默认] ' : ''
  return `${prefix}${region}${item.receiveAddress ?? ''}${person}`
}

/**
 * 选中货主地址：填入装货地址行；没有装货行时自动补一条
 * 同时记录来源货主，切换货主时只清理由旧货主带入的行
 * @param mailAddressId 地址 ID
 */
function handleAddressSelect(mailAddressId: number | null) {
  if (!mailAddressId) return
  const address = addressOptions.value.find((item) => item.mailAddressId === mailAddressId)
  if (!address) return

  let target = form.pathList.find((row) => row.type === PATH_TYPE.LOAD)
  if (!target) {
    target = createPath(PATH_TYPE.LOAD)
    const unloadIndex = form.pathList.findIndex((row) => row.type === PATH_TYPE.UNLOAD)
    form.pathList.splice(unloadIndex >= 0 ? unloadIndex : form.pathList.length, 0, target)
  }

  target.province = address.receiveProvinceCode ? String(address.receiveProvinceCode) : undefined
  target.provinceName = address.receiveProvinceName ?? undefined
  target.city = address.receiveCityCode ? String(address.receiveCityCode) : undefined
  target.cityName = address.receiveCityName ?? undefined
  target.district = address.receiveDistrictCode ? String(address.receiveDistrictCode) : undefined
  target.districtName = address.receiveDistrictName ?? undefined
  target.address = address.receiveAddress ?? undefined
  target.contactName = address.receivePerson ?? undefined
  target.contactPhone = address.receivePersonPhone ?? undefined
  target._shipperId = form.shipperId
  target._mailAddressId = address.mailAddressId ?? undefined
  clearValidate()
}

/**
 * 清空某行地址字段（仅用于货主切换时清理旧货主带入的数据）
 */
function clearAddressRow(row: OrderPathForm) {
  row.province = undefined
  row.provinceName = undefined
  row.city = undefined
  row.cityName = undefined
  row.district = undefined
  row.districtName = undefined
  row.address = undefined
  row.contactName = undefined
  row.contactPhone = undefined
  row._shipperId = undefined
  row._mailAddressId = undefined
}

/**
 * 货主切换：清空旧货主地址选项与由旧货主带入的地点行
 */
watch(
  () => form.shipperId,
  (shipperId) => {
    selectedAddressId.value = null
    form.pathList.forEach((row) => {
      if (row._shipperId !== undefined && row._shipperId !== shipperId) {
        clearAddressRow(row)
      }
    })
    clearValidate()
  }
)

/** 确保某类型至少有一行空地点，提箱插在装货前，还箱追加在末尾 */
function ensureTypeRow(type: OrderPathType) {
  if (form.pathList.some((row) => row.type === type)) return
  const row = createPath(type)
  if (type === PATH_TYPE.PICKUP) {
    const firstLoadIndex = form.pathList.findIndex((item) => item.type === PATH_TYPE.LOAD)
    form.pathList.splice(firstLoadIndex === -1 ? 0 : firstLoadIndex, 0, row)
  } else {
    form.pathList.push(row)
  }
}

/** 当前运输类型下的路线名称数据源 */
function loadRouteNames(params?: Record<string, any>) {
  const routeType = Number(params?.routeType ?? form.businessTypeCode)
  return queryRouteNames(routeType)
}

/** 行唯一 key（pathList 中的下标，增删后会重建，仅用于渲染） */
function rowKey(row: OrderPathForm) {
  return `${row.type}-${form.pathList.indexOf(row)}`
}

/** 地区级联的绑定值：优先区县，其次市、省 */
function areaCodeOf(row: OrderPathForm) {
  return row.district || row.city || row.province
}

/** 地区级联的完整路径，用于回填后显示省/市/区三级文本 */
function pathCodes(row: OrderPathForm) {
  return [row.province, row.city, row.district].filter((v): v is string => Boolean(v))
}

/** 只有装货和卸货地点允许移除，且至少要保留一行 */
function canRemove(type: number) {
  if (type !== PATH_TYPE.LOAD && type !== PATH_TYPE.UNLOAD) return false
  return form.pathList.filter((row) => row.type === type).length > 1
}

/** 行是否处于校验错误状态 */
function isError(row: OrderPathForm) {
  return Boolean(errorMap.value[String(form.pathList.indexOf(row))])
}

/**
 * 地区选择：把级联返回的省市区编码与名称写回当前行
 * @param row 当前地点行
 * @param payload 级联选择结果
 */
function handleAreaSelect(row: OrderPathForm, payload: AreaSelectPayload | null) {
  if (!payload) {
    row.province = undefined
    row.provinceName = undefined
    row.city = undefined
    row.cityName = undefined
    row.district = undefined
    row.districtName = undefined
    return
  }
  row.province = payload.codes[0]
  row.provinceName = payload.names[0]
  row.city = payload.codes[1]
  row.cityName = payload.names[1]
  row.district = payload.codes[2]
  row.districtName = payload.names[2]
}

/**
 * 选中运输路线：按路线详情重建地点行并回填里程
 * 说明：选择路线视为「用路线模板覆盖地点」，因此会替换用户之前手动填写的地点行
 * @param value 路线ID
 */
async function handleRouteChange(value: number | undefined) {
  if (!value) {
    form.distance = undefined
    return
  }
  try {
    const detail = await getRouteDetail(value)
    if (!detail) {
      ElMessage.warning('未查询到该路线详情，请手工填写地点')
      return
    }
    applyRouteDetail(detail)
  } catch (err) {
    ElMessage.error((err as Error).message || '查询路线详情失败')
  }
}

/**
 * 用路线详情覆盖地点行
 * @param detail 路线详情
 */
function applyRouteDetail(detail: TransportRouteDetailVO) {
  form.distance = detail.mileage
  // 只按当前运输类型可见的地点类型重建：普货路线详情本身也只有装/卸两行
  const rows: OrderPathForm[] = visibleTypes.value.map((type) => {
    const matched = detail.pathList?.find((path) => path.type === type)
    return matched ? { ...matched, type: type as OrderPathType } : createPath(type as OrderPathType)
  })
  // 原地替换，避免重新给 prop 的嵌套属性赋值
  form.pathList.splice(0, form.pathList.length, ...rows)
  clearValidate()
}

/**
 * 添加地点行：插入到同类型最后一行的后面
 * @param type 地点类型
 */
function addPath(type: 1 | 2 | 3 | 4) {
  const lastIndex = form.pathList.map((row) => row.type).lastIndexOf(type)
  form.pathList.splice(lastIndex + 1, 0, createPath(type))
}

/** 移除地点行 */
function removeRow(row: OrderPathForm) {
  const index = form.pathList.indexOf(row)
  if (index < 0) return
  form.pathList.splice(index, 1)
  clearValidate()
}

/**
 * 路线区校验
 * @returns 错误提示列表，空数组代表通过
 */
function validate(): string[] {
  const messages: string[] = []
  errorMap.value = {}

  // 装货、卸货是接口强制的
  ;[PATH_TYPE.LOAD, PATH_TYPE.UNLOAD].forEach((type) => {
    const exists = form.pathList.some((row) => row.type === type && row.address?.trim())
    if (!exists) messages.push(`请至少添加一个${PATH_TYPE_LABEL[type]}`)
  })

  form.pathList.forEach((row, index) => {
    // 普货下提箱/还箱已被移除，这里再兜底跳过不可见类型
    if (!visibleTypes.value.includes(row.type)) return
    const hasAny =
      row.province || row.city || row.address || row.contactName || row.contactPhone
    // 整行为空的非必填地点（提箱、还箱）直接跳过
    if (!hasAny) return
    const key = String(index)
    if (!row.province || !row.city) {
      messages.push(`${PATH_TYPE_LABEL[row.type]}：请选择省市区`)
      errorMap.value[key] = true
    }
    if (!row.address) {
      messages.push(`${PATH_TYPE_LABEL[row.type]}：请输入详细地址`)
      errorMap.value[key] = true
    }
  })

  return messages
}

/** 清除错误标记 */
function clearValidate() {
  errorMap.value = {}
}

defineExpose({ validate, clearValidate })
</script>

<style scoped>
.route-table {
  width: 100%;
  border-collapse: collapse;
  table-layout: fixed;
}

.route-table th,
.route-table td {
  border: 1px solid var(--el-border-color-lighter);
  padding: 6px 12px;
  vertical-align: middle;
}

.route-table__label {
  width: 110px;
  background-color: #f7f8fa;
  font-weight: 400;
  font-size: 13px;
  color: var(--el-text-color-regular);
  text-align: right;
  white-space: nowrap;
}

.route-table__route {
  text-align: left;
}

.route-table__route-select {
  display: inline-block;
  width: 240px;
  margin-right: 16px;
  vertical-align: middle;
}

.route-table__address-select {
  width: 360px;
  margin-right: 12px;
  vertical-align: middle;
}

.route-table__hint {
  color: var(--el-text-color-secondary);
  font-size: 12px;
}

.route-table :deep(.el-link) {
  margin-right: 12px;
  font-size: 13px;
}

.route-table__actions {
  white-space: nowrap;
}

/* 省市区列宽略窄，避免四列输入挤在一起 */
.route-table__area {
  width: 16%;
}

.route-table td.is-error :deep(.el-input__wrapper),
.route-table td.is-error :deep(.el-select__wrapper) {
  box-shadow: 0 0 0 1px var(--el-color-danger) inset;
}
</style>
