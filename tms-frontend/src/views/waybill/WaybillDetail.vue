<template>
  <section class="waybill-detail-page" aria-labelledby="waybill-detail-title">
    <header>
      <router-link v-if="route.query.orderId" :to="{ name: 'OrderDetail', query: route.query }">
        返回订单详情
      </router-link>
      <router-link v-else :to="{ name: 'WaybillList' }">返回运单列表</router-link>
      <h1 id="waybill-detail-title">运单详情</h1>
    </header>
    <WaybillDetailContent :waybill-id="waybillId" :local-detail="localDetail" />
  </section>
</template>

<script setup lang="ts">
import { computed } from 'vue'
import { useRoute } from 'vue-router'
import { useUserStore } from '@/stores/user'
import { allOrders, findOrder, address, unitName } from '@/apis/order/order-store'
import { GOODS_TYPE_ITEMS } from '@/apis/order/constants'
import { toWaybillDetailVO } from '@/apis/waybill'
import WaybillDetailContent from './WaybillDetailContent.vue'

const route = useRoute()
const waybillId = computed(() =>
  typeof route.params.waybillId === 'string' ? route.params.waybillId : undefined
)
const user = useUserStore()
const localDetail = computed(() => {
  const id = waybillId.value
  if (!id) return
  const order = route.query.orderId
    ? findOrder(user.user?.id, String(route.query.orderId))
    : allOrders(user.user?.id).find((o) => o.waybills.some((w) => w.id === id))
  const bill = order?.waybills.find((w) => w.id === id)
  if (!order || !bill) return
  const goods = order.payload.goodsList?.[bill.goodsIndex]
  return toWaybillDetailVO({
    waybillId: id,
    waybillNumber: id,
    status: 'transporting',
    orderNo: order.orderNo,
    shipperName: order.consignor,
    transportMode: order.transportType,
    driverName: bill.driver,
    vehicleNumber: bill.vehicle,
    createTime: new Date(bill.createdAt).toLocaleString('zh-CN'),
    goods: goods
      ? [
          {
            id: String(bill.goodsIndex),
            name: goods.goodsName,
            category:
              GOODS_TYPE_ITEMS.find((t) => t.code === goods.goodsType)?.label ?? goods.goodsType,
            quantity: bill.quantity,
            unit: unitName(goods.goodsUnit),
            remark: goods.remark
          }
        ]
      : [],
    stops: (order.payload.pathList ?? [])
      .filter((p) => p.type === 2 || p.type === 3)
      .map((p) => ({
        type: p.type === 2 ? 'loading' : 'unloading',
        address: address(p),
        contactName: p.contactName,
        contactPhone: p.contactPhone,
        expectedTime: p.type === 2 ? order.payload.loadTime : order.payload.unloadTime
      }))
  })
})
</script>

<style scoped>
.waybill-detail-page { min-width: 0; }
header { margin-bottom: 16px; }
header a { color: var(--el-color-primary); }
h1 { margin: 8px 0 0; font-size: 22px; }
</style>
