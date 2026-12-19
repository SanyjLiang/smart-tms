<!-- src/components/RecordCard.vue -->
<script lang="ts" setup>
import type { RecordAction, RecordField, RecordStatus } from '@/types/mobile'

const props = withDefaults(defineProps<{
  title: string
  status?: RecordStatus
  fields?: RecordField[]
  actions?: RecordAction[]
  clickable?: boolean
}>(), {
  status: undefined,
  fields: () => [],
  actions: () => [],
  clickable: false,
})

const emit = defineEmits<{
  (e: 'click'): void
  (e: 'action', key: string): void
}>()

// 批注：操作可见性由页面在 actions 里用 visible 控制，组件不再判断角色/权限。
const visibleActions = computed(() => props.actions.filter(action => action.visible !== false))

function displayValue(value?: string | number | null) {
  // 批注：空值统一显示 '--'，避免卡片出现「装货地点：」这种悬空标签。
  if (value === null || value === undefined || value === '')
    return '--'
  return String(value)
}

function handleCardClick() {
  if (props.clickable)
    emit('click')
}

function handleAction(action: RecordAction) {
  if (action.disabled)
    return
  emit('action', action.key)
}
</script>

<script lang="ts">
export default {
  options: { addGlobalClass: true, virtualHost: true, styleIsolation: 'shared' },
}
</script>

<template>
  <view
    class="record-card"
    :class="{ 'record-card--clickable': clickable }"
    @click="handleCardClick"
  >
    <view class="record-card__head">
      <text class="record-card__title">
        {{ title }}
      </text>
      <wd-tag
        v-if="status && status.label"
        :type="status.color || 'default'"
        variant="light"
        size="medium"
      >
        {{ status.label }}
      </wd-tag>
    </view>

    <view v-if="fields.length" class="record-card__body">
      <view v-for="field in fields" :key="field.label" class="record-card__row">
        <text class="record-card__label">
          {{ field.label }}
        </text>
        <text
          class="record-card__value"
          :class="{
            'record-card__value--highlight': field.highlight,
            'record-card__value--ellipsis': field.ellipsis !== false,
          }"
        >
          {{ displayValue(field.value) }}
        </text>
      </view>
    </view>

    <!-- 批注：操作区用 @click.stop，否则点「编辑」会同时触发整卡跳详情 -->
    <view v-if="visibleActions.length" class="record-card__footer">
      <view
        v-for="action in visibleActions"
        :key="action.key"
        class="record-card__action"
        :class="[
          `record-card__action--${action.type || 'default'}`,
          { 'record-card__action--disabled': action.disabled },
        ]"
        @click.stop="handleAction(action)"
      >
        {{ action.label }}
      </view>
    </view>
  </view>
</template>

<style scoped>
/* 批注：卡片视觉沿用 home/index.vue 与 mine/index.vue 的令牌，保证新列表页与首页同源 */
.record-card {
  padding: 14px 14px 12px;
  margin: 12px;
  background: rgba(255, 255, 255, 0.9);
  border: 1px solid var(--wot-border-light);
  border-radius: 10px;
  box-shadow: 0 2px 8px rgba(31, 35, 41, 0.04);
}

.dark .record-card {
  background: rgba(255, 255, 255, 0.06);
  border-color: rgba(255, 255, 255, 0.14);
  box-shadow: 0 14px 30px rgba(0, 0, 0, 0.28);
}

.record-card--clickable:active { transform: scale(0.995); opacity: 0.92; }

.record-card__head {
  display: flex;
  gap: 8px;
  align-items: center;
  justify-content: space-between;
}

.record-card__title {
  flex: 1;
  min-width: 0;
  overflow: hidden;
  font-size: 15px;
  font-weight: 600;
  color: var(--wot-text-main);
  text-overflow: ellipsis;
  white-space: nowrap;
}

.dark .record-card__title { color: rgba(255, 255, 255, 0.88); }

.record-card__body {
  display: grid;
  grid-template-columns: repeat(2, minmax(0, 1fr));
  gap: 8px 12px;
  margin-top: 10px;
}

.record-card__row {
  display: flex;
  gap: 6px;
  align-items: baseline;
  min-width: 0;
  font-size: 12px;
  line-height: 18px;
}

.record-card__label {
  flex-shrink: 0;
  color: var(--wot-text-auxiliary);
}

.dark .record-card__label { color: rgba(255, 255, 255, 0.45); }

.record-card__value {
  flex: 1;
  min-width: 0;
  color: var(--wot-text-secondary);
}

.dark .record-card__value { color: rgba(255, 255, 255, 0.72); }

.record-card__value--ellipsis {
  overflow: hidden;
  text-overflow: ellipsis;
  white-space: nowrap;
}

/* 批注：highlight 用于金额、车牌等关键信息 */
.record-card__value--highlight {
  font-weight: 600;
  color: var(--wot-primary-6);
}

.record-card__footer {
  display: flex;
  flex-wrap: wrap;
  gap: 8px;
  justify-content: flex-end;
  margin-top: 12px;
  padding-top: 10px;
  border-top: 1px solid var(--wot-border-light);
}

.dark .record-card__footer { border-top-color: rgba(255, 255, 255, 0.1); }

.record-card__action {
  padding: 4px 14px;
  border-radius: 6px;
  border: 1px solid currentColor;
  font-size: 13px;
  line-height: 20px;
  color: var(--wot-text-secondary);
}

.dark .record-card__action { color: rgba(255, 255, 255, 0.62); }

.record-card__action--primary {
  font-weight: 600;
  color: var(--wot-primary-6);
}

.record-card__action--danger { color: #f5222d; }

.record-card__action--disabled { opacity: 0.4; }
</style>
