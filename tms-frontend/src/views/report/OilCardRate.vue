<template>
  <ReportPage
    table-id="report-oil-card-rate"
    row-key="employeeName"
    title="外调车油卡比例"
    :user-id="user.user?.id"
    :fields="fields"
    :columns="columns"
    :defaults="defaults"
    :load="load"
    :export-fn="exportData"
    export-name="外调车油卡比例.xlsx"
    description="按员工统计外调车运费成本、分配外调车油卡金额及油卡占比。"
  >
    <template #summary="{ rows }">
      <div class="report-summary">
        <span>运费成本 <b>{{ formatMoney(sumBy(rows as OilCardRow[], 'payableAmount')) }}</b></span>
        <span>油卡金额 <b>{{ formatMoney(sumBy(rows as OilCardRow[], 'oilCardAmount')) }}</b></span>
      </div>
    </template>
    <template #cell="{ row, column }">
      <span v-if="column.prop === 'payableAmount' || column.prop === 'oilCardAmount'">{{
        formatMoney(row[column.prop])
      }}</span>
      <span v-else-if="column.prop === 'oilCardRate'">
        <el-progress
          :percentage="Math.min(100, Math.max(0, Number(row.oilCardRate ?? 0)))"
          :format="() => formatPercent(row.oilCardRate)"
          :stroke-width="12"
          style="width: 160px"
        />
      </span>
      <template v-else>{{ row[column.prop] ?? '—' }}</template>
    </template>
  </ReportPage>
</template>

<script setup lang="ts">
import ReportPage from './components/ReportPage.vue'
import type { ListColumn, ListQuery } from '@/components/listpage/type'
import type { MyFormItemAttr } from '@/components/myform/type'
import type { OilCardRateQuery, OilCardRateRow } from '@/apis/report/type'
import { exportOilCardRate, listOilCardRate } from '@/apis/report'
import { useUserStore } from '@/stores/user'
import { formatMoney, formatPercent, sumBy } from '@/utils/money'
import { currentMonthText } from '@/utils/period'
import { monthFirst } from './shared'

/** 外调车油卡比例：按员工统计外调车运费中的油卡占比。 */

interface OilCardRow extends OilCardRateRow {
  [key: string]: unknown
}

const user = useUserStore()

const fields: MyFormItemAttr[] = [
  {
    type: 'date',
    prop: 'month',
    label: '统计月份',
    fprops: {
      type: 'month',
      'value-format': 'YYYY-MM',
      placeholder: '选择月份',
      style: 'width:160px'
    }
  }
]

const columns: ListColumn[] = [
  { prop: 'employeeName', label: '员工姓名', width: '160', fixed: 'left' },
  { prop: 'payableAmount', label: '外调车运费成本', width: '160', align: 'right' },
  { prop: 'oilCardAmount', label: '分配外调车油卡', width: '160', align: 'right' },
  { prop: 'oilCardRate', label: '油卡比例', width: '220' }
]

const defaults = () => ({ month: currentMonthText() })

let lastFilter: Omit<OilCardRateQuery, 'pageIndex' | 'pageSize'> = {
  queryDate: monthFirst(currentMonthText())!
}

const load = async (query: ListQuery<{ month: string }>) => {
  lastFilter = { queryDate: monthFirst(query.filters.month) ?? monthFirst(currentMonthText())! }
  return listOilCardRate({
    ...lastFilter,
    pageIndex: query.pageIndex,
    pageSize: query.pageSize
  }) as Promise<{ rows: OilCardRateRow[]; total: number }>
}

const exportData = () => exportOilCardRate(lastFilter)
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
