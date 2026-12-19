<template>
  <div v-if="loading" class="detail-panel__loading" role="status">
    <p>正在加载详情…</p>
    <el-skeleton :rows="4" animated aria-hidden="true" />
  </div>

  <el-result v-else-if="error" icon="error" title="详情加载失败" :sub-title="error">
    <template #extra>
      <el-button type="primary" @click="emit('retry')">重试</el-button>
    </template>
  </el-result>

  <el-empty v-else-if="empty" :description="emptyText" />

  <slot v-else />
</template>

<script setup lang="ts">
withDefaults(
  defineProps<{
    loading?: boolean
    error?: string
    empty?: boolean
    emptyText?: string
  }>(),
  { emptyText: '暂无详情' }
)

const emit = defineEmits<{ retry: [] }>()
</script>

<style scoped>
.detail-panel__loading {
  padding: 16px;
  border: 1px solid var(--el-border-color);
  border-radius: var(--el-border-radius-base);
  background-color: var(--el-bg-color);
}

.detail-panel__loading p {
  margin: 0 0 12px;
  color: var(--el-text-color-secondary);
}
</style>
