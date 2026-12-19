# RecipientPicker 接收范围选择器

## 1. 组件用途

`RecipientPicker` 用于选择公告、通知、消息的接收范围，支持：

- “员工 / 部门”两个页签
- 左侧树搜索和选择
- 右侧已选列表回显、单个移除、全部清空
- 弹窗模式和内联模式
- 静态数据或异步 loader 两种数据来源

对应原型：`smart-tms-admin-web/src/views/business/oa/notice/components/notice-form-visible-modal.vue` 及两个 transfer 子组件。

## 2. 引入组件

```ts
import RecipientPicker from '@/components/business/recipient-picker/RecipientPicker.vue'
import type {
  RecipientEmployee,
  RecipientItem,
  RecipientTreeNode
} from '@/components/business/recipient-picker/type'
```

## 3. 数据结构

### 3.1 已选接收范围

```ts
interface RecipientItem {
  dataId: string | number
  dataName: string
  dataType: number // 默认 1 员工，2 部门
}
```

### 3.2 部门树

```ts
const departmentTree = [
  {
    departmentId: 1,
    name: '零壹科技',
    children: [
      { departmentId: 11, name: '产品研发部' },
      { departmentId: 12, name: '运营中心' }
    ]
  }
]
```

### 3.3 员工列表

```ts
const employeeList = [
  { employeeId: 1, actualName: '张三', departmentId: 11 },
  { employeeId: 2, actualName: '李四', departmentId: 12 }
]
```

## 4. 基础示例（弹窗模式）

```vue
<template>
  <el-button type="primary" @click="openPicker">选择接收范围</el-button>

  <recipient-picker
    ref="pickerRef"
    v-model="selected"
    title="选择公告接收范围"
    :department-tree="departmentTree"
    :employee-list="employeeList"
    :height="380"
    @confirm="handleConfirm"
  />
</template>

<script setup lang="ts">
import { ref } from 'vue'
import RecipientPicker from '@/components/business/recipient-picker/RecipientPicker.vue'
import type { RecipientEmployee, RecipientItem, RecipientTreeNode } from '@/components/business/recipient-picker/type'

const pickerRef = ref()
const selected = ref<RecipientItem[]>([])

const departmentTree: RecipientTreeNode[] = [
  { departmentId: 1, name: '零壹科技', children: [{ departmentId: 11, name: '产品研发部' }] }
]

const employeeList: RecipientEmployee[] = [
  { employeeId: 1, actualName: '张三', departmentId: 11 }
]

function openPicker() {
  pickerRef.value?.openDialog()
}

function handleConfirm(items: RecipientItem[]) {
  console.log('确认选择', items)
}
</script>
```

## 5. 内联模式

```vue
<recipient-picker
  v-model="selected"
  inline
  :department-tree="departmentTree"
  :employee-list="employeeList"
/>
```

内联模式没有弹窗，直接渲染左右面板和底部的“清空 / 确定”按钮，适合嵌入表单或抽屉。

## 6. Props

| 参数 | 说明 | 类型 | 默认值 |
| --- | --- | --- | --- |
| `modelValue` | 已选接收范围，支持 `v-model` | `RecipientItem[]` | `[]` |
| `title` | 标题 | `string` | `选择接收范围` |
| `width` | 弹窗宽度 | `string \| number` | `900px` |
| `inline` | 是否使用内联模式 | `boolean` | `false` |
| `height` | 左右面板高度 | `string \| number` | `420` |
| `showSearch` | 是否显示搜索框 | `boolean` | `true` |
| `disabled` | 是否禁用 | `boolean` | `false` |
| `loading` | 外部加载状态 | `boolean` | `false` |
| `departmentTree` | 部门树 | `RecipientTreeNode[]` | `[]` |
| `employeeList` | 员工列表 | `RecipientEmployee[]` | `[]` |
| `employeeTree` | 已构建好的“部门 + 员工”树，优先级最高 | `RecipientTreeNode[]` | `[]` |
| `loadDepartmentTree` | 异步加载部门树 | `() => Promise<RecipientTreeNode[]>` | - |
| `loadEmployees` | 异步加载员工列表 | `() => Promise<RecipientEmployee[]>` | - |
| `dataTypeMap` | 类型枚举映射 | `{ employee: number; department: number }` | `{ employee: 1, department: 2 }` |
| `fieldNames` | 字段映射 | `RecipientFieldNames` | 见下文 |
| `employeeTabText` | 员工页签文字 | `string` | `选择员工` |
| `departmentTabText` | 部门页签文字 | `string` | `选择部门` |
| `selectedTitle` | 已选面板标题 | `string` | `已选范围` |
| `confirmText` | 确认按钮文字 | `string` | `确定` |
| `cancelText` | 取消按钮文字 | `string` | `取消` |
| `clearText` | 清空按钮文字 | `string` | `清空` |
| `emptyText` | 空数据文案 | `string` | `暂无数据` |
| `immediate` | 内联模式下是否自动加载数据 | `boolean` | `true` |
| `closeOnConfirm` | 确认后是否自动关闭弹窗 | `boolean` | `true` |

默认字段映射：

```ts
{
  departmentId: 'departmentId',
  departmentLabel: 'name',
  departmentChildren: 'children',
  employeeId: 'employeeId',
  employeeLabel: 'actualName',
  employeeDepartmentId: 'departmentId'
}
```

## 7. Events

| 事件 | 说明 | 参数 |
| --- | --- | --- |
| `update:modelValue` | 点击确认后回传已选项 | `items: RecipientItem[]` |
| `change` | 草稿选择变化（添加、移除、清空） | `items: RecipientItem[]` |
| `confirm` | 点击确认 | `items: RecipientItem[]` |
| `cancel` | 点击取消 | - |
| `open` | 弹窗打开 | - |
| `close` | 弹窗关闭 | - |

> 注意：弹窗模式下，添加/移除只会改变草稿，点击“确定”后才通过 `update:modelValue` 回传；点击“取消”会丢弃草稿。内联模式同样以“确定”为准。

## 8. 暴露方法

```ts
pickerRef.value.openDialog()
pickerRef.value.closeDialog()
pickerRef.value.getSelected()
pickerRef.value.setSelected([{ dataId: 11, dataName: '产品研发部', dataType: 2 }])
pickerRef.value.clear()
await pickerRef.value.reload()
```

| 方法 | 说明 |
| --- | --- |
| `openDialog(selected?)` | 打开弹窗，可传入初始已选项 |
| `closeDialog()` | 关闭弹窗 |
| `getSelected()` | 获取当前草稿已选项 |
| `setSelected(items)` | 设置当前草稿已选项 |
| `clear()` | 清空当前草稿 |
| `reload()` | 重新调用 loader 加载部门/员工数据 |

## 9. 使用建议

1. 部门接口和员工接口通常由页面传入 `loadDepartmentTree`、`loadEmployees`，组件不直接请求接口。
2. 如果页面已经构建好“部门 + 员工”树，直接传 `employeeTree`，避免重复构建。
3. 员工树节点建议带上 `__recipientType`、`__recipientId`、`__label` 字段；没有时组件会根据 `dataType`、`employeeId`、`departmentId` 自动判断。
4. 接收范围保存到后端时，通常提交 `[{ dataId, dataType }]`，`dataName` 用于回显。
