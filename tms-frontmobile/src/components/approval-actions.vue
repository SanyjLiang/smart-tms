<script lang="ts" setup>
import type { FlowAuditStatus } from '@/api/business/types'
import { computed, ref, watch } from 'vue'
import { auditStatusMeta } from '@/api/business/dict'
import { FLOW_AUDIT_STATUS } from '@/api/business/types'
import { useGlobalToast } from '@/composables/useGlobalToast'

/**
 * 审批操作区（严格对齐原型 `approval-list.html` 的审核弹窗）。
 *
 * 原型定义：
 * - 卡片底部「审核」按钮 → 居中弹窗（宽 84%、最大 400、圆角 14）；
 * - 弹窗内**审核结果必填单选**（审核通过 / 审核驳回）+ 备注（0/140）；
 * - 底部「取消 / 确认」两个 52px 按钮，中间 1px 分割线；
 * - 只有「审核中」的单据才有「审核」按钮，审完即从列表移除。
 *
 * 三种用法：
 * - `mode="bar"`（默认）：底部固定条，左可放摘要，右「撤销 / 审核」；
 * - `mode="inline"`：区块内并排按钮（审批详情页、在途费用页）；
 * - `mode="dialog"`：只渲染弹窗，由页面用 `v-model:visible` 控制（审批列表的卡片按钮）。
 *
 * 接口现状（评审 P0-1）：后端没有审核提交接口，`submitFlowAudit` 会抛
 * `ApiPendingError`，页面 catch 后提示；本组件只负责收集与校验。
 */
interface Props {
  /** 当前审批状态：无可执行动作时用来展示状态标签 */
  status?: FlowAuditStatus
  /** 当前登录人是否可审核 */
  canAudit?: boolean
  /** 当前登录人是否可撤销 */
  canCancel?: boolean
  loading?: boolean
  /** bar=底部固定条，inline=区块内按钮，dialog=只渲染弹窗 */
  mode?: 'bar' | 'inline' | 'dialog'
  /** 弹窗显隐（mode=dialog 时用 `v-model:visible`） */
  visible?: boolean
  disabled?: boolean
  /** 备注字数上限（原型 0/140） */
  maxlength?: number
  /** bar/inline 模式下无可执行动作时的状态文案前缀 */
  readonlyLabel?: string
  customClass?: string
}

const props = withDefaults(defineProps<Props>(), {
  status: undefined,
  canAudit: false,
  canCancel: false,
  loading: false,
  mode: 'bar',
  visible: false,
  disabled: false,
  maxlength: 140,
  readonlyLabel: '审批状态',
  customClass: '',
})

const emit = defineEmits<{
  (e: 'audit', payload: { auditStatus: FlowAuditStatus, auditRemark: string }): void
  (e: 'cancel'): void
  (e: 'update:visible', visible: boolean): void
}>()

const toast = useGlobalToast()

/** 审核结果选项（原型：必填单选，只有通过 / 驳回） */
const AUDIT_OPTIONS: Array<{ value: FlowAuditStatus, label: string }> = [
  { value: FLOW_AUDIT_STATUS.PASS, label: '审核通过' },
  { value: FLOW_AUDIT_STATUS.REJECT, label: '审核驳回' },
]

const statusMeta = computed(() => (props.status == null ? undefined : auditStatusMeta(props.status)))
const canAct = computed(() => !props.disabled && (props.canAudit || props.canCancel))

/** 弹窗内部状态（mode=dialog 时仍由内部管理，只有显隐受控） */
const popupVisible = ref(false)
const auditStatus = ref<FlowAuditStatus | null>(null)
/** 审核结果是否已选：原型要求必填，未选时「确认」提示「请选择审核结果」 */
const remark = ref('')

watch(() => props.visible, (value) => {
  if (props.mode !== 'dialog')
    return
  popupVisible.value = value
  if (value)
    resetForm()
}, { immediate: true })

function setVisible(value: boolean) {
  popupVisible.value = value
  if (props.mode === 'dialog')
    emit('update:visible', value)
}

function resetForm() {
  auditStatus.value = null
  remark.value = ''
}

function openAudit() {
  resetForm()
  setVisible(true)
}

function closeAudit() {
  setVisible(false)
}

function confirm() {
  if (props.loading)
    return
  if (!auditStatus.value) {
    toast.error({ msg: '请选择审核结果', duration: 1600 })
    return
  }
  const payload = { auditStatus: auditStatus.value, auditRemark: remark.value.trim() }
  setVisible(false)
  emit('audit', payload)
}

function onRemarkInput(event: { detail: { value: string } }) {
  remark.value = String(event?.detail?.value ?? '').slice(0, props.maxlength)
}
</script>

<template>
  <view class="approval-actions" :class="customClass">
    <!-- 弹窗模式：只渲染弹窗 -->
    <template v-if="mode === 'dialog'">
      <!-- 由页面控制 visible -->
    </template>

    <!-- 无弹窗触发：展示当前状态，避免用户以为按钮丢失 -->
    <template v-else-if="!canAct">
      <view class="approval-actions__readonly">
        <text class="approval-actions__label">
          {{ readonlyLabel }}
        </text>
        <wd-tag v-if="statusMeta" :type="statusMeta.type" size="medium" variant="light">
          {{ statusMeta.label }}
        </wd-tag>
        <slot name="extra" />
      </view>
    </template>

    <template v-else>
      <form-action-bar
        v-if="mode === 'bar'"
        submit-text="审核"
        :loading="loading"
        :submit-disabled="!canAudit"
        :show-secondary="canCancel"
        secondary-text="撤销"
        @submit="openAudit"
        @secondary="emit('cancel')"
      >
        <template #left>
          <slot name="extra" />
        </template>
      </form-action-bar>

      <view v-else class="approval-actions__inline">
        <wd-button
          v-if="canCancel"
          variant="plain"
          :round="false"
          :disabled="loading"
          custom-class="approval-actions__btn"
          @click="emit('cancel')"
        >
          撤销
        </wd-button>
        <wd-button
          v-if="canAudit"
          type="primary"
          :round="false"
          :loading="loading"
          custom-class="approval-actions__btn"
          @click="openAudit"
        >
          审核
        </wd-button>
      </view>
    </template>

    <!-- 审核弹窗（原型 .audit-mask / .audit-box：居中、宽 84%、圆角 14） -->
    <view v-if="popupVisible" class="audit-mask" @click.self="closeAudit">
      <view class="audit-box">
        <text class="audit-title">
          审核
        </text>

        <view class="audit-form">
          <view class="af-row">
            <view class="af-lab">
              <text class="af-req">
                *
              </text>审核结果
            </view>
            <view class="af-ctrl af-radios">
              <view
                v-for="option in AUDIT_OPTIONS"
                :key="option.value"
                class="af-radio"
                @click="auditStatus = option.value"
              >
                <view class="af-dot" :class="{ 'is-active': auditStatus === option.value }" />
                <text class="af-text" :class="{ 'is-active': auditStatus === option.value }">
                  {{ option.label }}
                </text>
              </view>
            </view>
          </view>

          <view class="af-row">
            <view class="af-lab">
              备注
            </view>
            <view class="af-ctrl af-ta">
              <textarea
                class="af-textarea"
                :value="remark"
                :maxlength="maxlength"
                placeholder="请输入备注"
                placeholder-style="color: #bbbbbb"
                @input="onRemarkInput"
              />
              <text class="af-count">
                {{ remark.length }}/{{ maxlength }}
              </text>
            </view>
          </view>
        </view>

        <view class="audit-btns">
          <view class="audit-btn" @click="closeAudit">
            取消
          </view>
          <view class="audit-btn is-primary" :class="{ 'is-disabled': loading }" @click="confirm">
            {{ loading ? '提交中…' : '确认' }}
          </view>
        </view>
      </view>
    </view>
  </view>
</template>

<style scoped>
.approval-actions__readonly {
  display: flex;
  align-items: center;
  gap: 8px;
  padding: 10px 12px;
}

.approval-actions__label {
  font-size: 13px;
  color: var(--wot-text-auxiliary);
}

.approval-actions__inline {
  display: flex;
  gap: 8px;
  padding: 8px 12px;
}

.approval-actions__btn {
  flex: 1;
}

/* ===== 审核弹窗（原型 .audit-mask / .audit-box） ===== */
.audit-mask {
  position: fixed;
  inset: 0;
  z-index: 998;
  display: flex;
  align-items: center;
  justify-content: center;
  background: rgba(0, 0, 0, 0.5);
}

.audit-box {
  width: 84%;
  max-width: 400px;
  padding: 24px 20px 0;
  overflow: hidden;
  background: #fff;
  border-radius: 14px;
  box-shadow: 0 10px 36px rgba(0, 0, 0, 0.22);
}

.audit-title {
  display: block;
  font-size: 18px;
  font-weight: 700;
  color: #222;
  text-align: center;
  letter-spacing: 1px;
}

.audit-form {
  padding: 0 4px;
  margin-top: 10px;
}

.af-row {
  display: flex;
  align-items: flex-start;
  padding: 15px 0;
}

.af-row + .af-row {
  border-top: 1px solid #f0f0f0;
}

.af-lab {
  flex-shrink: 0;
  width: 76px;
  padding-top: 1px;
  font-size: 15px;
  line-height: 20px;
  color: #333;
}

.af-req {
  margin-right: 2px;
  font-style: normal;
  color: #f56c6c;
}

.af-ctrl {
  flex: 1;
  min-width: 0;
}

.af-radios {
  display: flex;
  align-items: center;
  gap: 18px;
}

.af-radio {
  display: flex;
  align-items: center;
  gap: 7px;
  white-space: nowrap;
}

.af-dot {
  position: relative;
  flex-shrink: 0;
  width: 18px;
  height: 18px;
  background: #fff;
  border: 1.5px solid #c9cdd6;
  border-radius: 50%;
}

.af-dot.is-active {
  border-color: #2d7aff;
}

.af-dot.is-active::after {
  position: absolute;
  top: 50%;
  left: 50%;
  width: 10px;
  height: 10px;
  content: '';
  background: #2d7aff;
  border-radius: 50%;
  transform: translate(-50%, -50%);
}

.af-text {
  font-size: 15px;
  color: #333;
}

.af-text.is-active {
  color: #2d7aff;
}

.af-ta {
  position: relative;
}

.af-textarea {
  display: block;
  width: 100%;
  height: 96px;
  padding: 10px 10px 28px;
  font-family: inherit;
  font-size: 15px;
  color: #333;
  resize: none;
  background: #fff;
  border: 1px solid #e5e6eb;
  border-radius: 8px;
  outline: none;
}

.af-count {
  position: absolute;
  right: 10px;
  bottom: 8px;
  font-size: 13px;
  color: #999;
}

.audit-btns {
  display: flex;
  margin: 18px -20px 0;
  border-top: 1px solid #e5e5e5;
}

.audit-btn {
  flex: 1;
  height: 52px;
  font-size: 16px;
  line-height: 52px;
  color: #333;
  text-align: center;
}

.audit-btn + .audit-btn {
  font-weight: 600;
  color: #2d7aff;
  border-left: 1px solid #e5e5e5;
}

.audit-btn:active {
  background: rgba(15, 23, 42, 0.04);
}

.audit-btn.is-disabled {
  color: #9aa3b2;
}

.dark .approval-actions__label {
  color: rgba(255, 255, 255, 0.45);
}

.dark .audit-box {
  background: var(--wot-dark-background2, #1a1a1a);
}

.dark .audit-title,
.dark .af-lab,
.dark .af-text {
  color: rgba(255, 255, 255, 0.9);
}

.dark .af-text {
  color: rgba(255, 255, 255, 0.86);
}

.dark .af-row + .af-row {
  border-top-color: rgba(255, 255, 255, 0.08);
}

.dark .af-textarea {
  color: rgba(255, 255, 255, 0.9);
  background: transparent;
  border-color: rgba(255, 255, 255, 0.16);
}

.dark .audit-btns {
  border-top-color: rgba(255, 255, 255, 0.12);
}

.dark .audit-btn {
  color: rgba(255, 255, 255, 0.8);
}
</style>
