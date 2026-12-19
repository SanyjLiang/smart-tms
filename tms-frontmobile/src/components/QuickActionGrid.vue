<!-- src/components/QuickActionGrid.vue -->
<script lang="ts" setup>
import type { QuickActionItem } from '@/types/mobile'

const props = withDefaults(defineProps<{
  items: QuickActionItem[]
  columns?: number
  iconSize?: number
}>(), {
  columns: 4,
  iconSize: 30,
})

const emit = defineEmits<{ (e: 'select', item: QuickActionItem): void }>()

// 批注：Wot 栅格固定 24 列，4 列 = span 6、3 列 = span 8；取整避免 5 列时出现 4.8 这种非法值。
const span = computed(() => Math.max(1, Math.floor(24 / Math.max(1, props.columns))))

function handleSelect(item: QuickActionItem) {
  // 批注：禁用项不派发事件，页面不需要在每个入口里重复判断。
  if (item.disabled)
    return
  emit('select', item)
}
</script>

<script lang="ts">
export default {
  options: { addGlobalClass: true, virtualHost: true, styleIsolation: 'shared' },
}
</script>

<template>
  <wd-row class="quick-grid">
    <wd-col v-for="item in items" :key="item.key" :span="span">
      <view
        class="quick-grid__item"
        :class="{ 'quick-grid__item--disabled': item.disabled }"
        @click="handleSelect(item)"
      >
        <view class="quick-grid__icon">
          <!-- 批注：icon 为空时降级为「首字圆点」，避免数据没配图标时出现空白占位 -->
          <view
            v-if="item.icon"
            :class="item.icon"
            class="quick-grid__glyph"
            :style="{ fontSize: `${iconSize}px` }"
          />
          <text v-else class="quick-grid__glyph-text">
            {{ item.label.slice(0, 1) }}
          </text>
          <text
            v-if="item.badge !== undefined && item.badge !== ''"
            class="quick-grid__badge"
          >
            {{ item.badge }}
          </text>
        </view>
        <text class="quick-grid__label">
          {{ item.label }}
        </text>
      </view>
    </wd-col>
  </wd-row>
</template>

<style scoped>
/* 批注：尺寸与 home/index.vue 的宫格保持一致（44px 圆 + 12px 文字），保证首页换组件后视觉不跳变 */
.quick-grid { margin-top: 4px; }

.quick-grid__item {
  display: flex;
  flex-direction: column;
  align-items: center;
  gap: 8px;
  padding: 8px 0 10px;
}

.quick-grid__item--disabled { opacity: 0.4; }

.quick-grid__icon {
  position: relative;
  display: flex;
  align-items: center;
  justify-content: center;
  width: 44px;
  height: 44px;
  border-radius: 50%;
  color: var(--wot-primary-6);
  background: radial-gradient(circle at 30% 25%, var(--wot-primary-2), var(--wot-primary-1));
}

.dark .quick-grid__icon {
  color: rgb(147, 197, 253);
  background: radial-gradient(circle at 30% 25%, rgba(96, 165, 250, 0.22), rgba(96, 165, 250, 0.1));
}

.quick-grid__glyph-text {
  font-size: 16px;
  font-weight: 600;
}

.quick-grid__label {
  max-width: 100%;
  overflow: hidden;
  font-size: 12px;
  line-height: 16px;
  color: var(--wot-text-secondary);
  text-overflow: ellipsis;
  white-space: nowrap;
}

.dark .quick-grid__label { color: rgba(255, 255, 255, 0.6); }

.quick-grid__badge {
  position: absolute;
  top: -2px;
  right: -6px;
  min-width: 16px;
  height: 16px;
  padding: 0 4px;
  font-size: 10px;
  line-height: 16px;
  color: #fff;
  text-align: center;
  background: #f5222d;
  border-radius: 8px;
}
</style>
