<script lang="ts" setup>
interface Props {
  title: string
}

defineProps<Props>()
</script>

<template>
  <view class="vf-section">
    <view class="vf-section__head">
      <view class="vf-section__bar" />
      <text class="vf-section__title">
        {{ title }}
      </text>
    </view>
    <view class="vf-section__body">
      <slot />
    </view>
  </view>
</template>

<style scoped>
.vf-section {
  margin: 12px;
  background: #fff;
  border-radius: 10px;
  overflow: hidden;
}

.vf-section__head {
  display: flex;
  align-items: center;
  gap: 8px;
  padding: 14px 12px 10px;
}

.vf-section__bar {
  width: 4px;
  height: 16px;
  border-radius: 2px;
  background: #2d7aff;
}

.vf-section__title {
  font-size: 16px;
  font-weight: 600;
  color: var(--wot-text-main);
}

.vf-section__body {
  padding: 0 12px 6px;
}

.dark .vf-section {
  background: var(--wot-dark-background2, #1f2937);
}

.dark .vf-section__title {
  color: rgba(255, 255, 255, 0.9);
}
</style>
