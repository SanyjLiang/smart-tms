<template>
  <ReportPage
    table-id="report-customer-new"
    row-key="month"
    title="客户新增"
    :user-id="user.user?.id"
    :fields="fields"
    :columns="columns"
    :defaults="defaults"
    :load="load"
    :paginated="false"
    description="按月份统计新增客户数量；选择年份后展示该年 1 至 12 月的新增客户数。"
  >
    <template #summary="{ rows }">
      <div class="report-summary">
        <el-text type="info">全年新增客户：</el-text>
        <b>{{ sumBy(rows as CustomerNewRow[], 'count') }}</b>
        <el-text type="info">家</el-text>
      </div>
    </template>
    <template #cell="{ row, column }">
      <span v-if="column.prop === 'count'">{{ row.count ?? 0 }}</span>
      <template v-else>{{ row[column.prop] ?? '—' }}</template>
    </template>
  </ReportPage>
</template>

<script setup lang="ts">
import ReportPage from './components/ReportPage.vue'
import type { ListColumn, ListQuery } from '@/components/listpage/type'
import type { MyFormItemAttr } from '@/components/myform/type'
import { useUserStore } from '@/stores/user'
import { sumBy } from '@/utils/money'
import { getCustomerNew } from '@/apis/report'
import { currentYear, yearOptions } from './shared'

/** 客户新增：按月统计新增客户数量。 */

interface CustomerNewRow {
  month: string
  count: number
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

const columns: ListColumn[] = [
  { prop: 'month', label: '月份', width: '180', fixed: 'left' },
  { prop: 'count', label: '新增客户数', width: '160', align: 'right' }
]

const defaults = () => ({ year: currentYear() })

const load = async (query: ListQuery<{ year: number }>) => {
  const result = await getCustomerNew({ year: Number(query.filters.year) || currentYear() })
  const rows: CustomerNewRow[] = (result.monthList ?? []).map((item) => ({
    month: item.month,
    count: Number(item.count ?? 0)
  }))
  return { rows, total: rows.length }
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
