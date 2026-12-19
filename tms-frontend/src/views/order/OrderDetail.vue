<template>
  <section class="detail">
    <header>
      <router-link :to="{ name: 'OrderList', query: listQuery }">返回订单列表</router-link>
      <h2>订单详情</h2>
      <OrderActions v-if="orderRef" ref="actions" :order="orderRef" @changed="refresh" />
    </header>
    <el-empty v-if="loading" description="正在加载订单…" />
    <el-empty v-else-if="!detail" description="未找到该订单" />
    <template v-else>
      <DetailSection title="基本信息"
        ><el-descriptions :column="3" border>
          <el-descriptions-item label="订单号">{{ detail.orderNo }}</el-descriptions-item>
          <el-descriptions-item label="订单状态"
            ><StatusTag :value="detail.status" :options="statuses"
          /></el-descriptions-item>
          <el-descriptions-item label="货主">{{ shipperName }}</el-descriptions-item>
          <el-descriptions-item label="调度员">{{ detail.scheduleName || '—' }}</el-descriptions-item>
          <el-descriptions-item label="销售">{{ detail.managerName || '—' }}</el-descriptions-item>
          <el-descriptions-item label="运输类型">{{ transportTypeName }}</el-descriptions-item>
          <el-descriptions-item label="装货时间">{{ detail.loadTime || '—' }}</el-descriptions-item>
          <el-descriptions-item label="卸货时间">{{ detail.unloadTime || '—' }}</el-descriptions-item>
          <el-descriptions-item label="创建时间">{{
            detail.createTime ? new Date(detail.createTime).toLocaleString('zh-CN') : '—'
          }}</el-descriptions-item>
          <el-descriptions-item label="备注">{{ detail.remark || '—' }}</el-descriptions-item>
        </el-descriptions></DetailSection
      >
      <DetailSection title="运输路线"
        ><el-table :data="detail.pathList ?? []">
          <el-table-column label="地点类型"
            ><template #default="{ row }">{{
              PATH_TYPE_LABEL[row.type as OrderPathType] ?? '—'
            }}</template></el-table-column
          >
          <el-table-column label="地址"
            ><template #default="{ row }">{{ pathText(row as OrderPathDTO) }}</template></el-table-column
          >
          <el-table-column prop="contactName" label="联系人" /><el-table-column
            prop="contactPhone"
            label="联系电话"
          /> </el-table
      ></DetailSection>
      <DetailSection title="货物明细"
        ><el-table v-if="detail.goodsList?.length" :data="detail.goodsList">
          <el-table-column prop="goodsName" label="货物名称" />
          <el-table-column label="货物类型"
            ><template #default="{ row }">{{
              GOODS_TYPE_ITEMS.find((t) => t.code === row.goodsType)?.label || row.goodsType || '—'
            }}</template></el-table-column
          >
          <el-table-column label="货物总量"
            ><template #default="{ row }"
              >{{ row.goodsQuantity ?? '—' }}{{ unitName(row.goodsUnit) }}</template
            ></el-table-column
          >
        </el-table>
        <p v-else>暂无货物明细</p></DetailSection
      >
      <DetailSection title="关联运单"
        ><el-table :data="linkedWaybills" empty-text="暂无关联运单">
          <el-table-column label="运单号" min-width="180"
            ><template #default="{ row }"
              ><router-link
                :to="{
                  name: 'WaybillDetail',
                  params: { waybillId: row.id },
                  query: { ...listQuery, orderId: detail.orderId }
                }"
                >{{ row.number || row.id }}</router-link
              ></template
            ></el-table-column
          >
          <el-table-column prop="driver" label="司机" min-width="100" /><el-table-column
            prop="vehicle"
            label="车牌号"
            min-width="120"
          /> </el-table
      ></DetailSection>
    </template>
  </section>
</template>
<script setup lang="ts">
import type { OrderPathDTO, OrderPathType, OrderDetailVO } from '@/apis/order/type'
import { computed, nextTick, ref, watch } from 'vue'
import { useRoute, useRouter } from 'vue-router'
import DetailSection from '@/components/detail/DetailSection.vue'
import StatusTag from '@/components/listpage/StatusTag.vue'
import {
  GOODS_TYPE_ITEMS,
  GOODS_UNIT_OPTIONS,
  PATH_TYPE_LABEL,
  TRANSPORT_TYPE_OPTIONS
} from '@/apis/order/constants'
import { getOrderDetail } from '@/apis/order'
import { listWaybills } from '@/apis/waybill'
import { statuses } from '@/apis/order/order-store'
import { readQuery, writeQuery } from './list-query'
import OrderActions from './OrderActions.vue'
const route = useRoute(),
  router = useRouter()
const detail = ref<OrderDetailVO>()
const loading = ref(false)
const actions = ref<InstanceType<typeof OrderActions>>()
const listQuery = computed(() => writeQuery(readQuery(route.query)))
const shipperName = computed(() => detail.value?.shortName || detail.value?.consignor || '—')
const transportTypeName = computed(
  () =>
    TRANSPORT_TYPE_OPTIONS.find((t) => t.value === detail.value?.businessTypeCode)?.label ?? '—'
)
const unitName = (unit?: number) => GOODS_UNIT_OPTIONS.find((u) => u.value === unit)?.label ?? ''
const pathText = (p: OrderPathDTO) =>
  [p.provinceName, p.cityName, p.districtName, p.address].filter(Boolean).join(' ')
/** 传给 OrderActions 的订单引用：列表/详情操作要用的状态与货物明细都从这里取 */
const orderRef = computed(() => {
  const d = detail.value
  if (!d) return undefined
  return {
    orderId: d.orderId,
    orderNo: d.orderNo,
    status: d.status,
    payload: { ...d, goodsList: d.goodsList ?? [], pathList: d.pathList ?? [] }
  }
})
const linkedWaybills = ref<Array<{ id: string | number; number?: string; driver?: string; vehicle?: string }>>([])
/** 关联运单：按订单号查真实运单（J9 POST /waybill/query） */
async function loadLinkedWaybills(orderNo?: string) {
  if (!orderNo) {
    linkedWaybills.value = []
    return
  }
  try {
    const res = await listWaybills({ orderNo, pageIndex: 1, pageSize: 100 })
    linkedWaybills.value = (res.rows ?? []).map((row) => ({
      id: row.waybillId,
      number: row.waybillNumber,
      driver: row.driverName ?? '',
      vehicle: row.vehicleNumber ?? ''
    }))
  } catch {
    linkedWaybills.value = []
  }
}
async function refresh() {
  const orderId = route.query.orderId
  if (!orderId || typeof orderId !== 'string') {
    detail.value = undefined
    return
  }
  loading.value = true
  try {
    detail.value = await getOrderDetail(orderId)
    void loadLinkedWaybills(detail.value?.orderNo)
  } catch {
    detail.value = undefined
  } finally {
    loading.value = false
  }
}
watch(
  () => route.fullPath,
  async () => {
    if (route.name !== 'OrderDetail') return
    await refresh()
    if (route.query.assign === '1') {
      await nextTick()
      actions.value?.openDispatch()
      void router.replace({
        name: 'OrderDetail',
        query: { ...listQuery.value, orderId: route.query.orderId }
      })
    }
  },
  { immediate: true }
)
</script>
<style scoped>
header {
  display: flex;
  align-items: center;
  gap: 10px;
  flex-wrap: wrap;
  margin-bottom: 16px;
}
h2 {
  font-size: 20px;
  margin: 0 auto 0 0;
}
a {
  color: var(--el-color-primary);
}
</style>