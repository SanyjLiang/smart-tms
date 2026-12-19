<template>
  <el-card shadow="never" class="notice-card">
    <template #header>
      <div class="card-header">
        <div class="header-left">
          <span v-if="titleIcon" class="title-icon">
            <el-icon :size="14"><component :is="titleIcon" /></el-icon>
          </span>
          <span class="header-title">{{ title }}</span>
        </div>
        <el-button v-if="showAction" type="primary" link @click="emit('more')">
          {{ actionText }}
        </el-button>
      </div>
    </template>
    <div class="notice-body">
      <div v-if="loading" class="notice-state">
        <el-icon class="is-loading"><Loading /></el-icon>
        <span>加载中...</span>
      </div>
      <el-empty v-else-if="items.length === 0" :description="emptyText" :image-size="80" />
      <ul v-else class="notice-list">
        <li
          v-for="item in items"
          :key="item.id"
          class="notice-item"
          :class="{ 'is-unread': item.read === false }"
          @click="emit('item-click', item)"
        >
          <div class="item-main">
            <div class="item-title">{{ item.title }}</div>
            <div v-if="item.summary" class="item-summary">{{ item.summary }}</div>
          </div>
          <div v-if="item.time" class="item-time">{{ item.time }}</div>
        </li>
      </ul>
    </div>
  </el-card>
</template>

<script setup lang="ts">
import { Loading } from '@element-plus/icons-vue'
import type { NoticeItem } from '@/types/Notice'

/**
 * 卡片式列表区块
 * 用于首页的公告、通知、待办事项等以列表形式展示的区块
 */
interface Props {
  /** 区块标题 */
  title?: string
  /** 列表数据 */
  items?: NoticeItem[]
  /** 标题右侧操作按钮文案，默认「更多」 */
  actionText?: string
  /** 是否显示标题右侧的操作按钮，默认显示 */
  showAction?: boolean
  /** 是否正在加载 */
  loading?: boolean
  /** 空状态文案 */
  emptyText?: string
  /** 标题前的方形图标，不传则不显示 */
  titleIcon?: any
}

withDefaults(defineProps<Props>(), {
  title: '公告',
  items: () => [],
  actionText: '更多',
  showAction: true,
  loading: false,
  emptyText: '暂无数据'
})

/**
 * 组件事件
 */
const emit = defineEmits<{
  /** 点击标题右侧的操作按钮 */
  (event: 'more'): void
  /** 点击列表项 */
  (event: 'item-click', item: NoticeItem): void
}>()
</script>

<style scoped>
.notice-card {
  border: none;
  border-radius: 8px;
}

.notice-card :deep(.el-card__header) {
  padding: 12px 16px;
}

.card-header {
  display: flex;
  align-items: center;
  justify-content: space-between;
}

.header-left {
  display: flex;
  align-items: center;
  gap: 8px;
}

.title-icon {
  width: 22px;
  height: 22px;
  border-radius: 6px;
  background-color: #409eff;
  color: #ffffff;
  display: flex;
  align-items: center;
  justify-content: center;
  flex-shrink: 0;
}

.header-title {
  font-size: 16px;
  font-weight: 700;
  color: var(--title-color, #2c3e50);
}

.notice-body {
  min-height: 120px;
}

.notice-state {
  display: flex;
  align-items: center;
  justify-content: center;
  gap: 6px;
  padding: 40px 0;
  color: #909399;
  font-size: 13px;
}

.notice-list {
  list-style: none;
  margin: 0;
  padding: 0;
}

.notice-item {
  display: flex;
  align-items: flex-start;
  justify-content: space-between;
  gap: 12px;
  padding: 10px 8px;
  border-bottom: 1px solid var(--el-border-color-lighter, #ebeef5);
  cursor: pointer;
  transition: background-color 0.2s;
}

.notice-item:last-child {
  border-bottom: 0;
}

.notice-item:hover {
  background-color: #f5f7fa;
}

.notice-item.is-unread .item-title {
  color: var(--el-color-primary, #409eff);
}

.item-main {
  min-width: 0;
  flex: 1;
}

.item-title {
  font-size: 14px;
  font-weight: 600;
  color: var(--title-color, #2c3e50);
  margin-bottom: 4px;
  display: -webkit-box;
  -webkit-line-clamp: 1;
  line-clamp: 1;
  -webkit-box-orient: vertical;
  overflow: hidden;
}

.item-summary {
  font-size: 13px;
  color: var(--desc-color, #606266);
  line-height: 1.5;
  display: -webkit-box;
  -webkit-line-clamp: 2;
  line-clamp: 2;
  -webkit-box-orient: vertical;
  overflow: hidden;
}

.item-time {
  flex-shrink: 0;
  font-size: 12px;
  color: #909399;
}
</style>
