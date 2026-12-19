<template>
  <section class="cost-daily">
    <el-alert type="info" :closable="false" show-icon>
      <template #title>
        费用日报按日期汇总自有车费用；未选择车辆时默认统计全部自有车。金额单位：元。
      </template>
    </el-alert>
    <ListPage
      ref="listRef"
      table-id="finance-cost-daily"
      row-key="key"
      title="费用日报"
      :user-id="user.user?.id"
      :fields="fields"
      :columns="columns"
      :defaults="defaults"
      :load="load"
      :paginated="false"
    >
      <template #summary="{ rows }">
        <div class="report-summary">
          <el-text type="info">日费用合计：</el-text>
          <b>{{ formatMoney(sumBy(rows as ReportRow[], 'totalCost')) }} 元</b>
          <el-text type="info">其中工资：</el-text>
          <b>{{ formatMoney(sumBy(rows as ReportRow[], 'salaryTotal')) }} 元</b>
          <el-text type="info">用油量：</el-text>
          <b>{{ formatNumber(sumBy(rows as ReportRow[], 'oilConsumption')) }} L</b>
        </div>
      </template>
      <template #cell="{ row, column }">
        <span v-if="column.prop === 'period'">{{ row.period }}</span>
        <span v-else-if="column.prop === 'highSpeedMileage' || column.prop === 'lowSpeedMileage' || column.prop === 'gpsMileage' || column.prop === 'oilConsumption'">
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
import { currentMonthRange } from '@/utils/period'
import { listCostReport } from '@/apis/finance/store'
import type { ReportRow } from '@/apis/finance/store'
import { loadSelectionOptions, vehicleOptions } from '@/apis/selection/options'

/**
 * 费用日报：按日期汇总车辆里程、油量与四类费用（含工资）。
 * 支持从费用月报「明细」带 vehicle 关键字进入。
 */

const user = useUserStore()
const route = useRoute()
const listRef = ref<{ refresh: () => Promise<void> }>()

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
  dateRange: currentMonthRange() as string[]
})

onMounted(() => {
  void loadSelectionOptions()
})

const moneyProps = ['cashCost', 'oilCost', 'etcCost', 'ureaCost', 'salaryTotal', 'totalCost']

const columns: ListColumn[] = [
  { prop: 'period', label: '日期', width: '120', fixed: 'left' },
  { prop: 'highSpeedMileage', label: '高速里程', width: '110', align: 'right' },
  { prop: 'lowSpeedMileage', label: '低速里程', width: '110', align: 'right' },
  { prop: 'gpsMileage', label: '总里程', width: '110', align: 'right' },
  { prop: 'oilConsumption', label: '用油量(L)', width: '110', align: 'right' },
  { prop: 'cashCost', label: '现金', width: '110', align: 'right' },
  { prop: 'oilCost', label: '油费', width: '110', align: 'right' },
  { prop: 'etcCost', label: 'ETC', width: '110', align: 'right' },
  { prop: 'ureaCost', label: '尿素', width: '110', align: 'right' },
  { prop: 'salaryTotal', label: '工资', width: '110', align: 'right' },
  { prop: 'totalCost', label: '费用合计', width: '120', align: 'right' }
]

const load = (query: ListQuery<Record<string, unknown>>) =>
  listCostReport({
    filters: query.filters,
    status: 'day',
    pageIndex: query.pageIndex,
    pageSize: query.pageSize
  }) as Promise<{ rows: ReportRow[]; total: number }>
</script>

<style scoped>
.cost-daily {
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
