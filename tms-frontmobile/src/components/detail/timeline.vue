<script lang="ts" setup>
import type { FlowTask } from '@/api/business/types'
import { auditStatusMeta } from '@/api/business/dict'
import { formatDateTime } from '@/utils/format'

/**
 * 审批流程时间轴（对齐参考项目 FlowTaskList）。
 *
 * 每个节点展示：处理人（或当前处理人）+ 状态标签 + 完成时间 + 审核备注 + 评论。
 * 未处理完的节点圆点为灰色，已处理为状态色。
 */
interface Props {
  tasks: FlowTask[]
  emptyText?: string
}

withDefaults(defineProps<Props>(), {
  emptyText: '暂无审批记录',
})

const FLOW_TASK_TYPE_LABEL: Record<number, string> = {
  1: '发起',
  2: '审核',
  3: '网关',
  4: '抄送',
}

function statusColor(task: FlowTask) {
  if (!task.handleFlag)
    return '#cbd5e1'
  switch (task.auditStatus) {
    case 3:
      return '#16a34a'
    case 4:
      return '#dc2626'
    case 9:
      return '#94a3b8'
    default:
      return '#2f6bff'
  }
}

function handlerName(task: FlowTask) {
  return task.auditRecordHandlerNames || task.handlerNames || '-'
}

function tagMeta(task: FlowTask) {
  // 审核节点显示审批状态；发起/抄送节点显示节点类型
  if (task.taskType === 2)
    return auditStatusMeta(task.auditStatus)
  return { label: FLOW_TASK_TYPE_LABEL[task.taskType] || '节点', type: 'default' as const }
}
</script>

<template>
  <view class="flow-timeline">
    <view v-for="(task, index) in tasks" :key="task.taskId" class="flow-timeline__row">
      <view class="flow-timeline__rail">
        <view class="flow-timeline__dot" :style="{ backgroundColor: statusColor(task) }" />
        <view v-if="index < tasks.length - 1" class="flow-timeline__line" />
      </view>

      <view class="flow-timeline__content">
        <view class="flow-timeline__head">
          <text class="flow-timeline__name">
            {{ task.taskName }} · {{ handlerName(task) }}
          </text>
          <wd-tag :type="tagMeta(task).type" size="small" variant="light">
            {{ tagMeta(task).label }}
          </wd-tag>
        </view>

        <text class="flow-timeline__time">
          {{ formatDateTime(task.finishTime) }}
        </text>

        <text v-if="task.auditRemark" class="flow-timeline__remark">
          审核备注：{{ task.auditRemark }}
        </text>

        <view
          v-for="comment in task.commentList || []"
          :key="comment.commentId"
          class="flow-timeline__comment"
        >
          <text class="flow-timeline__comment-text">
            {{ comment.creatorName }}：{{ comment.comment }}
          </text>
        </view>
      </view>
    </view>

    <text v-if="!tasks.length" class="flow-timeline__empty">
      {{ emptyText }}
    </text>
  </view>
</template>

<style scoped>
.flow-timeline {
  display: flex;
  flex-direction: column;
}

.flow-timeline__row {
  display: flex;
  gap: 8px;
}

.flow-timeline__rail {
  display: flex;
  flex-direction: column;
  align-items: center;
  width: 12px;
}

.flow-timeline__dot {
  width: 8px;
  height: 8px;
  margin-top: 6px;
  border-radius: 50%;
}

.flow-timeline__line {
  flex: 1;
  width: 1px;
  background-color: rgba(15, 23, 42, 0.12);
}

.flow-timeline__content {
  flex: 1;
  min-width: 0;
  padding-bottom: 14px;
}

.flow-timeline__head {
  display: flex;
  align-items: center;
  gap: 6px;
}

.flow-timeline__name {
  flex: 1;
  font-size: 13px;
  font-weight: 500;
  color: var(--wot-text-main);
}

.flow-timeline__time {
  display: block;
  margin-top: 2px;
  font-size: 12px;
  color: var(--wot-text-auxiliary);
}

.flow-timeline__remark {
  display: block;
  margin-top: 4px;
  padding: 6px 8px;
  font-size: 12px;
  line-height: 18px;
  color: var(--wot-text-secondary);
  background-color: rgba(15, 23, 42, 0.04);
  border-radius: 6px;
}

.flow-timeline__comment {
  margin-top: 6px;
  padding: 6px 8px;
  background-color: rgba(47, 107, 255, 0.06);
  border-radius: 6px;
}

.flow-timeline__comment-text {
  font-size: 12px;
  line-height: 18px;
  color: var(--wot-text-secondary);
}

.flow-timeline__empty {
  font-size: 12px;
  color: var(--wot-text-placeholder);
}

.dark .flow-timeline__name {
  color: rgba(255, 255, 255, 0.9);
}

.dark .flow-timeline__time,
.dark .flow-timeline__empty {
  color: rgba(255, 255, 255, 0.45);
}

.dark .flow-timeline__remark,
.dark .flow-timeline__comment-text {
  color: rgba(255, 255, 255, 0.72);
  background-color: rgba(255, 255, 255, 0.06);
}

.dark .flow-timeline__line {
  background-color: rgba(255, 255, 255, 0.12);
}
</style>
