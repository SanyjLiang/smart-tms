<template>
  <el-empty v-if="id && loading" description="正在加载订单…" />
  <template v-else>
    <el-empty v-if="id && !editable" description="订单不存在或当前状态无法编辑">
      <router-link :to="{ name: 'OrderList', query: listQuery }">返回订单列表</router-link>
    </el-empty>
    <OrderForm
      v-else
      :key="JSON.stringify([user.user?.id, id])"
      :initial="formInitial"
      :shipper-name="shipperName"
      :edit-id="id || undefined"
    />
  </template>
</template>
<script setup lang="ts">
import { computed, ref, watch } from 'vue'
import { useRoute } from 'vue-router'
import { useUserStore } from '@/stores/user'
import { getOrderDetail } from '@/apis/order'
import type { OrderAddDTO, OrderDetailVO } from '@/apis/order/type'
import { readQuery, writeQuery } from './list-query'
import OrderForm from './create/Index.vue'
const route = useRoute(),
  user = useUserStore()
const id = computed(() => {
  const param = route.params.orderId
  if (typeof param === 'string' && param) return param
  return typeof route.query.orderId === 'string' ? route.query.orderId : ''
})
const detail = ref<OrderDetailVO>()
const loading = ref(false)
const editable = computed(() => detail.value?.status === 50)
const listQuery = computed(() => writeQuery(readQuery(route.query)))

/** 详情 → 新增/编辑表单的 initial（子表带主键，update 时才知道改还是增；areaPath 用于区域级联回显） */
function detailToInitial(
  d: OrderDetailVO
): Partial<OrderAddDTO> & { areaPath?: string[] } {
  return {
    shipperId: d.shipperId,
    scheduleId: d.scheduleId,
    businessTypeCode: d.businessTypeCode,
    containerBusinessTypeId: d.containerBusinessTypeId,
    cabinetId: d.cabinetId,
    orderType: d.orderType,
    nftEnterpriseId: d.nftEnterpriseId,
    splitTransportFlag: !!d.splitTransportFlag,
    areaId: d.areaId,
    areaPath: d.areaPath,
    distance: d.distance,
    taxPoint: d.taxPoint,
    loadTime: d.loadTime,
    unloadTime: d.unloadTime,
    latestPackingTime: d.latestPackingTime,
    shipperContact: d.shipperContact,
    shipperOrderNumber: d.shipperOrderNumber,
    singleTripReceiveAmount: d.singleTripReceiveAmount,
    singleTripFreightAmount: d.singleTripFreightAmount,
    remark: d.remark,
    transportRouteId: d.transportRouteId,
    goodsList: d.goodsList ?? [],
    pathList: d.pathList ?? []
  }
}
const formInitial = computed(() => (id.value && detail.value ? detailToInitial(detail.value) : undefined))
const shipperName = computed(() => detail.value?.consignor || detail.value?.shortName || '')
watch(
  [id, () => user.user?.id],
  async () => {
    if (!id.value) {
      detail.value = undefined
      return
    }
    loading.value = true
    try {
      detail.value = await getOrderDetail(Number(id.value))
    } catch {
      detail.value = undefined
    } finally {
      loading.value = false
    }
  },
  { immediate: true }
)
</script>