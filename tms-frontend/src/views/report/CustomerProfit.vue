<template>
  <ReportPage
    table-id="report-customer-profit"
    row-key="customerName"
    title="客户毛利"
    :user-id="user.user?.id"
    :fields="fields"
    :columns="columns"
    :defaults="defaults"
    :load="load"
    :export-fn="exportData"
    export-name="客户毛利表.xlsx"
    description="按货主汇总应收、应付、工资、在途费用和税金，计算毛利润与毛利率；默认统计当月，可按月份范围筛选。"
  >
    <template #summary="{ rows }">
      <div class="report-summary">
        <span>应收总计 <b>{{ formatMoney(summary.totalReceivables) }}</b></span>
        <span>应付总计 <b>{{ formatMoney(summary.totalPayables) }}</b></span>
        <span>毛利润 <b>{{ formatMoney(summary.grossProfit) }}</b></span>
        <span>毛利率 <b>{{ formatPercent(summary.grossProfitMargin) }}</b></span>
        <span>总运单量 <b>{{ formatNumber(summary.totalWaybills, 0) }}</b></span>
        <el-text type="info" size="small">当前页 {{ rows.length }} 行</el-text>
      </div>
    </template>
    <template #cell="{ row, column }">
      <span v-if="moneyProps.includes(String(column.prop))">{{
        formatMoney(row[column.prop])
      }}</span>
      <span v-else-if="column.prop === 'grossProfitMargin'">{{
        formatPercent(row.grossProfitMargin)
      }}</span>
      <span v-else-if="countProps.includes(String(column.prop))">{{
        formatNumber(row[column.prop], 0)
      }}</span>
      <template v-else>{{ row[column.prop] ?? '—' }}</template>
    </template>
  </ReportPage>
</template>

<script setup lang="ts">
import { reactive } from 'vue'
import ReportPage from './components/ReportPage.vue'
import type { ListColumn, ListQuery } from '@/components/listpage/type'
import type { MyFormItemAttr } from '@/components/myform/type'
import type { CustomerGrossProfitRow, CustomerGrossProfitSummary } from '@/apis/report/type'
import { exportCustomerProfit, getCustomerProfitSummary, listCustomerProfit } from '@/apis/report'
import { useUserStore } from '@/stores/user'
import { formatMoney, formatNumber, formatPercent } from '@/utils/money'
import {
  TRANSPORT_MODE_OPTIONS,
  currentMonthRangeValues,
  monthFirst
} from './shared'

/** 客户毛利：按货主汇总应收、应付与毛利。 */

interface ProfitFilter {
  shipperName?: string
  managers?: string
  transportMode?: number
  startDate?: string
  endDate?: string
}

const user = useUserStore()
const summary = reactive<CustomerGrossProfitSummary>({})
const moneyProps = [
  'selfVehicleReceivables',
  'affiliatedVehicleReceivables',
  'outsourcedVehicleReceivables',
  'totalReceivables',
  'uninvoicedAmount',
  'invoicedAmount',
  'selfVehiclePayables',
  'affiliatedVehiclePayables',
  'outsourcedVehiclePayables',
  'totalPayables',
  'wages',
  'inTransitExpenses',
  'taxes',
  'grossProfit'
]
const countProps = [
  'selfVehicleWaybillCount',
  'affiliatedVehicleWaybillCount',
  'outsourcedVehicleWaybillCount',
  'totalWaybills'
]

const fields: MyFormItemAttr[] = [
  {
    type: 'input',
    prop: 'shipperName',
    label: '客户名称',
    fprops: { placeholder: '客户名称关键字', clearable: true }
  },
  {
    type: 'input',
    prop: 'managers',
    label: '所属销售',
    fprops: { placeholder: '业务负责人', clearable: true }
  },
  {
    type: 'select',
    prop: 'transportMode',
    label: '运输类型',
    fprops: {
      placeholder: '全部类型',
      clearable: true,
      options: TRANSPORT_MODE_OPTIONS,
      style: 'width:150px'
    }
  },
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
  { prop: 'customerName', label: '客户名称', width: '220', fixed: 'left' },
  { prop: 'selfVehicleReceivables', label: '自有车应收', width: '120', align: 'right' },
  { prop: 'affiliatedVehicleReceivables', label: '挂靠车应收', width: '120', align: 'right' },
  { prop: 'outsourcedVehicleReceivables', label: '外派车应收', width: '120', align: 'right' },
  { prop: 'totalReceivables', label: '应收总计', width: '120', align: 'right' },
  { prop: 'uninvoicedAmount', label: '未开票金额', width: '120', align: 'right' },
  { prop: 'invoicedAmount', label: '已开票金额', width: '120', align: 'right' },
  { prop: 'selfVehicleWaybillCount', label: '自有车单量', width: '110', align: 'right' },
  { prop: 'affiliatedVehicleWaybillCount', label: '挂靠车单量', width: '110', align: 'right' },
  { prop: 'outsourcedVehicleWaybillCount', label: '外派车单量', width: '110', align: 'right' },
  { prop: 'totalWaybills', label: '总运单量', width: '100', align: 'right' },
  { prop: 'selfVehiclePayables', label: '自有车应付', width: '120', align: 'right' },
  { prop: 'affiliatedVehiclePayables', label: '挂靠车应付', width: '120', align: 'right' },
  { prop: 'outsourcedVehiclePayables', label: '外派车应付', width: '120', align: 'right' },
  { prop: 'totalPayables', label: '应付总计', width: '120', align: 'right' },
  { prop: 'wages', label: '司机工资', width: '110', align: 'right' },
  { prop: 'inTransitExpenses', label: '在途费用', width: '110', align: 'right' },
  { prop: 'taxes', label: '税金', width: '110', align: 'right' },
  { prop: 'grossProfit', label: '毛利润', width: '120', align: 'right' },
  { prop: 'grossProfitMargin', label: '毛利率', width: '100', align: 'right' },
  { prop: 'salesperson', label: '所属销售', width: '110', fixed: 'right' }
]

const defaults = () => ({ shipperName: '', managers: '', transportMode: '', monthRange: currentMonthRangeValues() })

let lastFilter: ProfitFilter = {}

const load = async (
  query: ListQuery<{ shipperName: string; managers: string; transportMode: number | string; monthRange: string[] }>
) => {
  const range = query.filters.monthRange ?? []
  const filter: ProfitFilter = {
    shipperName: String(query.filters.shipperName ?? '').trim() || undefined,
    managers: String(query.filters.managers ?? '').trim() || undefined,
    transportMode: query.filters.transportMode ? Number(query.filters.transportMode) : undefined,
    startDate: monthFirst(range[0]),
    endDate: monthFirst(range[1])
  }
  lastFilter = filter
  const [page] = await Promise.all([
    listCustomerProfit({ ...filter, pageIndex: query.pageIndex, pageSize: query.pageSize }),
    getCustomerProfitSummary(filter)
      .then((data) => Object.assign(summary, data))
      .catch(() => undefined)
  ])
  return page as { rows: CustomerGrossProfitRow[]; total: number }
}

const exportData = () => exportCustomerProfit(lastFilter)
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
