<script lang="ts" setup>
/**
 * 费用表单行（严格对齐原型 report/transit-*.html 的 `.form-row`）。
 *
 * 标签 86px、整行至少 56px、下边框 #f0f0f0；必填星号绝对定位到标签左侧，
 * 不影响标签文字对齐；`top` 用于上传/备注这类顶部对齐的行。
 * 值区域默认渲染 `value` 文本，也可以用默认插槽放输入框 / 选择器。
 */
interface Props {
  label: string
  required?: boolean
  /** 顶部对齐 + 12px 上下内边距（凭证 / 备注行） */
  top?: boolean
  /** 值行右侧箭头（可点开抽屉） */
  arrow?: boolean
  /** 值未填写，用灰色占位色 */
  placeholder?: boolean
  /** 整行可点击 */
  clickable?: boolean
  /** 纯文本值；有默认插槽时忽略 */
  value?: string
  /** 值后面的灰色说明，如「未计入待审核的费用金额」 */
  tip?: string
}

withDefaults(defineProps<Props>(), {
  required: false,
  top: false,
  arrow: false,
  placeholder: false,
  clickable: false,
  value: '',
  tip: '',
})

const emit = defineEmits<{
  (e: 'click'): void
}>()
</script>

<template>
  <view
    class="form-row"
    :class="{
      'form-row--top': top,
      'form-row--clickable': clickable,
    }"
    @click="emit('click')"
  >
    <view class="form-row__label">
      <text v-if="required" class="form-row__req">
        *
      </text>{{ label }}
    </view>
    <view class="form-row__body">
      <slot>
        <text class="form-row__value" :class="{ 'form-row__value--ph': placeholder }">
          {{ value }}
        </text>
      </slot>
      <text v-if="tip" class="form-row__tip">
        {{ tip }}
      </text>
      <view v-if="arrow" class="form-row__arrow" />
    </view>
  </view>
</template>

<style scoped>
.form-row {
  display: flex;
  gap: 14px;
  align-items: center;
  min-height: 56px;
  border-bottom: 1px solid #f0f0f0;
}

.form-row:last-child { border-bottom: none; }

.form-row--top {
  align-items: flex-start;
  padding: 12px 0;
}

.form-row--clickable:active { background: #f7f9fc; }

.form-row__label {
  position: relative;
  flex-shrink: 0;
  width: 86px;
  font-size: 15px;
  color: #333;
}

.form-row__req {
  position: absolute;
  top: 0;
  left: -10px;
  color: #ef6b6b;
}

.form-row__body {
  display: flex;
  flex: 1;
  gap: 8px;
  align-items: center;
  min-width: 0;
}

.form-row__value {
  flex: 1;
  min-width: 0;
  font-size: 15px;
  color: #333;
}

.form-row__value--ph { color: #bbb; }

.form-row__tip {
  flex-shrink: 0;
  font-size: 13px;
  color: #999;
}

.form-row__arrow {
  flex-shrink: 0;
  width: 8px;
  height: 8px;
  border-top: 1.6px solid #ccc;
  border-right: 1.6px solid #ccc;
  transform: rotate(45deg);
}
</style>

<style>
/* 批注：页面插槽内容（输入框 / 静态文案）走全局工具类，避免每个费用页重复定义同一套样式 */
.expense-input {
  flex: 1;
  min-width: 0;
  min-height: 24px;
  font-size: 15px;
  color: #333;
  background: transparent;
}

.expense-static {
  flex: 1;
  min-width: 0;
  font-size: 15px;
  color: #333;
}
</style>
