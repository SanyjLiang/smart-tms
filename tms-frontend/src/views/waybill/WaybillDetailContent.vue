<template>
  <DetailPanel
    :loading="entry?.loading"
    :error="entry?.error"
    :empty="!detail"
    :empty-text="validId ? '未找到这张运单' : '运单编号无效'"
    @retry="refresh"
  >
    <div v-if="detail" class="waybill-detail-content">
      <header class="waybill-summary">
        <div>
          <strong>{{ detail.waybillNumber }}</strong>
          <el-tag effect="plain" :style="{ color: status.color, borderColor: status.color }">
            {{ status.label }}
          </el-tag>
        </div>
        <div v-if="validId" class="summary-actions">
          <el-button @click="refresh">刷新详情</el-button>
          <el-button
            v-if="detail.waybillStatus !== WAYBILL_STATUS.CANCELLED"
            @click="contractOpen = true"
          >
            上传司机合同
          </el-button>
          <el-button
            v-if="detail.waybillStatus !== WAYBILL_STATUS.CANCELLED"
            @click="costOpen = true"
          >
            费 用
          </el-button>
          <el-button
            v-if="detail.waybillStatus !== WAYBILL_STATUS.CANCELLED"
            type="danger"
            plain
            @click="confirmCancel"
          >
            作 废
          </el-button>
          <el-button
            v-if="detail.waybillStatus === WAYBILL_STATUS.TRANSPORTING"
            @click="sealOpen = true"
          >
            修改铅封号
          </el-button>
        </div>
      </header>

      <DetailSection title="基础信息">
        <el-descriptions :column="2" border>
          <el-descriptions-item label="订单号">
            <router-link
              v-if="detail.orderNo"
              class="order-link"
              :to="{ name: 'OrderList', query: { orderNo: detail.orderNo } }"
              >{{ detail.orderNo }}</router-link
            >
            <span v-else>—</span>
          </el-descriptions-item>
          <el-descriptions-item
            v-for="field in basicFields"
            :key="field.label"
            :label="field.label"
          >
            {{ display(field.value) }}
          </el-descriptions-item>
        </el-descriptions>
      </DetailSection>

      <el-tabs v-model="activeSection">
        <el-tab-pane label="路线／货物" name="route">
          <DetailSection title="路线信息">
            <el-table :data="stops" empty-text="暂无路线信息">
              <el-table-column label="地点类型" min-width="85">
                <template #default="{ row }">{{ stopNames[row.type] ?? '—' }}</template>
              </el-table-column>
              <el-table-column label="地址" min-width="150">
                <template #default="{ row }">{{ stopAddress(row as WaybillPathVO) }}</template>
              </el-table-column>
              <el-table-column prop="contactName" label="联系人" min-width="85" />
              <el-table-column prop="contactPhone" label="联系电话" min-width="120" />
              <el-table-column label="预计时间" min-width="155">
                <template #default="{ row }">{{ stopTime(row.type, false) }}</template>
              </el-table-column>
              <el-table-column label="实际时间" min-width="155">
                <template #default="{ row }">{{ stopTime(row.type, true) }}</template>
              </el-table-column>
            </el-table>
          </DetailSection>
          <DetailSection title="货物信息">
            <el-table :data="detail.goodsList ?? []" empty-text="暂无货物信息">
              <el-table-column prop="goodsTypeName" label="货物类型" min-width="95" />
              <el-table-column prop="goodsName" label="货物名称" min-width="125" />
              <el-table-column prop="goodsQuantity" label="数量" align="right" width="82" />
              <el-table-column label="单位" width="75">
                <template #default="{ row }">{{ goodsUnit(row.goodsUnit) }}</template>
              </el-table-column>
              <el-table-column prop="remark" label="备注" min-width="95" />
            </el-table>
          </DetailSection>
        </el-tab-pane>

        <el-tab-pane label="应付费用信息" name="payable">
          <DetailSection title="应付费用明细">
            <el-table :data="payableCosts" empty-text="暂无应付费用明细">
              <el-table-column prop="name" label="费用名称" min-width="140" />
              <el-table-column label="应付金额" min-width="120" align="right">
                <template #default="{ row }">{{ money(row.amount) }}</template>
              </el-table-column>
              <el-table-column prop="remark" label="备注" min-width="180" />
            </el-table>
          </DetailSection>
        </el-tab-pane>

        <el-tab-pane label="应收费用信息" name="receivable">
          <DetailSection title="应收费用明细">
            <el-table :data="receivableCosts" empty-text="暂无应收费用明细">
              <el-table-column prop="name" label="费用名称" min-width="140" />
              <el-table-column label="金额" min-width="120" align="right">
                <template #default="{ row }">{{ money(row.amount) }}</template>
              </el-table-column>
              <el-table-column prop="remark" label="备注" min-width="180" />
            </el-table>
          </DetailSection>
        </el-tab-pane>

        <el-tab-pane label="在途费用" name="inTransit">
          <DetailSection title="在途费用">
            <div class="voucher-toolbar">
              <el-button
                v-if="detail.waybillStatus !== WAYBILL_STATUS.CANCELLED"
                @click="oilCardOpen = true"
                >油卡充值</el-button
              >
            </div>
            <el-table :data="payableCosts" empty-text="暂无在途费用">
              <el-table-column prop="name" label="费用名称" min-width="140" />
              <el-table-column label="金额" min-width="120" align="right">
                <template #default="{ row }">{{ money(row.amount) }}</template>
              </el-table-column>
              <el-table-column prop="remark" label="备注" min-width="180" />
            </el-table>
          </DetailSection>
        </el-tab-pane>

        <el-tab-pane label="结算信息" name="settlement">
          <DetailSection title="应收／应付汇总">
            <el-descriptions :column="2" border>
              <el-descriptions-item
                v-for="field in amounts"
                :key="field.label"
                :label="field.label"
              >
                {{ money(field.value) }}
              </el-descriptions-item>
            </el-descriptions>
          </DetailSection>
          <DetailSection title="结算信息">
            <el-descriptions :column="2" border>
              <el-descriptions-item label="结算方式">{{
                display(detail.settleTypeDesc)
              }}</el-descriptions-item>
              <el-descriptions-item label="付款状态">{{
                detail.payStatus == null ? '—' : payStatusMeta(detail.payStatus).label
              }}</el-descriptions-item>
              <el-descriptions-item label="应付结算">{{
                flag(detail.submitPayFlag, '已提交', '未提交')
              }}</el-descriptions-item>
              <el-descriptions-item label="应收结算">{{
                flag(detail.submitReceiveFlag, '已提交', '未提交')
              }}</el-descriptions-item>
              <el-descriptions-item label="确认收款">{{
                flag(detail.confirmReceiveFlag, '已确认', '未确认')
              }}</el-descriptions-item>
              <el-descriptions-item label="已付金额">{{
                money(detail.paidAmount)
              }}</el-descriptions-item>
            </el-descriptions>
          </DetailSection>
        </el-tab-pane>

        <el-tab-pane v-if="validId" label="异常信息" name="exceptions">
          <DetailSection title="异常信息">
            <el-table v-loading="extrasLoading" :data="exceptions" empty-text="暂无异常记录">
              <el-table-column prop="exceptionTypeName" label="异常类型" min-width="140" />
              <el-table-column prop="exceptionMessage" label="异常描述" min-width="220" />
              <el-table-column prop="createUserName" label="触发人" min-width="100" />
              <el-table-column prop="createTime" label="触发时间" min-width="170" />
            </el-table>
          </DetailSection>
        </el-tab-pane>

        <el-tab-pane v-if="validId" label="凭证／磅单" name="vouchers">
          <DetailSection title="装卸凭证">
            <div class="voucher-toolbar">
              <el-radio-group v-model="activeType">
                <el-radio-button
                  v-for="option in voucherTypes"
                  :key="option.type"
                  :value="option.type"
                >
                  {{ option.label }}
                </el-radio-button>
              </el-radio-group>
              <el-button
                v-if="detail.waybillStatus === WAYBILL_STATUS.TRANSPORTING"
                :disabled="entry?.vouchersLoading || !!entry?.voucherError"
                @click="openVoucher(null)"
                >{{ records.length ? '维护凭证' : '补录凭证' }}</el-button
              >
            </div>
            <DetailPanel
              :loading="entry?.vouchersLoading"
              :error="entry?.voucherError"
              :empty="!records.length"
              empty-text="暂无此类凭证"
              @retry="refresh"
            >
              <article
                v-for="(record, index) in records"
                :key="record.waybillVoucherId ?? record.voucherId ?? index"
                class="voucher-record"
              >
                <header class="voucher-toolbar">
                  <strong>{{ display(record.createTime ?? record.operateTime) }}</strong>
                  <el-button
                    v-if="
                      detail.waybillStatus === WAYBILL_STATUS.TRANSPORTING &&
                      (record.waybillVoucherId ?? record.voucherId) != null
                    "
                    link
                    type="primary"
                    @click="openVoucher(record)"
                    >编辑</el-button
                  >
                  <el-button
                    v-if="(record.waybillVoucherId ?? record.voucherId) != null"
                    link
                    type="danger"
                    @click="confirmRemoveVoucher(record)"
                    >删除</el-button
                  >
                </header>
                <el-descriptions :column="2" border>
                  <el-descriptions-item label="位置">{{
                    display(record.location)
                  }}</el-descriptions-item>
                  <el-descriptions-item label="经纬度">{{
                    record.longitude != null && record.latitude != null
                      ? `${record.longitude}, ${record.latitude}`
                      : '—'
                  }}</el-descriptions-item>
                  <el-descriptions-item label="磅重">{{
                    record.poundListQuantity == null ? '—' : `${record.poundListQuantity} 吨`
                  }}</el-descriptions-item>
                  <el-descriptions-item label="操作人">{{
                    display(record.createUserName)
                  }}</el-descriptions-item>
                  <el-descriptions-item
                    v-for="field in voucherAttachmentFields"
                    :key="field.key"
                    :label="field.label"
                    :span="2"
                  >
                    <WaybillAttachmentList :attachments="record[field.key]" />
                  </el-descriptions-item>
                </el-descriptions>
              </article>
            </DetailPanel>
          </DetailSection>
          <DetailSection title="运单磅单">
            <el-descriptions :column="2" border>
              <el-descriptions-item label="装货磅重">{{
                display(detail.loadPoundListQuantity ?? detail.loadingPoundListQuantity)
              }}</el-descriptions-item>
              <el-descriptions-item label="卸货磅重">{{
                display(detail.unloadPoundListQuantity ?? detail.unloadingPoundListQuantity)
              }}</el-descriptions-item>
              <el-descriptions-item label="装货磅单"
                ><WaybillAttachmentList :attachments="detail.loadPoundListAttachment"
              /></el-descriptions-item>
              <el-descriptions-item label="卸货磅单"
                ><WaybillAttachmentList :attachments="detail.unloadPoundListAttachment"
              /></el-descriptions-item>
            </el-descriptions>
          </DetailSection>
        </el-tab-pane>
      </el-tabs>

      <WaybillVoucherDialog
        v-model="voucherOpen"
        :waybill-id="validId"
        :type="activeType"
        :record="editingVoucher"
        @success="saveAndRefresh"
      />
      <WaybillSealDialog
        v-model="sealOpen"
        :waybill-id="validId"
        :waybill-number="detail.waybillNumber"
        :lead-seal-number="detail.leadSealNumber"
        :container-number="detail.containerNumber"
        @success="saveAndRefresh"
      />
      <WaybillContractDialog
        v-model="contractOpen"
        :waybill-id="validId"
        :waybill-number="detail.waybillNumber"
        @success="saveAndRefresh"
      />
      <WaybillCostDialog
        v-model="costOpen"
        :waybill-id="validId"
        :waybill="detail"
        @success="saveAndRefresh"
      />
      <WaybillSettlementDialog
        v-model="oilCardOpen"
        :waybill-id="validId"
        :waybill="detail"
        kind="oil"
        @success="saveAndRefresh"
      />
    </div>
  </DetailPanel>
</template>

<script setup lang="ts">
import { computed, ref, watch } from 'vue'
import { ElMessage, ElMessageBox } from 'element-plus'
import { MOCK_BUSINESS_ENABLED } from '@/mocks'
import { voucherAttachmentFields } from '@/apis/waybill/attachments'
import {
  cancelWaybill,
  getWaybillCostDetail,
  listWaybillExceptions,
  removeLoadingVoucher
} from '@/apis/waybill'
import {
  LOAD_UNLOAD_TYPE,
  WAYBILL_STATUS,
  type LoadUnloadType,
  type WaybillDetailVO,
  type WaybillExceptionVO,
  type WaybillFeeDetailVO,
  type WaybillPathVO,
  type WaybillVoucherVO
} from '@/apis/waybill/type'
import DetailPanel from '@/components/detail/DetailPanel.vue'
import DetailSection from '@/components/detail/DetailSection.vue'
import { useWaybillDetailStore } from '@/stores/waybill-detail'
import { auditStatusMeta, payStatusMeta, waybillStatusMeta } from './model'
import WaybillAttachmentList from './WaybillAttachmentList.vue'
import WaybillSealDialog from './WaybillSealDialog.vue'
import WaybillVoucherDialog from './WaybillVoucherDialog.vue'
import WaybillContractDialog from './WaybillContractDialog.vue'
import WaybillCostDialog from './WaybillCostDialog.vue'
import WaybillSettlementDialog from './WaybillSettlementDialog.vue'

const props = defineProps<{ waybillId?: number | string; localDetail?: WaybillDetailVO }>()
const emit = defineEmits<{ updated: [] }>()
const store = useWaybillDetailStore()
const validId = computed(() => {
  if (props.localDetail) return undefined
  const id = String(props.waybillId ?? '')
  return /^[1-9]\d*$/.test(id) ? id : undefined
})
const entry = computed(() => (validId.value ? store.entries[validId.value] : undefined))
const detail = computed(() => props.localDetail ?? entry.value?.detail)
const status = computed(() => waybillStatusMeta(detail.value?.waybillStatus))
const activeSection = ref('route')
const activeType = ref<LoadUnloadType>(LOAD_UNLOAD_TYPE.LOADING)
const voucherOpen = ref(false)
const sealOpen = ref(false)
const contractOpen = ref(false)
const costOpen = ref(false)
const oilCardOpen = ref(false)
const editingVoucher = ref<WaybillVoucherVO | null>(null)
const costDetail = ref<WaybillFeeDetailVO>()
const exceptions = ref<WaybillExceptionVO[]>([])
const extrasLoading = ref(false)
const voucherTypes = [
  { type: LOAD_UNLOAD_TYPE.LOADING, label: '装货' },
  { type: LOAD_UNLOAD_TYPE.UNLOADING, label: '卸货' },
  ...(MOCK_BUSINESS_ENABLED
    ? [
        { type: LOAD_UNLOAD_TYPE.PACKING, label: '装箱' },
        { type: LOAD_UNLOAD_TYPE.UNPACKING, label: '卸箱' }
      ]
    : [])
]
const records = computed(
  () => entry.value?.records.filter((record) => Number(record.type) === activeType.value) ?? []
)

watch(
  validId,
  () => {
    activeSection.value = 'route'
    activeType.value = LOAD_UNLOAD_TYPE.LOADING
    voucherOpen.value = false
    sealOpen.value = false
    contractOpen.value = false
    costOpen.value = false
    oilCardOpen.value = false
    editingVoucher.value = null
    costDetail.value = undefined
    exceptions.value = []
    void refresh()
  },
  { immediate: true }
)

async function refresh() {
  const id = validId.value
  if (!id) return
  void store.load(id)
  await loadExtras(id)
}

/** 加载费用详情与异常列表（失败时保留详情接口的数据） */
async function loadExtras(id: string) {
  if (MOCK_BUSINESS_ENABLED) return
  extrasLoading.value = true
  const [cost, list] = await Promise.allSettled([
    getWaybillCostDetail(id),
    listWaybillExceptions(id)
  ])
  if (id !== validId.value) return
  if (cost.status === 'fulfilled') costDetail.value = cost.value
  if (list.status === 'fulfilled') exceptions.value = list.value
  extrasLoading.value = false
}

async function saveAndRefresh() {
  await refresh()
  emit('updated')
}

async function confirmCancel() {
  const item = detail.value
  if (!validId.value || !item) return
  try {
    await ElMessageBox.confirm(`您确定要作废运单【${item.waybillNumber}】吗？`, '作废', {
      type: 'warning',
      confirmButtonText: '作 废',
      cancelButtonText: '取消'
    })
  } catch {
    return
  }
  try {
    await cancelWaybill(validId.value)
    ElMessage.success('运单已作废')
    await saveAndRefresh()
  } catch (error) {
    ElMessage.error(error instanceof Error ? error.message : '作废运单失败')
  }
}

async function confirmRemoveVoucher(record: WaybillVoucherVO) {
  const voucherId = record.waybillVoucherId ?? record.voucherId
  if (voucherId == null) return
  try {
    await ElMessageBox.confirm('确定删除这条凭证吗？', '删除凭证', {
      type: 'warning',
      confirmButtonText: '删除',
      cancelButtonText: '取消'
    })
  } catch {
    return
  }
  try {
    await removeLoadingVoucher(voucherId)
    ElMessage.success('凭证已删除')
    await saveAndRefresh()
  } catch (error) {
    ElMessage.error(error instanceof Error ? error.message : '删除凭证失败')
  }
}

function openVoucher(record: WaybillVoucherVO | null) {
  editingVoucher.value = record
  voucherOpen.value = true
}

const basicFields = computed(() => {
  const item = detail.value
  if (!item) return []
  return [
    { label: '货主', value: item.shipperName || item.shortName },
    { label: '司机', value: item.driverName },
    { label: '司机电话', value: item.driverTelephone },
    { label: '车辆', value: item.vehicleNumber },
    { label: '车队', value: item.fleetName },
    { label: '销售', value: item.salespersonName || item.orderManagerName },
    { label: '调度', value: item.dispatcherName || item.scheduleName },
    { label: '箱号', value: item.containerNumber },
    { label: '铅封号', value: item.leadSealNumber },
    { label: '运输路线', value: item.routeName },
    {
      label: '审批状态',
      value: item.auditStatus == null ? undefined : auditStatusMeta(item.auditStatus).label
    },
    { label: '业务时间', value: item.businessDate },
    { label: '创建时间', value: item.createTime },
    { label: '创建人', value: item.createUserName || item.creatorName },
    { label: '备注', value: item.remark }
  ]
})

const amounts = computed(() => [
  { label: '应收金额', value: detail.value?.receiveAmount },
  { label: '应付金额', value: detail.value?.payableAmount },
  { label: '应付现金', value: detail.value?.payableCashAmount },
  { label: '应付油卡', value: detail.value?.payableOilCardAmount },
  { label: '司机工资', value: detail.value?.salaryAmount },
  { label: '在途费用', value: detail.value?.carCostAmount ?? detail.value?.inTransitExpense },
  { label: '税金', value: detail.value?.taxAmount },
  { label: '利润', value: detail.value?.profitAmount }
])
interface CostRow {
  name?: string
  amount?: number
  remark?: string
}

const payableCosts = computed<CostRow[]>(() => {
  const rows = costDetail.value?.costList
  if (rows?.length) {
    return rows.map((row) => ({
      name: row.costItemName,
      amount: row.costAmount,
      remark: row.remark
    }))
  }
  return (detail.value?.costList ?? []).map((row) => ({
    name: row.costName,
    amount: row.costAmount,
    remark: row.remark
  }))
})

const receivableCosts = computed<CostRow[]>(() => {
  const rows = costDetail.value?.receiveCostList
  if (rows?.length) {
    return rows.map((row) => ({
      name: row.costItemName,
      amount: row.costAmount,
      remark: row.remark
    }))
  }
  return (detail.value?.receiveCostList ?? []).map((row) => ({
    name: row.costName,
    amount: row.costAmount,
    remark: row.remark
  }))
})

const stopNames: Record<number, string> = { 1: '提箱', 2: '装货', 3: '卸货', 4: '还箱' }
const stops = computed<WaybillPathVO[]>(() => {
  const item = detail.value
  if (!item) return []
  if (item.pathList?.length) return item.pathList
  return [
    { type: 1, address: item.containerLocation || item.containerLoadingAddress },
    { type: 2, address: item.placingLocation || item.loadingAddress || item.loadAddress },
    { type: 3, address: item.unloadingLocation || item.unloadingAddress || item.unloadAddress },
    { type: 4, address: item.returnContainerLocation || item.containerReturnAddress }
  ].filter((stop) => stop.address)
})

function stopAddress(stop: WaybillPathVO) {
  const region = [stop.provinceName, stop.cityName, stop.districtName].filter(Boolean).join('')
  if (!region || stop.address?.startsWith(region)) return display(stop.address)
  return display(region + (stop.address ?? ''))
}

function stopTime(type: number, actual: boolean) {
  if (type === 2) return display(actual ? detail.value?.deliverGoodsTime : detail.value?.loadTime)
  if (type === 3) return display(actual ? detail.value?.receiveGoodsTime : detail.value?.unloadTime)
  return '—'
}

function goodsUnit(unit?: string | number) {
  const names: Record<number, string> = { 10: '车', 20: '箱', 30: '件', 40: '吨' }
  return names[Number(unit)] ?? display(unit)
}

function display(value?: string | number | null) {
  return value == null || value === '' ? '—' : String(value)
}

function money(value?: number) {
  return value == null || !Number.isFinite(Number(value))
    ? '—'
    : Number(value).toLocaleString('zh-CN', { style: 'currency', currency: 'CNY' })
}

function flag(value: boolean | undefined, yes: string, no: string) {
  return value == null ? '—' : value ? yes : no
}
</script>

<style scoped>
.waybill-detail-content {
  display: grid;
  gap: 16px;
}
.waybill-summary,
.voucher-toolbar {
  display: flex;
  flex-wrap: wrap;
  align-items: center;
  justify-content: space-between;
  gap: 10px;
}
.waybill-summary {
  padding: 14px 16px;
  border-radius: 8px;
  background: var(--el-fill-color-light);
}
.waybill-summary strong {
  margin-right: 10px;
  font-size: 18px;
}
.summary-actions {
  display: flex;
  flex-wrap: wrap;
  gap: 8px;
}
.voucher-toolbar {
  margin-bottom: 12px;
}
.voucher-record + .voucher-record {
  margin-top: 16px;
}
.order-link {
  color: var(--el-color-primary);
}
</style>
