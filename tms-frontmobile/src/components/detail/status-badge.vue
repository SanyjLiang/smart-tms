<script lang="ts" setup>
import { computed } from 'vue'

/**
 * 状态徽章（对齐原型两套配色）。
 *
 * - `plain`：列表页用，无边框浅底（原型 waybill.html）
 * - `bordered`：详情/在途费用用，带 1px 边框（原型 waybill-detail.html / waybill-transit.html）
 */
export type BadgeTone
  = | 'wait'
    | 'transit'
    | 'done'
    | 'apply'
    | 'paid'
    | 'cancel'
    | 'pass'
    | 'pending'
    | 'reject'

interface Props {
  label: string
  tone?: BadgeTone
  /** bordered=详情风格；plain=列表风格 */
  variant?: 'plain' | 'bordered'
  customClass?: string
}

const props = withDefaults(defineProps<Props>(), {
  tone: 'wait',
  variant: 'bordered',
  customClass: '',
})

const classes = computed(() => [
  'status-badge',
  `is-${props.tone}`,
  props.variant === 'plain' ? 'is-plain' : 'is-bordered',
  props.customClass,
])
</script>

<template>
  <text :class="classes">
    {{ label }}
  </text>
</template>

<style scoped>
.status-badge {
  display: inline-flex;
  align-items: center;
  flex-shrink: 0;
  line-height: 1.4;
  white-space: nowrap;
}

/* 详情/在途费用：12px、radius 4、1px 边框 */
.status-badge.is-bordered {
  padding: 2px 8px;
  font-size: 12px;
  border: 1px solid transparent;
  border-radius: 4px;
}

/* 列表：14px、radius 4、无边框 */
.status-badge.is-plain {
  padding: 3px 10px;
  font-size: 14px;
  border-radius: 4px;
}

/* ---- bordered 配色 ---- */
.status-badge.is-bordered.is-wait {
  color: #909399;
  border-color: #dcdfe6;
  background: #f4f4f5;
}

.status-badge.is-bordered.is-transit,
.status-badge.is-bordered.is-pending {
  color: #e6a23c;
  border-color: #f5d9a8;
  background: #fdf6ec;
}

.status-badge.is-bordered.is-done {
  color: #2d7aff;
  border-color: #bcd4ff;
  background: #f0f6ff;
}

.status-badge.is-bordered.is-apply {
  color: #7d7ff0;
  border-color: #cfd0fa;
  background: #eeeffe;
}

.status-badge.is-bordered.is-paid,
.status-badge.is-bordered.is-pass {
  color: #67c23a;
  border-color: #95d475;
  background: #f0f9eb;
}

.status-badge.is-bordered.is-cancel {
  color: #999;
  border-color: #dcdfe6;
  background: #f2f3f5;
}

.status-badge.is-bordered.is-reject {
  color: #f56c6c;
  border-color: #fbc4c4;
  background: #fef0f0;
}

/* ---- plain 配色（列表页） ---- */
.status-badge.is-plain.is-wait {
  color: #e6a23c;
  background: #fdf3e3;
}

.status-badge.is-plain.is-transit,
.status-badge.is-plain.is-pending {
  color: #2d7aff;
  background: #e8f1ff;
}

.status-badge.is-plain.is-done,
.status-badge.is-plain.is-paid,
.status-badge.is-plain.is-pass {
  color: #2faf6f;
  background: #e6f7ee;
}

.status-badge.is-plain.is-apply {
  color: #7d7ff0;
  background: #eeeffe;
}

.status-badge.is-plain.is-cancel {
  color: #999;
  background: #f2f3f5;
}

.status-badge.is-plain.is-reject {
  color: #f5222d;
  background: #fef0f0;
}
</style>
