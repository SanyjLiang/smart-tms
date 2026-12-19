# DataScopeEditor 数据范围编辑器

## 1. 组件用途

`DataScopeEditor` 用于给角色配置不同业务单据的“数据查看范围”，例如：

- 运单：本人 / 本部门 / 本部门及下级 / 全部
- 费用单：本人 / 本部门 / 全部
- 报销单：本人 / 本部门及下级

对应原型：`smart-tms-admin-web/src/views/system/employee/role/components/role-data-scope/index.vue`。

组件只负责展示和收集配置，不直接调用接口。

## 2. 引入组件

```ts
import DataScopeEditor from '@/components/business/data-scope-editor/DataScopeEditor.vue'
import type {
  DataScopeOption,
  DataScopeValue
} from '@/components/business/data-scope-editor/type'
```

## 3. 数据结构

```ts
interface DataScopeOption {
  dataScopeType: number
  dataScopeTypeName: string
  dataScopeTypeDesc?: string
  viewTypeList: Array<{
    viewType: number
    viewTypeName: string
  }>
}

interface DataScopeValue {
  dataScopeType: number
  viewType: number
}
```

## 4. 基础示例

```vue
<template>
  <data-scope-editor
    v-model="dataScopeValues"
    :scope-list="dataScopeList"
    require-all
    @save="handleSave"
  />
</template>

<script setup lang="ts">
import { ref } from 'vue'
import DataScopeEditor from '@/components/business/data-scope-editor/DataScopeEditor.vue'
import type { DataScopeOption, DataScopeValue } from '@/components/business/data-scope-editor/type'

const dataScopeList: DataScopeOption[] = [
  {
    dataScopeType: 1,
    dataScopeTypeName: '运单',
    dataScopeTypeDesc: '控制运单列表和运单详情的查看范围',
    viewTypeList: [
      { viewType: 1, viewTypeName: '本人' },
      { viewType: 2, viewTypeName: '本部门' },
      { viewType: 3, viewTypeName: '本部门及下级' },
      { viewType: 4, viewTypeName: '全部' }
    ]
  }
]

const dataScopeValues = ref<DataScopeValue[]>([{ dataScopeType: 1, viewType: 2 }])

function handleSave(values: DataScopeValue[]) {
  console.log('保存数据范围', values)
}
</script>
```

## 5. Props

| 参数 | 说明 | 类型 | 默认值 |
| --- | --- | --- | --- |
| `modelValue` | 已配置数据范围，支持 `v-model` | `DataScopeValue[]` | `[]` |
| `scopeList` | 系统支持的数据范围配置 | `DataScopeOption[]` | `[]` |
| `fieldNames` | 字段映射 | `DataScopeFieldNames` | 见下文 |
| `disabled` | 是否禁用 | `boolean` | `false` |
| `loading` | 加载状态 | `boolean` | `false` |
| `showToolbar` | 是否显示工具栏 | `boolean` | `true` |
| `showTitle` | 是否显示标题 | `boolean` | `false` |
| `title` | 标题文字 | `string` | `数据范围配置` |
| `requireAll` | 是否要求每类业务单据都必须选择 | `boolean` | `false` |
| `showRefresh` | 是否显示刷新按钮 | `boolean` | `true` |
| `showSave` | 是否显示保存按钮 | `boolean` | `true` |
| `saveText` | 保存按钮文字 | `string` | `保存` |
| `refreshText` | 刷新按钮文字 | `string` | `刷新` |
| `emptyText` | 空数据文案 | `string` | `暂无数据范围配置` |
| `maxHeight` | 表格最大高度 | `string \| number` | - |

默认字段映射：

```ts
{
  type: 'dataScopeType',
  typeName: 'dataScopeTypeName',
  desc: 'dataScopeTypeDesc',
  viewList: 'viewTypeList',
  viewValue: 'viewType',
  viewLabel: 'viewTypeName'
}
```

## 6. Events

| 事件 | 说明 | 参数 |
| --- | --- | --- |
| `update:modelValue` | 配置值变化 | `values: DataScopeValue[]` |
| `change` | 配置值变化 | `values: DataScopeValue[]` |
| `save` | 点击保存 | `values: DataScopeValue[]` |
| `refresh` | 点击刷新 | - |

## 7. Slots

| 插槽 | 说明 | 作用域参数 |
| --- | --- | --- |
| `header` | 工具栏左侧 | `{ value, save, refresh }` |
| `toolbar` | 工具栏按钮区域 | `{ value, save, refresh, reset }` |
| `footer` | 底部统计区域 | `{ value, validation }` |

## 8. 暴露方法

```ts
dataScopeRef.value.getValue()
dataScopeRef.value.setValue([{ dataScopeType: 1, viewType: 4 }])
dataScopeRef.value.reset()
dataScopeRef.value.validate() // { valid: boolean, missing: Array<string | number> }
```

## 9. 注意事项

1. `scopeList` 通常来自后端“获取系统支持的数据范围”接口，组件不负责请求。
2. 保存时只回传已选择的范围；未选择的业务单据不会出现在 `values` 中。
3. `requireAll = true` 时，点击保存会校验是否所有业务单据都已选择。
4. 每行单选组是纵向排列的，适合选项较多的场景。
