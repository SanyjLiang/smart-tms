<template>
  <section class="vehicle-report">
    <ListPage
      ref="listRef"
      table-id="finance-vehicle-report"
      row-key="key"
      title="车辆日/月报表"
      :user-id="user.user?.id"
      :fields="fields"
      :columns="columns"
      :tabs="tabs"
      :defaults="defaults"
      :load="load"
      :paginated="false"
    >
      <template #summary="{ rows }">
        <div class="report-summary">
          <el-text type="info">里程合计：</el-text>
          <b>{{ formatNumber(sumBy(rows as ReportRow[], 'gpsMileage')) }} km</b>
          <el-text type="info">用油量合计：</el-text>
          <b>{{ formatNumber(sumBy(rows as ReportRow[], 'oilConsumption')) }} L</b>
          <el-text type="info">费用合计：</el-text>
          <b>{{ formatMoney(sumBy(rows as ReportRow[], 'totalCost')) }} 元</b>
        </div>
      </template>
      <template #cell="{ row, column }">
        <span v-if="column.prop === 'period'">{{ row.period }}</span>
        <span v-else-if="column.prop === 'highSpeedMileage' || column.prop === 'lowSpeedMileage' || column.prop === 'gpsMileage'">
          {{ formatNumber(row[column.prop]) }}
        </span>
        <span v-else-if="column.prop === 'oilConsumption'">{{ formatNumber(row[column.prop]) }}</span>
        <span v-else-if="moneyProps.includes(String(column.prop))">{{ formatMoney(row[column.prop]) }}</span>
        <template v-else>{{ row[column.prop] ?? '—' }}</template>
      </template>
    </ListPage>
  </section>
</template>

<script setup lang="ts">
import { onMounted, ref } from 'vue'
import ListPage from '@/components/listpage/ListPage.vue'
import type { ListColumn, ListQuery, StatusOption } from '@/components/listpage/type'
import type { MyFormItemAttr } from '@/components/myform/type'
import { useUserStore } from '@/stores/user'
import { formatMoney, formatNumber, sumBy } from '@/utils/money'
import { currentMonthRange } from '@/utils/period'
import { listVehicleReport } from '@/apis/finance/store'
import type { ReportRow } from '@/apis/finance/store'
import { loadSelectionOptions, vehicleOptions } from '@/apis/selection/options'

/**
 * 车辆日/月报表：按车辆维度汇总里程、用油与四类费用。
 * 后端报表接口未开放，当前使用本地演示数据；口径与费用日报一致。
 */

const user = useUserStore()
const listRef = ref<{ refresh: () => Promise<void> }>()

const tabs: StatusOption[] = [
  { value: 'day', label: '车辆日报' },
  { value: 'month', label: '车辆月报' }
]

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

const defaults = () => ({ keyword: '', vehicleNumber: '', dateRange: currentMonthRange() as string[] })

onMounted(() => {
  void loadSelectionOptions()
})

const moneyProps = ['cashCost', 'oilCost', 'etcCost', 'ureaCost', 'salaryTotal', 'totalCost']

const columns: ListColumn[] = [
  { prop: 'period', label: '日期', width: '120', fixed: 'left' },
  { prop: 'vehicleNumber', label: '车牌号', width: '120' },
  { prop: 'driverName', label: '司机', width: '100' },
  { prop: 'highSpeedMileage', label: '高速里程', width: '110', align: 'right' },
  { prop: 'lowSpeedMileage', label: '低速里程', width: '110', align: 'right' },
  { prop: 'gpsMileage', label: '总里程', width: '110', align: 'right' },
  { prop: 'oilConsumption', label: '用油量(L)', width: '110', align: 'right' },
  { prop: 'cashCost', label: '现金', width: '110', align: 'right' },
  { prop: 'oilCost', label: '油费', width: '110', align: 'right' },
  { prop: 'etcCost', label: 'ETC', width: '110', align: 'right' },
  { prop: 'ureaCost', label: '尿素', width: '110', align: 'right' },
  { prop: 'totalCost', label: '费用合计', width: '120', align: 'right' }
]

const load = (query: ListQuery<Record<string, unknown>>) =>
  listVehicleReport({
    filters: query.filters,
    status: query.status,
    pageIndex: query.pageIndex,
    pageSize: query.pageSize
  }) as Promise<{ rows: ReportRow[]; total: number }>
</script>

<style scoped>
.vehicle-report {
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
