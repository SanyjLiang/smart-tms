<script lang="ts" setup>
import type { FileVO } from '@/api/business/types'
import { computed } from 'vue'
import { toFileList } from '@/api/business/adapters'
import { fileUrl } from '@/api/business/upload'

/**
 * 图片组（只读预览）。
 *
 * 对齐参考项目移动端「装货凭证」一栏：默认 `list` 为竖排大图（一张一行，接近原图比例），
 * `grid` 为小方块九宫格，用于费用小票等次要附件。
 *
 * 入参兼容后端三种附件口径（`FileVO[]` / `string[]` / 逗号分隔 string），
 * 统一经 `adapters.toFileList` 归一后再渲染 —— 页面不必自己拆字符串。
 */
interface Props {
  files?: Array<FileVO | string> | string
  /** list=竖排大图（凭证默认），grid=小方块 */
  layout?: 'list' | 'grid'
  /** 最多展示几张，超出显示 +N */
  max?: number
  emptyText?: string
}

const props = withDefaults(defineProps<Props>(), {
  files: () => [],
  layout: 'list',
  max: 9,
  emptyText: '暂无图片',
})

const normalized = computed<FileVO[]>(() => toFileList(props.files))
const visible = computed(() => normalized.value.slice(0, props.max))
const rest = computed(() => Math.max(0, normalized.value.length - props.max))
const urls = computed(() => normalized.value.map(item => fileUrl(item)).filter(Boolean))

function preview(index: number) {
  uni.previewImage({ urls: urls.value, current: urls.value[index] })
}
</script>

<template>
  <view class="photo-group" :class="`is-${layout}`">
    <view
      v-for="(item, index) in visible"
      :key="`${item.fileKey}-${index}`"
      class="photo-group__item"
      @click="preview(index)"
    >
      <image :src="fileUrl(item)" mode="aspectFill" class="photo-group__img" />
      <view v-if="index === visible.length - 1 && rest > 0" class="photo-group__more">
        +{{ rest }}
      </view>
    </view>
    <text v-if="!normalized.length" class="photo-group__empty">
      {{ emptyText }}
    </text>
  </view>
</template>

<style scoped>
.photo-group {
  display: flex;
}

.photo-group.is-list {
  flex-direction: column;
  gap: 8px;
}

.photo-group.is-list .photo-group__item {
  position: relative;
  width: 34%;
  min-width: 96px;
  height: 128px;
  overflow: hidden;
  background-color: rgba(15, 23, 42, 0.04);
  border-radius: 8px;
}

.photo-group.is-grid {
  flex-wrap: wrap;
  gap: 8px;
}

.photo-group.is-grid .photo-group__item {
  position: relative;
  width: 76px;
  height: 76px;
  overflow: hidden;
  background-color: rgba(15, 23, 42, 0.04);
  border-radius: 8px;
}

.photo-group__img {
  width: 100%;
  height: 100%;
}

.photo-group__more {
  position: absolute;
  inset: 0;
  display: flex;
  align-items: center;
  justify-content: center;
  font-size: 14px;
  color: #fff;
  background-color: var(--wot-text-auxiliary);
}

.photo-group__empty {
  font-size: 12px;
  color: var(--wot-text-placeholder);
}

.dark .photo-group__item {
  background-color: rgba(255, 255, 255, 0.06);
}

.dark .photo-group__empty {
  color: rgba(255, 255, 255, 0.3);
}
</style>
