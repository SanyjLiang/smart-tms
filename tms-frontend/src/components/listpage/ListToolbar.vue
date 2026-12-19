<template>
  <div class="toolbar">
    <div class="actions"><slot /></div>
    <div class="actions">
      <el-button
        circle
        text
        :icon="ArrowLeft"
        aria-label="向左滚动"
        title="向左滚动"
        @click="$emit('scroll', -1)"
      />
      <el-button
        circle
        text
        :icon="ArrowRight"
        aria-label="向右滚动"
        title="向右滚动"
        @click="$emit('scroll', 1)"
      />
      <el-button
        circle
        text
        :icon="Refresh"
        aria-label="刷新"
        title="刷新"
        @click="$emit('refresh')"
      />
      <slot name="settings" />
    </div>
  </div>
</template>
<script setup lang="ts">
import { ArrowLeft, ArrowRight, Refresh } from '@element-plus/icons-vue'
defineEmits<{ refresh: []; scroll: [direction: -1 | 1] }>()
</script>
<style scoped>
.toolbar,
.actions {
  display: flex;
  align-items: center;
  gap: 6px;
  flex-wrap: wrap;
}
.toolbar {
  justify-content: space-between;
  padding: 8px 12px;
  background: var(--el-bg-color);
}
</style>
