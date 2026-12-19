<!-- src/components/MobileEmpty.vue -->
<script lang="ts">
export default {
  options: { addGlobalClass: true, virtualHost: true, styleIsolation: 'shared' },
}
</script>

<script lang="ts" setup>
withDefaults(defineProps<{
  icon?: string
  image?: string
  tip?: string
  description?: string
  actionText?: string
  iconSize?: string
}>(), {
  icon: 'empty',
  image: '',
  tip: '暂无数据',
  description: '',
  actionText: '',
  iconSize: '96px',
})

const emit = defineEmits<{ (e: 'action'): void }>()
</script>

<template>
  <view class="m-empty">
    <!-- 批注：wd-empty 自带 image → tip 的纵向结构；错误态复用同一组件，只是换图标与文案 -->
    <wd-empty :icon="image ? '' : icon" :icon-size="iconSize" :tip="tip">
      <template v-if="image" #image>
        <image :src="image" class="m-empty__image" mode="aspectFit" />
      </template>
    </wd-empty>

    <text v-if="description" class="m-empty__desc">
      {{ description }}
    </text>

    <view v-if="actionText" class="m-empty__action">
      <wd-button type="primary" size="small" variant="plain" @click="emit('action')">
        {{ actionText }}
      </wd-button>
    </view>
  </view>
</template>

<style scoped>
.m-empty {
  display: flex;
  flex-direction: column;
  align-items: center;
  padding: 56px 24px 24px;
}

.m-empty__image {
  width: 140px;
  height: 120px;
}

.m-empty__desc {
  margin-top: -8px;
  font-size: 12px;
  line-height: 18px;
  color: var(--wot-text-auxiliary);
  text-align: center;
}

.dark .m-empty__desc { color: rgba(255, 255, 255, 0.45); }

.m-empty__action { margin-top: 16px; }
</style>
