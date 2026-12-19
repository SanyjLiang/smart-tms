<template>
  <ReportPage
    table-id="report-sale-target-matrix"
    row-key="key"
    title="销售目标完成表"
    :user-id="user.user?.id"
    :fields="fields"
    :columns="columns"
    :defaults="defaults"
    :load="load"
    description="按员工展示全年 12 个月的销售目标金额；目标维护入口见「销售目标」页面。"
  >
    <template #summary="{ rows }">
      <div class="report-summary">
        <el-text type="info">当前页全年目标合计：</el-text>
        <b>{{ formatMoney(sumBy(rows as TargetMatrixRow[], 'total')) }}</b>
      </div>
    </template>
    <template #cell="{ row, column }">
      <span v-if="String(column.prop).startsWith('month')">{{
        formatMoney(row[column.prop])
      }}</span>
      <span v-else-if="column.prop === 'total'"><b>{{ formatMoney(row.total) }}</b></span>
      <template v-else>{{ row[column.prop] ?? '—' }}</template>
    </template>
  </ReportPage>
</template>

<script setup lang="ts">
import { computed } from 'vue'
import ReportPage from './components/ReportPage.vue'
import type { ListColumn, ListQuery } from '@/components/listpage/type'
import type { MyFormItemAttr } from '@/components/myform/type'
import type { SalesTargetRow } from '@/apis/report/type'
import { listSalesTarget } from '@/apis/report'
import { useUserStore } from '@/stores/user'
import { formatMoney, sumBy } from '@/utils/money'
import { currentYear, flattenMonthTargets, monthColumns, rowTotal, yearOptions } from './shared'

/** 销售目标完成表：员工 × 12 个月目标矩阵。 */

interface TargetMatrixRow extends SalesTargetRow {
  key: string
  total: number
  [key: string]: unknown
}

const user = useUserStore()

const fields: MyFormItemAttr[] = [
  {
    type: 'select',
    prop: 'year',
    label: '统计年份',
    fprops: { options: yearOptions(), style: 'width:140px' }
  }
]

const columns = computed<ListColumn[]>(() => [
  { prop: 'employeeName', label: '员工', width: '140', fixed: 'left' },
  ...monthColumns(),
  { prop: 'total', label: '合计', width: '120', align: 'right', fixed: 'right' }
])

const defaults = () => ({ year: currentYear() })

const load = async (query: ListQuery<{ year: number }>) => {
  const year = Number(query.filters.year) || currentYear()
  const data = await listSalesTarget({
    year,
    pageIndex: query.pageIndex,
    pageSize: query.pageSize
  })
  const rows: TargetMatrixRow[] = data.rows.map((row, index) => {
    const months = flattenMonthTargets(row.monthList)
    return {
      ...row,
      ...months,
      key: `${row.employeeId ?? 'employee'}-${index}`,
      total: rowTotal(months, 'month', 12)
    }
  })
  return { rows, total: data.total }
}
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
