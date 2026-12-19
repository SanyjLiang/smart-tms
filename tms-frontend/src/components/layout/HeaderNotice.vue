<template>
  <el-popover
    placement="bottom-end"
    :width="360"
    trigger="click"
    popper-class="header-notice-popper"
  >
    <template #reference>
      <el-badge :value="unread" :hidden="unread <= 0" :max="99" class="notice-badge">
        <el-icon :size="18" class="notice-icon"><Bell /></el-icon>
      </el-badge>
    </template>
    <div class="notice-panel">
      <!-- 面板头部 -->
      <div class="panel-header">
        <span class="panel-title">通知消息</span>
        <el-button link type="primary" size="small" :disabled="unread <= 0" @click="emit('readAll')">
          全部已读
        </el-button>
      </div>
      <!-- 面板内容 -->
      <el-scrollbar max-height="300px">
        <div v-if="loading" class="panel-state">
          <el-icon class="is-loading"><Loading /></el-icon>
          <span>加载中...</span>
        </div>
        <el-empty v-else-if="notices.length === 0" description="暂无通知" :image-size="60" />
        <ul v-else class="notice-list">
          <li
            v-for="notice in notices"
            :key="notice.id"
            class="notice-item"
            :class="{ 'is-unread': !notice.read }"
            @click="handleItemClick(notice)"
          >
            <div class="item-title">{{ notice.title }}</div>
            <div v-if="notice.summary" class="item-summary">{{ notice.summary }}</div>
            <div v-if="notice.time" class="item-time">{{ notice.time }}</div>
          </li>
        </ul>
      </el-scrollbar>
      <!-- 面板底部 -->
      <div class="panel-footer">
        <el-button link type="primary" @click="emit('more')">查看更多</el-button>
      </div>
    </div>
  </el-popover>
</template>

<script setup lang="ts">
import { Bell, Loading } from '@element-plus/icons-vue'
import type { NoticeItem } from '@/types/Notice'

/**
 * 顶部通知铃铛
 * 展示未读角标，点击展开消息面板
 */
interface Props {
  /** 通知列表 */
  notices?: NoticeItem[]
  /** 未读数量 */
  unread?: number
  /** 是否正在加载 */
  loading?: boolean
}

withDefaults(defineProps<Props>(), {
  notices: () => [],
  unread: 0,
  loading: false
})

/**
 * 组件事件
 */
const emit = defineEmits<{
  /** 点击某条通知 */
  (event: 'read', id: string): void
  /** 标记全部已读 */
  (event: 'readAll'): void
  /** 查看更多通知 */
  (event: 'more'): void
}>()

/**
 * 点击通知条目
 * @param notice 通知对象
 */
function handleItemClick(notice: NoticeItem) {
  emit('read', notice.id)
}
</script>

<style scoped>
.notice-badge {
  display: flex;
  align-items: center;
  cursor: pointer;
}

.notice-icon {
  color: var(--layout-header-text, #606266);
  transition: color 0.2s;
}

.notice-icon:hover {
  color: var(--layout-header-active, #409eff);
}

.notice-panel {
  display: flex;
  flex-direction: column;
}

.panel-header {
  display: flex;
  align-items: center;
  justify-content: space-between;
  padding: 4px 4px 10px;
  border-bottom: 1px solid var(--el-border-color-lighter, #ebeef5);
}

.panel-title {
  font-size: 15px;
  font-weight: 700;
  color: var(--title-color, #2c3e50);
}

.panel-state {
  display: flex;
  align-items: center;
  justify-content: center;
  gap: 6px;
  padding: 28px 0;
  color: #909399;
  font-size: 13px;
}

.notice-list {
  list-style: none;
  margin: 0;
  padding: 0;
}

.notice-item {
  position: relative;
  padding: 10px 12px;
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

.notice-item.is-unread::before {
  content: '';
  position: absolute;
  top: 16px;
  left: 4px;
  width: 6px;
  height: 6px;
  border-radius: 50%;
  background-color: var(--el-color-danger, #f56c6c);
}

.item-title {
  font-size: 14px;
  font-weight: 600;
  color: var(--title-color, #2c3e50);
  margin-bottom: 4px;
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
  margin-top: 6px;
  font-size: 12px;
  color: #909399;
}
</style>
