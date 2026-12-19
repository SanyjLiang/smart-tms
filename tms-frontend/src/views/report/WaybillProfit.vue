<template>
  <ReportPage
    table-id="report-waybill-profit"
    row-key="key"
    title="运单利润"
    :user-id="user.user?.id"
    :fields="fields"
    :columns="columns"
    :defaults="defaults"
    :load="load"
    :export-fn="exportData"
    export-name="运单利润.xlsx"
    description="按运单统计应收、应付、司机工资、在途费用、税金和利润；创建日期与业务月份为必填条件，单次跨度不超过一个月。"
  >
    <template #summary="{ rows }">
      <div class="report-summary">
        <span>应收 <b>{{ formatMoney(sumBy(rows as WaybillProfitRow[], 'receiveAmount')) }}</b></span>
        <span>应付 <b>{{ formatMoney(sumBy(rows as WaybillProfitRow[], 'payableAmount')) }}</b></span>
        <span>税金 <b>{{ formatMoney(sumBy(rows as WaybillProfitRow[], 'taxAmount')) }}</b></span>
        <span>利润 <b>{{ formatMoney(sumBy(rows as WaybillProfitRow[], 'profitAmount')) }}</b></span>
      </div>
    </template>
    <template #cell="{ row, column }">
      <span v-if="moneyProps.includes(String(column.prop))">{{
        formatMoney(row[column.prop])
      }}</span>
      <span v-else-if="column.prop === 'payStatus'">
        <el-tag effect="plain" size="small">{{ payStatusLabel(row.payStatus) }}</el-tag>
      </span>
      <span v-else-if="column.prop === 'transportMode'">{{
        transportModeLabel(row.transportMode)
      }}</span>
      <span v-else-if="column.prop === '__ops__'">
        <el-button link type="primary" @click="openDetail(row as WaybillProfitRow)">详情</el-button>
      </span>
      <template v-else>{{ row[column.prop] ?? '—' }}</template>
    </template>
  </ReportPage>

  <el-drawer v-model="detailVisible" title="运单利润详情" size="760px">
    <template v-if="current">
      <el-descriptions :column="2" border>
        <el-descriptions-item label="运单号">{{ current.waybillNumber || '—' }}</el-descriptions-item>
        <el-descriptions-item label="订单号">{{ current.orderNo || '—' }}</el-descriptions-item>
        <el-descriptions-item label="货主简称">{{ current.shortName || '—' }}</el-descriptions-item>
        <el-descriptions-item label="结算单位">{{ current.enterpriseName || '—' }}</el-descriptions-item>
        <el-descriptions-item label="业务时间">{{ current.businessDate || '—' }}</el-descriptions-item>
        <el-descriptions-item label="创建时间">{{ current.createTime || '—' }}</el-descriptions-item>
        <el-descriptions-item label="车牌 / 司机">
          {{ current.vehicleNumber || '—' }} / {{ current.driverName || '—' }}
        </el-descriptions-item>
        <el-descriptions-item label="箱号 / 铅封">
          {{ current.containerNumber || '—' }} / {{ current.leadSealNumber || '—' }}
        </el-descriptions-item>
        <el-descriptions-item label="业务类型">{{ current.containerBusinessTypeName || '—' }}</el-descriptions-item>
        <el-descriptions-item label="柜型">{{ current.cabinetName || '—' }}</el-descriptions-item>
        <el-descriptions-item label="装货时间">{{ current.loadTime || '—' }}</el-descriptions-item>
        <el-descriptions-item label="卸货时间">{{ current.unloadTime || '—' }}</el-descriptions-item>
        <el-descriptions-item label="装货地">{{ current.placingLocation || '—' }}</el-descriptions-item>
        <el-descriptions-item label="卸货地">{{ current.unloadingLocation || '—' }}</el-descriptions-item>
        <el-descriptions-item label="应收金额">{{ formatMoney(current.receiveAmount) }}</el-descriptions-item>
        <el-descriptions-item label="应付金额">{{ formatMoney(current.payableAmount) }}</el-descriptions-item>
        <el-descriptions-item label="司机工资">{{ formatMoney(current.salaryAmount) }}</el-descriptions-item>
        <el-descriptions-item label="在途费用">{{ formatMoney(current.carCostAmount) }}</el-descriptions-item>
        <el-descriptions-item label="税金">{{ formatMoney(current.taxAmount) }}</el-descriptions-item>
        <el-descriptions-item label="利润">
          <b class="profit-value">{{ formatMoney(current.profitAmount) }}</b>
        </el-descriptions-item>
        <el-descriptions-item label="付款状态">{{ payStatusLabel(current.payStatus) }}</el-descriptions-item>
        <el-descriptions-item label="运输方式">{{ transportModeLabel(current.transportMode) }}</el-descriptions-item>
        <el-descriptions-item label="业务负责人">{{ current.shipperManagerName || '—' }}</el-descriptions-item>
        <el-descriptions-item label="调度 / 客服">
          {{ current.scheduleName || '—' }} / {{ current.orderCreateUserName || '—' }}
        </el-descriptions-item>
        <el-descriptions-item label="订单备注" :span="2">{{ current.orderRemark || '—' }}</el-descriptions-item>
      </el-descriptions>

      <div class="cost-grid">
        <section>
          <h4>应付费用明细</h4>
          <el-table :data="current.costList ?? []" border size="small">
            <el-table-column prop="costItemId" label="费用项 ID" width="120" />
            <el-table-column label="金额" align="right">
              <template #default="{ row }">{{ formatMoney(row.costAmount) }}</template>
            </el-table-column>
          </el-table>
        </section>
        <section>
          <h4>应收费用明细</h4>
          <el-table :data="current.receiveCostList ?? []" border size="small">
            <el-table-column prop="costItemId" label="费用项 ID" width="120" />
            <el-table-column label="金额" align="right">
              <template #default="{ row }">{{ formatMoney(row.costAmount) }}</template>
            </el-table-column>
          </el-table>
        </section>
      </div>
    </template>
  </el-drawer>
</template>

<script setup lang="ts">
import { ref } from 'vue'
import ReportPage from './components/ReportPage.vue'
import type { ListColumn, ListQuery } from '@/components/listpage/type'
import type { MyFormItemAttr } from '@/components/myform/type'
import type { WaybillProfitQuery, WaybillProfitRow } from '@/apis/report/type'
import { exportWaybillProfit, listWaybillProfit } from '@/apis/report'
import { useUserStore } from '@/stores/user'
import { formatMoney, sumBy } from '@/utils/money'
import { currentMonthRange } from '@/utils/period'
import {
  PAY_STATUS_OPTIONS,
  TRANSPORT_MODE_OPTIONS,
  currentMonthRangeValues,
  dateOnly,
  monthFirst
} from './shared'

/** 运单利润：按运单统计收入、成本、税金和利润。 */

interface ProfitRow extends WaybillProfitRow {
  key: string
  [key: string]: unknown
}

const user = useUserStore()
const detailVisible = ref(false)
const current = ref<WaybillProfitRow>()
const moneyProps = [
  'receiveAmount',
  'payableAmount',
  'salaryAmount',
  'carCostAmount',
  'taxAmount',
  'profitAmount'
]

function payStatusLabel(value?: number) {
  return PAY_STATUS_OPTIONS.find((option) => option.value === value)?.label ?? (value == null ? '—' : String(value))
}

function transportModeLabel(value?: number) {
  return (
    TRANSPORT_MODE_OPTIONS.find((option) => option.value === value)?.label ??
    (value == null ? '—' : String(value))
  )
}

function openDetail(row: WaybillProfitRow) {
  current.value = row
  detailVisible.value = true
}

const fields: MyFormItemAttr[] = [
  {
    type: 'input',
    prop: 'keywords',
    label: '关键字',
    fprops: { placeholder: '运单号 / 订单号 / 货主', clearable: true }
  },
  {
    type: 'date',
    prop: 'createRange',
    label: '创建日期',
    required: true,
    fprops: {
      type: 'daterange',
      'value-format': 'YYYY-MM-DD',
      'start-placeholder': '开始日期',
      'end-placeholder': '结束日期',
      style: 'width:260px'
    }
  },
  {
    type: 'date',
    prop: 'businessRange',
    label: '业务月份',
    required: true,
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
    prop: 'transportMode',
    label: '运输方式',
    fprops: {
      placeholder: '全部方式',
      clearable: true,
      options: TRANSPORT_MODE_OPTIONS,
      style: 'width:150px'
    }
  },
  {
    type: 'number',
    prop: 'startProfitAmount',
    label: '利润下限',
    fprops: { controls: false, placeholder: '最低利润', style: 'width:130px' }
  },
  {
    type: 'number',
    prop: 'endProfitAmount',
    label: '利润上限',
    fprops: { controls: false, placeholder: '最高利润', style: 'width:130px' }
  }
]

const columns: ListColumn[] = [
  { prop: 'waybillNumber', label: '运单号', width: '180', fixed: 'left' },
  { prop: 'orderNo', label: '订单号', width: '170' },
  { prop: 'shortName', label: '货主', width: '120' },
  { prop: 'enterpriseName', label: '结算单位', width: '160' },
  { prop: 'businessDate', label: '业务时间', width: '110' },
  { prop: 'vehicleNumber', label: '车牌号', width: '120' },
  { prop: 'driverName', label: '司机', width: '100' },
  { prop: 'containerNumber', label: '箱号', width: '140' },
  { prop: 'leadSealNumber', label: '铅封号', width: '140' },
  { prop: 'receiveAmount', label: '应收', width: '110', align: 'right' },
  { prop: 'payableAmount', label: '应付', width: '110', align: 'right' },
  { prop: 'salaryAmount', label: '司机工资', width: '110', align: 'right' },
  { prop: 'carCostAmount', label: '在途费用', width: '110', align: 'right' },
  { prop: 'taxAmount', label: '税金', width: '110', align: 'right' },
  { prop: 'profitAmount', label: '利润', width: '120', align: 'right' },
  { prop: 'payStatus', label: '付款状态', width: '100' },
  { prop: 'transportMode', label: '运输方式', width: '110' },
  { prop: '__ops__', label: '操作', width: '80', fixed: 'right' }
]

const defaults = () => ({
  keywords: '',
  createRange: currentMonthRange() as string[],
  businessRange: currentMonthRangeValues(),
  transportMode: '',
  startProfitAmount: undefined,
  endProfitAmount: undefined
})

let lastFilter: Omit<WaybillProfitQuery, 'pageIndex' | 'pageSize'> = {
  startTime: currentMonthRange()[0],
  endTime: currentMonthRange()[1],
  businessStartDate: monthFirst(currentMonthRangeValues()[0])!,
  businessEndDate: monthFirst(currentMonthRangeValues()[1])!
}

function optionalNumber(value: unknown) {
  if (value === '' || value == null) return undefined
  const number = Number(value)
  return Number.isFinite(number) ? number : undefined
}

const load = async (query: ListQuery<Record<string, any>>) => {
  const fallback = currentMonthRange()
  const months = currentMonthRangeValues()
  const createRange = query.filters.createRange ?? []
  const businessRange = query.filters.businessRange ?? []
  lastFilter = {
    keywords: String(query.filters.keywords ?? '').trim() || undefined,
    transportMode: query.filters.transportMode
      ? Number(query.filters.transportMode)
      : undefined,
    startTime: dateOnly(createRange[0]) ?? fallback[0]!,
    endTime: dateOnly(createRange[1]) ?? fallback[1]!,
    businessStartDate: monthFirst(businessRange[0]) ?? monthFirst(months[0])!,
    businessEndDate: monthFirst(businessRange[1]) ?? monthFirst(months[1])!,
    startProfitAmount: optionalNumber(query.filters.startProfitAmount),
    endProfitAmount: optionalNumber(query.filters.endProfitAmount)
  }
  const data = await listWaybillProfit({
    ...lastFilter,
    pageIndex: query.pageIndex,
    pageSize: query.pageSize
  })
  const rows: ProfitRow[] = data.rows.map((row, index) => ({
    ...row,
    key: `${row.waybillId ?? row.waybillNumber ?? 'waybill'}-${index}`
  }))
  return { rows, total: data.total }
}

const exportData = () => exportWaybillProfit(lastFilter)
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
.profit-value {
  color: var(--el-color-danger);
}
.cost-grid {
  display: grid;
  grid-template-columns: repeat(auto-fit, minmax(300px, 1fr));
  gap: 16px;
  margin-top: 16px;
}
.cost-grid h4 {
  margin: 0 0 8px;
}
</style>
