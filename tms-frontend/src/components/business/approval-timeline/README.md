# ApprovalTimeline 审批时间轴

## 1. 组件用途

`ApprovalTimeline` 用于展示审批流程节点，支持：

- 发起、审核、条件网关、抄送等节点
- 审核状态标签（待审核 / 审核中 / 审核通过 / 审核驳回 / 已撤销）
- 处理人、处理时间、审核备注
- 节点内嵌评论列表
- 审核、撤销、评论操作入口

对应原型：`smart-tms-admin-web/src/components/flow-task-list/index.vue` 和 `task-comment.vue`。

## 2. 引入组件

```ts
import ApprovalTimeline from '@/components/business/approval-timeline/ApprovalTimeline.vue'
import type { ApprovalTask } from '@/components/business/approval-timeline/type'
```

## 3. 数据结构

```ts
interface ApprovalTask {
  taskId: number
  taskType: 1 | 2 | 3 | 4 // 1 发起，2 审核，3 条件网关，4 抄送
  auditStatus?: number // 1 待审核，2 审核中，3 通过，4 驳回，5 已抄送，9 已撤销
  handlerNames?: string
  auditRecordHandlerNames?: string
  finishTime?: string
  createTime?: string
  auditRemark?: string
  handleFlag?: boolean
  commentList?: Array<{
    creatorName: string
    createTime: string
    content: string
  }>
}
```

## 4. 基础示例

```vue
<template>
  <approval-timeline
    :tasks="tasks"
    title="费用审批流程"
    :can-audit="canAudit"
    :can-cancel="canCancel"
    :processing="processing"
    @audit="handleAudit"
    @cancel="handleCancel"
    @comment="handleComment"
  />
</template>

<script setup lang="ts">
import { ref } from 'vue'
import ApprovalTimeline from '@/components/business/approval-timeline/ApprovalTimeline.vue'
import type { ApprovalTask } from '@/components/business/approval-timeline/type'

const canAudit = ref(true)
const canCancel = ref(true)
const processing = ref(true)

const tasks = ref<ApprovalTask[]>([
  {
    taskId: 1,
    taskType: 1,
    handlerNames: '张三',
    finishTime: '2026-11-21 09:10:00',
    handleFlag: true
  },
  {
    taskId: 2,
    taskType: 2,
    auditStatus: 2,
    handlerNames: '李四（财务主管）',
    handleFlag: false
  }
])

function handleAudit(task?: ApprovalTask) {
  console.log('审核', task)
}

function handleCancel(task?: ApprovalTask) {
  console.log('撤销', task)
}

function handleComment(task?: ApprovalTask) {
  console.log('评论', task)
}
</script>
```

## 5. Props

| 参数 | 说明 | 类型 | 默认值 |
| --- | --- | --- | --- |
| `tasks` | 审批任务列表 | `ApprovalTask[]` | `[]` |
| `title` | 标题 | `string` | - |
| `showCard` | 是否使用卡片样式 | `boolean` | `true` |
| `loading` | 加载状态 | `boolean` | `false` |
| `canAudit` | 是否显示审核按钮 | `boolean` | `false` |
| `canCancel` | 是否显示撤销按钮 | `boolean` | `false` |
| `showActions` | 是否显示底部操作区 | `boolean` | `true` |
| `showComment` | 是否显示评论按钮和评论列表 | `boolean` | `true` |
| `processing` | 流程是否处理中 | `boolean` | `false` |
| `emptyText` | 空数据文案 | `string` | `暂无审批记录` |
| `fieldNames` | 字段映射 | `ApprovalTimelineFieldNames` | 见下文 |
| `auditStatusMap` | 审核状态展示映射 | `Record<string, ApprovalStatusOption>` | 内置 |
| `taskTypeMap` | 任务类型展示映射 | `Record<string, ApprovalTaskTypeOption>` | 内置 |
| `commentProps` | 透传给 `ApprovalComment` 的属性 | `Partial<ApprovalCommentProps>` | `{}` |

默认字段映射：

```ts
{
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
}
```

## 6. Events

| 事件 | 说明 | 参数 |
| --- | --- | --- |
| `audit` | 点击审核 | `task?: ApprovalTask` |
| `cancel` | 点击撤销 | `task?: ApprovalTask` |
| `comment` | 点击评论 | `task?: ApprovalTask` |
| `refresh` | 调用 `reload()` 时触发 | - |

## 7. Slots

| 插槽 | 说明 | 作用域参数 |
| --- | --- | --- |
| `header` | 卡片标题区域 | `{ tasks, activeTask }` |
| `header-extra` | 标题右侧扩展 | `{ tasks, activeTask }` |
| `task` | 自定义节点内容 | `{ task, index, status, taskType }` |
| `actions` | 自定义底部操作区 | `{ task, audit, cancel, comment }` |

## 8. 暴露方法

```ts
timelineRef.value.reload()
timelineRef.value.getActiveTask()
```

| 方法 | 说明 |
| --- | --- |
| `reload()` | 触发 `refresh` 事件，由页面重新查询流程 |
| `getActiveTask()` | 获取当前操作任务（优先第一个未处理节点） |

## 9. 使用建议

1. 组件不直接查询流程接口，`tasks` 由页面查询后传入。
2. 未处理节点使用空心时间轴圆点，已处理节点使用实心圆点。
3. 审核状态和任务类型的文案可以通过 `auditStatusMap`、`taskTypeMap` 覆盖，适配不同业务的枚举。
4. 节点内评论默认使用 `ApprovalComment` 展示，可通过 `commentProps` 调整空文案、字段映射等。
5. 审核弹窗建议配合 `AuditDialog` 使用，评论弹窗建议配合 `ApprovalCommentDialog` 使用。
