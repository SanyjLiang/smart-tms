<!-- src/components/waybill/action-bar.vue -->
<script lang="ts" setup>
import type { RecordAction } from '@/types/mobile'

/**
 * 运单详情底部动作栏。
 *
 * 按钮由 `@/utils/waybill-action` 按状态、角色、权限算好后传入；
 * 本组件只负责固定底部、安全区留白和点击上抛，避免列表/详情各写一套。
 */
const props = withDefaults(defineProps<{
  actions: RecordAction[]
  /** 请求中：全部按钮禁用，防止重复提交 */
  loading?: boolean
}>(), {
  loading: false,
})

const emit = defineEmits<{
  (e: 'action', key: string): void
}>()

const visibleActions = computed(() => props.actions.filter(action => action.visible !== false))

function handleClick(action: RecordAction) {
  if (props.loading || action.disabled)
    return
  emit('action', action.key)
}
</script>

<template>
  <view v-if="visibleActions.length" class="waybill-action-bar">
    <view
      v-for="action in visibleActions"
      :key="action.key"
      class="waybill-action-bar__btn"
      :class="[
        `waybill-action-bar__btn--${action.type || 'default'}`,
        { 'is-disabled': loading || action.disabled },
      ]"
      @click="handleClick(action)"
    >
      {{ action.label }}
    </view>
  </view>
</template>

<style scoped>
.waybill-action-bar {
  position: fixed;
  right: 0;
  bottom: 0;
  left: 0;
  z-index: 10;
  display: flex;
  gap: 6px;
  align-items: center;
  justify-content: flex-end;
  padding: 10px 16px calc(10px + env(safe-area-inset-bottom));
  background: #fff;
  border-top: 1px solid #f0f0f0;
}

.waybill-action-bar__btn {
  display: inline-flex;
  align-items: center;
  justify-content: center;
  box-sizing: border-box;
  flex: 1 1 auto;
  min-width: 0;
  max-width: 135px;
  white-space: nowrap;
  height: 40px;
  padding: 0 4px;
  font-size: 14px;
  font-weight: 600;
  border-radius: 20px;
}

.waybill-action-bar__btn--default {
  color: #2d7aff;
  background: #fff;
  border: 1px solid #2d7aff;
}

.waybill-action-bar__btn--primary {
  color: #fff;
  background: linear-gradient(135deg, #4facfe 0%, #2d7aff 100%);
  box-shadow: 0 4px 12px rgba(45, 122, 255, 0.3);
}

.waybill-action-bar__btn--danger {
  color: #f5605f;
  background: #fff;
  border: 1px solid #f5605f;
}

.waybill-action-bar__btn.is-disabled {
  opacity: 0.5;
}

.dark .waybill-action-bar {
  background: var(--wot-dark-background, #1c1c1e);
  border-top-color: rgba(255, 255, 255, 0.08);
}
</style>
