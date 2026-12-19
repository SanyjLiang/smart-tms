<template>
  <section class="waybill-page">
    <ListPage
      ref="listPage"
      table-id="waybill-list-v2"
      :title="'运单筛选'"
      row-key="waybillId"
      :columns="columns"
      :tabs="WAYBILL_TABS"
      :defaults="createWaybillFilters"
      :load="load"
      selectable
      collapsible-filters
      @row-click="openDetail"
    >
      <!-- 查询区按原型：默认收起，展开后为四列网格，查询/重置在最后一行右侧 -->
      <template #filters="{ draft, search, reset }">
        <WaybillFilterForm :model="draft" @search="search" @reset="reset" />
      </template>

      <template #metrics="{ rows }">
        <div class="waybill-metrics">
          <span class="metrics-title">合计：</span>
          <span
            >应收金额
            <b class="receive">{{
              formatMoney(statistics?.receiveAmount ?? sumOf(rows, 'receiveAmount'))
            }}</b></span
          >
          <span
            >司机工资
            <b>{{ formatMoney(statistics?.salaryAmount ?? sumOf(rows, 'salaryAmount')) }}</b></span
          >
          <span
            >在途费用
            <b>{{
              formatMoney(
                statistics?.carCostAmount ?? sumOf(rows, 'carCostAmount', 'inTransitExpense')
              )
            }}</b></span
          >
          <span
            >应付金额
            <b class="payable">{{
              formatMoney(statistics?.payableAmount ?? sumOf(rows, 'payableAmount'))
            }}</b></span
          >
          <span
            >利润总额
            <b class="profit">{{
              formatMoney(statistics?.profitAmount ?? sumOf(rows, 'profitAmount'))
            }}</b></span
          >
        </div>
      </template>

      <template #actions="{ selected }">
        <el-button
          :disabled="single(selected) == null || !canEdit(single(selected))"
          @click="openEdit(selected)"
        >
          编 辑
        </el-button>
        <el-button :disabled="single(selected) == null" @click="openSeal(selected)">
          填写箱号/铅封号
        </el-button>
        <el-button :disabled="single(selected) == null" @click="openVoucher(selected, LOADING)">
          装 货
        </el-button>
        <el-button :disabled="single(selected) == null" @click="openVoucher(selected, UNLOADING)">
          卸 货
        </el-button>
        <el-button
          :disabled="single(selected) == null || !canEdit(single(selected))"
          @click="openContract(selected)"
        >
          生成合同
        </el-button>
        <el-button
          :disabled="single(selected) == null || !canEdit(single(selected))"
          @click="openCost(selected)"
        >
          费 用
        </el-button>
        <el-button
          :disabled="single(selected) == null || !canSettle(single(selected))"
          @click="openSettlement(selected, 'cash')"
        >
          提交应付结算
        </el-button>
        <el-button
          :disabled="single(selected) == null || !canSettle(single(selected))"
          @click="openSettlement(selected, 'oil')"
        >
          油卡充值
        </el-button>
        <el-button
          type="danger"
          plain
          :disabled="single(selected) == null || !canEdit(single(selected))"
          @click="confirmCancel(selected)"
        >
          作 废
        </el-button>
        <el-button
          :disabled="single(selected) == null || !canFinish(single(selected))"
          @click="confirmFinish(selected)"
        >
          运输完成
        </el-button>
        <ExportAction
          :export-fn="exportWaybills"
          :params="exportParams"
          :disabled="!hasRows"
          :title="exportHint"
          filename="运单列表.xlsx"
        >
          导 出
        </ExportAction>
        <el-button
          :disabled="single(selected) == null || !canEdit(single(selected))"
          @click="openReceipt(selected)"
        >
          上传回单
        </el-button>
        <el-button
          :disabled="single(selected) == null || !canEdit(single(selected))"
          @click="openRoute(selected)"
        >
          修改路线
        </el-button>
      </template>

      <template #cell="{ column, row }">
        <template v-if="column.prop === 'waybillNumber'">
          <div class="number-cell">
            <el-link
              type="primary"
              :underline="false"
              class="number-link"
              @click.stop="openDetail(row)"
              >{{ row.waybillNumber || '--' }}</el-link
            >
            <el-tag
              v-if="row.auditStatus != null"
              size="small"
              effect="plain"
              :style="{
                color: auditStatusMeta(row.auditStatus).color,
                borderColor: auditStatusMeta(row.auditStatus).color
              }"
              >{{ auditStatusMeta(row.auditStatus).label }}</el-tag
            >
          </div>
        </template>
        <template v-else-if="column.prop === 'shipperName'">
          {{ row.shortName || row.shipperName || '--' }}
        </template>
        <template v-else-if="column.prop === 'driverName'">
          <div v-if="row.driverName" class="driver-cell">
            <span>{{ row.driverName }}</span>
            <small v-if="row.driverTelephone">{{ row.driverTelephone }}</small>
          </div>
          <span v-else>--</span>
        </template>
        <template v-else-if="column.prop === 'businessDate'">
          {{ formatDate(row.businessDate) }}
        </template>
        <template v-else-if="column.prop === 'waybillStatus'">
          <el-tag
            effect="light"
            :style="{
              color: waybillStatusMeta(row.waybillStatus).color,
              borderColor: waybillStatusMeta(row.waybillStatus).color,
              backgroundColor: waybillStatusMeta(row.waybillStatus).color + '14'
            }"
            >{{ row.waybillStatusName || waybillStatusMeta(row.waybillStatus).label }}</el-tag
          >
        </template>
        <template v-else-if="column.prop === 'payStatus'">
          <el-tag
            effect="plain"
            :style="{
              color: payStatusMeta(displayPayStatus(row)).color,
              borderColor: payStatusMeta(displayPayStatus(row)).color
            }"
            >{{ payStatusMeta(displayPayStatus(row)).label }}</el-tag
          >
        </template>
        <template v-else-if="column.prop === 'settleMode'">
          {{ settleModeLabel(row.settleMode) }}
        </template>
        <template v-else-if="column.prop === 'transportMode'">
          {{ transportModeLabel(row.transportMode) }}
        </template>
        <template v-else-if="isMoneyProp(column.prop)">
          <span class="money">{{ formatMoney(row[column.prop]) }}</span>
        </template>
        <template v-else-if="column.prop === 'taxPoint'">
          {{ row.taxPoint ?? '--' }}
        </template>
        <template v-else-if="isQuantityProp(column.prop)">
          {{ formatQuantity(row[column.prop]) }}
        </template>
        <template v-else-if="column.prop === 'receiptAttachment'">
          <el-link
            v-if="receiptUrl(row)"
            type="primary"
            :underline="false"
            @click.stop="previewReceipt(row)"
            >查看</el-link
          >
          <span v-else>--</span>
        </template>
        <template v-else-if="column.prop === 'createTime'">
          {{ formatDateTime(row.createTime) }}
        </template>
        <template v-else-if="column.prop === 'operate'">
          <el-button
            link
            type="primary"
            :data-waybill-id="row.waybillId"
            @click.stop="openDetail(row)"
            >详情</el-button
          >
          <router-link
            v-if="row.waybillId != null"
            class="el-link el-link--primary"
            :to="{ name: 'WaybillDetail', params: { waybillId: row.waybillId } }"
            @click.stop
            >打开页面</router-link
          >
        </template>
        <template v-else>{{ displayCell(row, column.prop) }}</template>
      </template>

      <template #empty>
        <el-empty description="暂无运单，换个状态或筛选条件试试" :image-size="88" />
      </template>
    </ListPage>

    <WaybillDetailDrawer v-model="detailVisible" :waybill="currentWaybill" @updated="refreshList" />

    <WaybillVoucherDialog
      v-model="voucherVisible"
      :waybill-id="voucherWaybillId"
      :type="voucherType"
      @success="refreshList"
    />

    <WaybillSealDialog
      v-model="sealVisible"
      :waybill-id="sealWaybillId"
      :waybill-number="sealWaybillNumber"
      :lead-seal-number="sealNumber"
      :container-number="sealContainerNumber"
      @success="refreshList"
    />

    <WaybillEditDialog v-model="editVisible" :waybill="editWaybill" @success="refreshList" />
    <WaybillContractDialog
      v-model="contractVisible"
      :waybill-id="contractWaybillId"
      :waybill-number="contractWaybillNumber"
      @success="refreshList"
    />
    <WaybillCostDialog
      v-model="costVisible"
      :waybill-id="costWaybillId"
      :waybill="costWaybill"
      @success="refreshList"
    />
    <WaybillSettlementDialog
      v-model="settleVisible"
      :waybill-id="settleWaybillId"
      :waybill="settleWaybill"
      :kind="settleKind"
      @success="refreshList"
    />
    <WaybillRouteDialog
      v-model="routeVisible"
      :waybill-id="routeWaybillId"
      :route-name="routeWaybillName"
      @success="refreshList"
    />
    <WaybillReceiptDialog
      v-model="receiptVisible"
      :waybill-id="receiptWaybillId"
      @success="refreshList"
    />
  </section>
</template>

<script setup lang="ts">
import { computed, onActivated, onMounted, onUnmounted, ref } from 'vue'
import { ElMessage, ElMessageBox } from 'element-plus'
import { MOCK_BUSINESS_ENABLED } from '@/mocks'
import ListPage from '@/components/listpage/ListPage.vue'
import ExportAction from '@/components/export-action/ExportAction.vue'
import type { ListColumn, ListQuery } from '@/components/listpage/type'
import {
  cancelWaybill,
  countWaybillFeeStatistics,
  exportWaybills,
  finishWaybillTransport,
  listWaybills
} from '@/apis/waybill'
import {
  LOAD_UNLOAD_TYPE,
  WAYBILL_STATUS,
  type LoadUnloadType,
  type WaybillAttachments,
  type WaybillFeeStatisticsVO,
  type WaybillQuery,
  type WaybillVO
} from '@/apis/waybill/type'
import {
  listCabinetOptions,
  listDriverOptions,
  listFleetOptions,
  listRoleEmployeeOptions,
  listRoleOptions,
  listShipperFilterOptions,
  listVehicleOptions,
  WAYBILL_ROLE_CONFIG_KEYS
} from '@/apis/waybill/options'
import WaybillDetailDrawer from './WaybillDetailDrawer.vue'
import WaybillVoucherDialog from './WaybillVoucherDialog.vue'
import WaybillSealDialog from './WaybillSealDialog.vue'
import WaybillEditDialog from './WaybillEditDialog.vue'
import WaybillContractDialog from './WaybillContractDialog.vue'
import WaybillCostDialog from './WaybillCostDialog.vue'
import WaybillSettlementDialog from './WaybillSettlementDialog.vue'
import WaybillRouteDialog from './WaybillRouteDialog.vue'
import WaybillReceiptDialog from './WaybillReceiptDialog.vue'
import WaybillFilterForm from './WaybillFilterForm.vue'
import {
  PAY_STATUS_FILTERS,
  WAYBILL_STATUS_FILTERS,
  WAYBILL_TABS,
  auditStatusMeta,
  createWaybillFilters,
  payStatusMeta,
  settleModeLabel,
  toWaybillExportParams,
  toWaybillQuery,
  transportModeLabel,
  waybillStatusMeta,
  type WaybillFilters
} from './model'
import { formatDate, formatDateTime, formatMoney } from './format'
import { consumeWaybillRefresh, WAYBILL_REFRESH_EVENT } from './refresh'

defineOptions({ name: 'WaybillList' })

const { LOADING, UNLOADING } = LOAD_UNLOAD_TYPE

/** 结算方式选项（j9：10 到付，20 月结） */
const SETTLE_MODE_OPTIONS = [
  { value: 10, label: '到付' },
  { value: 20, label: '月结' }
]

/** 运输方式选项（j9：10 长途，20 短驳内部，30 短驳外部） */
const TRANSPORT_MODE_OPTIONS = [
  { value: 10, label: '长途' },
  { value: 20, label: '短驳内部' },
  { value: 30, label: '短驳外部' }
]

const loadShipperOptions = () => listShipperFilterOptions()
const loadDriverOptions = () => listDriverOptions()
const loadVehicleOptions = () => listVehicleOptions()
const loadFleetOptions = () => listFleetOptions()
const loadCabinetOptions = () => listCabinetOptions()
const loadScheduleEmployees = () => listRoleEmployeeOptions(WAYBILL_ROLE_CONFIG_KEYS.schedule)
const loadSalesEmployees = () => listRoleEmployeeOptions(WAYBILL_ROLE_CONFIG_KEYS.sales)
const loadCustomerEmployees = () =>
  listRoleEmployeeOptions(WAYBILL_ROLE_CONFIG_KEYS.customerService)
const loadRoleOptions = () => listRoleOptions()

/** 与列宽单位保持一致，统一写成 px 字符串 */
const w = (value: number) => `${value}px`

const columns: ListColumn[] = [
  {
    prop: 'waybillNumber',
    label: '运单号',
    width: w(196),
    fixed: 'left',
    filter: { type: 'text' }
  },
  {
    prop: 'orderNo',
    label: '订单号',
    width: w(170),
    fixed: 'left',
    'show-overflow-tooltip': true,
    filter: { type: 'text' }
  },
  {
    prop: 'businessDate',
    label: '业务时间',
    width: w(120),
    filter: { type: 'month' }
  },
  {
    prop: 'shipperName',
    label: '货主',
    width: w(150),
    'show-overflow-tooltip': true,
    filter: { type: 'entity', loadOptions: loadShipperOptions, placeholder: '选择货主' }
  },
  {
    prop: 'driverName',
    label: '司机',
    width: w(150),
    filter: {
      type: 'entity',
      multiple: true,
      loadOptions: loadDriverOptions,
      placeholder: '选择司机'
    }
  },
  {
    prop: 'vehicleNumber',
    label: '车辆',
    width: w(130),
    filter: {
      type: 'entity',
      multiple: true,
      loadOptions: loadVehicleOptions,
      placeholder: '选择车辆'
    }
  },
  {
    prop: 'fleetName',
    label: '车队',
    width: w(140),
    'show-overflow-tooltip': true,
    filter: { type: 'entity', loadOptions: loadFleetOptions, placeholder: '选择车队' }
  },
  {
    prop: 'waybillStatus',
    label: '运单状态',
    width: w(120),
    filter: { type: 'multi-select', options: WAYBILL_STATUS_FILTERS }
  },
  {
    prop: 'containerNumber',
    label: '箱号',
    width: w(140),
    'show-overflow-tooltip': true,
    filter: { type: 'text' }
  },
  {
    prop: 'leadSealNumber',
    label: '铅封号',
    width: w(150),
    'show-overflow-tooltip': true,
    filter: { type: 'text' }
  },
  {
    prop: 'cabinetName',
    label: '柜型',
    width: w(100),
    filter: { type: 'entity', loadOptions: loadCabinetOptions, placeholder: '选择柜型' }
  },
  {
    prop: 'settleMode',
    label: '结算方式',
    width: w(110),
    filter: { type: 'select', options: SETTLE_MODE_OPTIONS }
  },
  {
    prop: 'transportMode',
    label: '运输方式',
    width: w(120),
    filter: { type: 'select', options: TRANSPORT_MODE_OPTIONS }
  },
  { prop: 'payableCashAmount', label: '应付现金', width: w(130), align: 'right' },
  { prop: 'payableOilCardAmount', label: '应付油卡', width: w(130), align: 'right' },
  { prop: 'payableAmount', label: '合计应付', width: w(130), align: 'right' },
  { prop: 'receiveAmount', label: '合计应收', width: w(130), align: 'right' },
  { prop: 'taxPoint', label: '税点', width: w(90), align: 'right' },
  { prop: 'taxAmount', label: '税金', width: w(120), align: 'right' },
  { prop: 'salaryAmount', label: '司机工资', width: w(120), align: 'right' },
  { prop: 'carCostAmount', label: '在途费用', width: w(120), align: 'right' },
  { prop: 'profitAmount', label: '利润', width: w(120), align: 'right' },
  { prop: 'loadPoundListQuantity', label: '装货磅重', width: w(120), align: 'right' },
  { prop: 'unloadPoundListQuantity', label: '卸货磅重', width: w(120), align: 'right' },
  { prop: 'receiptAttachment', label: '回单', width: w(110), align: 'center' },
  {
    prop: 'containerLocation',
    label: '装箱地点',
    width: w(170),
    'show-overflow-tooltip': true,
    filter: { type: 'text' }
  },
  {
    prop: 'placingLocation',
    label: '装货地点',
    width: w(190),
    'show-overflow-tooltip': true,
    filter: { type: 'text' }
  },
  {
    prop: 'unloadingLocation',
    label: '卸货地点',
    width: w(190),
    'show-overflow-tooltip': true,
    filter: { type: 'text' }
  },
  {
    prop: 'returnContainerLocation',
    label: '还箱地点',
    width: w(170),
    'show-overflow-tooltip': true,
    filter: { type: 'text' }
  },
  {
    prop: 'scheduleName',
    label: '调度',
    width: w(110),
    filter: {
      type: 'entity',
      multiple: true,
      loadOptions: loadScheduleEmployees,
      placeholder: '选择调度'
    }
  },
  {
    prop: 'orderManagerName',
    label: '销售',
    width: w(110),
    filter: {
      type: 'entity',
      multiple: true,
      loadOptions: loadSalesEmployees,
      placeholder: '选择销售'
    }
  },
  {
    prop: 'orderCreateUserName',
    label: '客服',
    width: w(110),
    filter: {
      type: 'entity',
      multiple: true,
      loadOptions: loadCustomerEmployees,
      placeholder: '选择客服'
    }
  },
  {
    prop: 'createUserName',
    label: '创建人',
    width: w(110),
    filter: { type: 'entity', loadOptions: loadRoleOptions, placeholder: '选择角色' }
  },
  {
    prop: 'createTime',
    label: '创建时间',
    width: w(170),
    filter: { type: 'daterange' }
  },
  {
    prop: 'payStatus',
    label: '费用状态',
    width: w(112),
    filter: { type: 'select', options: PAY_STATUS_FILTERS }
  },
  {
    prop: 'operate',
    label: '操作',
    width: w(96),
    align: 'center',
    fixed: 'right'
  }
]

const listPage = ref<{ refresh: () => Promise<void> }>()
const detailVisible = ref(false)
const currentWaybill = ref<WaybillVO | null>(null)
/** 最近一次实际生效的查询条件，导出沿用同一口径 */
const currentQuery = ref<WaybillQuery | null>(null)
const statistics = ref<WaybillFeeStatisticsVO>()
const hasRows = ref(false)
const hasExportDate = computed(() =>
  Boolean(currentQuery.value?.createTimeStart && currentQuery.value?.createTimeEnd)
)
const exportDateRangeValid = computed(() => {
  const startTime = currentQuery.value?.createTimeStart
  const endTime = currentQuery.value?.createTimeEnd
  if (!startTime || !endTime) return false
  const start = Date.parse(`${startTime}T00:00:00`)
  const end = Date.parse(`${endTime}T00:00:00`)
  return (
    Number.isFinite(start) &&
    Number.isFinite(end) &&
    end >= start &&
    (end - start) / 86_400_000 <= 100
  )
})
const exportHint = computed(() => {
  if (!hasRows.value) return '当前筛选条件下暂无可导出运单'
  if (!hasExportDate.value) return '请先选择创建日期后再导出'
  if (!exportDateRangeValid.value) return '创建日期范围无效或超过100天'
  return '导出当前筛选条件下的全部运单'
})
const exportParams = computed(() =>
  currentQuery.value ? toWaybillExportParams(currentQuery.value) : {}
)

/** 金额列 */
const MONEY_PROPS = new Set([
  'payableCashAmount',
  'payableOilCardAmount',
  'payableAmount',
  'receiveAmount',
  'taxAmount',
  'salaryAmount',
  'carCostAmount',
  'profitAmount'
])
/** 磅重列 */
const QUANTITY_PROPS = new Set(['loadPoundListQuantity', 'unloadPoundListQuantity'])

function isMoneyProp(prop: string) {
  return MONEY_PROPS.has(prop)
}

function isQuantityProp(prop: string) {
  return QUANTITY_PROPS.has(prop)
}

/** 磅重等数量：保留两位小数，缺失显示 -- */
function formatQuantity(value?: number | string | null) {
  if (value == null || value === '') return '--'
  const quantity = Number(value)
  if (!Number.isFinite(quantity)) return '--'
  return quantity.toLocaleString('zh-CN', { maximumFractionDigits: 2 })
}

/** 普通单元格：空字符串也显示 -- */
function displayCell(row: Record<string, any>, prop: string) {
  const value = row?.[prop]
  return value === null || value === undefined || value === '' ? '--' : value
}

/** 取回单第一个可访问地址 */
function receiptUrl(row: Record<string, any>) {
  const value = row.receiptAttachment as WaybillAttachments | undefined
  if (!value) return ''
  const first = Array.isArray(value) ? value[0] : value
  if (!first) return ''
  return typeof first === 'string' ? first : first.fileUrl || first.url || ''
}

/** 查看回单 */
function previewReceipt(row: Record<string, any>) {
  const url = receiptUrl(row)
  if (url) window.open(url, '_blank', 'noopener')
}

const voucherVisible = ref(false)
const voucherWaybillId = ref<string | number>()
const voucherType = ref<LoadUnloadType>(LOADING)
const sealVisible = ref(false)
const sealWaybillId = ref<string | number>()
const sealWaybillNumber = ref('')
const sealNumber = ref('')
const sealContainerNumber = ref('')

const editVisible = ref(false)
const editWaybill = ref<WaybillVO | null>(null)
const contractVisible = ref(false)
const contractWaybillId = ref<string | number>()
const contractWaybillNumber = ref('')
const costVisible = ref(false)
const costWaybillId = ref<string | number>()
const costWaybill = ref<WaybillVO | null>(null)
const settleVisible = ref(false)
const settleKind = ref<'cash' | 'oil'>('cash')
const settleWaybillId = ref<string | number>()
const settleWaybill = ref<WaybillVO | null>(null)
const routeVisible = ref(false)
const routeWaybillId = ref<string | number>()
const routeWaybillName = ref('')
const receiptVisible = ref(false)
const receiptWaybillId = ref<string | number>()

async function load(query: ListQuery<WaybillFilters>) {
  const mapped = toWaybillQuery(
    query.filters,
    query.headers,
    query.status,
    query.pageIndex ?? 1,
    query.pageSize ?? 10
  )
  currentQuery.value = mapped
  const statsPromise = MOCK_BUSINESS_ENABLED
    ? Promise.reject(new Error('mock'))
    : countWaybillFeeStatistics(mapped)
  const [listResult, statsResult] = await Promise.allSettled([listWaybills(mapped), statsPromise])
  if (listResult.status === 'rejected') throw listResult.reason
  statistics.value = statsResult.status === 'fulfilled' ? statsResult.value : undefined
  const result = listResult.value
  const rows = result.rows ?? []
  hasRows.value = rows.length > 0
  return {
    rows,
    total: result.total
  }
}

function refreshList() {
  return listPage.value?.refresh()
}

/**
 * 调度等外部动作完成后的刷新：
 * - 收到 `waybill:refresh` 事件时立即刷新；
 * - 从其他页面返回列表（KeepAlive 激活）时，若有未消费的刷新标记也刷新。
 * 刷新只重查当前页，页签/筛选条件保持不变。
 */
let activatedOnce = false
function handleWaybillRefresh() {
  consumeWaybillRefresh()
  void refreshList()
}
onMounted(() => window.addEventListener(WAYBILL_REFRESH_EVENT, handleWaybillRefresh))
onUnmounted(() => window.removeEventListener(WAYBILL_REFRESH_EVENT, handleWaybillRefresh))
onActivated(() => {
  if (!activatedOnce) {
    activatedOnce = true
    return
  }
  if (consumeWaybillRefresh()) void refreshList()
})

function openDetail(row: unknown) {
  currentWaybill.value = row as WaybillVO
  detailVisible.value = true
}

/** 取唯一勾选行，未勾选或勾选多行时返回 null */
function single(selected: unknown): WaybillVO | null {
  const rows = Array.isArray(selected) ? (selected as WaybillVO[]) : []
  return rows.length === 1 ? (rows[0] ?? null) : null
}

function openVoucher(selected: unknown, type: LoadUnloadType) {
  const row = single(selected)
  if (!row) {
    ElMessage.warning('请先勾选一条运单')
    return
  }
  voucherWaybillId.value = row.waybillId
  voucherType.value = type
  voucherVisible.value = true
}

function openSeal(selected: unknown) {
  const row = single(selected)
  if (!row) {
    ElMessage.warning('请先勾选一条运单')
    return
  }
  sealWaybillId.value = row.waybillId
  sealWaybillNumber.value = row.waybillNumber
  sealNumber.value = row.leadSealNumber ?? ''
  sealContainerNumber.value = row.containerNumber ?? ''
  sealVisible.value = true
}

/** 是否允许编辑/作废等修改类操作 */
function canEdit(row: WaybillVO | null) {
  return row != null && row.waybillStatus !== WAYBILL_STATUS.CANCELLED
}

/** 是否允许完成运输 */
function canFinish(row: WaybillVO | null) {
  return row != null && row.waybillStatus === WAYBILL_STATUS.TRANSPORTING
}

/** 是否允许提交应付结算 / 油卡充值（与参考页面一致：作废单之外都可进入） */
function canSettle(row: WaybillVO | null) {
  return row != null && row.waybillStatus !== WAYBILL_STATUS.CANCELLED
}

/** 取唯一勾选行，未勾选时提示 */
function selectedRow(selected: unknown): WaybillVO | null {
  const row = single(selected)
  if (!row) ElMessage.warning('请先勾选一条运单')
  return row
}

function openEdit(selected: unknown) {
  const row = selectedRow(selected)
  if (!row) return
  editWaybill.value = { ...row }
  editVisible.value = true
}

function openContract(selected: unknown) {
  const row = selectedRow(selected)
  if (!row) return
  contractWaybillId.value = row.waybillId
  contractWaybillNumber.value = row.waybillNumber
  contractVisible.value = true
}

function openCost(selected: unknown) {
  const row = selectedRow(selected)
  if (!row) return
  costWaybillId.value = row.waybillId
  costWaybill.value = { ...row }
  costVisible.value = true
}

function openSettlement(selected: unknown, kind: 'cash' | 'oil') {
  const row = selectedRow(selected)
  if (!row) return
  settleKind.value = kind
  settleWaybillId.value = row.waybillId
  settleWaybill.value = { ...row }
  settleVisible.value = true
}

function openRoute(selected: unknown) {
  const row = selectedRow(selected)
  if (!row) return
  routeWaybillId.value = row.waybillId
  routeWaybillName.value = row.routeName ?? ''
  routeVisible.value = true
}

function openReceipt(selected: unknown) {
  const row = selectedRow(selected)
  if (!row) return
  receiptWaybillId.value = row.waybillId
  receiptVisible.value = true
}

async function confirmCancel(selected: unknown) {
  const row = selectedRow(selected)
  if (!row) return
  try {
    await ElMessageBox.confirm(`您确定要作废运单【${row.waybillNumber}】吗？`, '作废', {
      type: 'warning',
      confirmButtonText: '作 废',
      cancelButtonText: '取消'
    })
  } catch {
    return
  }
  try {
    await cancelWaybill(row.waybillId)
    ElMessage.success('运单已作废')
    await refreshList()
  } catch (error) {
    ElMessage.error(error instanceof Error ? error.message : '作废运单失败')
  }
}

async function confirmFinish(selected: unknown) {
  const row = selectedRow(selected)
  if (!row) return
  try {
    await ElMessageBox.confirm(`确定将运单【${row.waybillNumber}】标记为运输完成吗？`, '运输完成', {
      type: 'warning',
      confirmButtonText: '确定',
      cancelButtonText: '取消'
    })
  } catch {
    return
  }
  try {
    await finishWaybillTransport(row.waybillId)
    ElMessage.success('运单已完成运输')
    await refreshList()
  } catch (error) {
    ElMessage.error(error instanceof Error ? error.message : '完成运输失败')
  }
}

/** 当前页金额合计，行字段支持多个兼容名 */
function sumOf(rows: unknown, ...props: string[]) {
  const list = Array.isArray(rows) ? (rows as Record<string, unknown>[]) : []
  return list.reduce((total, row) => {
    const value = props.map((prop) => Number(row[prop])).find((amount) => Number.isFinite(amount))
    return total + (value ?? 0)
  }, 0)
}

function displayPayStatus(row: unknown) {
  const waybill = row as WaybillVO
  if (waybill.payStatus != null) return waybill.payStatus
  return waybill.submitPayFlag ? 10 : 0
}
</script>

<style scoped>
.waybill-page {
  width: 100%;
  max-width: 100%;
  min-width: 0;
  overflow-x: hidden;
}

/* 操作按钮保持灰色底：禁用/可用只改文字颜色，不切换到白底或蓝底 */
.waybill-page :deep(.list-page .toolbar .actions) {
  gap: 6px;
}

.waybill-page :deep(.list-page .toolbar .actions .el-button + .el-button) {
  margin-left: 0;
}

.waybill-page :deep(.list-page .toolbar .actions .el-button:not(.is-text):not(.is-link)) {
  --el-button-bg-color: var(--el-fill-color-light);
  --el-button-border-color: var(--el-border-color);
  --el-button-text-color: var(--el-text-color-primary);
  --el-button-hover-bg-color: var(--el-fill-color-light);
  --el-button-hover-border-color: var(--el-border-color);
  --el-button-hover-text-color: var(--el-text-color-primary);
  --el-button-active-bg-color: var(--el-fill-color-light);
  --el-button-active-border-color: var(--el-border-color);
  --el-button-active-text-color: var(--el-text-color-primary);
  --el-button-disabled-bg-color: var(--el-fill-color-light);
  --el-button-disabled-border-color: var(--el-border-color-lighter);
}

/* 表格更紧凑 */
.waybill-page :deep(.el-table .cell) {
  padding: 0 8px;
}

.waybill-page :deep(.el-table td.el-table__cell),
.waybill-page :deep(.el-table th.el-table__cell) {
  padding: 6px 0;
}

.waybill-page :deep(.el-table__row) {
  cursor: pointer;
}

.number-cell {
  display: flex;
  align-items: center;
  gap: 7px;
}

.number-cell strong {
  color: var(--el-text-color-primary);
  font-variant-numeric: tabular-nums;
}

.driver-cell {
  display: grid;
  gap: 2px;
}

.driver-cell small {
  color: var(--el-text-color-secondary);
}

.money {
  font-variant-numeric: tabular-nums;
}

.waybill-metrics {
  display: flex;
  align-items: center;
  gap: 18px;
  flex-wrap: wrap;
  padding: 10px 12px;
  font-size: 13px;
  color: var(--el-text-color-regular);
  background: var(--el-bg-color);
  border-bottom: 1px solid var(--el-border-color-lighter);
}

.metrics-title {
  color: var(--el-text-color-secondary);
}

.waybill-metrics b {
  font-weight: 600;
  font-variant-numeric: tabular-nums;
}

.waybill-metrics .receive {
  color: #c45656;
}

.waybill-metrics .payable {
  color: #b88230;
}

.waybill-metrics .profit {
  color: #337e66;
}
</style>
