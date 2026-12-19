<template>
  <section
    v-loading="loading"
    class="approval-timeline"
    :class="{ 'is-card': showCard }"
  >
    <!-- 标题 -->
    <header v-if="title || $slots.header" class="timeline-header">
      <slot name="header" :tasks="tasks" :active-task="activeTask">
        <h3 class="timeline-title">{{ title }}</h3>
      </slot>
      <section class="timeline-header-extra">
        <el-tag v-if="processing" size="small" type="warning">处理中</el-tag>
        <slot name="header-extra" :tasks="tasks" :active-task="activeTask"></slot>
      </section>
    </header>

    <!-- 时间轴 -->
    <template v-if="tasks.length">
      <el-timeline class="timeline-body">
        <el-timeline-item
          v-for="(task, index) in tasks"
          :key="String(task[taskIdKey] ?? index)"
          :type="timelineType(task)"
          :hollow="!isHandled(task)"
          size="normal"
        >
          <slot name="task" :task="task" :index="index" :status="statusOf(task)" :task-type="typeOf(task)">
            <div class="timeline-task">
              <div class="timeline-task-header">
                <span class="timeline-handler">{{ handlerNames(task) }}</span>
                <el-tag
                  v-if="statusOf(task).label"
                  size="small"
                  :type="statusOf(task).type || 'info'"
                >
                  （{{ statusOf(task).label }}）
                </el-tag>
                <el-tag v-else size="small" :type="typeOf(task).type || 'info'">
                  （{{ typeOf(task).label }}）
                </el-tag>
                <span class="timeline-time">{{ finishTime(task) }}</span>
              </div>

              <p v-if="auditRemarkOf(task)" class="timeline-remark">
                审核备注：{{ auditRemarkOf(task) }}
              </p>

              <approval-comment
                v-if="showComment && commentsOf(task).length > 0"
                v-bind="commentProps"
                class="timeline-comment"
                :comments="commentsOf(task)"
                compact
              />
            </div>
          </slot>
        </el-timeline-item>
      </el-timeline>

      <!-- 底部操作区 -->
      <footer v-if="showActions" class="timeline-actions">
        <slot
          name="actions"
          :task="activeTask"
          :audit="handleAudit"
          :cancel="handleCancel"
          :comment="handleComment"
        >
          <el-button v-if="showComment" type="primary" plain @click="handleComment">
            评论
          </el-button>
          <el-button v-if="canAudit" type="primary" @click="handleAudit">审核</el-button>
          <el-button v-if="canCancel" type="primary" @click="handleCancel">撤销</el-button>
        </slot>
      </footer>
    </template>

    <el-empty v-else :description="emptyText" :image-size="64" />
  </section>
</template>

<script setup lang="ts">
import { computed } from 'vue'
import ApprovalComment from '../approval-comment/ApprovalComment.vue'
import { toDisplayText } from '../shared'
import type {
  ApprovalStatusOption,
  ApprovalTask,
  ApprovalTaskTypeOption,
  ApprovalTimelineProps,
  ApprovalTagType
} from './type'

/** 默认审核状态映射 */
const DEFAULT_AUDIT_STATUS_MAP: Record<string, ApprovalStatusOption> = {
  '1': { label: '待审核', type: 'warning' },
  '2': { label: '审核中', type: 'warning' },
  '3': { label: '审核通过', type: 'success' },
  '4': { label: '审核驳回', type: 'danger' },
  '5': { label: '已抄送', type: 'info' },
  '9': { label: '已撤销', type: 'info' }
}

/** 默认任务类型映射 */
const DEFAULT_TASK_TYPE_MAP: Record<string, ApprovalTaskTypeOption> = {
  '1': { label: '发起', type: 'primary' },
  '2': { label: '审核', type: 'warning' },
  '3': { label: '条件网关', type: 'info' },
  '4': { label: '抄送', type: 'info' }
}

/**
 * 组件属性
 */
const props = withDefaults(defineProps<ApprovalTimelineProps>(), {
  tasks: () => [],
  title: '',
  showCard: true,
  loading: false,
  canAudit: false,
  canCancel: false,
  showActions: true,
  showComment: true,
  processing: false,
  emptyText: '暂无审批记录',
  fieldNames: () => ({
    taskId: 'taskId',
    taskType: 'taskType',
    auditStatus: 'auditStatus',
    handlerNames: 'handlerNames',
    auditRecordHandlerNames: 'auditRecordHandlerNames',
    finishTime: 'finishTime',
    createTime: 'createTime',
    auditRemark: 'auditRemark',
    commentList: 'commentList',
    handleFlag: 'handleFlag'
  }),
  auditStatusMap: () => ({}),
  taskTypeMap: () => ({}),
  commentProps: () => ({})
})

/**
 * 组件事件
 */
const emit = defineEmits<{
  /** 点击审核 */
  (event: 'audit', task?: ApprovalTask): void
  /** 点击撤销 */
  (event: 'cancel', task?: ApprovalTask): void
  /** 点击评论 */
  (event: 'comment', task?: ApprovalTask): void
  /** 点击刷新 */
  (event: 'refresh'): void
}>()

// 字段名
const taskIdKey = computed(() => props.fieldNames.taskId || 'taskId')
const taskTypeKey = computed(() => props.fieldNames.taskType || 'taskType')
const auditStatusKey = computed(() => props.fieldNames.auditStatus || 'auditStatus')
const handlerNamesKey = computed(() => props.fieldNames.handlerNames || 'handlerNames')
const auditRecordHandlerNamesKey = computed(
  () => props.fieldNames.auditRecordHandlerNames || 'auditRecordHandlerNames'
)
const finishTimeKey = computed(() => props.fieldNames.finishTime || 'finishTime')
const createTimeKey = computed(() => props.fieldNames.createTime || 'createTime')
const auditRemarkKey = computed(() => props.fieldNames.auditRemark || 'auditRemark')
const commentListKey = computed(() => props.fieldNames.commentList || 'commentList')
const handleFlagKey = computed(() => props.fieldNames.handleFlag || 'handleFlag')

// 合并状态映射
const auditStatusMap = computed(() => ({
  ...DEFAULT_AUDIT_STATUS_MAP,
  ...props.auditStatusMap
}))
// 合并任务类型映射
const taskTypeMap = computed(() => ({
  ...DEFAULT_TASK_TYPE_MAP,
  ...props.taskTypeMap
}))

/**
 * 当前可操作任务：优先第一个未处理任务，否则最后一条
 */
const activeTask = computed<ApprovalTask | undefined>(() => {
  const unhandled = props.tasks.filter((task) => !task[handleFlagKey.value])
  if (unhandled.length > 0) {
    return unhandled[0]
  }
  return props.tasks[props.tasks.length - 1]
})

/**
 * 获取任务状态
 * @param task 任务
 * @returns 状态配置
 */
function statusOf(task: ApprovalTask): ApprovalStatusOption {
  const value = task[auditStatusKey.value]
  const key = toDisplayText(value, '')
  const found = auditStatusMap.value[key]
  if (found) {
    return found
  }
  return {
    label: key ? key : '',
    type: 'info'
  }
}

/**
 * 获取任务类型
 * @param task 任务
 * @returns 任务类型配置
 */
function typeOf(task: ApprovalTask): ApprovalTaskTypeOption {
  const value = task[taskTypeKey.value]
  const key = toDisplayText(value, '')
  const found = taskTypeMap.value[key]
  if (found) {
    return found
  }
  return {
    label: key ? key : '节点',
    type: 'info'
  }
}

/**
 * 获取时间轴节点颜色
 * @param task 任务
 * @returns 节点颜色类型
 */
function timelineType(task: ApprovalTask): ApprovalTagType {
  if (isHandled(task) && statusOf(task).type) {
    return statusOf(task).type as ApprovalTagType
  }
  return (typeOf(task).type || 'primary') as ApprovalTagType
}

/**
 * 任务是否已处理
 * @param task 任务
 * @returns 是否已处理
 */
function isHandled(task: ApprovalTask): boolean {
  return Boolean(task[handleFlagKey.value])
}

/**
 * 获取处理人
 * @param task 任务
 * @returns 处理人文本
 */
function handlerNames(task: ApprovalTask): string {
  return (
    task[auditRecordHandlerNamesKey.value] ||
    task[handlerNamesKey.value] ||
    '待处理'
  )
}

/**
 * 获取完成时间
 * @param task 任务
 * @returns 时间文本
 */
function finishTime(task: ApprovalTask): string {
  return task[finishTimeKey.value] || task[createTimeKey.value] || ''
}

/**
 * 获取审核备注
 * @param task 任务
 * @returns 审核备注
 */
function auditRemarkOf(task: ApprovalTask): string {
  return task[auditRemarkKey.value] || ''
}

/**
 * 获取评论列表
 * @param task 任务
 * @returns 评论列表
 */
function commentsOf(task: ApprovalTask) {
  const list = task[commentListKey.value]
  return Array.isArray(list) ? list : []
}

/**
 * 审核
 */
function handleAudit() {
  emit('audit', activeTask.value)
}

/**
 * 撤销
 */
function handleCancel() {
  emit('cancel', activeTask.value)
}

/**
 * 评论
 */
function handleComment() {
  emit('comment', activeTask.value)
}

/**
 * 暴露方法
 */
defineExpose({
  reload() {
    emit('refresh')
  },
  getActiveTask() {
    return activeTask.value
  }
})

defineOptions({ name: 'ApprovalTimeline' })
</script>

<style scoped>
.approval-timeline {
  width: 100%;
  box-sizing: border-box;
}

.approval-timeline.is-card {
  padding: 14px 16px;
  background-color: var(--el-bg-color);
  border: 1px solid var(--el-border-color-lighter);
  border-radius: 6px;
}

.timeline-header {
  display: flex;
  flex-direction: row;
  align-items: center;
  justify-content: space-between;
  gap: 12px;
  margin-bottom: 12px;
}

.timeline-title {
  margin: 0;
  font-size: 15px;
  font-weight: 600;
  color: var(--el-text-color-primary);
}

.timeline-header-extra {
  display: flex;
  align-items: center;
  gap: 8px;
  margin-left: auto;
}

.timeline-body {
  padding-left: 2px;
}

.timeline-task {
  display: flex;
  flex-direction: column;
  gap: 4px;
}

.timeline-task-header {
  display: flex;
  flex-direction: row;
  align-items: center;
  flex-wrap: wrap;
  gap: 8px;
}

.timeline-handler {
  font-weight: 500;
  color: var(--el-text-color-primary);
}

.timeline-time {
  margin-left: auto;
  font-size: 12px;
  color: var(--el-text-color-secondary);
}

.timeline-remark {
  margin: 2px 0 0;
  font-size: 13px;
  line-height: 1.6;
  color: var(--el-text-color-regular);
}

.timeline-comment {
  margin-top: 6px;
}

.timeline-actions {
  display: flex;
  flex-direction: row;
  align-items: center;
  justify-content: flex-end;
  gap: 8px;
  margin-top: 12px;
  padding-top: 10px;
  border-top: 1px solid var(--el-border-color-lighter);
}
</style>
