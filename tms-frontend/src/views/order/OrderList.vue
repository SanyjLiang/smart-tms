<template>
  <section class="orders">
    <el-card shadow="never"
      ><h2>订单列表</h2>
      <el-form inline @submit.prevent="search">
        <el-form-item v-for="field in inputs" :key="field.prop" :label="field.label">
          <el-input v-model="draft[field.prop]" :placeholder="field.placeholder" clearable />
        </el-form-item>
        <el-form-item label="创建时间"
          ><el-date-picker
            v-model="draft.dates"
            type="daterange"
            value-format="YYYY-MM-DD"
            start-placeholder="开始日期"
            end-placeholder="结束日期"
        /></el-form-item>
        <el-button type="primary" native-type="submit">查询</el-button
        ><el-button @click="reset">重置</el-button>
      </el-form>
    </el-card>
    <StatusTabs :model-value="state.status" :options="tabs" @change="changeStatus" />
    <ListToolbar @refresh="refresh">
      <el-button type="primary" @click="router.push({ name: 'OrderCreate' })">新增订单</el-button>
      <OrderActions :order="selected.length === 1 ? selected[0] : undefined" @changed="refresh" />
      <template #settings
        ><TableColumnSettings :entries="entries" @toggle="toggle" @move="move" @restore="restore"
      /></template>
    </ListToolbar>
    <el-alert v-if="error" type="error" :title="error" :closable="false" />
    <MyTable
      ref="table"
      :tabdata="page"
      :tabdatacolumns="visible"
      istabmultiple
      :hide-single-page="false"
      :tabattr="{ 'row-key': 'orderId' }"
      @selection-change="selected = $event"
      @page-change="paginate"
    >
      <template #customercell="{ row, column }">
        <router-link
          v-if="column.prop === 'orderNo'"
          :to="{ name: 'OrderDetail', query: { ...route.query, orderId: row.orderId } }"
          >{{ row.orderNo }}</router-link
        >
        <StatusTag v-else-if="column.prop === 'status'" :value="row.status" :options="statuses" />
        <template v-else-if="column.prop === 'loadTime'">{{ row.loadTime || '—' }}</template>
        <template v-else-if="column.prop === 'unloadTime'">{{ row.unloadTime || '—' }}</template>
        <template v-else-if="column.prop === 'createTime'">{{
          row.createTime ? new Date(row.createTime).toLocaleString('zh-CN') : '—'
        }}</template>
        <template v-else-if="column.prop === 'transportType'">{{
          transportTypeName(row.businessTypeCode)
        }}</template>
        <template v-else>{{ row[column.prop as keyof OrderPageVO] || '—' }}</template>
      </template>
    </MyTable>
  </section>
</template>
<script setup lang="ts">
import { ref, computed, watch } from 'vue'
import { useRoute, useRouter } from 'vue-router'
import { useUserStore } from '@/stores/user'
import MyTable from '@/components/mytable/MyTable.vue'
import StatusTag from '@/components/listpage/StatusTag.vue'
import { useTableColumns } from '@/composables/useTableColumns'
import TableColumnSettings from '@/components/listpage/TableColumnSettings.vue'
import StatusTabs from '@/components/listpage/StatusTabs.vue'
import ListToolbar from '@/components/listpage/ListToolbar.vue'
import { queryOrderPage } from '@/apis/order'
import { TRANSPORT_TYPE_OPTIONS } from '@/apis/order/constants'
import type { OrderPageQuery, OrderPageVO } from '@/apis/order/type'
import { defaultFilters, statuses } from '@/apis/order/order-store'
import OrderActions from './OrderActions.vue'
import { readQuery, writeQuery } from './list-query'
const route = useRoute(),
  router = useRouter(),
  user = useUserStore()
const tabs = [{ label: '全部', value: 'all' }, ...statuses]
const inputs = [
  { prop: 'orderNo', label: '订单号', placeholder: '请输入订单号' },
  { prop: 'consignor', label: '货主', placeholder: '请输入货主名称' },
  { prop: 'salesName', label: '销售', placeholder: '请输入销售姓名' },
  { prop: 'scheduleName', label: '调度员', placeholder: '请输入调度员姓名' },
  { prop: 'keyword', label: '关键字', placeholder: '货物、地点或客户订单号' }
] as const
const columns = [
  ['orderNo', '订单号', 220],
  ['status', '状态', 100],
  ['consignor', '货主', 160],
  ['scheduleName', '调度员', 120],
  ['managerName', '销售', 100],
  ['transportType', '运输类型', 110],
  ['placingLocation', '装货地点', 180],
  ['unloadingLocation', '卸货地点', 180],
  ['loadTime', '装货时间', 170],
  ['unloadTime', '卸货时间', 170],
  ['createTime', '创建时间', 170]
] as const
const tableColumns = columns.map(([prop, label, width]) => ({ prop, label, 'min-width': width }))
const { entries, visible, toggle, move, restore } = useTableColumns(
  () => tableColumns,
  () => 'order-list',
  () => user.user?.id
)
function transportTypeName(code?: number) {
  return TRANSPORT_TYPE_OPTIONS.find((item) => item.value === code)?.label ?? '—'
}
const table = ref<{ clearSelection: () => void }>(),
  selected = ref<OrderPageVO[]>([]),
  error = ref('')
const state = computed(() => readQuery(route.query)),
  draft = ref(defaultFilters())
const page = ref({ pageIndex: 1, pageSize: 10, total: 0, rows: [] as OrderPageVO[] })

/** 把前端查询条件映射成后端 POST /order/query-order-page 支持的字段 */
function toQuery(s: ReturnType<typeof readQuery>): OrderPageQuery {
  const f = s.filters
  const keywords = [f.keyword, f.salesName, f.scheduleName]
    .map((value) => value.trim())
    .filter(Boolean)
    .join(' ')
  return {
    pageIndex: s.pageIndex,
    pageSize: s.pageSize,
    orderNo: f.orderNo.trim() || undefined,
    consignor: f.consignor.trim() || undefined,
    keywords: keywords || undefined,
    status: s.status === 'all' ? undefined : Number(s.status),
    startTime: f.dates?.[0],
    endTime: f.dates?.[1]
  }
}
async function refresh() {
  const s = state.value
  selected.value = []
  table.value?.clearSelection()
  try {
    const result = await queryOrderPage(toQuery(s))
    const last = Math.max(1, Math.ceil(result.total / s.pageSize))
    if (s.pageIndex > last) {
      navigate({ ...s, pageIndex: last })
      return
    }
    page.value = { ...result, pageIndex: s.pageIndex, pageSize: s.pageSize }
    error.value = ''
  } catch (err) {
    error.value = (err as Error).message || '订单加载失败，请点击刷新重试'
    page.value = { pageIndex: 1, pageSize: s.pageSize, rows: [], total: 0 }
  }
}
function navigate(s: ReturnType<typeof readQuery>) {
  const to = { name: 'OrderList', query: writeQuery(s) }
  if (router.resolve(to).fullPath === route.fullPath) refresh()
  else void router.replace(to)
}
function search() {
  navigate({ ...state.value, filters: draft.value, pageIndex: 1 })
}
function reset() {
  draft.value = defaultFilters()
  navigate({ ...state.value, filters: draft.value, status: 'all', pageIndex: 1 })
}
function paginate(p: { pageIndex: number; pageSize: number }) {
  navigate({ ...state.value, ...p })
}
function changeStatus(value: string | number) {
  navigate({ ...state.value, status: value, pageIndex: 1 })
}
watch(
  [() => route.fullPath, () => user.user?.id],
  () => {
    if (route.name === 'OrderList') {
      draft.value = readQuery(route.query).filters
      refresh()
    }
  },
  { immediate: true }
)
</script>
<style scoped>
.orders {
  display: grid;
  gap: 10px;
  min-width: 0;
}
h2 {
  font-size: 18px;
  margin: 0 0 16px;
}
.orders :deep(.el-form-item) {
  margin: 0 16px 10px 0;
}
a {
  color: var(--el-color-primary);
}
</style>