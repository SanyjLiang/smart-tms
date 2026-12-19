<template>
  <ReportPage
    table-id="report-sale-daily"
    row-key="key"
    title="销售日报"
    :user-id="user.user?.id"
    :fields="fields"
    :columns="columns"
    :defaults="defaults"
    :load="load"
    :export-fn="exportData"
    export-name="销售日报表.xlsx"
    description="按销售人员统计月指标、完成情况、运单量、应收应付和税后毛利。"
  >
    <template #summary="{ rows }">
      <div class="report-summary">
        <span>月指标 <b>{{ formatMoney(sumBy(rows as SaleDayRow[], 'targetAmount')) }}</b></span>
        <span>已完成 <b>{{ formatMoney(sumBy(rows as SaleDayRow[], 'completedAmount')) }}</b></span>
        <span>运单量 <b>{{ formatNumber(sumBy(rows as SaleDayRow[], 'waybillCount'), 0) }}</b></span>
        <span>税后毛利 <b>{{ formatMoney(sumBy(rows as SaleDayRow[], 'profitAmount')) }}</b></span>
      </div>
    </template>
    <template #cell="{ row, column, index }">
      <span v-if="column.prop === 'serialNo'">{{ index + 1 }}</span>
      <span v-else-if="moneyProps.includes(String(column.prop))">{{
        formatMoney(row[column.prop])
      }}</span>
      <span v-else-if="column.prop === 'waybillCount'">{{
        formatNumber(row.waybillCount, 0)
      }}</span>
      <span v-else-if="percentProps.includes(String(column.prop))">{{
        formatPercent(row[column.prop])
      }}</span>
      <template v-else>{{ row[column.prop] ?? '—' }}</template>
    </template>
  </ReportPage>
</template>

<script setup lang="ts">
import ReportPage from './components/ReportPage.vue'
import type { ListColumn, ListQuery } from '@/components/listpage/type'
import type { MyFormItemAttr } from '@/components/myform/type'
import type { SaleDayQuery, SaleDayRow } from '@/apis/report/type'
import { exportSaleDaily, listSaleDaily } from '@/apis/report'
import { useUserStore } from '@/stores/user'
import { formatMoney, formatNumber, formatPercent, sumBy } from '@/utils/money'
import { currentMonthRange } from '@/utils/period'
import { dateOnly } from './shared'

/** 销售日报：按销售人员统计指标完成与收入成本。 */

interface DailyRow extends SaleDayRow {
  key: string
  [key: string]: unknown
}

const user = useUserStore()
const moneyProps = [
  'targetAmount',
  'completedAmount',
  'inCompleteAmount',
  'lastYearTargetAmount',
  'lastYearCompletedAmount',
  'receiveAmount',
  'freightAmount',
  'oilCardAmount',
  'exceptionAmount',
  'salaryAmount',
  'carCostAmount',
  'profitAmount'
]
const percentProps = ['completeRate', 'rate', 'profitRate']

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
  { prop: 'serialNo', label: '序号', width: '70', align: 'center', fixed: 'left' },
  { prop: 'employeeName', label: '员工姓名', width: '110', fixed: 'left' },
  { prop: 'departmentName', label: '所属部门', width: '110' },
  { prop: 'targetAmount', label: '月指标', width: '120', align: 'right' },
  { prop: 'completedAmount', label: '已完成指标', width: '120', align: 'right' },
  { prop: 'inCompleteAmount', label: '未完成指标', width: '120', align: 'right' },
  { prop: 'completeRate', label: '完成比例', width: '110', align: 'right' },
  { prop: 'lastYearTargetAmount', label: '去年月指标', width: '120', align: 'right' },
  { prop: 'lastYearCompletedAmount', label: '去年已完成', width: '120', align: 'right' },
  { prop: 'rate', label: '比例', width: '100', align: 'right' },
  { prop: 'waybillCount', label: '运单量', width: '90', align: 'right' },
  { prop: 'receiveAmount', label: '应收金额', width: '120', align: 'right' },
  { prop: 'freightAmount', label: '运费金额', width: '120', align: 'right' },
  { prop: 'oilCardAmount', label: '油卡金额', width: '110', align: 'right' },
  { prop: 'exceptionAmount', label: '异常金额', width: '110', align: 'right' },
  { prop: 'salaryAmount', label: '司机工资', width: '110', align: 'right' },
  { prop: 'carCostAmount', label: '在途费用', width: '110', align: 'right' },
  { prop: 'profitAmount', label: '税后毛利额', width: '120', align: 'right' },
  { prop: 'profitRate', label: '毛利率', width: '100', align: 'right' }
]

const defaults = () => ({ dateRange: currentMonthRange() as string[] })

let lastFilter: Omit<SaleDayQuery, 'pageIndex' | 'pageSize'> = {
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
  const data = await listSaleDaily({
    ...lastFilter,
    pageIndex: query.pageIndex,
    pageSize: query.pageSize
  })
  const rows: DailyRow[] = data.rows.map((row, index) => ({
    ...row,
    key: `${row.employeeId ?? 'sale'}-${index}`
  }))
  return { rows, total: data.total }
}

const exportData = () => exportSaleDaily(lastFilter)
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
