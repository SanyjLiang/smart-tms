# AuditDialog 通用审核弹窗

## 1. 组件用途

`AuditDialog` 用于费用审批、运单审核、批量审核等通用审核场景，提供：

- 审核结果单选（通过 / 驳回，可自定义）
- 审核备注
- 驳回时备注必填
- 异步提交 loading
- 防止重复提交
- 单条 / 批量模式
- 提交数据携带业务字段

对应原型：

- `smart-tms-admin-web/src/components/audit-modal/index.vue`
- `smart-tms-admin-web/src/components/flow-audit/index.vue`
- `smart-tms-admin-web/src/views/business/car-cost/cost-review/components/audit-modal.vue`

## 2. 引入组件

```ts
import AuditDialog from '@/components/business/audit-dialog/AuditDialog.vue'
import type { AuditPayload, AuditResultOption } from '@/components/business/audit-dialog/type'
```

## 3. 基础示例

```vue
<template>
  <el-button type="primary" @click="openAudit">审核费用</el-button>

  <audit-dialog
    ref="auditDialogRef"
    title="费用审核"
    :results="results"
    :submit-handler="handleSubmit"
  />
</template>

<script setup lang="ts">
import { ref } from 'vue'
import AuditDialog from '@/components/business/audit-dialog/AuditDialog.vue'
import type { AuditPayload, AuditResultOption } from '@/components/business/audit-dialog/type'

const auditDialogRef = ref()

const results: AuditResultOption[] = [
  { value: 3, label: '审核通过' },
  { value: 4, label: '审核驳回', requireRemark: true }
]

function openAudit() {
  auditDialogRef.value?.openDialog({
    mode: 'single',
    count: 1,
    defaultStatus: 3,
    payload: {
      tabulationId: 'FY20261121001'
    }
  })
}

async function handleSubmit(payload: AuditPayload) {
  // 模拟接口请求
  await new Promise((resolve) => setTimeout(resolve, 600))
  console.log('提交审核', payload)
}
</script>
```

## 4. Props

| 参数 | 说明 | 类型 | 默认值 |
| --- | --- | --- | --- |
| `title` | 弹窗标题 | `string` | `审核` |
| `width` | 弹窗宽度 | `string \| number` | `560px` |
| `results` | 审核结果选项 | `AuditResultOption[]` | 通过 / 驳回 |
| `auditStatusKey` | 审核结果字段名 | `string` | `auditStatus` |
| `remarkKey` | 审核备注字段名 | `string` | `auditRemark` |
| `remarkLabel` | 备注标签 | `string` | `审核备注` |
| `remarkPlaceholder` | 备注占位文字 | `string` | `请输入审核备注` |
| `showRemark` | 是否显示备注 | `boolean` | `true` |
| `remarkRequired` | 是否所有结果都必须填写备注 | `boolean` | `false` |
| `remarkRows` | 备注输入框行数 | `number` | `4` |
| `submitText` | 提交按钮文字 | `string` | `提交` |
| `cancelText` | 取消按钮文字 | `string` | `取消` |
| `submitLoading` | 外部控制提交中状态 | `boolean` | `false` |
| `defaultStatus` | 默认审核结果 | `string \| number` | - |
| `basePayload` | 基础提交数据 | `Record<string, any>` | `{}` |
| `submitHandler` | 异步提交方法 | `(payload) => Promise<void> \| void` | - |

`AuditResultOption`：

```ts
interface AuditResultOption {
  value: string | number
  label: string
  requireRemark?: boolean
  description?: string
}
```

## 5. Events

| 事件 | 说明 | 参数 |
| --- | --- | --- |
| `submit` | 点击提交 | `payload: AuditPayload` |
| `success` | 提交成功 | `payload: AuditPayload` |
| `error` | 提交失败 | `error: unknown` |
| `cancel` | 取消 | - |
| `open` | 弹窗打开 | - |
| `close` | 弹窗关闭 | - |

`AuditPayload` 至少包含：

```ts
{
  auditStatus: string | number
  auditRemark: string
  mode: 'single' | 'batch'
  count: number
  // 以及 openDialog 时传入的 payload 字段
}
```

## 6. Slots

| 插槽 | 说明 | 作用域参数 |
| --- | --- | --- |
| `default` | 审核表单中的扩展字段 | `{ form, mode, count }` |
| `result-extra` | 审核结果下方扩展内容 | `{ form, mode }` |

## 7. 暴露方法

```ts
auditDialogRef.value.openDialog({
  mode: 'batch',
  count: 5,
  defaultStatus: 3,
  payload: { tabulationIdList: [1, 2, 3, 4, 5] }
})
auditDialogRef.value.closeDialog()
auditDialogRef.value.getPayload()
auditDialogRef.value.setLoading(true)
```

| 方法 | 说明 |
| --- | --- |
| `openDialog(options?)` | 打开弹窗 |
| `closeDialog(force?)` | 关闭弹窗，`force = true` 可强制关闭 |
| `getPayload()` | 获取当前表单数据 |
| `setLoading(loading)` | 设置提交中状态，适合在 `@submit` 中自行控制异步 |

## 8. 使用建议

1. 推荐使用 `submitHandler` 处理异步提交，组件会自动展示 loading、成功提示、失败提示，并在成功后关闭弹窗。
2. 如果页面需要在 `@submit` 中自行请求接口，可以调用 `setLoading(true/false)` 控制按钮状态，成功后再调用 `closeDialog(true)`。
3. 驳回备注必填通过 `results` 中的 `requireRemark: true` 控制，默认驳回项已开启。
4. 批量审核时，通过 `openDialog({ mode: 'batch', count, payload: { idList } })` 传入批量 ID 列表。
5. 组件不会直接调用业务接口，审核接口由页面通过 `submitHandler` 提供。
