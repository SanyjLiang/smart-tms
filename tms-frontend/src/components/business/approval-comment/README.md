# ApprovalComment 审批评论

## 1. 组件用途

本目录包含两个组件：

- `ApprovalComment.vue`：评论列表，用于审批时间轴内嵌评论，或单独展示评论记录
- `ApprovalCommentDialog.vue`：发表评论弹窗，支持校验、字数限制、异步提交

对应原型：

- `smart-tms-admin-web/src/components/flow-comment/index.vue`（评论弹窗）
- `smart-tms-admin-web/src/components/flow-task-list/task-comment.vue`（评论气泡）

## 2. 引入组件

```ts
import ApprovalComment from '@/components/business/approval-comment/ApprovalComment.vue'
import ApprovalCommentDialog from '@/components/business/approval-comment/ApprovalCommentDialog.vue'
import type {
  ApprovalCommentItem,
  ApprovalCommentDialogOpenOptions
} from '@/components/business/approval-comment/type'
```

## 3. 评论列表

### 3.1 基础示例

```vue
<template>
  <approval-comment
    :comments="comments"
    show-header
    title="全部评论"
    :max-height="320"
  />
</template>

<script setup lang="ts">
import ApprovalComment from '@/components/business/approval-comment/ApprovalComment.vue'
import type { ApprovalCommentItem } from '@/components/business/approval-comment/type'

const comments: ApprovalCommentItem[] = [
  {
    creatorName: '李四',
    createTime: '2026-11-21 09:30:00',
    content: '请补充一下本次差旅的行程单。'
  }
]
</script>
```

### 3.2 Props

| 参数 | 说明 | 类型 | 默认值 |
| --- | --- | --- | --- |
| `comments` | 评论数据 | `ApprovalCommentItem[]` | `[]` |
| `fieldNames` | 字段映射 | `ApprovalCommentFieldNames` | 见下文 |
| `showHeader` | 是否显示列表头部 | `boolean` | `false` |
| `title` | 列表标题 | `string` | `评论` |
| `emptyText` | 空数据文案 | `string` | `暂无评论` |
| `compact` | 是否使用紧凑气泡样式（限制最大宽度） | `boolean` | `true` |
| `maxHeight` | 最大高度 | `string \| number` | - |

默认字段映射：

```ts
{
  creator: 'creatorName',
  time: 'createTime',
  content: 'content'
}
```

### 3.3 Slots

| 插槽 | 说明 | 作用域参数 |
| --- | --- | --- |
| `comment` | 自定义单条评论内容 | `{ item, index }` |

## 4. 评论弹窗

### 4.1 基础示例

```vue
<template>
  <el-button type="primary" @click="openComment">发表评论</el-button>

  <approval-comment-dialog
    ref="commentDialogRef"
    title="审批评论"
    :submit-handler="handleSubmit"
  />
</template>

<script setup lang="ts">
import { ref } from 'vue'
import ApprovalCommentDialog from '@/components/business/approval-comment/ApprovalCommentDialog.vue'

const commentDialogRef = ref()

function openComment() {
  commentDialogRef.value?.openDialog({
    payload: { taskId: 2 }
  })
}

async function handleSubmit(content: string, payload: Record<string, any>) {
  // 模拟接口请求
  await new Promise((resolve) => setTimeout(resolve, 400))
  console.log('提交评论', content, payload)
}
</script>
```

### 4.2 Props

| 参数 | 说明 | 类型 | 默认值 |
| --- | --- | --- | --- |
| `title` | 弹窗标题 | `string` | `评论` |
| `width` | 弹窗宽度 | `string \| number` | `560px` |
| `placeholder` | 输入框占位文字 | `string` | `请输入评论` |
| `rows` | 输入框行数 | `number` | `4` |
| `maxLength` | 最大字数 | `number` | `500` |
| `required` | 是否必填 | `boolean` | `true` |
| `submitText` | 提交按钮文字 | `string` | `提交` |
| `cancelText` | 取消按钮文字 | `string` | `取消` |
| `defaultContent` | 默认评论内容 | `string` | `''` |
| `submitLoading` | 外部控制提交中状态 | `boolean` | `false` |
| `submitHandler` | 异步提交方法 | `(content, payload) => Promise<void> \| void` | - |

### 4.3 Events

| 事件 | 说明 | 参数 |
| --- | --- | --- |
| `submit` | 点击提交 | `(content, payload)` |
| `success` | 提交成功 | `(content, payload)` |
| `error` | 提交失败 | `error: unknown` |
| `cancel` | 取消 | - |
| `open` | 弹窗打开 | - |
| `close` | 弹窗关闭 | - |

### 4.4 Slots

| 插槽 | 说明 | 作用域参数 |
| --- | --- | --- |
| `default` | 评论输入框下方的扩展内容 | `{ form }` |

### 4.5 暴露方法

```ts
commentDialogRef.value.openDialog({ content: '默认内容', payload: { taskId: 2 } })
commentDialogRef.value.closeDialog()
commentDialogRef.value.getContent()
commentDialogRef.value.setLoading(true)
```

| 方法 | 说明 |
| --- | --- |
| `openDialog(options?)` | 打开弹窗，可传入初始内容和业务数据 |
| `closeDialog(force?)` | 关闭弹窗，`force = true` 可强制关闭 |
| `getContent()` | 获取当前评论内容 |
| `setLoading(loading)` | 设置提交中状态 |

## 5. 使用建议

1. 评论列表只负责展示，不请求接口；数据由页面查询后传入。
2. 评论弹窗推荐使用 `submitHandler`，组件会自动处理 loading、成功提示和关闭。
3. 时间轴组件 `ApprovalTimeline` 已经内置评论列表，通常不需要单独再放一个 `ApprovalComment`；只有在页面需要“全部评论”独立区域时才单独使用。
4. `payload` 可以携带 `taskId`、`instanceId` 等业务字段，提交时原样回传。
