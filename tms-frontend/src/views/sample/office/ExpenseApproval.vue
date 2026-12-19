<template>
  <section class="demo-page">
    <el-card shadow="never" class="expense-card">
      <template #header>
        <section class="expense-header">
          <section>
            <h3 class="expense-title">费用审批演示</h3>
            <p class="expense-subtitle">
              模拟“费用申请 → 财务审核 → 审批通过/驳回”的完整交互
            </p>
          </section>
          <section class="expense-actions">
            <el-button
              v-if="canAudit"
              type="primary"
              icon="IconCheck"
              @click="openAudit"
            >
              审核费用
            </el-button>
            <el-button icon="IconMessage" @click="openComment">发表评论</el-button>
          </section>
        </section>
      </template>

      <section class="expense-body">
        <el-descriptions :column="3" border>
          <el-descriptions-item label="费用单号">{{ detail.no }}</el-descriptions-item>
          <el-descriptions-item label="申请人">{{ detail.applicant }}</el-descriptions-item>
          <el-descriptions-item label="所属部门">{{ detail.department }}</el-descriptions-item>
          <el-descriptions-item label="费用类型">{{ detail.category }}</el-descriptions-item>
          <el-descriptions-item label="费用金额">
            <span class="expense-amount">¥ {{ detail.amount.toFixed(2) }}</span>
          </el-descriptions-item>
          <el-descriptions-item label="当前状态">
            <el-tag :type="statusTag.type">{{ statusTag.label }}</el-tag>
          </el-descriptions-item>
        </el-descriptions>

        <section class="expense-content">
          <section class="expense-main">
            <approval-timeline
              :tasks="tasks"
              title="费用审批流程"
              :can-audit="canAudit"
              :can-cancel="canCancel"
              :processing="processing"
              :audit-status-map="auditStatusMap"
              @audit="openAudit"
              @cancel="handleTimelineCancel"
              @comment="openComment"
            />
          </section>

          <aside class="expense-side">
            <el-card shadow="never" class="comment-card">
              <template #header>
                <section class="comment-card-header">
                  <span class="comment-card-title">全部评论</span>
                  <el-tag size="small" type="info">{{ allComments.length }}</el-tag>
                </section>
              </template>
              <approval-comment :comments="allComments" :max-height="300" />
            </el-card>
          </aside>
        </section>
      </section>
    </el-card>

    <audit-dialog
      ref="auditDialogRef"
      title="费用审核"
      :results="auditResults"
      :submit-handler="handleAuditSubmit"
    />

    <approval-comment-dialog
      ref="commentDialogRef"
      title="审批评论"
      :submit-handler="handleCommentSubmit"
    />
  </section>
</template>

<script setup lang="ts">
import { computed, onMounted, reactive, ref } from 'vue'
import { useRoute } from 'vue-router'
import { ElMessage, ElMessageBox } from 'element-plus'
import ApprovalTimeline from '@/components/business/approval-timeline/ApprovalTimeline.vue'
import AuditDialog from '@/components/business/audit-dialog/AuditDialog.vue'
import ApprovalComment from '@/components/business/approval-comment/ApprovalComment.vue'
import ApprovalCommentDialog from '@/components/business/approval-comment/ApprovalCommentDialog.vue'
import type { ApprovalTask } from '@/components/business/approval-timeline/type'
import type {
  AuditPayload,
  AuditResultOption
} from '@/components/business/audit-dialog/type'

/** 费用详情 */
interface ExpenseDetail {
  /** 费用单 ID */
  id: string
  /** 费用单号 */
  no: string
  /** 申请人 */
  applicant: string
  /** 所属部门 */
  department: string
  /** 费用类型 */
  category: string
  /** 金额 */
  amount: number
  /** 状态：2 审核中，3 通过，4 驳回，9 撤销 */
  status: number
}

// 路由参数，用于演示页直达弹窗
const route = useRoute()

// 费用详情
const detail = reactive<ExpenseDetail>({
  id: 'FY20261121001',
  no: 'FY20261121001',
  applicant: '张三',
  department: '产品研发部',
  category: '差旅费',
  amount: 2680.5,
  status: 2
})

// 审核结果
const auditResults: AuditResultOption[] = [
  { value: 3, label: '审核通过' },
  { value: 4, label: '审核驳回', requireRemark: true }
]

// 审批状态映射
const auditStatusMap = {
  '1': { label: '待审核', type: 'warning' as const },
  '2': { label: '审核中', type: 'warning' as const },
  '3': { label: '审核通过', type: 'success' as const },
  '4': { label: '审核驳回', type: 'danger' as const },
  '9': { label: '已撤销', type: 'info' as const }
}

// 费用单状态映射
const expenseStatusMap = {
  '2': { label: '审核中', type: 'warning' as const },
  '3': { label: '审核通过', type: 'success' as const },
  '4': { label: '审核驳回', type: 'danger' as const },
  '9': { label: '已撤销', type: 'info' as const }
}

// 审批任务
const tasks = ref<ApprovalTask[]>([
  {
    taskId: 1,
    taskType: 1,
    handlerNames: '张三',
    finishTime: '2026-11-21 09:10:00',
    handleFlag: true,
    commentList: []
  },
  {
    taskId: 2,
    taskType: 2,
    auditStatus: 2,
    handlerNames: '李四（财务主管）',
    handleFlag: false,
    finishTime: '',
    commentList: [
      {
        creatorName: '李四',
        createTime: '2026-11-21 09:30:00',
        content: '请补充一下本次差旅的行程单。'
      }
    ]
  }
])

// 是否可审核/撤销/处理中
const canAudit = ref(true)
const canCancel = ref(true)
const processing = ref(true)
// 当前评论任务
const activeCommentTaskId = ref<string | number | undefined>()

// 审核弹窗
const auditDialogRef = ref()
// 评论弹窗
const commentDialogRef = ref()

// 费用单状态标签
const statusTag = computed(
  () => expenseStatusMap[String(detail.status) as keyof typeof expenseStatusMap] || {
    label: '未知',
    type: 'info' as const
  }
)

// 全部评论
const allComments = computed(() =>
  tasks.value.flatMap((task) => task.commentList || [])
)

/**
 * 延迟，模拟接口请求
 * @param ms 毫秒
 * @returns Promise
 */
function delay(ms: number): Promise<void> {
  return new Promise((resolve) => {
    setTimeout(resolve, ms)
  })
}

/**
 * 当前时间文本
 * @returns 时间字符串
 */
function nowText(): string {
  return new Date().toLocaleString('zh-CN', { hour12: false })
}

/**
 * 打开审核弹窗
 */
function openAudit() {
  auditDialogRef.value?.openDialog({
    mode: 'single',
    count: 1,
    defaultStatus: 3,
    payload: {
      tabulationId: detail.id,
      applicant: detail.applicant
    }
  })
}

/**
 * 审核提交
 * @param payload 审核数据
 */
async function handleAuditSubmit(payload: AuditPayload) {
  await delay(600)
  const rejected = payload.auditStatus === 4
  detail.status = rejected ? 4 : 3
  processing.value = false
  canAudit.value = false
  canCancel.value = false
  tasks.value = tasks.value.map((task) => {
    if (task.taskId !== 2) {
      return task
    }
    return {
      ...task,
      auditStatus: rejected ? 4 : 3,
      auditRecordHandlerNames: '当前用户',
      finishTime: nowText(),
      auditRemark: payload.auditRemark,
      handleFlag: true
    }
  })
}

/**
 * 撤销流程
 */
function handleTimelineCancel() {
  ElMessageBox.confirm('该费用单正在审核中，确定要撤销吗？', '撤销确认', {
    confirmButtonText: '确定撤销',
    cancelButtonText: '取消',
    type: 'warning'
  })
    .then(() => {
      detail.status = 9
      processing.value = false
      canAudit.value = false
      canCancel.value = false
      tasks.value = tasks.value.map((task) => {
        if (task.taskId !== 2) {
          return task
        }
        return {
          ...task,
          auditStatus: 9,
          auditRecordHandlerNames: '当前用户',
          finishTime: nowText(),
          handleFlag: true,
          auditRemark: '发起人撤销'
        }
      })
      ElMessage.success('已撤销审批')
    })
    .catch(() => {})
}

/**
 * 打开评论弹窗
 * @param task 目标任务
 */
function openComment(task?: ApprovalTask) {
  const target = task || tasks.value[tasks.value.length - 1]
  activeCommentTaskId.value = target?.taskId
  commentDialogRef.value?.openDialog({
    payload: { taskId: target?.taskId }
  })
}

/**
 * 评论提交
 * @param content 评论内容
 * @param payload 业务数据
 */
async function handleCommentSubmit(content: string, payload: Record<string, any>) {
  await delay(400)
  const taskId = payload.taskId ?? activeCommentTaskId.value
  tasks.value = tasks.value.map((task) => {
    if (String(task.taskId) !== String(taskId)) {
      return task
    }
    return {
      ...task,
      commentList: [
        ...(task.commentList || []),
        {
          creatorName: '当前用户',
          createTime: nowText(),
          content
        }
      ]
    }
  })
}

onMounted(() => {
  if (route.query.audit === '1') {
    openAudit()
  }
  if (route.query.comment === '1') {
    openComment()
  }
})

defineOptions({ name: 'OfficeExpenseApproval' })
</script>

<style scoped>
.demo-page {
  width: 100%;
  height: 100%;
}

.expense-card {
  max-width: 1400px;
}

.expense-header {
  display: flex;
  flex-direction: row;
  align-items: center;
  justify-content: space-between;
  gap: 16px;
}

.expense-title {
  margin: 0;
  font-size: 16px;
  font-weight: 600;
  color: var(--el-text-color-primary);
}

.expense-subtitle {
  margin: 4px 0 0;
  font-size: 13px;
  color: var(--el-text-color-secondary);
}

.expense-actions {
  display: flex;
  align-items: center;
  gap: 8px;
}

.expense-body {
  display: flex;
  flex-direction: column;
  gap: 16px;
}

.expense-amount {
  font-weight: 600;
  color: var(--el-color-danger);
}

.expense-content {
  display: flex;
  flex-direction: row;
  gap: 16px;
  align-items: flex-start;
}

.expense-main {
  flex: 1 1 auto;
  min-width: 0;
}

.expense-side {
  flex: 0 0 360px;
}

.comment-card-header {
  display: flex;
  align-items: center;
  justify-content: space-between;
}

.comment-card-title {
  font-size: 14px;
  font-weight: 600;
  color: var(--el-text-color-primary);
}

@media (max-width: 1200px) {
  .expense-content {
    flex-direction: column;
  }

  .expense-side {
    flex-basis: auto;
    width: 100%;
  }
}
</style>
