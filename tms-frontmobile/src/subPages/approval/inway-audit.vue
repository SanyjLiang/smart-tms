<script lang="ts" setup>
import type { CarCostTabulation, FlowAuditStatus, ModuleType, WaybillDetail } from '@/api/business/types'
import type { DetailField } from '@/components/detail/types'
import { onLoad } from '@dcloudio/uni-app'
import { computed, ref } from 'vue'
import { auditInwayCost, fetchInwayAuditDetail } from '@/api/business/approval'
import { auditStatusMeta, MODULE_TYPE_LABEL } from '@/api/business/dict'
import { fetchCostDetail } from '@/api/business/expense'
import { fetchWaybillDetail } from '@/api/business/waybill'
import { useGlobalToast } from '@/composables/useGlobalToast'
import { formatAmount, formatDateTime } from '@/utils/format'

/**
 * 在途费用审批详情（功能清单「审批列表 - 在途费用审批」）。
 *
 * 与流程类审批不同：审核对象是自有车费用记录（CarCostTabulation），
 * 不是流程实例，审核直接改记录的 auditStatus / auditRemark。
 */
definePage({
  name: 'approval-inway',
  type: 'page',
  style: {
    navigationBarTitleText: '费用详情',
    navigationBarBackgroundColor: '#2d7aff',
    navigationBarTextStyle: 'white',
  },
})

const { isStaff } = useRole()
const bill = ref<WaybillDetail>()
const billError = ref('')
const fromRecords = ref(false)
const router = useRouter()
const toast = useGlobalToast()

const tabulationId = ref('')
const record = ref<CarCostTabulation>()
const loading = ref(false)
const submitting = ref(false)
const error = ref('')
const moduleId = ref('')
const moduleType = ref<number>()

const statusMeta = computed(() => auditStatusMeta(record.value?.auditStatus))

const fields = computed<DetailField[]>(() => {
  const data = record.value
  if (!data)
    return []
  return [
    { label: '运单号', value: data.waybillNumber || '-', span: 2 },
    { label: '费用类型', value: MODULE_TYPE_LABEL[data.moduleType] },
    { label: '费用项', value: data.categoryName || '-' },
    { label: '司机', value: data.driverName || '-' },
    { label: '车辆', value: data.vehicleNumber || '-' },
    { label: '金额', value: formatAmount(data.amount) },
    { label: '提交时间', value: formatDateTime(data.createTime) },
    { label: '备注', value: data.remark, span: 2 },
  ]
})

async function load() {
  loading.value = true
  error.value = ''
  try {
    bill.value = undefined
    billError.value = ''
    const data = fromRecords.value || !isStaff.value
      ? await fetchCostDetail({ tabulationId: tabulationId.value, moduleType: moduleType.value as ModuleType, moduleId: moduleId.value })
      : await fetchInwayAuditDetail(tabulationId.value, moduleType.value, moduleId.value)
    record.value = data
    if (data.waybillId) {
      try {
        bill.value = await fetchWaybillDetail(String(data.waybillId))
      }
      catch {
        billError.value = '运单信息加载失败，点击重试'
      }
    }
  }
  catch (err) {
    record.value = undefined
    error.value = err instanceof Error ? err.message : '加载失败'
  }
  finally {
    loading.value = false
  }
}

onLoad((options) => {
  fromRecords.value = options?.source === 'records'
  tabulationId.value = String(options?.tabulationId ?? '')
  moduleId.value = String(options?.moduleId ?? '')
  moduleType.value = Number(options?.moduleType) || undefined
  void load()
})

async function onAudit(payload: { auditStatus: FlowAuditStatus, auditRemark: string }) {
  if (!isStaff.value || submitting.value || record.value?.auditStatus !== 1)
    return
  submitting.value = true
  try {
    await auditInwayCost({ tabulationId: tabulationId.value, ...payload })
    toast.success({ msg: payload.auditStatus === 3 ? '已审核通过' : '已驳回', duration: 1400 })
    setTimeout(() => router.back(), 500)
  }
  catch (err) {
    toast.error({ msg: err instanceof Error ? err.message : '操作失败', duration: 1800 })
  }
  finally {
    submitting.value = false
  }
}
</script>

<template>
  <view class="inway-audit">
    <view v-if="loading" class="inway-audit__loading">
      <wd-loading />
    </view>

    <template v-else-if="record">
      <detail-section title="申请信息">
        <template #right>
          <wd-tag :type="statusMeta.type" size="small" variant="light">
            {{ statusMeta.label }}
          </wd-tag>
        </template>
        <detail-field-list :fields="fields" :columns="2" />
      </detail-section>

      <detail-section v-if="record.attachment?.length" title="附件">
        <detail-photo-group :files="record.attachment" layout="grid" />
      </detail-section>

      <detail-section title="运单信息">
        <view v-if="billError" @click="load">
          {{ billError }}
        </view>
        <detail-field-list
          :columns="1" :fields="[
            { label: '客户简称', value: bill?.shortName || bill?.shipperName || '--' },
            { label: '运单号', value: bill?.waybillNumber || record.waybillNumber || '--' },
            { label: '订单号', value: bill?.orderNo || '--' },
            { label: '车辆', value: bill?.vehicleNumber || record.vehicleNumber || '--' },
            { label: '装货时间', value: bill?.loadTime || '--' },
            { label: '卸货时间', value: bill?.unloadTime || '--' },
          ]"
        />
      </detail-section>
      <detail-section v-if="record.auditRemark" title="审核意见">
        {{ record.auditRemark }}
      </detail-section>
      <approval-actions
        v-if="isStaff && record.auditStatus === 1"
        :status="record.auditStatus"
        :can-audit="record.auditStatus === 1"
        :loading="submitting"
        @audit="onAudit"
      >
        <template #extra>
          <text class="inway-audit__summary">
            {{ MODULE_TYPE_LABEL[record.moduleType] }} · {{ formatAmount(record.amount) }}
          </text>
        </template>
      </approval-actions>
    </template>

    <view v-else class="inway-audit__empty">
      <wd-button plain @click="load">
        {{ error || '未找到该记录' }}，重试
      </wd-button>
    </view>
  </view>
</template>

<style scoped>
.inway-audit {
  min-height: 100vh;
  padding: 12px;
  background-color: #f5f6f8;
}

.inway-audit__loading {
  padding-top: 120px;
  text-align: center;
}

.inway-audit__summary {
  font-size: 12px;
  color: var(--wot-text-secondary);
}

.inway-audit__empty {
  padding-top: 120px;
  font-size: 13px;
  color: var(--wot-text-auxiliary);
  text-align: center;
}

.dark .inway-audit {
  background-color: var(--wot-dark-background, #121212);
}

.dark .inway-audit__summary {
  color: rgba(255, 255, 255, 0.45);
}
</style>
