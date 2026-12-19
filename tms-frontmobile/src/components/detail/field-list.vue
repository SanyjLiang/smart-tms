<script lang="ts" setup>
import type { DetailField } from './types'
import { computed } from 'vue'

/**
 * 详情字段列表（对齐原型 waybill-detail.html `.f-row`）。
 *
 * 两种排布：
 * - `columns=1`（默认，运单详情）：单列 label-value 行，最小高 56px、底边 1px #f0f0f0、
 *   label 15px #333、值右对齐、空值 #bbb；
 * - `columns=2`（审批详情 / 在途费用详情）：两列网格，`span: 2` 占满一行。
 *
 * 本组件只负责展示，不请求接口；字段映射（后端 DTO → DetailField）在页面侧完成。
 */
interface Props {
  fields: DetailField[]
  /** 1=单列行（运单详情），2=两列网格（审批详情） */
  columns?: 1 | 2
  labelWidth?: string
}

const props = withDefaults(defineProps<Props>(), {
  columns: 1,
  labelWidth: '86px',
})

const emit = defineEmits<{
  (e: 'copy', field: DetailField): void
}>()

const isGrid = computed(() => props.columns === 2)

function isEmpty(value?: string | number | null) {
  return value === undefined || value === null || value === ''
}

function display(field: DetailField) {
  if (isEmpty(field.value))
    return '--'
  const text = String(field.value)
  return field.prefix ? `${field.prefix}${text}` : text
}

function cellStyle(field: DetailField) {
  if (!isGrid.value)
    return {}
  return { gridColumn: field.span === 2 ? 'span 2' : 'span 1' }
}

function onCopy(field: DetailField) {
  if (isEmpty(field.value))
    return
  uni.setClipboardData({
    data: String(field.value),
    success: () => emit('copy', field),
  })
}
</script>

<template>
  <!-- 单列：原型 .f-row -->
  <view v-if="!isGrid" class="detail-rows">
    <view
      v-for="(field, index) in fields"
      :key="`${field.label}-${index}`"
      class="detail-rows__item"
    >
      <text class="detail-rows__label" :style="{ width: labelWidth }">
        {{ field.label }}
      </text>
      <view class="detail-rows__value-wrap">
        <text class="detail-rows__value" :class="{ 'is-empty': isEmpty(field.value) }">
          {{ display(field) }}
        </text>
        <wd-icon
          v-if="field.copyable && !isEmpty(field.value)"
          name="copy"
          size="14px"
          custom-class="detail-rows__copy"
          @click="onCopy(field)"
        />
      </view>
    </view>
  </view>

  <!-- 两列网格：审批详情 / 在途费用详情 -->
  <view v-else class="detail-grid">
    <view
      v-for="(field, index) in fields"
      :key="`${field.label}-${index}`"
      class="detail-grid__item"
      :style="cellStyle(field)"
    >
      <text class="detail-grid__label">
        {{ field.label }}
      </text>
      <view class="detail-grid__value-wrap">
        <text class="detail-grid__value" :class="{ 'is-empty': isEmpty(field.value) }">
          {{ display(field) }}
        </text>
        <wd-icon
          v-if="field.copyable && !isEmpty(field.value)"
          name="copy"
          size="14px"
          custom-class="detail-rows__copy"
          @click="onCopy(field)"
        />
      </view>
    </view>
  </view>
</template>

<style scoped>
.detail-rows {
  display: flex;
  flex-direction: column;
}

.detail-rows__item {
  display: flex;
  align-items: center;
  justify-content: space-between;
  gap: 12px;
  min-height: 56px;
  border-bottom: 1px solid #f0f0f0;
}

.detail-rows__item:last-child {
  border-bottom: none;
}

.detail-rows__label {
  flex-shrink: 0;
  font-size: 15px;
  color: #333;
}

.detail-rows__value-wrap {
  display: flex;
  flex: 1;
  align-items: center;
  justify-content: flex-end;
  gap: 8px;
  min-width: 0;
}

.detail-rows__value {
  font-size: 15px;
  color: #333;
  text-align: right;
  word-break: break-all;
}

.detail-rows__value.is-empty {
  color: #bbb;
}

.detail-rows__copy {
  flex-shrink: 0;
  color: #bbb;
}

/* ===== 两列网格 ===== */
.detail-grid {
  display: grid;
  grid-template-columns: repeat(2, minmax(0, 1fr));
  gap: 14px 12px;
  padding: 12px 0;
}

.detail-grid__item {
  display: flex;
  flex-direction: column;
  gap: 4px;
  min-width: 0;
}

.detail-grid__label {
  font-size: 13px;
  color: #999;
}

.detail-grid__value-wrap {
  display: flex;
  align-items: center;
  gap: 6px;
  min-width: 0;
}

.detail-grid__value {
  flex: 1;
  font-size: 15px;
  color: #333;
  word-break: break-all;
}

.detail-grid__value.is-empty {
  color: #bbb;
}

.dark .detail-rows__label,
.dark .detail-rows__value,
.dark .detail-grid__value {
  color: rgba(255, 255, 255, 0.88);
}

.dark .detail-rows__value.is-empty,
.dark .detail-grid__value.is-empty {
  color: rgba(255, 255, 255, 0.3);
}

.dark .detail-grid__label {
  color: rgba(255, 255, 255, 0.45);
}

.dark .detail-rows__item {
  border-bottom-color: rgba(255, 255, 255, 0.08);
}
</style>
