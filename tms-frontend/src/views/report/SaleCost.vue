<template>
  <ReportPage
    table-id="report-sale-cost"
    row-key="key"
    title="销售成本"
    :user-id="user.user?.id"
    :fields="fields"
    :columns="columns"
    :defaults="defaults"
    :load="load"
    :export-fn="exportData"
    export-name="销售成本统计.xlsx"
    description="按销售人员统计业务应收、业务应付、费用支出、税金、司机工资、在途费用和毛利润。"
  >
    <template #summary="{ rows }">
      <div class="report-summary">
        <span>业务应收 <b>{{ formatMoney(sumBy(rows as SaleCostRow[], 'receiveAmount')) }}</b></span>
        <span>业务应付 <b>{{ formatMoney(sumBy(rows as SaleCostRow[], 'payableAmount')) }}</b></span>
        <span>毛利润 <b>{{ formatMoney(sumBy(rows as SaleCostRow[], 'profitAmount')) }}</b></span>
      </div>
    </template>
    <template #cell="{ row, column }">
      <span v-if="moneyProps.includes(String(column.prop))">{{
        formatMoney(row[column.prop])
      }}</span>
      <span v-else-if="column.prop === 'profitRate'">{{ formatPercent(row.profitRate) }}</span>
      <template v-else>{{ row[column.prop] ?? '—' }}</template>
    </template>
  </ReportPage>
</template>

<script setup lang="ts">
import ReportPage from './components/ReportPage.vue'
import type { ListColumn, ListQuery } from '@/components/listpage/type'
import type { MyFormItemAttr } from '@/components/myform/type'
import type { SaleAmountQuery, SaleAmountRow } from '@/apis/report/type'
import { exportSaleAmount, listSaleAmount } from '@/apis/report'
import { useUserStore } from '@/stores/user'
import { formatMoney, formatPercent, sumBy } from '@/utils/money'
import { currentMonthText } from '@/utils/period'
import { monthFirst } from './shared'

/** 销售成本：按销售人员汇总收入成本明细。 */

interface SaleCostRow extends SaleAmountRow {
  key: string
  [key: string]: unknown
}

const user = useUserStore()
const moneyProps = [
  'receiveAmount',
  'payableAmount',
  'expenseAmount',
  'taxAmount',
  'salaryAmount',
  'carCostAmount',
  'profitAmount'
]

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
  }
]

const columns: ListColumn[] = [
  { prop: 'employeeName', label: '员工姓名', width: '140', fixed: 'left' },
  { prop: 'receiveAmount', label: '业务应收', width: '130', align: 'right' },
  { prop: 'payableAmount', label: '业务应付', width: '130', align: 'right' },
  { prop: 'expenseAmount', label: '费用支出', width: '120', align: 'right' },
  { prop: 'taxAmount', label: '税金', width: '120', align: 'right' },
  { prop: 'salaryAmount', label: '司机工资', width: '120', align: 'right' },
  { prop: 'carCostAmount', label: '在途费用', width: '120', align: 'right' },
  { prop: 'profitAmount', label: '毛利润', width: '130', align: 'right' },
  { prop: 'profitRate', label: '毛利率', width: '110', align: 'right' }
]

const defaults = () => ({ month: currentMonthText() })

let lastFilter: Omit<SaleAmountQuery, 'pageIndex' | 'pageSize'> = {
  queryDate: monthFirst(currentMonthText())!
}

const load = async (query: ListQuery<{ month: string }>) => {
  lastFilter = { queryDate: monthFirst(query.filters.month) ?? monthFirst(currentMonthText())! }
  const data = await listSaleAmount({
    ...lastFilter,
    pageIndex: query.pageIndex,
    pageSize: query.pageSize
  })
  const rows: SaleCostRow[] = data.rows.map((row, index) => ({
    ...row,
    key: `${row.employeeId ?? 'sale'}-${index}`
  }))
  return { rows, total: data.total }
}

const exportData = () => exportSaleAmount(lastFilter)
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
