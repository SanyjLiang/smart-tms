<script lang="ts" setup>
import type { OptionSheetItem } from './types'

/**
 * 底部选项抽屉（严格对齐原型 `css/drawer.css`）。
 *
 * 头部 52px 标题 17/700 + 右上关闭；选项 16px 居中、16px 内边距、下边框；
 * 最高 62vh，超长滚动。
 */
const props = withDefaults(defineProps<{
  visible: boolean
  title?: string
  options?: OptionSheetItem[]
  emptyText?: string
}>(), {
  title: '请选择',
  options: () => [],
  emptyText: '暂无可选项',
})

const emit = defineEmits<{
  (e: 'update:visible', value: boolean): void
  (e: 'select', value: string): void
}>()

function close() {
  emit('update:visible', false)
}

function pick(item: OptionSheetItem) {
  emit('select', item.value)
  close()
}
</script>

<template>
  <wd-popup
    :model-value="props.visible"
    position="bottom"
    :z-index="30"
    custom-style="max-height: 62vh; border-radius: 12px 12px 0 0;"
    @update:model-value="emit('update:visible', $event)"
  >
    <view class="sheet">
      <view class="sheet__head">
        <text class="sheet__title">
          {{ title }}
        </text>
        <text class="sheet__close" @click="close">
          ×
        </text>
      </view>
      <scroll-view class="sheet__body" scroll-y>
        <view
          v-for="item in options"
          :key="item.value"
          class="sheet__option"
          @click="pick(item)"
        >
          <text class="sheet__label">
            {{ item.label }}
          </text>
          <text v-if="item.description" class="sheet__desc">
            {{ item.description }}
          </text>
        </view>
        <view v-if="!options.length" class="sheet__empty">
          {{ emptyText }}
        </view>
      </scroll-view>
    </view>
  </wd-popup>
</template>

<style scoped>
.sheet {
  display: flex;
  flex-direction: column;
  max-height: 62vh;
  background: #fff;
  border-radius: 12px 12px 0 0;
}

.sheet__head {
  position: relative;
  display: flex;
  flex-shrink: 0;
  align-items: center;
  justify-content: center;
  height: 52px;
  border-bottom: 1px solid #f0f0f0;
}

.sheet__title {
  font-size: 17px;
  font-weight: 700;
  color: #222;
}

.sheet__close {
  position: absolute;
  top: 50%;
  right: 14px;
  display: flex;
  align-items: center;
  justify-content: center;
  width: 28px;
  height: 28px;
  font-size: 22px;
  line-height: 1;
  color: #999;
  transform: translateY(-50%);
}

.sheet__body {
  flex: 1;
  height: 0;
  padding: 4px 0 8px;
}

.sheet__option {
  padding: 16px;
  text-align: center;
  border-bottom: 1px solid #f0f0f0;
}

.sheet__option:last-child { border-bottom: none; }

.sheet__option:active { background: #f5f6f8; }

.sheet__label {
  display: block;
  font-size: 16px;
  color: #222;
}

.sheet__desc {
  display: block;
  margin-top: 2px;
  font-size: 12px;
  color: #999;
}

.sheet__empty {
  padding: 32px 0;
  font-size: 14px;
  color: #bbb;
  text-align: center;
}
</style>
