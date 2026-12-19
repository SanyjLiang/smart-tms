<template>
  <section class="cost-weekly">
    <el-alert type="info" :closable="false" show-icon>
      <template #title>
        费用周报按自然周（周一至周日）汇总自有车里程、油量与四类费用；周次采用 ISO 8601 编号，金额单位：元。
      </template>
    </el-alert>
    <ListPage
      ref="listRef"
      table-id="finance-cost-weekly"
      row-key="key"
      title="费用周报"
      :user-id="user.user?.id"
      :fields="fields"
      :columns="columns"
      :defaults="defaults"
      :load="load"
      :paginated="false"
    >
      <template #summary="{ rows }">
        <div class="report-summary">
          <el-text type="info">周费用合计：</el-text>
          <b>{{ formatMoney(sumBy(rows as ReportRow[], 'totalCost')) }} 元</b>
          <el-text type="info">其中工资：</el-text>
          <b>{{ formatMoney(sumBy(rows as ReportRow[], 'salaryTotal')) }} 元</b>
          <el-text type="info">用油量：</el-text>
          <b>{{ formatNumber(sumBy(rows as ReportRow[], 'oilConsumption')) }} L</b>
          <el-text type="info">总里程：</el-text>
          <b>{{ formatNumber(sumBy(rows as ReportRow[], 'gpsMileage')) }} km</b>
        </div>
      </template>
      <template #cell="{ row, column }">
        <span v-if="column.prop === 'period'">{{ row.period }}</span>
        <span
          v-else-if="
            column.prop === 'highSpeedMileage' ||
            column.prop === 'lowSpeedMileage' ||
            column.prop === 'gpsMileage' ||
            column.prop === 'oilConsumption'
          "
        >
          {{ formatNumber(row[column.prop]) }}
        </span>
        <span v-else-if="moneyProps.includes(String(column.prop))">{{ formatMoney(row[column.prop]) }}</span>
        <template v-else>{{ row[column.prop] ?? '—' }}</template>
      </template>
    </ListPage>
  </section>
</template>

<script setup lang="ts">
import { onMounted, ref } from 'vue'
import { useRoute } from 'vue-router'
import ListPage from '@/components/listpage/ListPage.vue'
import type { ListColumn, ListQuery } from '@/components/listpage/type'
import type { MyFormItemAttr } from '@/components/myform/type'
import { useUserStore } from '@/stores/user'
import { formatMoney, formatNumber, sumBy } from '@/utils/money'
import { listCostWeekReport, recentWeekOptions } from '@/apis/finance/store'
import type { ReportRow } from '@/apis/finance/store'
import { loadSelectionOptions, vehicleOptions } from '@/apis/selection/options'

/**
 * 费用周报：按 ISO 周汇总车辆里程、油量与四类费用（含工资）。
 * 与费用日报 / 月报同源（车辆费用明细表），仅聚合口径不同。
 */

const user = useUserStore()
const route = useRoute()
const listRef = ref<{ refresh: () => Promise<void> }>()

const weekOptions = recentWeekOptions(16)

const fields: MyFormItemAttr[] = [
  {
    type: 'input',
    prop: 'keyword',
    label: '车辆 / 司机',
    fprops: { placeholder: '车牌号 / 司机姓名', clearable: true }
  },
  {
    type: 'select',
    prop: 'vehicleNumber',
    label: '车辆',
    fprops: { placeholder: '全部车辆', clearable: true, filterable: true, options: vehicleOptions, style: 'width:150px' }
  },
  {
    type: 'select',
    prop: 'week',
    label: '周次',
    fprops: { placeholder: '全部周次', clearable: true, filterable: true, options: weekOptions, style: 'width:230px' }
  },
  {
    type: 'date',
    prop: 'dateRange',
    label: '统计日期',
    fprops: {
      type: 'daterange',
      'value-format': 'YYYY-MM-DD',
      'start-placeholder': '开始日期',
      'end-placeholder': '结束日期',
      style: 'width:260px'
    }
  }
]

const defaults = () => ({
  keyword: String(route.query.keyword ?? ''),
  vehicleNumber: '',
  week: '',
  dateRange: [] as string[]
})

onMounted(() => {
  void loadSelectionOptions()
})

const moneyProps = ['cashCost', 'oilCost', 'etcCost', 'ureaCost', 'salaryTotal', 'totalCost']

const columns: ListColumn[] = [
  { prop: 'period', label: '周次', width: '170', fixed: 'left' },
  { prop: 'highSpeedMileage', label: '高速里程', width: '92', align: 'right' },
  { prop: 'lowSpeedMileage', label: '低速里程', width: '92', align: 'right' },
  { prop: 'gpsMileage', label: '总里程', width: '92', align: 'right' },
  { prop: 'oilConsumption', label: '用油量(L)', width: '92', align: 'right' },
  { prop: 'cashCost', label: '现金', width: '92', align: 'right' },
  { prop: 'oilCost', label: '油费', width: '92', align: 'right' },
  { prop: 'etcCost', label: 'ETC', width: '92', align: 'right' },
  { prop: 'ureaCost', label: '尿素', width: '92', align: 'right' },
  { prop: 'salaryTotal', label: '工资', width: '92', align: 'right' },
  { prop: 'totalCost', label: '费用合计', width: '110', align: 'right' }
]

const load = (query: ListQuery<Record<string, unknown>>) =>
  listCostWeekReport({
    filters: query.filters,
    status: 'week',
    pageIndex: query.pageIndex,
    pageSize: query.pageSize
  }) as Promise<{ rows: ReportRow[]; total: number }>
</script>

<style scoped>
.cost-weekly {
  display: grid;
  gap: 8px;
  min-width: 0;
}
.report-summary {
  display: flex;
  align-items: center;
  gap: 8px;
  padding: 6px 12px;
  font-size: 13px;
}
</style>
