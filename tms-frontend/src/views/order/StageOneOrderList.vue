<template>
  <ListPage
    :key="user.user?.id"
    title="订单列表"
    table-id="order-list"
    :user-id="user.user?.id"
    row-key="orderNo"
    :fields="fields"
    :columns="columns"
    :tabs="tabs"
    :defaults="defaultFilters"
    :load="load"
  >
    <template #actions>
      <el-button type="primary" :icon="Plus" @click="router.push({ name: 'OrderCreate' })">
        新增订单
      </el-button>
      <el-text size="small" type="info">本机数据</el-text>
    </template>
    <template #cell="{ row, column }">
      <StatusTag v-if="column.prop === 'status'" :value="row.status" :options="statuses" />
      <template v-else-if="column.prop === 'createdAt'">{{
        dateFormat.format(row.createdAt)
      }}</template>
      <template v-else>{{ row[column.prop as keyof typeof row] || '—' }}</template>
    </template>
  </ListPage>
</template>

<script setup lang="ts">
import { useRouter } from 'vue-router'
import { Plus } from '@element-plus/icons-vue'
import ListPage from '@/components/listpage/ListPage.vue'
import StatusTag from '@/components/listpage/StatusTag.vue'
import type { ListColumn, ListQuery } from '@/components/listpage/type'
import type { MyFormItemAttr } from '@/components/myform/type'
import { useUserStore } from '@/stores/user'
import { defaultFilters, loadOrders, statuses } from './orders'

const router = useRouter()
const user = useUserStore()
const dateFormat = new Intl.DateTimeFormat('zh-CN', { dateStyle: 'short', timeStyle: 'short' })
const tabs = [{ label: '全部', value: 'all' }, ...statuses]
const fields: MyFormItemAttr[] = [
  {
    type: 'input',
    prop: 'orderNo',
    label: '订单号',
    fprops: { placeholder: '请输入订单号', clearable: true }
  },
  {
    type: 'input',
    prop: 'consignor',
    label: '货主',
    fprops: { placeholder: '请输入货主名称', clearable: true }
  }
]
const columns: ListColumn[] = [
  { prop: 'orderNo', label: '订单号', 'min-width': 225, fixed: 'left' },
  { prop: 'status', label: '订单状态', 'min-width': 100 },
  { prop: 'scheduleName', label: '调度员', 'min-width': 100 },
  { prop: 'consignor', label: '货主全称', 'min-width': 160 },
  { prop: 'goodsName', label: '货物名称', 'min-width': 130 },
  { prop: 'transportType', label: '运输类型', 'min-width': 110 },
  { prop: 'placingLocation', label: '装货地点', 'min-width': 160 },
  { prop: 'unloadingLocation', label: '卸货地点', 'min-width': 160 },
  { prop: 'createdAt', label: '创建时间', 'min-width': 160 }
]
const load = (query: ListQuery<ReturnType<typeof defaultFilters>>) =>
  loadOrders(user.user?.id, query)
</script>
