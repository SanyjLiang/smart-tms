<template>
  <section class="detail-section">
    <h3 class="detail-section__title">{{ title }}</h3>
    <slot />
  </section>
</template>

<script setup lang="ts">
defineProps<{ title: string }>()
</script>

<style scoped>
.detail-section {
  min-width: 0;
  padding: 16px;
  border: 1px solid var(--el-border-color);
  border-radius: var(--el-border-radius-base);
  background-color: var(--el-bg-color);
}

.detail-section + .detail-section {
  margin-top: 16px;
}

.detail-section__title {
  margin: 0 0 12px;
  color: var(--el-text-color-primary);
  font-size: 16px;
  font-weight: 600;
}
</style>
