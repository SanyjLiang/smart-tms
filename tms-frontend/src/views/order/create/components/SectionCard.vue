<template>
  <section class="section-card">
    <header class="section-card__header">
      <section class="section-card__title">
        <span class="section-card__bar" />
        <span>{{ title }}</span>
      </section>
      <section class="section-card__extra">
        <slot name="extra" />
      </section>
    </header>
    <slot />
  </section>
</template>

<script setup lang="ts">
/** 业务区块卡片，视觉与 MyForm 的卡片头保持一致（标题 + 左侧蓝条 + 右侧扩展位） */
defineProps<{
  /** 区块标题 */
  title: string
}>()
</script>

<style scoped>
.section-card {
  box-sizing: border-box;
  width: 100%;
  padding: 10px 14px 14px;
  background-color: #fff;
  border-radius: 5px;
}

.section-card__header {
  display: flex;
  align-items: center;
  justify-content: space-between;
  gap: 12px;
  margin-bottom: 10px;
}

.section-card__title {
  display: flex;
  align-items: center;
  gap: 8px;
  font-size: 15px;
  font-weight: 600;
  color: var(--el-text-color-primary);
}

.section-card__bar {
  width: 3px;
  height: 16px;
  border-radius: 2px;
  background-color: var(--el-color-primary);
}

.section-card__extra {
  font-size: 13px;
  color: var(--el-text-color-regular);
}
</style>
