<!-- src/components/StatusFilterTabs.vue -->
<script lang="ts" setup>
import type { StatusTabOption } from '@/types/mobile'

const props = withDefaults(defineProps<{
  modelValue: string
  options: StatusTabOption[]
  showCount?: boolean
  /**
   * 展示形态：
   * - pill：圆角胶囊（默认，团队列表页通用）
   * - underline：原型白底 44px 页签条 + 28×3 下划线（运单列表）
   */
  variant?: 'pill' | 'underline'
}>(), {
  showCount: true,
  variant: 'pill',
})

const emit = defineEmits<{
  (e: 'update:modelValue', value: string): void
  (e: 'change', value: string): void
}>()

// 批注：scroll-into-view 依赖 id，而 id 不能以数字开头，统一加前缀。
const scrollIntoView = ref('')

function tabId(value: string) {
  return `sf-tab-${value}`
}

function handleSelect(option: StatusTabOption) {
  if (option.disabled || option.value === props.modelValue)
    return
  // 批注：先更新 v-model 再抛 change，页面在 change 里直接读最新值即可。
  emit('update:modelValue', option.value)
  emit('change', option.value)
}

watch(
  () => props.modelValue,
  (value) => {
    if (value)
      scrollIntoView.value = tabId(value)
  },
  { immediate: true },
)
</script>

<script lang="ts">
export default {
  options: { addGlobalClass: true, virtualHost: true, styleIsolation: 'shared' },
}
</script>

<template>
  <scroll-view
    class="status-tabs"
    :class="`status-tabs--${variant}`"
    scroll-x
    :show-scrollbar="false"
    :scroll-into-view="scrollIntoView"
    scroll-with-animation
  >
    <view class="status-tabs__inner">
      <view
        v-for="option in options"
        :id="tabId(option.value)"
        :key="option.value"
        class="status-tabs__item"
        :class="{
          'status-tabs__item--active': option.value === modelValue,
          'status-tabs__item--disabled': option.disabled,
        }"
        @click="handleSelect(option)"
      >
        <text>{{ option.label }}</text>
        <text
          v-if="showCount && option.count !== undefined"
          class="status-tabs__count"
        >
          {{ option.count }}
        </text>
        <view v-if="variant === 'underline'" class="status-tabs__line" />
      </view>
    </view>
  </scroll-view>
</template>

<style scoped>
.status-tabs {
  width: 100%;
  white-space: nowrap;
}

.status-tabs__inner {
  display: inline-flex;
  gap: 8px;
  padding: 2px 12px 10px;
}

.status-tabs__item {
  display: inline-flex;
  flex-shrink: 0;
  gap: 4px;
  align-items: center;
  height: 32px;
  padding: 0 14px;
  font-size: 13px;
  color: var(--wot-text-secondary);
  background: var(--wot-border-light);
  border-radius: 999px;
  transition: all 0.18s ease;
}

.dark .status-tabs__item {
  color: rgba(255, 255, 255, 0.65);
  background: rgba(255, 255, 255, 0.08);
}

/* 批注：选中态用主色渐变 + 投影，和首页主色 (#0165FF 系) 保持同一色相 */
.status-tabs__item--active {
  font-weight: 600;
  color: #fff;
  background: linear-gradient(135deg, var(--wot-primary-6), rgb(59, 130, 246));
  box-shadow: 0 6px 14px rgba(37, 99, 235, 0.24);
}

.status-tabs__item--disabled {
  opacity: 0.45;
}

.status-tabs__count {
  font-size: 11px;
  line-height: 1;
  opacity: 0.9;
}

/* ===== underline 形态：原型白底 44px 页签条（driver/waybill/waybill.html） ===== */
.status-tabs--underline {
  height: 44px;
  background: #fff;
  border-bottom: 1px solid #f0f0f0;
}

.status-tabs--underline .status-tabs__inner {
  gap: 0;
  height: 44px;
  padding: 0;
}

.status-tabs--underline .status-tabs__item {
  position: relative;
  height: 44px;
  padding: 0 14px;
  font-size: 15px;
  color: #333;
  background: transparent;
  border-radius: 0;
}

.status-tabs--underline .status-tabs__item--active {
  font-weight: 600;
  color: #2d7aff;
  background: transparent;
  box-shadow: none;
}

.status-tabs__line {
  position: absolute;
  bottom: 0;
  left: 50%;
  visibility: hidden;
  width: 28px;
  height: 3px;
  background: #2d7aff;
  border-radius: 2px;
  transform: translateX(-50%);
}

.status-tabs__item--active .status-tabs__line { visibility: visible; }
</style>
