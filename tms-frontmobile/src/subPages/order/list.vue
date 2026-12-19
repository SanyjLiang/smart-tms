<script lang="ts" setup>
import type { MobileOrder } from '@/api/business/orders'
import { fetchOrders, ORDER_STATUS_LABEL } from '@/api/business/orders'

definePage({ name: 'order-list', style: { navigationStyle: 'custom', navigationBarTitleText: '订单管理', enablePullDownRefresh: true } })

const router = useRouter()
const keyword = ref('')
const status = ref('')
const tabs = [{ value: '', label: '全部' }, ...Object.entries(ORDER_STATUS_LABEL).map(([value, label]) => ({ value, label }))]
const { rows, count, loading, state, error, search, retry, initialized, refresh } = useMobileListPage<MobileOrder>({
  fetcher: query => fetchOrders(query, keyword.value.trim(), status.value ? Number(status.value) : undefined),
  keyOf: row => row.orderId,
  pullDownRefresh: true,
})

onShow(() => {
  if (initialized.value)
    void refresh()
})
</script>

<template>
  <mobile-list-page :count="count" :loading="loading" :state="state" :error="error" empty-tip="暂无订单" fab @retry="retry" @fab="router.push({ name: 'order-form' })">
    <template #header>
      <mobile-search-bar v-model="keyword" variant="navbar" back placeholder="搜索订单号 / 货主" @search="search" />
      <status-filter-tabs v-model="status" variant="underline" :options="tabs" @change="search" />
    </template>
    <record-card
      v-for="order in rows"
      :key="order.orderId"
      :title="order.orderNo || order.orderId"
      :status="{ label: ORDER_STATUS_LABEL[order.status] || '未知状态', color: order.status === 50 ? 'primary' : 'default' }"
      :fields="[
        { label: '货主', value: order.shortName || order.consignor },
        { label: '装货时间', value: order.loadTime },
        { label: '卸货时间', value: order.unloadTime },
        { label: '调度', value: order.scheduleFlag ? '已指派' : '未指派' },
      ]"
      clickable
      @click="router.push({ name: 'order-detail', params: { id: order.orderId } })"
    />
  </mobile-list-page>
</template>
