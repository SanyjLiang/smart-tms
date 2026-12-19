<script lang="ts" setup>
/**
 * 表单底部操作条。
 *
 * 手册/原型里三处底部按钮统一走这个组件：
 * - 费用上报/申请「提交」（原型 `.submit-btn`：整宽 50px、圆角 8、#1e7bff，无吸底）
 * - 装卸货「确定上传」（原型 `.edit-btns`：取消 + 主按钮并排）
 * - 审批「审核 / 撤销」（`ApprovalActions` 复用 bar 模式）
 *
 * 两个形态：
 * - `variant="bar"`（默认）：吸底操作条，`wd-button` 样式，适合详情/审批；
 * - `variant="solid"`：整宽实心按钮（原型费用表单的「提交」），不吸底。
 *
 * 组件只负责 UI 与防重复提交，表单校验交给页面。
 */
interface Props {
  submitText?: string
  /** 次要按钮，如「存草稿」「继续上报」 */
  secondaryText?: string
  cancelText?: string
  loading?: boolean
  submitDisabled?: boolean
  secondaryDisabled?: boolean
  showSecondary?: boolean
  showCancel?: boolean
  /** 固定在底部（仅 bar 形态有效） */
  fixed?: boolean
  /** 底部安全区适配 */
  safeAreaInsetBottom?: boolean
  /** fixed 时是否自动插入占位，避免内容被遮挡 */
  placeholder?: boolean
  /** 上方提示行，例如「还有 2 项必填未完成」 */
  tip?: string
  /** 主按钮主题 */
  type?: 'primary' | 'success' | 'info' | 'warning' | 'danger'
  /** bar=吸底操作条（默认）；solid=整宽实心按钮（原型费用表单） */
  variant?: 'bar' | 'solid'
  customClass?: string
}

const props = withDefaults(defineProps<Props>(), {
  submitText: '提交',
  secondaryText: '',
  cancelText: '取消',
  loading: false,
  submitDisabled: false,
  secondaryDisabled: false,
  showSecondary: false,
  showCancel: false,
  fixed: true,
  safeAreaInsetBottom: true,
  placeholder: true,
  tip: '',
  type: 'primary',
  variant: 'bar',
  customClass: '',
})

const emit = defineEmits<{
  (e: 'submit'): void
  (e: 'secondary'): void
  (e: 'cancel'): void
}>()

/** solid 形态主按钮：禁用/加载中不重复触发 */
function onSolidSubmit() {
  if (props.submitDisabled || props.loading)
    return
  emit('submit')
}

function onSecondary() {
  if (props.secondaryDisabled || props.loading)
    return
  emit('secondary')
}
</script>

<template>
  <view
    class="form-action-bar"
    :class="[variant === 'solid' ? 'is-solid' : '', variant === 'bar' && fixed ? 'is-fixed' : '', customClass]"
  >
    <!-- ===== solid：原型费用表单的整宽实心「提交」 ===== -->
    <view v-if="variant === 'solid'" class="form-action-bar__solid">
      <view v-if="tip" class="form-action-bar__tip">
        {{ tip }}
      </view>
      <view class="form-action-bar__solid-row">
        <view v-if="showCancel" class="form-action-bar__solid-ghost" @click="emit('cancel')">
          {{ cancelText }}
        </view>
        <view
          v-if="showSecondary"
          class="form-action-bar__solid-ghost"
          :class="{ 'is-disabled': secondaryDisabled || loading }"
          @click="onSecondary"
        >
          {{ secondaryText }}
        </view>
        <view
          class="form-action-bar__solid-btn"
          :class="{ 'is-disabled': submitDisabled || loading }"
          @click="onSolidSubmit"
        >
          {{ loading ? '提交中…' : submitText }}
        </view>
      </view>
      <slot />
    </view>

    <!-- ===== bar：吸底操作条 ===== -->
    <template v-else>
      <!-- 占位必须放在 bar 外面：bar 在 fixed 模式下是 fixed 定位，占位放里面会一起被固定 -->
      <view v-if="fixed && placeholder" class="form-action-bar__placeholder" />
      <view class="form-action-bar__bar">
        <view v-if="tip" class="form-action-bar__tip">
          {{ tip }}
        </view>

        <view class="form-action-bar__inner">
          <view class="form-action-bar__left">
            <slot name="left" />
          </view>

          <view class="form-action-bar__buttons">
            <slot>
              <wd-button
                v-if="showCancel"
                :round="false"
                size="large"
                variant="plain"
                :disabled="loading"
                @click="emit('cancel')"
              >
                {{ cancelText }}
              </wd-button>
              <wd-button
                v-if="showSecondary"
                :round="false"
                size="large"
                variant="plain"
                :disabled="secondaryDisabled || loading"
                @click="emit('secondary')"
              >
                {{ secondaryText }}
              </wd-button>
              <wd-button
                :type="props.type"
                :round="false"
                size="large"
                :loading="loading"
                :disabled="submitDisabled || loading"
                custom-class="form-action-bar__submit"
                @click="emit('submit')"
              >
                {{ submitText }}
              </wd-button>
            </slot>
          </view>
        </view>

        <view v-if="safeAreaInsetBottom" class="form-action-bar__safe" />
      </view>
    </template>
  </view>
</template>

<style scoped>
.form-action-bar__placeholder {
  height: 68px;
}

.form-action-bar__bar {
  background-color: #fff;
  border-top: 1px solid var(--wot-border-light);
}

.form-action-bar.is-fixed .form-action-bar__bar {
  position: fixed;
  right: 0;
  bottom: 0;
  left: 0;
  z-index: 99;
}

.form-action-bar__tip {
  padding: 6px 12px 0;
  font-size: 12px;
  color: #f97316;
}

.form-action-bar__inner {
  display: flex;
  align-items: center;
  gap: 8px;
  padding: 8px 12px;
}

.form-action-bar__left {
  display: flex;
  flex: 1;
  align-items: center;
  gap: 6px;
  min-width: 0;
}

.form-action-bar__buttons {
  display: flex;
  align-items: center;
  gap: 8px;
  margin-left: auto;
}

.form-action-bar__submit {
  min-width: 104px;
}

.form-action-bar__safe {
  height: env(safe-area-inset-bottom);
}

.dark .form-action-bar__bar {
  background-color: var(--wot-dark-background2, #1a1a1a);
  border-top-color: rgba(255, 255, 255, 0.08);
}

/* ===== solid 形态（原型 .submit-btn：margin 22px 12px 0、高 50、圆角 8、#1e7bff） ===== */
.form-action-bar.is-solid {
  padding: 0 12px;
}

.form-action-bar__solid {
  padding-top: 22px;
}

.form-action-bar__solid-row {
  display: flex;
  gap: 12px;
}

.form-action-bar__solid-btn {
  display: flex;
  flex: 1;
  align-items: center;
  justify-content: center;
  height: 50px;
  font-size: 17px;
  font-weight: 600;
  color: #fff;
  background: #1e7bff;
  border-radius: 8px;
}

.form-action-bar__solid-btn:active {
  opacity: 0.9;
}

.form-action-bar__solid-btn.is-disabled {
  background: #bcc3cd;
}

.form-action-bar__solid-ghost {
  display: flex;
  flex: none;
  align-items: center;
  justify-content: center;
  width: 120px;
  height: 50px;
  font-size: 16px;
  color: #666;
  background: #fff;
  border: 1px solid #ddd;
  border-radius: 8px;
}

.form-action-bar__solid-ghost.is-disabled {
  color: #bbb;
}

.dark .form-action-bar__solid-ghost {
  color: rgba(255, 255, 255, 0.7);
  background: transparent;
  border-color: rgba(255, 255, 255, 0.16);
}
</style>
