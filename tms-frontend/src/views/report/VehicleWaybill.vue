<template>
  <ReportPage
    table-id="report-vehicle-waybill"
    row-key="key"
    title="车辆运单"
    :user-id="user.user?.id"
    :fields="fields"
    :columns="columns"
    :defaults="defaults"
    :load="load"
    :export-fn="exportData"
    export-name="车辆运单统计.xlsx"
    description="按车辆统计业务月份内的运单数量和司机姓名，并按运单量排行。"
  >
    <template #summary="{ rows }">
      <div class="report-summary">
        <span>车辆数 <b>{{ rows.length }}</b></span>
        <span>运单合计 <b>{{ formatNumber(sumBy(rows as VehicleRow[], 'waybillAmount'), 0) }}</b></span>
      </div>
    </template>
    <template #cell="{ row, column }">
      <span v-if="column.prop === 'rank'">
        <el-tag :type="Number(row.rank) <= 3 ? 'danger' : 'info'" effect="plain" size="small">
          {{ row.rank }}
        </el-tag>
      </span>
      <span v-else-if="column.prop === 'waybillAmount'">{{
        formatNumber(row.waybillAmount, 0)
      }}</span>
      <span v-else-if="column.prop === 'driverNameList'">{{
        (row.driverNameList ?? []).join('、') || '—'
      }}</span>
      <template v-else>{{ row[column.prop] ?? '—' }}</template>
    </template>
  </ReportPage>
</template>

<script setup lang="ts">
import ReportPage from './components/ReportPage.vue'
import type { ListColumn, ListQuery } from '@/components/listpage/type'
import type { MyFormItemAttr } from '@/components/myform/type'
import type { VehicleWaybillQuery, VehicleWaybillRow } from '@/apis/report/type'
import { exportVehicleWaybill, listVehicleWaybill } from '@/apis/report'
import { useUserStore } from '@/stores/user'
import { formatNumber, sumBy } from '@/utils/money'
import {
  SETTLE_MODE_OPTIONS,
  currentMonthRangeValues,
  monthFirst
} from './shared'

/** 车辆运单：按车辆统计运单量并排行。 */

interface VehicleRow extends VehicleWaybillRow {
  key: string
  [key: string]: unknown
}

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
  },
  {
    type: 'select',
    prop: 'waybillSettleMode',
    label: '结算方式',
    fprops: {
      placeholder: '全部方式',
      clearable: true,
      options: SETTLE_MODE_OPTIONS,
      style: 'width:160px'
    }
  }
]

const columns: ListColumn[] = [
  { prop: 'rank', label: '排行', width: '80', align: 'center', fixed: 'left' },
  { prop: 'vehicleNumber', label: '车牌号', width: '160', fixed: 'left' },
  { prop: 'waybillAmount', label: '运单数量', width: '120', align: 'right' },
  { prop: 'driverNameList', label: '司机姓名', 'min-width': 220 }
]

const defaults = () => ({
  monthRange: currentMonthRangeValues(),
  waybillSettleMode: ''
})

let lastFilter: Omit<VehicleWaybillQuery, 'pageIndex' | 'pageSize'> = {}

const load = async (
  query: ListQuery<{ monthRange: string[]; waybillSettleMode: number | string }>
) => {
  const range = query.filters.monthRange ?? []
  lastFilter = {
    businessStartDate: monthFirst(range[0]),
    businessEndDate: monthFirst(range[1]),
    waybillSettleMode: query.filters.waybillSettleMode
      ? Number(query.filters.waybillSettleMode)
      : undefined
  }
  const data = await listVehicleWaybill({
    ...lastFilter,
    pageIndex: query.pageIndex,
    pageSize: query.pageSize
  })
  const rows: VehicleRow[] = data.rows.map((row, index) => ({
    ...row,
    key: `${row.vehicleId ?? row.vehicleNumber}-${index}`
  }))
  return { rows, total: data.total }
}

const exportData = () => exportVehicleWaybill(lastFilter)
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
