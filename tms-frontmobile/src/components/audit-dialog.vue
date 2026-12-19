<script lang="ts" setup>
import { computed, ref, watch } from 'vue'
import { FLOW_AUDIT_STATUS } from '@/api/business/types'
import { useGlobalToast } from '@/composables/useGlobalToast'

/**
 * 审核弹窗（对齐原型通用审核弹窗，审批列表 / 费用列表 / 费用详情三处完全一致）。
 *
 * 遮罩 rgba(0,0,0,.5)；白盒 84%/max 400、圆角 14、padding 24px 20px 0；
 * 标题「审核」18/700；审核结果必填单选（审核通过 / 审核驳回）；备注选填、maxlength 140、右下计数；
 * 底部双按钮 52px 高，「取消」#333、「确认」#2d7aff 600。
 */
interface Props {
  visible: boolean
  /** 提交中 */
  loading?: boolean
}

const props = withDefaults(defineProps<Props>(), {
  loading: false,
})

const emit = defineEmits<{
  (e: 'update:visible', value: boolean): void
  (e: 'confirm', payload: { auditStatus: 3 | 4, auditRemark: string }): void
}>()

const toast = useGlobalToast()
const auditStatus = ref<3 | 4 | undefined>()
const remark = ref('')

const canSubmit = computed(() => auditStatus.value != null && !props.loading)

watch(() => props.visible, (value) => {
  if (value) {
    auditStatus.value = undefined
    remark.value = ''
  }
})

function close() {
  if (props.loading)
    return
  emit('update:visible', false)
}

function confirm() {
  if (props.loading)
    return
  if (auditStatus.value == null) {
    toast.error({ msg: '请选择审核结果', duration: 2000 })
    return
  }
  emit('confirm', {
    auditStatus: auditStatus.value,
    auditRemark: remark.value.trim(),
  })
}
</script>

<template>
  <view v-if="visible" class="audit-dialog">
    <view class="audit-dialog__mask" @click="close" />
    <view class="audit-dialog__box">
      <text class="audit-dialog__title">
        审核
      </text>

      <view class="audit-dialog__row">
        <text class="audit-dialog__label">
          审核结果
          <text class="audit-dialog__required">
            *
          </text>
        </text>
        <view class="audit-dialog__radios">
          <view class="audit-dialog__radio" @click="auditStatus = FLOW_AUDIT_STATUS.PASS">
            <view class="audit-dialog__dot" :class="{ 'is-checked': auditStatus === FLOW_AUDIT_STATUS.PASS }" />
            <text class="audit-dialog__radio-text">
              审核通过
            </text>
          </view>
          <view class="audit-dialog__radio" @click="auditStatus = FLOW_AUDIT_STATUS.REJECT">
            <view class="audit-dialog__dot" :class="{ 'is-checked': auditStatus === FLOW_AUDIT_STATUS.REJECT }" />
            <text class="audit-dialog__radio-text">
              审核驳回
            </text>
          </view>
        </view>
      </view>

      <view class="audit-dialog__row is-column">
        <text class="audit-dialog__label">
          备注
        </text>
        <view class="audit-dialog__textarea-wrap">
          <textarea
            v-model="remark"
            class="audit-dialog__textarea"
            placeholder="请输入备注"
            :maxlength="140"
          />
          <text class="audit-dialog__count">
            {{ remark.length }}/140
          </text>
        </view>
      </view>

      <view class="audit-dialog__foot">
        <view class="audit-dialog__btn" @click="close">
          取消
        </view>
        <view class="audit-dialog__btn is-primary" :class="{ 'is-disabled': !canSubmit }" @click="confirm">
          {{ loading ? '提交中...' : '确认' }}
        </view>
      </view>
    </view>
  </view>
</template>

<style scoped>
.audit-dialog {
  position: fixed;
  inset: 0;
  z-index: 999;
}

.audit-dialog__mask {
  position: absolute;
  inset: 0;
  background: rgba(0, 0, 0, 0.5);
}

.audit-dialog__box {
  position: absolute;
  top: 50%;
  left: 50%;
  width: 84%;
  max-width: 400px;
  padding: 24px 20px 0;
  background: #fff;
  border-radius: 14px;
  box-shadow: 0 10px 36px rgba(0, 0, 0, 0.22);
  transform: translate(-50%, -50%);
}

.audit-dialog__title {
  display: block;
  margin-bottom: 8px;
  font-size: 18px;
  font-weight: 700;
  letter-spacing: 1px;
  color: #222;
  text-align: center;
}

.audit-dialog__row {
  display: flex;
  align-items: center;
  gap: 12px;
  padding: 15px 0;
  border-bottom: 1px solid #f0f0f0;
}

.audit-dialog__row.is-column {
  flex-direction: column;
  align-items: stretch;
  gap: 10px;
  border-bottom: none;
}

.audit-dialog__label {
  flex-shrink: 0;
  font-size: 15px;
  color: #333;
}

.audit-dialog__required {
  margin-left: 2px;
  color: #f56c6c;
}

.audit-dialog__radios {
  display: flex;
  gap: 18px;
}

.audit-dialog__radio {
  display: flex;
  align-items: center;
  gap: 8px;
}

.audit-dialog__dot {
  position: relative;
  width: 18px;
  height: 18px;
  border: 1.5px solid #c9cdd6;
  border-radius: 50%;
}

.audit-dialog__dot.is-checked {
  border-color: #2d7aff;
}

.audit-dialog__dot.is-checked::after {
  content: '';
  position: absolute;
  top: 50%;
  left: 50%;
  width: 10px;
  height: 10px;
  background: #2d7aff;
  border-radius: 50%;
  transform: translate(-50%, -50%);
}

.audit-dialog__radio-text {
  font-size: 15px;
  color: #333;
}

.audit-dialog__textarea-wrap {
  position: relative;
}

.audit-dialog__textarea {
  width: 100%;
  height: 96px;
  padding: 10px 12px;
  font-size: 15px;
  line-height: 1.4;
  color: #222;
  background: #fff;
  border: 1px solid #e5e6eb;
  border-radius: 8px;
}

.audit-dialog__count {
  position: absolute;
  right: 10px;
  bottom: 8px;
  font-size: 13px;
  color: #999;
}

.audit-dialog__foot {
  display: flex;
  margin: 0 -20px;
  border-top: 1px solid #e5e5e5;
}

.audit-dialog__btn {
  flex: 1;
  height: 52px;
  font-size: 16px;
  line-height: 52px;
  color: #333;
  text-align: center;
}

.audit-dialog__btn + .audit-dialog__btn {
  border-left: 1px solid #e5e5e5;
}

.audit-dialog__btn.is-primary {
  font-weight: 600;
  color: #2d7aff;
}

.audit-dialog__btn.is-disabled {
  opacity: 0.5;
}
</style>
