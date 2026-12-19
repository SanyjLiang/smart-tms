<template>
  <el-popover
    trigger="click"
    placement="bottom-end"
    :width="300"
    popper-class="column-settings-popper"
  >
    <template #reference>
      <el-button circle text :icon="Setting" aria-label="列设置" title="列设置" />
    </template>
    <div class="column-settings">
      <div class="column-settings__title">列设置</div>
      <div class="column-settings__list">
        <div v-for="(item, i) in entries" :key="item.prop" class="column-option">
          <el-checkbox
            :model-value="item.visible"
            :disabled="item.visible && visibleCount === 1"
            @change="$emit('toggle', item.prop)"
            >{{ item.column.label }}</el-checkbox
          >
          <span class="column-option__actions">
            <el-button
              link
              :icon="ArrowLeft"
              :disabled="i === 0"
              :aria-label="item.column.label + '左移'"
              :title="item.column.label + '左移'"
              @click="$emit('move', item.prop, -1)"
            />
            <el-button
              link
              :icon="ArrowRight"
              :disabled="i === entries.length - 1"
              :aria-label="item.column.label + '右移'"
              :title="item.column.label + '右移'"
              @click="$emit('move', item.prop, 1)"
            />
          </span>
        </div>
      </div>
      <div class="column-settings__footer">
        <el-button link type="primary" @click="$emit('restore')">恢复默认</el-button>
      </div>
    </div>
  </el-popover>
</template>
<script setup lang="ts">
import { computed } from 'vue'
import { ArrowLeft, ArrowRight, Setting } from '@element-plus/icons-vue'
import type { ListColumn } from './type'
const props = defineProps<{ entries: { prop: string; visible: boolean; column: ListColumn }[] }>()
defineEmits<{ toggle: [prop: string]; move: [prop: string, step: -1 | 1]; restore: [] }>()
const visibleCount = computed(() => props.entries.filter((i) => i.visible).length)
</script>
<style scoped>
.column-settings {
  display: flex;
  flex-direction: column;
  max-height: 60vh;
}
.column-settings__title {
  margin-bottom: 6px;
  color: var(--el-text-color-primary);
  font-weight: 600;
}
.column-settings__list {
  flex: 1;
  min-height: 0;
  overflow-y: auto;
  padding-right: 4px;
}
.column-settings__list::-webkit-scrollbar {
  width: 8px;
}
.column-settings__list::-webkit-scrollbar-thumb {
  background: var(--el-border-color);
  border-radius: 4px;
}
.column-settings__list::-webkit-scrollbar-track {
  background: transparent;
}
.column-option {
  display: flex;
  justify-content: space-between;
  align-items: center;
  padding: 2px 0;
}
.column-option__actions {
  display: flex;
  align-items: center;
  gap: 2px;
}
.column-option__actions :deep(.el-button + .el-button) {
  margin-left: 0;
}
.column-settings__footer {
  padding-top: 6px;
  border-top: 1px solid var(--el-border-color-lighter);
}
</style>
