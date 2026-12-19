<script lang="ts" setup>
import type { Choice, MobileOrder } from '@/api/business/orders'
import { dispatchOrder, fetchOrder } from '@/api/business/orders'
import { fetchDrivers } from '@/api/mobile/drivers'
import { fetchVehiclePage } from '@/api/mobile/vehicle'
import { formatDate } from '@/utils/format'

definePage({ name: 'order-dispatch', style: { navigationBarTitleText: '指派司机' } })

const router = useRouter()
const toast = useGlobalToast()
const id = ref('')
const order = ref<MobileOrder>()
const loading = ref(false)
const submitting = ref(false)
const error = ref('')
const driver = ref<Choice>()
const vehicle = ref<Choice>()
const loadTime = ref(0)
const unloadTime = ref(0)
const businessDate = ref(Date.now())
const settleMode = ref(10)
const transportMode = ref(10)
const receive = ref('')
const cash = ref('')
const oil = ref('0')
const containerNumber = ref('')
const leadSealNumber = ref('')
const remark = ref('')
const quantities = ref<Record<string, string>>({})
const settleModes = [{ value: 10, label: '到付' }, { value: 20, label: '月结' }]
const transportModes = [{ value: 10, label: '长途' }, { value: 20, label: '短驳内部' }, { value: 30, label: '短驳外部' }]

async function load() {
  loading.value = true
  error.value = ''
  try {
    const result = await fetchOrder(id.value)
    if (result.status !== 50)
      throw new Error('当前订单不可指派司机')
    order.value = result
    loadTime.value = Date.parse((result.loadTime ?? '').replace(' ', 'T')) || 0
    unloadTime.value = Date.parse((result.unloadTime ?? '').replace(' ', 'T')) || 0
    receive.value = String(result.singleTripReceiveAmount ?? 0)
    cash.value = String(result.singleTripFreightAmount ?? 0)
    quantities.value = Object.fromEntries((result.goodsList ?? []).filter(item => item.orderGoodsId)
      .map(item => [item.orderGoodsId!, String(item.remainGoodsQuantity ?? item.goodsQuantity)]))
  }
  catch (err) {
    error.value = err instanceof Error ? err.message : '订单加载失败'
  }
  finally {
    loading.value = false
  }
}

onLoad((query) => {
  id.value = String(query?.id ?? '')
  void load()
})

async function drivers(keyword: string) {
  const { rows } = await fetchDrivers({ pageIndex: 1, pageSize: 30 }, keyword, 2)
  return rows.map(row => ({ label: row.driverName, value: row.driverId }))
}

async function vehicles(keyword: string) {
  const { rows } = await fetchVehiclePage({ pageIndex: 1, pageSize: 50, keyword, auditStatus: 2 })
  return rows.filter(row => row.auditStatus === 'approved').map(row => ({ label: row.plateNo, value: row.id }))
}

async function submit() {
  if (loading.value || submitting.value || !order.value)
    return
  if (!driver.value || !vehicle.value)
    return toast.error('请选择司机和车辆')
  if (!businessDate.value || !loadTime.value || !unloadTime.value || loadTime.value > unloadTime.value)
    return toast.error('请核对业务日期及装卸时间')

  const goodsFormList = []
  for (const item of order.value.goodsList ?? []) {
    if (!item.orderGoodsId)
      continue
    const quantity = quantities.value[item.orderGoodsId] || '0'
    const remaining = item.remainGoodsQuantity ?? item.goodsQuantity
    if (!/^\d{1,8}(?:\.\d{1,3})?$/.test(quantity) || Number(quantity) > remaining)
      return toast.error(`${item.goodsName}的分配量不能超过剩余数量，最多三位小数`)
    if (Number(quantity) > 0)
      goodsFormList.push({ orderItemId: item.orderGoodsId, goodsQuantity: Number(quantity) })
  }
  if (!goodsFormList.length)
    return toast.error('请至少填写一项货物的指派数量')
  if (![receive.value, cash.value, oil.value].every(amount => /^\d{1,12}(?:\.\d{1,2})?$/.test(amount)))
    return toast.error('请填写非负金额，最多两位小数')

  submitting.value = true
  try {
    await dispatchOrder({
      orderId: id.value,
      driverId: driver.value.value,
      vehicleId: vehicle.value.value,
      businessDate: formatDate(businessDate.value),
      loadTime: formatDate(loadTime.value, true).replace(' ', 'T'),
      unloadTime: formatDate(unloadTime.value, true).replace(' ', 'T'),
      settleMode: settleMode.value,
      transportMode: transportMode.value,
      receiveAmount: Number(receive.value),
      cashAmount: Number(cash.value),
      oilCardAmount: Number(oil.value),
      containerNumber: containerNumber.value.trim() || undefined,
      leadSealNumber: leadSealNumber.value.trim() || undefined,
      remark: remark.value.trim() || undefined,
      goodsFormList,
    })
    toast.success('司机已指派')
    router.back()
  }
  catch (err) {
    toast.error(err instanceof Error ? err.message : '指派司机失败')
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
    <wd-button v-else-if="error" plain @click="load">
      {{ error }}，重试
    </wd-button>
    <template v-else-if="order">
      <detail-section :title="order.orderNo || order.orderId">
        <business-choice label="司机" :selected="driver?.label" :query="drivers" @select="driver = $event" />
        <business-choice label="车辆" :selected="vehicle?.label" :query="vehicles" @select="vehicle = $event" />
        <order-field v-model="businessDate" mode="date" label="业务日期" />
        <order-field v-model="loadTime" mode="datetime" label="装货时间" />
        <order-field v-model="unloadTime" mode="datetime" label="卸货时间" />
        <order-field v-model="settleMode" mode="select" label="结算方式" :columns="settleModes" />
        <order-field v-model="transportMode" mode="select" label="运输方式" :columns="transportModes" />
        <order-field v-if="order.businessTypeCode === 1002998" v-model="containerNumber" label="集装箱号" placeholder="选填" />
        <order-field v-if="order.businessTypeCode === 1002998" v-model="leadSealNumber" label="铅封号" placeholder="选填" />
        <order-field v-model="receive" label="应收金额（元）" type="digit" />
        <order-field v-model="cash" label="现金应付（元）" type="digit" />
        <order-field v-model="oil" label="油卡应付（元）" type="digit" />
        <order-field v-model="remark" label="备注" placeholder="选填" />
      </detail-section>

      <detail-section title="分配货物">
        <template v-for="item in order.goodsList" :key="item.orderGoodsId">
          <order-field v-if="item.orderGoodsId" v-model="quantities[item.orderGoodsId]" :label="item.goodsName" :placeholder="`剩余 ${item.remainGoodsQuantity ?? item.goodsQuantity}`" type="digit" />
        </template>
      </detail-section>

      <form-action-bar submit-text="确认指派" :loading="submitting" show-cancel @submit="submit" @cancel="router.back()" />
    </template>
  </view>
</template>
