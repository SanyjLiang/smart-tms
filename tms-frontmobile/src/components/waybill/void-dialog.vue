<!-- src/components/waybill/void-dialog.vue -->
<script lang="ts" setup>
/**
 * 运单作废弹窗（列表/详情共用）。
 *
 * 只负责展示、必填校验和把作废原因上抛；真正调接口和刷新由页面处理，
 * 这样列表和详情不需要各写一套弹窗逻辑。
 */
const props = withDefaults(defineProps<{
  modelValue: boolean
  /** 运单号，弹窗里给用户二次确认 */
  waybillNumber?: string
  /** 请求中：按钮禁用 */
  loading?: boolean
}>(), {
  waybillNumber: '',
  loading: false,
})

const emit = defineEmits<{
  (e: 'update:modelValue', value: boolean): void
  (e: 'confirm', reason: string): void
}>()

const visible = computed({
  get: () => props.modelValue,
  set: value => emit('update:modelValue', value),
})

const MAX_LENGTH = 140
const reason = ref('')
const error = ref('')

watch(visible, (open) => {
  if (!open)
    return
  reason.value = ''
  error.value = ''
})

function close() {
  if (props.loading)
    return
  visible.value = false
}

function confirm() {
  if (props.loading)
    return
  const text = reason.value.trim()
  if (!text) {
    error.value = '请填写作废原因'
    return
  }
  if (text.length > MAX_LENGTH) {
    error.value = `作废原因不能超过 ${MAX_LENGTH} 字`
    return
  }
  error.value = ''
  emit('confirm', text)
}
</script>

<template>
  <wd-popup v-model="visible" position="bottom" round safe-area-inset-bottom>
    <view class="void-dialog">
      <view class="void-dialog__head">
        <text class="void-dialog__cancel" @click="close">
          取消
        </text>
        <text class="void-dialog__title">
          作废运单
        </text>
        <text class="void-dialog__placeholder" />
      </view>

      <view class="void-dialog__body">
        <view class="void-dialog__tip">
          运单号：{{ waybillNumber || '--' }}
        </view>
        <textarea
          v-model="reason"
          class="void-dialog__textarea"
          :maxlength="MAX_LENGTH"
          placeholder="请填写作废原因（必填）"
          :disabled="loading"
        />
        <view class="void-dialog__meta">
          <text v-if="error" class="void-dialog__error">
            {{ error }}
          </text>
          <text class="void-dialog__count">
            {{ reason.length }}/{{ MAX_LENGTH }}
          </text>
        </view>
      </view>

      <view class="void-dialog__foot">
        <view
          class="void-dialog__btn"
          :class="{ 'is-disabled': loading || !reason.trim() }"
          @click="confirm"
        >
          {{ loading ? '作废中…' : '确认作废' }}
        </view>
      </view>
    </view>
  </wd-popup>
</template>

<style scoped>
.void-dialog {
  padding: 0 16px;
}

.void-dialog__head {
  display: flex;
  align-items: center;
  justify-content: space-between;
  height: 50px;
}

.void-dialog__cancel {
  min-width: 56px;
  font-size: 15px;
  color: #999;
}

.void-dialog__title {
  font-size: 16px;
  font-weight: 600;
  color: #222;
}

.void-dialog__placeholder {
  min-width: 56px;
}

.void-dialog__body {
  padding: 8px 0 4px;
}

.void-dialog__tip {
  margin-bottom: 10px;
  font-size: 14px;
  color: #666;
}

.void-dialog__textarea {
  width: 100%;
  box-sizing: border-box;
  height: 120px;
  padding: 12px 14px;
  font-size: 15px;
  line-height: 1.5;
  color: #222;
  background: #f7f7f7;
  border-radius: 10px;
}

.void-dialog__meta {
  display: flex;
  align-items: center;
  justify-content: space-between;
  min-height: 24px;
  font-size: 12px;
}

.void-dialog__error {
  color: #f5605f;
}

.void-dialog__count {
  margin-left: auto;
  color: #999;
}

.void-dialog__foot {
  padding: 8px 0 calc(16px + env(safe-area-inset-bottom));
}

.void-dialog__btn {
  height: 50px;
  font-size: 16px;
  line-height: 50px;
  color: #fff;
  text-align: center;
  background: linear-gradient(135deg, #ff8a80 0%, #f5605f 100%);
  border-radius: 25px;
  box-shadow: 0 6px 16px rgba(245, 96, 95, 0.28);
}

.void-dialog__btn.is-disabled {
  background: #bcc3cd;
  box-shadow: none;
}

.dark .void-dialog__title,
.dark .void-dialog__textarea {
  color: rgba(255, 255, 255, 0.9);
}

.dark .void-dialog__textarea {
  background: rgba(255, 255, 255, 0.08);
}
</style>
