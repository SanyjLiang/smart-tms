<template>
  <ReportPage
    table-id="report-customer-daily"
    row-key="key"
    title="客户日报"
    :user-id="user.user?.id"
    :fields="fields"
    :columns="columns"
    :defaults="defaults"
    :load="load"
    :export-fn="exportData"
    export-name="客户日报.xlsx"
    description="按货主统计运单量、应收、运费、司机工资、在途费用、开票和回款情况；日期范围为必填条件。"
  >
    <template #summary="{ rows }">
      <div class="report-summary">
        <span>运单量 <b>{{ formatNumber(sumBy(rows as CustomerDailyRow[], 'waybillCount'), 0) }}</b></span>
        <span>应收金额 <b>{{ formatMoney(sumBy(rows as CustomerDailyRow[], 'receiveAmount')) }}</b></span>
        <span>利润 <b>{{ formatMoney(sumBy(rows as CustomerDailyRow[], 'profitAmount')) }}</b></span>
        <span>未开票 <b>{{ formatMoney(sumBy(rows as CustomerDailyRow[], 'waitInvoiceAmount')) }}</b></span>
        <span>未回收 <b>{{ formatMoney(sumBy(rows as CustomerDailyRow[], 'unRecoveredAmount')) }}</b></span>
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
      <span v-else-if="column.prop === 'taxRate'">{{ formatNumber(row.taxRate, 2) }}</span>
      <template v-else>{{ row[column.prop] ?? '—' }}</template>
    </template>
  </ReportPage>
</template>

<script setup lang="ts">
import ReportPage from './components/ReportPage.vue'
import type { ListColumn, ListQuery } from '@/components/listpage/type'
import type { MyFormItemAttr } from '@/components/myform/type'
import type { CustomerDailyQuery, CustomerDailyRow } from '@/apis/report/type'
import { exportCustomerDaily, listCustomerDaily } from '@/apis/report'
import { useUserStore } from '@/stores/user'
import { formatMoney, formatNumber, formatPercent, sumBy } from '@/utils/money'
import { currentMonthRange } from '@/utils/period'
import { dateOnly } from './shared'

/** 客户日报：按货主汇总运单、金额、开票与回款。 */

interface DailyRow extends CustomerDailyRow {
  key: string
  [key: string]: unknown
}

const user = useUserStore()
const moneyProps = [
  'receiveAmount',
  'freightAmount',
  'exceptionAmount',
  'salaryAmount',
  'carCostAmount',
  'profitAmount',
  'lastYearWReceiveAmount',
  'receiveCostAmount',
  'invoiceAmount',
  'waitInvoiceAmount',
  'unRecoveredAmount'
]
const countProps = ['waybillCount', 'cancelOrderCount', 'lastYearWaybillCount']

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
  { prop: 'consignor', label: '货主名称', width: '220', fixed: 'left' },
  { prop: 'waybillCount', label: '运单数量', width: '100', align: 'right' },
  { prop: 'cancelOrderCount', label: '异常运单', width: '100', align: 'right' },
  { prop: 'receiveAmount', label: '应收金额', width: '120', align: 'right' },
  { prop: 'freightAmount', label: '运费金额', width: '120', align: 'right' },
  { prop: 'exceptionAmount', label: '异常金额', width: '110', align: 'right' },
  { prop: 'salaryAmount', label: '司机工资', width: '110', align: 'right' },
  { prop: 'carCostAmount', label: '在途费用', width: '110', align: 'right' },
  { prop: 'taxRate', label: '税率', width: '90', align: 'right' },
  { prop: 'profitAmount', label: '利润', width: '120', align: 'right' },
  { prop: 'lastYearWaybillCount', label: '去年运单量', width: '110', align: 'right' },
  { prop: 'lastYearWReceiveAmount', label: '去年下单金额', width: '130', align: 'right' },
  { prop: 'rate', label: '比例', width: '100', align: 'right' },
  { prop: 'receiveCostAmount', label: '应收账款', width: '120', align: 'right' },
  { prop: 'invoiceAmount', label: '已开票', width: '110', align: 'right' },
  { prop: 'waitInvoiceAmount', label: '未开票', width: '110', align: 'right' },
  { prop: 'unRecoveredAmount', label: '未回收', width: '110', align: 'right' },
  { prop: 'managerName', label: '业务负责人', width: '110', fixed: 'right' }
]

const defaults = () => ({ dateRange: currentMonthRange() as string[] })

let lastFilter: Omit<CustomerDailyQuery, 'pageIndex' | 'pageSize'> = {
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
  const data = await listCustomerDaily({
    ...lastFilter,
    pageIndex: query.pageIndex,
    pageSize: query.pageSize
  })
  const rows: DailyRow[] = data.rows.map((row, index) => ({
    ...row,
    key: `${row.shipperId ?? 'shipper'}-${row.managerId ?? index}-${index}`
  }))
  return { rows, total: data.total }
}

const exportData = () => exportCustomerDaily(lastFilter)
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
