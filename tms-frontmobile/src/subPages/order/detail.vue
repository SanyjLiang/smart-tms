<script lang="ts" setup>
import type { MobileOrder } from '@/api/business/orders'
import { cancelOrder, fetchOrder, GOODS_UNITS, ORDER_PATH_LABEL, ORDER_STATUS_LABEL } from '@/api/business/orders'

definePage({ name: 'order-detail', style: { navigationBarTitleText: '订单详情' } })

const router = useRouter()
const toast = useGlobalToast()
const dialog = useGlobalDialog()
const id = ref('')
const order = ref<MobileOrder>()
const loading = ref(false)
const cancelling = ref(false)
const error = ref('')
const canDispatch = computed(() => order.value?.status === 50 && order.value.goodsList?.some(
  item => item.orderGoodsId && (item.remainGoodsQuantity ?? item.goodsQuantity) > 0,
))

async function load() {
  if (loading.value)
    return
  loading.value = true
  error.value = ''
  try {
    if (!id.value)
      throw new Error('缺少订单编号')
    order.value = await fetchOrder(id.value)
  }
  catch (err) {
    order.value = undefined
    error.value = err instanceof Error ? err.message : '订单加载失败'
  }
  finally {
    loading.value = false
  }
}

onLoad((query) => {
  id.value = String(query?.id ?? '')
})
onShow(load)

function confirmCancel() {
  if (!order.value || cancelling.value || order.value.status !== 50 || order.value.scheduleFlag)
    return
  dialog.confirm({
    title: '取消订单',
    msg: `确定取消订单 ${order.value.orderNo || id.value}？`,
    success: async () => {
      if (cancelling.value)
        return
      cancelling.value = true
      try {
        await cancelOrder(id.value)
        toast.success('订单已取消')
        await load()
      }
      catch (err) {
        toast.error(err instanceof Error ? err.message : '取消订单失败')
      }
      finally {
        cancelling.value = false
      }
    },
  })
}
</script>

<template>
  <view class="pb-6">
    <view v-if="loading" class="p-4">
      <wd-loading />
    </view>
    <wd-button v-else-if="error" plain @click="load">
      {{ error }}，重试
    </wd-button>
    <template v-else-if="order">
      <detail-section :title="order.orderNo || order.orderId">
        <template #right>
          <wd-tag>{{ ORDER_STATUS_LABEL[order.status] || '未知状态' }}</wd-tag>
        </template>
        <detail-field-list
          :fields="[
            { label: '货主', value: order.shortName || order.consignor },
            { label: '调度员', value: order.scheduleName },
            { label: '调度状态', value: order.scheduleFlag ? '已指派' : '未指派' },
            { label: '装货时间', value: order.loadTime },
            { label: '卸货时间', value: order.unloadTime },
            { label: '客户订单号', value: order.shipperOrderNumber },
            { label: '应收运价', value: order.singleTripReceiveAmount },
            { label: '应付运价', value: order.singleTripFreightAmount },
            { label: '备注', value: order.remark },
          ]"
        />
      </detail-section>

      <detail-section v-if="order.pathList?.length" title="运输地点">
        <wd-cell v-for="(item, index) in order.pathList" :key="index" :title="ORDER_PATH_LABEL[item.type]" :label="[item.contactName, item.contactPhone].filter(Boolean).join(' / ')" :value="[item.provinceName, item.cityName, item.districtName, item.address].filter(Boolean).join(' ')" />
      </detail-section>

      <detail-section v-if="order.goodsList?.length" title="货物明细">
        <wd-cell
          v-for="(item, index) in order.goodsList"
          :key="item.orderGoodsId || index"
          :title="item.goodsName"
          :label="item.remark"
          :value="`${item.goodsQuantity}${GOODS_UNITS.find(unit => Number(unit.value) === item.goodsUnit)?.label || ''} · 剩余 ${item.remainGoodsQuantity ?? item.goodsQuantity}`"
        />
      </detail-section>

      <view class="flex flex-wrap gap-2 px-3 py-2">
        <wd-button size="small" plain @click="router.push({ name: 'order-form', params: { copyId: id } })">
          复制订单
        </wd-button>
        <wd-button v-if="canDispatch" size="small" @click="router.push({ name: 'order-dispatch', params: { id } })">
          指派司机
        </wd-button>
        <wd-button v-if="order.status === 50 && !order.scheduleFlag" size="small" type="danger" plain :loading="cancelling" @click="confirmCancel">
          取消订单
        </wd-button>
      </view>
    </template>
  </view>
</template>
