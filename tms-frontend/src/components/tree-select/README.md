# TreeSelect 树选择

用于部门、组织、菜单、资产分类等层级数据的单选/多选。

## 快速开始

```vue
<template>
  <tree-select v-model="form.departmentId" :data="departmentTree" />
</template>

<script setup lang="ts">
import TreeSelect from '@/components/tree-select/TreeSelect.vue'

const departmentTree = [
  {
    id: 1,
    name: '杭州总部',
    children: [
      { id: 11, name: '调度中心', children: [{ id: 111, name: '城配组' }] },
      { id: 12, name: '财务部' }
    ]
  }
]
</script>
```

后端返回扁平 `parentId` 结构时，不用自己转树，传 `parent-key` 即可：

```vue
<tree-select v-model="form.deptId" :data="flatList" parent-key="parentId" />
```

## Props

| 属性 | 类型 | 默认 | 说明 |
| --- | --- | --- | --- |
| `modelValue` | `any` | - | 绑定值，多选为数组 |
| `data` | `TreeNode[]` | - | 树数据（支持扁平 + `parentKey`） |
| `nodeKey` | `string` | `id` | 节点唯一字段 |
| `labelKey` | `string` | `name` | 节点显示字段 |
| `childrenKey` | `string` | `children` | 子节点字段 |
| `parentKey` | `string` | - | 扁平数据的父级字段，传入后自动建树 |
| `multiple` | `boolean` | `false` | 多选 |
| `checkStrictly` | `boolean` | `false` | 父子不关联（可选父节点） |
| `onlyLeaf` | `boolean` | `false` | 只能选叶子节点 |
| `filterable` | `boolean` | `true` | 可筛选 |
| `clearable` | `boolean` | `true` | 可清空 |
| `disabled` | `boolean` | `false` | 禁用 |
| `defaultExpandAll` | `boolean` | `false` | 默认展开全部 |
| `load` | `(node, resolve) => void` | - | 懒加载方法，传入后自动开启 lazy |
| `placeholder` | `string` | - | 占位文本 |
| `width` | `string` | `100%` | 组件宽度 |

## 事件

`update:modelValue(value)`、`change(value, nodes)`：值 + 节点对象（多选为数组）。

## 暴露方法

`getTreeRef()`、`getCheckedNodes()`。

## 注意事项

- **懒加载 + 回显是最大的坑**：`el-tree-select` 懒加载模式下，只知道 ID 时不会自动展开父链，编辑页会显示空白。接入懒加载前，要么让后端提供"按 ID 查父链"的接口，要么先用全量树（数据量小时更稳）。
- 父节点是否可选由 `check-strictly` / `only-leaf` 决定，业务上"部门必须选到叶子"时用 `only-leaf`。
- 树数据的 `id` 类型要保持一致（全字符串或全数字），否则回显匹配不上。
