<script lang="ts" setup>
import type { MobileOrder, OrderDraft, OrderGoods, OrderPath } from '@/api/business/orders'
import { fetchOrder, fetchOrderChoices, GOODS_TYPES, GOODS_UNITS, publishOrder } from '@/api/business/orders'
import { formatDate } from '@/utils/format'

definePage({ name: 'order-form', style: { navigationBarTitleText: '发布订单' } })

const router = useRouter()
const toast = useGlobalToast()
const loading = ref(false)
const submitting = ref(false)
const error = ref('')
const copyId = ref('')
const shipper = ref('')
const employee = ref('')
const cabinet = ref('')
const business = ref('')
const transportTypes = [{ value: 1002996, label: '普货运输' }, { value: 1002998, label: '集装箱运输' }]

const draft = ref<Partial<OrderDraft>>({ businessTypeCode: 1002996 })
const newGoods = (): OrderGoods => ({ goodsName: '', goodsType: '', goodsQuantity: 0, goodsUnit: 30 })
const goods = ref<OrderGoods[]>([newGoods()])
const emptyPath = (type: number): OrderPath => ({ type, province: '', provinceName: '', city: '', cityName: '', address: '' })
const paths = ref<OrderPath[]>([1, 2, 3, 4].map(emptyPath))
const loadDate = ref(0)
const unloadDate = ref(0)
const receive = ref('')
const freight = ref('')
const container = computed(() => draft.value.businessTypeCode === 1002998)

function copyOrder(source: MobileOrder) {
  const {
    consignor,
    shortName,
    scheduleName,
    pathList,
    goodsList,
    shipperId,
    scheduleId,
    businessTypeCode,
    containerBusinessTypeId,
    cabinetId,
    orderType,
    nftEnterpriseId,
    splitTransportFlag,
    areaId,
    distance,
    taxPoint,
    latestPackingTime,
    transportRouteId,
    shipperContact,
    shipperOrderNumber,
    loadTime,
    unloadTime,
    singleTripReceiveAmount,
    singleTripFreightAmount,
    remark,
  } = source
  draft.value = {
    shipperId,
    scheduleId,
    businessTypeCode: businessTypeCode ?? 1002996,
    containerBusinessTypeId,
    cabinetId,
    orderType,
    nftEnterpriseId,
    splitTransportFlag,
    areaId,
    distance,
    taxPoint,
    latestPackingTime,
    transportRouteId,
    shipperContact,
    shipperOrderNumber,
    remark,
  }
  shipper.value = shortName || consignor || String(shipperId ?? '')
  employee.value = scheduleName || String(scheduleId ?? '')
  cabinet.value = String(cabinetId ?? '')
  business.value = String(containerBusinessTypeId ?? '')
  goods.value = goodsList?.length
    ? goodsList.map(({ goodsName, goodsQuantity, goodsType, goodsUnit, remark }) => ({ goodsName, goodsQuantity, goodsType, goodsUnit, remark }))
    : [newGoods()]
  paths.value = (pathList?.length ? pathList : [2, 3].map(emptyPath)).map((row) => {
    const { orderPathId: _, ...path } = row as OrderPath & { orderPathId?: string }
    return path
  })
  for (const type of [1, 2, 3, 4]) {
    if (!paths.value.some(path => path.type === type))
      paths.value.push(emptyPath(type))
  }
  loadDate.value = parseTime(loadTime)
  unloadDate.value = parseTime(unloadTime)
  receive.value = String(singleTripReceiveAmount ?? '')
  freight.value = String(singleTripFreightAmount ?? '')
}

function parseTime(value?: string) {
  const time = Date.parse((value || '').replace(' ', 'T'))
  return Number.isFinite(time) ? time : 0
}

async function loadCopy() {
  loading.value = true
  error.value = ''
  try {
    copyOrder(await fetchOrder(copyId.value))
  }
  catch (err) {
    error.value = err instanceof Error ? err.message : '订单加载失败'
  }
  finally {
    loading.value = false
  }
}

onLoad((query) => {
  copyId.value = String(query?.copyId ?? '')
  if (copyId.value) {
    uni.setNavigationBarTitle({ title: '复制订单' })
    void loadCopy()
  }
})

async function submit() {
  if (loading.value || submitting.value || error.value)
    return
  const { shipperId, scheduleId, businessTypeCode } = draft.value
  if (!shipperId || !scheduleId || !businessTypeCode)
    return toast.error('请选择货主、调度员和运输类型')
  if (container.value && (!draft.value.containerBusinessTypeId || !draft.value.cabinetId))
    return toast.error('请选择集装箱业务类型和柜型')
  const load = loadDate.value
  const unload = unloadDate.value
  if (!load || !unload || load > unload)
    return toast.error('请选择正确的装卸货时间')
  const activePaths = paths.value.filter(path => container.value || path.type === 2 || path.type === 3)
  if (activePaths.some(row => !row.province || !row.city || !row.address.trim()))
    return toast.error('请填写各地点的省市和详细地址')
  if (!goods.value.length || goods.value.some(row => !row.goodsName.trim() || !row.goodsType.trim() || !/^\d{1,8}(?:\.\d{1,3})?$/.test(String(row.goodsQuantity)) || Number(row.goodsQuantity) <= 0))
    return toast.error('请填写货物名称、类型编码和大于零的数量，数量最多三位小数')
  if (![receive.value, freight.value].every(value => /^\d{1,12}(?:\.\d{1,2})?$/.test(value)))
    return toast.error('请填写有效的应收和应付运价，最多两位小数')

  submitting.value = true
  try {
    await publishOrder({
      ...draft.value,
      shipperId,
      scheduleId,
      businessTypeCode,
      cabinetId: container.value ? draft.value.cabinetId : undefined,
      containerBusinessTypeId: container.value ? draft.value.containerBusinessTypeId : undefined,
      latestPackingTime: container.value ? draft.value.latestPackingTime : undefined,
      loadTime: `${formatDate(load, true)}:00`,
      unloadTime: `${formatDate(unload, true)}:00`,
      singleTripReceiveAmount: Number(receive.value),
      singleTripFreightAmount: Number(freight.value),
      goodsList: goods.value.map(row => ({ ...row, goodsName: row.goodsName.trim(), goodsType: row.goodsType.trim(), goodsQuantity: Number(row.goodsQuantity), goodsUnit: Number(row.goodsUnit) })),
      pathList: activePaths,
    })
    toast.success('订单已发布')
    router.back()
  }
  catch (err) {
    toast.error(err instanceof Error ? err.message : '发布失败')
  }
  finally {
    submitting.value = false
  }
}
</script>

<template>
  <view class="pb-24">
    <view v-if="loading" class="p-4">
      <wd-loading />
    </view>
    <wd-button v-else-if="error" plain @click="loadCopy">
      {{ error }}，重试
    </wd-button>
    <template v-else>
      <detail-section title="基本信息">
        <business-choice label="货主" :selected="shipper" :query="(text: string) => fetchOrderChoices('shipper', text)" @select="draft.shipperId = $event.value; shipper = $event.label" />
        <business-choice label="调度员" :selected="employee" :query="(text: string) => fetchOrderChoices('employee', text)" @select="draft.scheduleId = $event.value; employee = $event.label" />
        <order-field mode="select" :model-value="draft.businessTypeCode ?? 1002996" label="运输类型" :columns="transportTypes" @update:model-value="draft.businessTypeCode = Number($event)" />
        <template v-if="container">
          <business-choice label="集装箱业务" :selected="business" :query="(text: string) => fetchOrderChoices('business', text)" @select="draft.containerBusinessTypeId = $event.value; business = $event.label" />
          <business-choice label="柜型" :selected="cabinet" :query="(text: string) => fetchOrderChoices('cabinet', text)" @select="draft.cabinetId = $event.value; cabinet = $event.label" />
        </template>
        <order-field v-model="draft.shipperContact" label="客户联系人" placeholder="选填" />
        <order-field v-model="draft.shipperOrderNumber" label="客户订单号" placeholder="选填" />
        <order-field v-model="loadDate" mode="datetime" label="装货时间" placeholder="请选择" />
        <order-field v-model="unloadDate" mode="datetime" label="卸货时间" placeholder="请选择" />
        <order-field v-model="receive" label="应收运价（元）" type="digit" placeholder="请输入金额" />
        <order-field v-model="freight" label="应付运价（元）" type="digit" placeholder="请输入金额" />
        <order-field v-model="draft.remark" label="备注" placeholder="选填" />
      </detail-section>

      <template v-for="(path, index) in paths" :key="index">
        <order-location v-if="container || path.type === 2 || path.type === 3" v-model="paths[index]" />
      </template>

      <detail-section title="货物信息">
        <view class="goods-tip" @click="router.push({ name: 'goods-prohibited' })">
          请勿发布及托运危险货物、违禁货物 <text>查看更多 ›</text>
        </view>
        <view v-for="(item, index) in goods" :key="index" class="mb-3 border-b border-gray-200 pb-2">
          <order-field v-model="item.goodsName" label="货物名称" placeholder="请输入" />
          <order-field v-model="item.goodsType" mode="select" label="货物类型" :columns="GOODS_TYPES" />
          <order-field :model-value="item.goodsQuantity || ''" label="货物数量" type="digit" placeholder="请输入" @update:model-value="item.goodsQuantity = Number($event)" />
          <order-field v-model="item.goodsUnit" mode="select" label="单位" :columns="GOODS_UNITS.map(unit => ({ ...unit, value: Number(unit.value) }))" />
          <order-field v-model="item.remark" label="货物备注" placeholder="选填" />
          <wd-button v-if="goods.length > 1" size="small" type="danger" plain @click="goods.splice(index, 1)">
            移除货物
          </wd-button>
        </view>
        <wd-button size="small" plain @click="goods.push(newGoods())">
          添加货物
        </wd-button>
      </detail-section>
      <form-action-bar submit-text="发布订单" :loading="submitting" show-cancel @submit="submit" @cancel="router.back()" />
    </template>
  </view>
</template>

<style scoped>
.goods-tip{color:#b56a20;font-size:13px;padding:10px;background:#fff7e8;border-radius:6px;margin:6px 0}
.goods-tip text{color:#2d7aff}
</style>
