<template>
  <ReportPage
    table-id="report-sale-receive"
    row-key="employeeName"
    title="销售应收"
    :user-id="user.user?.id"
    :fields="fields"
    :columns="columns"
    :defaults="defaults"
    :load="load"
    :export-fn="exportData"
    export-name="销售应收统计.xlsx"
    description="按销售人员统计业务月份的应收金额及占全部销售应收的比例。"
  >
    <template #summary="{ rows }">
      <div class="report-summary">
        <span>应收合计 <b>{{ formatMoney(sumBy(rows as SalesReceiveRow[], 'receiveAmount')) }}</b></span>
        <span>销售人员 <b>{{ rows.length }}</b> 人</span>
      </div>
    </template>
    <template #cell="{ row, column }">
      <span v-if="column.prop === 'receiveAmount'">{{ formatMoney(row.receiveAmount) }}</span>
      <span v-else-if="column.prop === 'receiveAmountRate'">{{
        formatPercent(row.receiveAmountRate)
      }}</span>
      <template v-else>{{ row[column.prop] ?? '—' }}</template>
    </template>
  </ReportPage>
</template>

<script setup lang="ts">
import ReportPage from './components/ReportPage.vue'
import type { ListColumn, ListQuery } from '@/components/listpage/type'
import type { MyFormItemAttr } from '@/components/myform/type'
import type { SalesReceiveFilter, SalesReceiveRow } from '@/apis/report/type'
import { exportSalesReceive, listSalesReceive } from '@/apis/report'
import { useUserStore } from '@/stores/user'
import { formatMoney, formatPercent, sumBy } from '@/utils/money'
import { currentMonthRangeValues, monthFirst } from './shared'

/** 销售应收：按销售人员统计应收金额及占比。 */

const user = useUserStore()

const fields: MyFormItemAttr[] = [
  {
    type: 'date',
    prop: 'monthRange',
    label: '业务月份',
    fprops: {
      type: 'monthrange',
      'value-format': 'YYYY-MM',
      'start-placeholder': '开始月份',
      'end-placeholder': '结束月份',
      style: 'width:260px'
    }
  }
]

const columns: ListColumn[] = [
  { prop: 'employeeName', label: '员工姓名', width: '180', fixed: 'left' },
  { prop: 'receiveAmount', label: '应收金额', width: '180', align: 'right' },
  { prop: 'receiveAmountRate', label: '应收占比', width: '140', align: 'right' }
]

const defaults = () => ({ monthRange: currentMonthRangeValues() })

let lastFilter: SalesReceiveFilter = {}

const load = async (query: ListQuery<{ monthRange: string[] }>) => {
  const range = query.filters.monthRange ?? []
  lastFilter = {
    businessStartDate: monthFirst(range[0]),
    businessEndDate: monthFirst(range[1])
  }
  return listSalesReceive({
    ...lastFilter,
    pageIndex: query.pageIndex,
    pageSize: query.pageSize
  }) as Promise<{ rows: SalesReceiveRow[]; total: number }>
}

const exportData = () => exportSalesReceive(lastFilter)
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
