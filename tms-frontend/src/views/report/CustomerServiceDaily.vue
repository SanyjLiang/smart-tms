<template>
  <ReportPage
    table-id="report-customer-service-daily"
    row-key="key"
    title="客服日报"
    :user-id="user.user?.id"
    :fields="fields"
    :columns="columns"
    :defaults="defaults"
    :load="load"
    :export-fn="exportData"
    export-name="客服日报.xlsx"
    description="按客服人员统计订单量、运单量、应收应付、异常订单和提交应付单量。"
  >
    <template #summary="{ rows }">
      <div class="report-summary">
        <span>订单量 <b>{{ formatNumber(sumBy(rows as CustomerServiceDailyRow[], 'orderCount'), 0) }}</b></span>
        <span>运单量 <b>{{ formatNumber(sumBy(rows as CustomerServiceDailyRow[], 'waybillCount'), 0) }}</b></span>
        <span>运单应收 <b>{{ formatMoney(sumBy(rows as CustomerServiceDailyRow[], 'totalReceiveAmount')) }}</b></span>
        <span>应付金额 <b>{{ formatMoney(sumBy(rows as CustomerServiceDailyRow[], 'payableAmount')) }}</b></span>
      </div>
    </template>
    <template #cell="{ row, column }">
      <span v-if="moneyProps.includes(String(column.prop))">{{
        formatMoney(row[column.prop])
      }}</span>
      <span v-else-if="countProps.includes(String(column.prop))">{{
        formatNumber(row[column.prop], 0)
      }}</span>
      <span v-else-if="column.prop === 'rate'">{{ formatPercent(row.rate) }}</span>
      <template v-else>{{ row[column.prop] ?? '—' }}</template>
    </template>
  </ReportPage>
</template>

<script setup lang="ts">
import ReportPage from './components/ReportPage.vue'
import type { ListColumn, ListQuery } from '@/components/listpage/type'
import type { MyFormItemAttr } from '@/components/myform/type'
import type { CustomerServiceDailyQuery, CustomerServiceDailyRow } from '@/apis/report/type'
import { exportCustomerServiceDaily, listCustomerServiceDaily } from '@/apis/report'
import { useUserStore } from '@/stores/user'
import { formatMoney, formatNumber, formatPercent, sumBy } from '@/utils/money'
import { currentMonthRange } from '@/utils/period'
import { dateOnly } from './shared'

/** 客服日报：按客服人员统计订单、运单和金额。 */

interface DailyRow extends CustomerServiceDailyRow {
  key: string
  [key: string]: unknown
}

const user = useUserStore()
const moneyProps = [
  'totalReceiveAmount',
  'totalPayableAmount',
  'payableAmount',
  'lastYearWaybillAmount'
]
const countProps = [
  'orderCount',
  'waybillCount',
  'cancelOrderCount',
  'payOrderCount',
  'lastYearWaybillCount'
]

const fields: MyFormItemAttr[] = [
  {
    type: 'date',
    prop: 'dateRange',
    label: '日期范围',
    required: true,
    fprops: {
      type: 'daterange',
      'value-format': 'YYYY-MM-DD',
      'start-placeholder': '开始日期',
      'end-placeholder': '结束日期',
      style: 'width:260px'
    }
  }
]

const columns: ListColumn[] = [
  { prop: 'employeeName', label: '员工', width: '110', fixed: 'left' },
  { prop: 'departmentName', label: '所属部门', width: '110' },
  { prop: 'enterpriseName', label: '业务所属公司', 'min-width': 200 },
  { prop: 'orderCount', label: '订单量', width: '90', align: 'right' },
  { prop: 'waybillCount', label: '运单量', width: '90', align: 'right' },
  { prop: 'totalReceiveAmount', label: '运单应收', width: '120', align: 'right' },
  { prop: 'totalPayableAmount', label: '运单应付', width: '120', align: 'right' },
  { prop: 'cancelOrderCount', label: '异常订单量', width: '110', align: 'right' },
  { prop: 'payOrderCount', label: '提交应付单量', width: '120', align: 'right' },
  { prop: 'payableAmount', label: '应付金额', width: '120', align: 'right' },
  { prop: 'lastYearWaybillCount', label: '去年运单量', width: '110', align: 'right' },
  { prop: 'lastYearWaybillAmount', label: '去年运单金额', width: '130', align: 'right' },
  { prop: 'rate', label: '比例', width: '100', align: 'right' }
]

const defaults = () => ({ dateRange: currentMonthRange() as string[] })

let lastFilter: Omit<CustomerServiceDailyQuery, 'pageIndex' | 'pageSize'> = {
  startDate: currentMonthRange()[0],
  endDate: currentMonthRange()[1]
}

const load = async (query: ListQuery<{ dateRange: string[] }>) => {
  const fallback = currentMonthRange()
  const range = query.filters.dateRange ?? []
  lastFilter = {
    startDate: dateOnly(range[0]) ?? fallback[0]!,
    endDate: dateOnly(range[1]) ?? fallback[1]!
  }
  const data = await listCustomerServiceDaily({
    ...lastFilter,
    pageIndex: query.pageIndex,
    pageSize: query.pageSize
  })
  const rows: DailyRow[] = data.rows.map((row, index) => ({
    ...row,
    key: `${row.employeeId ?? 'service'}-${index}`
  }))
  return { rows, total: data.total }
}

const exportData = () => exportCustomerServiceDaily(lastFilter)
</script>

<style scoped>
.report-summary {
  display: flex;
  align-items: center;
  gap: 16px;
  flex-wrap: wrap;
  padding: 6px 12px;
  font-size: 13px;
}
.report-summary b {
  color: var(--el-color-primary);
}
</style>
