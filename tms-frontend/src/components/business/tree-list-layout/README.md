# TreeListLayout 树列表联动布局

## 1. 组件用途

`TreeListLayout` 提供“左侧树 + 右侧内容”的通用布局，适合组织架构、角色管理、帮助文档目录、资产分类等页面。

组件只负责：

- 左侧树的展示、搜索、选中、折叠
- 把当前选中的节点通过 `v-model` 和 `node-click` 告诉页面
- 给右侧内容提供默认插槽和选中节点上下文

组件不负责：

- 右侧列表的查询和分页
- 部门、角色、资产等业务接口
- 新增/编辑/删除等业务操作

右侧内容由页面使用 `MySearch`、`MyTable` 或自定义内容自行组合。

## 2. 引入组件

```ts
import TreeListLayout from '@/components/business/tree-list-layout/TreeListLayout.vue'
```

## 3. 基础示例

```vue
<template>
  <tree-list-layout
    v-model="selectedDepartmentId"
    height="640px"
    tree-title="组织架构"
    node-key="departmentId"
    :tree-data="departmentTree"
    :field-names="{ label: 'name', children: 'children' }"
    @node-click="handleNodeClick"
  >
    <template #header="{ selectedNode }">
      <h3>{{ selectedNode?.name || '部门人员' }}</h3>
    </template>

    <template #default="{ selectedNode }">
      <my-search ... />
      <my-table ... />
    </template>
  </tree-list-layout>
</template>

<script setup lang="ts">
import { ref } from 'vue'
import TreeListLayout from '@/components/business/tree-list-layout/TreeListLayout.vue'

const selectedDepartmentId = ref<number | null>(null)
const departmentTree = [
  {
    departmentId: 1,
    name: '零壹科技',
    children: [{ departmentId: 11, name: '产品研发部' }]
  }
]

function handleNodeClick(node: any, key: number | null) {
  console.log('当前部门', node, key)
}
</script>
```

## 4. Props

| 参数 | 说明 | 类型 | 默认值 |
| --- | --- | --- | --- |
| `treeData` | 树数据 | `TreeListNode[]` | `[]` |
| `nodeKey` | 树节点主键字段 | `string` | `id` |
| `fieldNames` | 字段映射，默认 `{ label: 'name', children: 'children', disabled: 'disabled' }` | `TreeListFieldNames` | - |
| `title` | 右侧内容区标题 | `string` | - |
| `treeTitle` | 左侧树标题 | `string` | `组织架构` |
| `treeWidth` | 左侧树宽度 | `string \| number` | `260` |
| `height` | 整体高度 | `string \| number` | `100%` |
| `showSearch` | 是否显示树搜索框 | `boolean` | `true` |
| `searchPlaceholder` | 搜索框占位文字 | `string` | `请输入关键字` |
| `showRefresh` | 是否显示刷新按钮 | `boolean` | `true` |
| `loading` | 树加载状态 | `boolean` | `false` |
| `defaultExpandAll` | 是否默认展开全部 | `boolean` | `true` |
| `autoSelectFirst` | 没有选中项时是否自动选中第一个节点 | `boolean` | `true` |
| `modelValue` | 当前选中的树节点主键，支持 `v-model` | `string \| number \| null` | `null` |
| `defaultSelectedKey` | 初始选中主键 | `string \| number \| null` | `null` |
| `emptyText` | 空数据文案 | `string` | `暂无数据` |
| `treeEmptyText` | 树空数据文案（兼容旧命名） | `string` | `暂无数据` |
| `filterNode` | 自定义树节点过滤方法 | `(value, data) => boolean` | - |
| `collapsible` | 是否允许折叠左侧树 | `boolean` | `true` |
| `defaultCollapsed` | 是否默认折叠左侧树 | `boolean` | `false` |

## 5. Events

| 事件 | 说明 | 参数 |
| --- | --- | --- |
| `update:modelValue` | 选中节点主键变化 | `key: string \| number \| null` |
| `node-click` | 点击树节点 | `(node, key)` |
| `search` | 搜索关键字变化 | `keyword: string` |
| `refresh` | 点击刷新按钮 | - |
| `collapse-change` | 左侧树折叠状态变化 | `collapsed: boolean` |

## 6. Slots

| 插槽 | 说明 | 作用域参数 |
| --- | --- | --- |
| `tree-header` | 左侧树标题区 | `{ selectedNode, selectedKey }` |
| `tree-extra` | 左侧树标题区右侧扩展 | `{ selectedNode, selectedKey }` |
| `tree-node` | 自定义树节点内容 | `{ node, data }` |
| `header` | 右侧内容区标题 | `{ selectedNode, selectedKey }` |
| `default` | 右侧内容区 | `{ selectedNode, selectedKey }` |
| `footer` | 右侧内容区底部 | `{ selectedNode, selectedKey }` |

## 7. 暴露方法

通过组件 `ref` 调用：

```ts
treeLayoutRef.value.getSelectedKey()
treeLayoutRef.value.getSelectedNode()
treeLayoutRef.value.setSelectedKey(11)
treeLayoutRef.value.filter('研发')
treeLayoutRef.value.getTreeInstance()
```

| 方法 | 说明 |
| --- | --- |
| `getSelectedKey()` | 获取当前选中主键 |
| `getSelectedNode()` | 获取当前选中节点数据 |
| `setSelectedKey(key)` | 设置选中主键，并同步树高亮 |
| `filter(keyword)` | 按关键字过滤树 |
| `getTreeInstance()` | 获取 `el-tree` 实例 |

## 8. 注意事项

1. `autoSelectFirst` 默认开启，首次加载会自动选中第一个节点，并通过 `update:modelValue` 通知页面。
2. 组件不请求业务接口，树数据通过 `treeData` 传入；异步加载请在页面完成后再赋值。
3. 右侧列表的查询条件、分页、加载状态由页面负责。
4. 树节点字段不是 `name` / `children` 时，通过 `fieldNames` 映射。
