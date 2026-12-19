<template>
  <ReportPage
    table-id="report-customer-service-progress"
    row-key="key"
    title="客服日推进"
    :user-id="user.user?.id"
    :fields="fields"
    :columns="columns"
    :defaults="defaults"
    :load="load"
    :export-fn="exportData"
    export-name="客服日推进.xlsx"
    description="按客服和运输类型统计当月每日运单数量；选择月份后展示该月每天的数据。"
  >
    <template #summary="{ rows }">
      <div class="report-summary">
        <el-text type="info">当前页合计：</el-text>
        <b>{{ sumBy(rows as ProgressRow[], 'waybillTotal') }}</b>
        <el-text type="info">单</el-text>
        <el-text type="info" size="small">（{{ days }} 天）</el-text>
      </div>
    </template>
    <template #cell="{ row, column }">
      <span v-if="String(column.prop).startsWith('day')">{{ row[column.prop] ?? 0 }}</span>
      <span v-else-if="column.prop === 'waybillTotal'"><b>{{ row.waybillTotal ?? 0 }}</b></span>
      <template v-else>{{ row[column.prop] ?? '—' }}</template>
    </template>
  </ReportPage>
</template>

<script setup lang="ts">
import { computed, ref } from 'vue'
import ReportPage from './components/ReportPage.vue'
import type { ListColumn, ListQuery } from '@/components/listpage/type'
import type { MyFormItemAttr } from '@/components/myform/type'
import type { CustomerWaybillCountQuery, CustomerWaybillCountRow } from '@/apis/report/type'
import { exportCustomerWaybillCount, listCustomerWaybillCount } from '@/apis/report'
import { useUserStore } from '@/stores/user'
import { sumBy } from '@/utils/money'
import { currentMonthText } from '@/utils/period'
import {
  TRIP_TYPE_OPTIONS,
  dayColumns,
  daysInMonth,
  flattenDays,
  monthFirst
} from './shared'

/** 客服日推进：客服 × 运输类型 × 当月每日运单数量。 */

interface ProgressRow extends CustomerWaybillCountRow {
  key: string
  [key: string]: unknown
}

const user = useUserStore()
const days = ref(daysInMonth(currentMonthText()))

const fields: MyFormItemAttr[] = [
  {
    type: 'date',
    prop: 'month',
    label: '业务月份',
    required: true,
    fprops: {
      type: 'month',
      'value-format': 'YYYY-MM',
      placeholder: '选择月份',
      style: 'width:160px'
    }
  },
  {
    type: 'select',
    prop: 'tripTypeList',
    label: '运输类型',
    fprops: {
      multiple: true,
      collapseTags: true,
      clearable: true,
      placeholder: '全部类型',
      options: TRIP_TYPE_OPTIONS,
      style: 'width:220px'
    }
  }
]

const columns = computed<ListColumn[]>(() => [
  { prop: 'employeeName', label: '客服', width: '120', fixed: 'left' },
  { prop: 'tripType', label: '运输类型', width: '120', fixed: 'left' },
  ...dayColumns(days.value),
  { prop: 'waybillTotal', label: '合计', width: '90', align: 'right', fixed: 'right' }
])

const defaults = () => ({ month: currentMonthText(), tripTypeList: [] as number[] })

let lastFilter: Omit<CustomerWaybillCountQuery, 'pageIndex' | 'pageSize'> = {
  time: monthFirst(currentMonthText())!
}

const load = async (query: ListQuery<{ month: string; tripTypeList: number[] }>) => {
  const month = query.filters.month || currentMonthText()
  lastFilter = {
    time: monthFirst(month) ?? monthFirst(currentMonthText())!,
    tripTypeList: query.filters.tripTypeList?.length ? query.filters.tripTypeList : undefined
  }
  days.value = daysInMonth(month)
  const data = await listCustomerWaybillCount({
    ...lastFilter,
    pageIndex: query.pageIndex,
    pageSize: query.pageSize
  })
  const rows: ProgressRow[] = data.rows.map((row, index) => ({
    ...row,
    ...flattenDays(row.waybillCount, days.value),
    key: `${row.employeeName}-${row.tripType}-${index}`
  }))
  return { rows, total: data.total }
}

const exportData = () => exportCustomerWaybillCount(lastFilter)
</script>

<style scoped>
.report-summary {
  display: flex;
  align-items: center;
  gap: 8px;
  padding: 6px 12px;
  font-size: 13px;
}
</style>
