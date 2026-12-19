<template>
  <ReportPage
    table-id="report-operate-daily"
    row-key="key"
    title="运营日报"
    :user-id="user.user?.id"
    :fields="fields"
    :columns="columns"
    :defaults="defaults"
    :load="load"
    :export-fn="exportData"
    export-name="运营日报.xlsx"
    description="按调度人员统计运单量、派车金额、油卡金额占比、异常数量和去年同期数据。"
  >
    <template #summary="{ rows }">
      <div class="report-summary">
        <span>运单量 <b>{{ formatNumber(sumBy(rows as OperateRow[], 'waybillCount'), 0) }}</b></span>
        <span>派车金额 <b>{{ formatMoney(sumBy(rows as OperateRow[], 'freightAmount')) }}</b></span>
        <span>油卡金额 <b>{{ formatMoney(sumBy(rows as OperateRow[], 'oilCardAmount')) }}</b></span>
        <span>异常数量 <b>{{ formatNumber(sumBy(rows as OperateRow[], 'inCompleteOrderCount'), 0) }}</b></span>
      </div>
    </template>
    <template #cell="{ row, column }">
      <span v-if="moneyProps.includes(String(column.prop))">{{
        formatMoney(row[column.prop])
      }}</span>
      <span v-else-if="countProps.includes(String(column.prop))">{{
        formatNumber(row[column.prop], 0)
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
import type { ScheduleDailyQuery, ScheduleDailyRow } from '@/apis/report/type'
import { exportScheduleDaily, listScheduleDaily } from '@/apis/report'
import { useUserStore } from '@/stores/user'
import { formatMoney, formatNumber, formatPercent, sumBy } from '@/utils/money'
import { currentMonthRange } from '@/utils/period'
import { dateOnly } from './shared'

/** 运营日报：按调度人员统计运单与金额。 */

interface OperateRow extends ScheduleDailyRow {
  key: string
  [key: string]: unknown
}

const user = useUserStore()
const moneyProps = ['payableAmount', 'freightAmount', 'oilCardAmount', 'lastYearFreightAmount']
const countProps = ['waybillCount', 'inCompleteOrderCount', 'lastYearWaybillCount']
const percentProps = ['oilCardRate', 'rate']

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
  { prop: 'employeeName', label: '员工姓名', width: '110', fixed: 'left' },
  { prop: 'departmentName', label: '所属部门', width: '110' },
  { prop: 'enterpriseName', label: '业务所属公司', 'min-width': 200 },
  { prop: 'waybillCount', label: '运单量', width: '90', align: 'right' },
  { prop: 'freightAmount', label: '派车金额', width: '120', align: 'right' },
  { prop: 'oilCardAmount', label: '油卡金额', width: '120', align: 'right' },
  { prop: 'oilCardRate', label: '油卡占比', width: '110', align: 'right' },
  { prop: 'inCompleteOrderCount', label: '异常数量', width: '100', align: 'right' },
  { prop: 'lastYearWaybillCount', label: '去年派车量', width: '110', align: 'right' },
  { prop: 'lastYearFreightAmount', label: '去年运单金额', width: '130', align: 'right' },
  { prop: 'rate', label: '比例', width: '100', align: 'right' }
]

const defaults = () => ({ dateRange: currentMonthRange() as string[] })

let lastFilter: Omit<ScheduleDailyQuery, 'pageIndex' | 'pageSize'> = {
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
  const data = await listScheduleDaily({
    ...lastFilter,
    pageIndex: query.pageIndex,
    pageSize: query.pageSize
  })
  const rows: OperateRow[] = data.rows.map((row, index) => ({
    ...row,
    key: `${row.employeeId ?? 'schedule'}-${index}`
  }))
  return { rows, total: data.total }
}

const exportData = () => exportScheduleDaily(lastFilter)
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
