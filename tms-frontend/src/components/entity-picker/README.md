# EntityPickerModal 实体选择弹窗

用于"从列表里挑数据"的场景：多条件查询、分页、跨页勾选、确认后回传 ID 和完整对象。

典型使用：订单选货主、调度选司机/车辆、选择运单。

## 快速开始

```vue
<template>
  <section>
    <el-button type="primary" @click="pickerRef?.open(selectedRows)">
      选择货主（已选 {{ selectedIds.length }}）
    </el-button>
    <entity-picker-modal
      ref="pickerRef"
      v-model="selectedIds"
      :columns="columns"
      :load-data="loadShipperPage"
      :search-items="searchItems"
      title="选择货主"
      @confirm="handleConfirm"
    />
  </section>
</template>

<script setup lang="ts">
import { reactive, ref } from 'vue'
import EntityPickerModal from '@/components/entity-picker/EntityPickerModal.vue'
import type { MyTableColumn } from '@/components/mytable/type'
import type { MyFormItemAttr } from '@/components/myform/type'

const pickerRef = ref<any>()
const selectedIds = ref<any[]>([])
const selectedRows = ref<Record<string, any>[]>([])

const columns = reactive<MyTableColumn[]>([
  { label: '货主全称', prop: 'name', 'min-width': 220 },
  { label: '简称', prop: 'shortName', width: '140px' }
])

const searchItems = reactive<MyFormItemAttr[]>([
  { type: 'input', prop: 'keyword', label: '关键字', fprops: { placeholder: '全称/简称' } }
])

/** 必须返回统一分页结构：pageIndex / pageSize / total / rows */
const loadShipperPage = (query: Record<string, any>) => listShippers(query)

function handleConfirm(ids: any[], rows: Record<string, any>[]) {
  selectedIds.value = ids
  selectedRows.value = rows
}
</script>
```

## Props

| 属性 | 类型 | 默认 | 说明 |
| --- | --- | --- | --- |
| `modelValue` | `any` | - | 已选值：多选为数组，单选为单值 |
| `multiple` | `boolean` | `true` | 是否多选 |
| `rowKey` | `string` | `id` | 行唯一键，跨页选择依赖它 |
| `columns` | `MyTableColumn[]` | - | 表格列 |
| `loadData` | `(query) => Promise<PageDTO>` | - | 查询方法，返回 `pageIndex/pageSize/total/rows` |
| `defaultQuery` | `object` | - | 默认查询条件 |
| `searchItems` | `MyFormItemAttr[]` | - | 搜索字段，内部复用 `MySearch` |
| `initialRows` | `object[]` | - | 初始已选对象，仅用于显示 |
| `title` | `string` | `选择数据` | 弹窗标题 |
| `width` | `string` | `70vw` | 弹窗宽度 |
| `pageSize` | `number` | `10` | 每页条数 |
| `max` | `number` | `0` | 最多可选数量，0 不限制 |
| `confirmText` / `cancelText` | `string` | 确定 / 取消 | 按钮文字 |
| `tableAttr` | `MyTableAttr` | - | 表格附加属性 |

## 事件

| 事件 | 参数 | 说明 |
| --- | --- | --- |
| `update:modelValue` | `ids \| id` | 确认后同步值 |
| `confirm` | `ids, rows` | 确认选择，回传主键与完整行数据 |
| `cancel` | - | 取消 |

## 暴露方法

| 方法 | 说明 |
| --- | --- |
| `open(rows?)` | 打开弹窗，`rows` 用于回显已选对象 |
| `close()` | 关闭 |
| `refresh()` | 按当前条件刷新 |

## 跨页选择如何保证正确

1. 内部用 `Map<rowKey, row>` 保存选择池，翻页只改变当前页展示，不改变选择池。
2. 每次数据加载完成后，按选择池回填当前页的勾选框，所以翻回上一页勾选仍在。
3. `selection-change` 只用于同步**当前页**的选择状态：当前页新增的加入池、取消的从池中移除，不会误删其他页的选择。
4. 单选模式下隐藏勾选列，点击整行即选中，确认时只返回一个值。

## 注意事项

- `loadData` 返回结构必须是 `pageIndex / pageSize / total / rows`；后端字段不同请在 API 层适配，不要在组件里改。
- `rowKey` 必须稳定且唯一，否则跨页选择会串行。
- 弹窗关闭只清理表格勾选状态，不清空选择池；重开时按 `modelValue` 重新回显。
- 搜索字段复用 `MyForm` 的 `item` 配置，所以在搜索栏里也能直接用 `enum` / `dict` 等控件。
