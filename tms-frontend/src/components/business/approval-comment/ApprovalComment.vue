<template>
  <section class="approval-comment" :style="{ maxHeight: maxHeightStyle }">
    <header v-if="showHeader" class="comment-list-header">
      <span class="comment-list-title">{{ title }}</span>
      <el-tag size="small" type="info">{{ comments.length }}</el-tag>
    </header>

    <div v-if="comments.length" class="comment-list" :class="{ compact }">
      <article v-for="(item, index) in comments" :key="index" class="comment-item">
        <slot name="comment" :item="item" :index="index">
          <header class="comment-item-header">
            <span class="comment-creator">{{ item[creatorKey] || '未知用户' }} 添加的评论</span>
            <span class="comment-time">{{ item[timeKey] || '' }}</span>
          </header>
          <div class="comment-item-content">{{ item[contentKey] || '' }}</div>
        </slot>
      </article>
    </div>

    <el-empty v-else :description="emptyText" :image-size="48" />
  </section>
</template>

<script setup lang="ts">
import { computed } from 'vue'
import type { ApprovalCommentProps } from './type'

/**
 * 组件属性
 */
const props = withDefaults(defineProps<ApprovalCommentProps>(), {
  comments: () => [],
  fieldNames: () => ({
    creator: 'creatorName',
    time: 'createTime',
    content: 'content'
  }),
  showHeader: false,
  title: '评论',
  emptyText: '暂无评论',
  compact: true,
  maxHeight: undefined
})

// 字段名
const creatorKey = computed(() => props.fieldNames.creator || 'creatorName')
const timeKey = computed(() => props.fieldNames.time || 'createTime')
const contentKey = computed(() => props.fieldNames.content || 'content')
// 最大高度样式
const maxHeightStyle = computed(() =>
  props.maxHeight === undefined
    ? undefined
    : typeof props.maxHeight === 'number'
      ? `${props.maxHeight}px`
      : props.maxHeight
)

defineOptions({ name: 'ApprovalComment' })
</script>

<style scoped>
.approval-comment {
  width: 100%;
  overflow-y: auto;
}

.comment-list-header {
  display: flex;
  flex-direction: row;
  align-items: center;
  gap: 8px;
  margin-bottom: 8px;
}

.comment-list-title {
  font-size: 14px;
  font-weight: 600;
  color: var(--el-text-color-primary);
}

.comment-list {
  display: flex;
  flex-direction: column;
  gap: 8px;
}

.comment-item {
  padding: 8px 12px;
  background-color: var(--el-fill-color-light);
  border-radius: 6px;
  box-sizing: border-box;
}

.comment-list.compact .comment-item {
  max-width: 460px;
}

.comment-item-header {
  display: flex;
  flex-direction: row;
  align-items: center;
  justify-content: space-between;
  gap: 16px;
  margin-bottom: 4px;
}

.comment-creator,
.comment-time {
  font-size: 12px;
  color: var(--el-text-color-secondary);
  line-height: 20px;
}

.comment-creator {
  overflow: hidden;
  text-overflow: ellipsis;
  white-space: nowrap;
}

.comment-time {
  flex: 0 0 auto;
}

.comment-item-content {
  font-size: 14px;
  line-height: 1.6;
  color: var(--el-text-color-primary);
  word-break: break-word;
  white-space: pre-wrap;
}
</style>
