<script lang="ts" setup>
import type { FlowAuditStatus, FlowInstanceDetail } from '@/api/business/types'
import { onLoad } from '@dcloudio/uni-app'
import { ref } from 'vue'
import { cancelFlow, fetchFlowInstance, submitFlowAudit } from '@/api/business/approval'
import { auditStatusMeta } from '@/api/business/dict'
import { useGlobalToast } from '@/composables/useGlobalToast'

/** 显示流程实例业务信息和审核记录。 */
definePage({
  name: 'approval-detail',
  type: 'page',
  style: {
    navigationBarTitleText: '审批详情',
  },
})

const router = useRouter()
const toast = useGlobalToast()

const instanceId = ref('')
const detail = ref<FlowInstanceDetail>()
const loading = ref(false)
const submitting = ref(false)

async function load() {
  if (!instanceId.value)
    return
  loading.value = true
  try {
    detail.value = await fetchFlowInstance(instanceId.value)
    uni.setNavigationBarTitle({ title: detail.value.flowTypeName || '审批详情' })
  }
  catch (err) {
    toast.error({ msg: err instanceof Error ? err.message : '加载失败', duration: 1800 })
  }
  finally {
    loading.value = false
  }
}

onLoad((options) => {
  instanceId.value = String(options?.instanceId ?? '')
  void load()
})

async function onAudit(payload: { auditStatus: FlowAuditStatus, auditRemark: string }) {
  submitting.value = true
  try {
    await submitFlowAudit({ instanceId: instanceId.value, ...payload })
    if (detail.value)
      detail.value.canAudit = false
    toast.success({ msg: payload.auditStatus === 3 ? '已审核通过' : '已驳回', duration: 1400 })
    await load()
  }
  catch (err) {
    toast.error({ msg: err instanceof Error ? err.message : '操作失败', duration: 1800 })
  }
  finally {
    submitting.value = false
  }
}

async function onCancel() {
  submitting.value = true
  try {
    await cancelFlow(instanceId.value)
    toast.success({ msg: '已撤销', duration: 1400 })
    await load()
  }
  catch (err) {
    toast.error({ msg: err instanceof Error ? err.message : '撤销失败', duration: 1800 })
  }
  finally {
    submitting.value = false
  }
}

function goBack() {
  router.back()
}
</script>

<template>
  <view class="approval-detail">
    <view v-if="loading && !detail" class="approval-detail__loading">
      <wd-loading />
    </view>

    <template v-else-if="detail">
      <detail-section :title="detail.flowTypeName" :show-more="false">
        <template #right>
          <wd-tag :type="auditStatusMeta(detail.auditStatus).type" size="small" variant="light">
            {{ auditStatusMeta(detail.auditStatus).label }}
          </wd-tag>
        </template>
        <detail-field-list :fields="detail.businessFields" :columns="2" />
      </detail-section>

      <detail-section v-if="detail.businessFiles.length" title="附件">
        <detail-photo-group :files="detail.businessFiles" layout="grid" />
      </detail-section>

      <detail-section v-if="detail.tasks.length" title="审批流程">
        <template #right>
          <text v-if="detail.currentTaskName" class="approval-detail__current">
            当前：{{ detail.currentTaskName }}（{{ detail.currentHandlerNames || '-' }}）
          </text>
        </template>
        <detail-timeline :tasks="detail.tasks" />
      </detail-section>

      <approval-actions
        :status="detail.auditStatus"
        :can-audit="detail.canAudit"
        :can-cancel="detail.canCancel"
        :loading="submitting"
        @audit="onAudit"
        @cancel="onCancel"
      >
        <template #extra>
          <text class="approval-detail__summary">
            {{ detail.businessCode }}
          </text>
        </template>
      </approval-actions>
    </template>

    <view v-else class="approval-detail__empty">
      <text class="approval-detail__empty-text">
        未找到该审批实例
      </text>
      <wd-button size="small" variant="plain" :round="false" @click="goBack">
        返回
      </wd-button>
    </view>
  </view>
</template>

<style scoped>
.approval-detail {
  min-height: 100vh;
  padding: 12px;
  background-color: #f5f6f8;
}

.approval-detail__loading {
  padding-top: 120px;
  text-align: center;
}

.approval-detail__current {
  font-size: 12px;
  color: var(--wot-text-auxiliary);
}

.approval-detail__summary {
  font-size: 12px;
  color: var(--wot-text-secondary);
}

.approval-detail__empty {
  display: flex;
  flex-direction: column;
  align-items: center;
  gap: 12px;
  padding-top: 120px;
}

.approval-detail__empty-text {
  font-size: 13px;
  color: var(--wot-text-auxiliary);
}

.dark .approval-detail {
  background-color: var(--wot-dark-background, #121212);
}

.dark .approval-detail__current,
.dark .approval-detail__summary {
  color: rgba(255, 255, 255, 0.45);
}
</style>
