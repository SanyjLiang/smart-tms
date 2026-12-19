# PermissionTree 权限树

## 1. 组件用途

`PermissionTree` 用于展示“目录 → 菜单 → 按钮权限点”的权限树，支持回显已授权项、父子联动、关联菜单联动、全选/清空、展开/收起和保存事件。

适用场景：

- 角色管理中的“功能权限”授权
- 菜单功能配置
- 其他需要按树形结构勾选权限点的页面

对应原型：`smart-tms-admin-web/src/views/system/employee/role/components/role-menu/*`。

## 2. 引入组件

```ts
import PermissionTree from '@/components/business/permission-tree/PermissionTree.vue'
import type { PermissionKey, PermissionNode } from '@/components/business/permission-tree/type'
```

## 3. 数据结构

默认字段：

```ts
interface PermissionNode {
  menuId: number
  menuName: string
  menuType: 1 | 2 | 3 // 1 目录，2 菜单，3 按钮权限点
  parentId: number
  contextMenuId?: number
  children?: PermissionNode[]
}
```

字段不一致时，通过 `fieldNames` 映射：

```vue
<permission-tree
  :tree-data="treeData"
  :field-names="{
    id: 'id',
    label: 'name',
    children: 'children',
    parentId: 'parentId',
    type: 'type',
    contextMenuId: 'contextMenuId'
  }"
/>
```

## 4. 基础示例

```vue
<template>
  <permission-tree
    v-model="checkedKeys"
    :tree-data="menuTree"
    height="520px"
    @save="handleSave"
  />
</template>

<script setup lang="ts">
import { ref } from 'vue'
import PermissionTree from '@/components/business/permission-tree/PermissionTree.vue'
import type { PermissionKey } from '@/components/business/permission-tree/type'

const checkedKeys = ref<PermissionKey[]>([1, 11, 111])
const menuTree = [
  {
    menuId: 1,
    menuName: '企业办公',
    menuType: 1,
    parentId: 0,
    children: [
      {
        menuId: 11,
        menuName: '组织架构',
        menuType: 2,
        parentId: 1,
        children: [
          { menuId: 111, menuName: '新增部门', menuType: 3, parentId: 11 }
        ]
      }
    ]
  }
]

function handleSave(keys: PermissionKey[]) {
  console.log('保存权限', keys)
}
</script>
```

## 5. Props

| 参数 | 说明 | 类型 | 默认值 |
| --- | --- | --- | --- |
| `treeData` | 权限树数据 | `PermissionNode[]` | `[]` |
| `modelValue` | 已选权限主键，支持 `v-model` | `PermissionKey[]` | `[]` |
| `fieldNames` | 字段映射 | `PermissionFieldNames` | 见上文 |
| `pointType` | 权限点类型值，默认 `3`；也可传判断函数 | `string \| number \| ((node) => boolean)` | `3` |
| `disabled` | 是否整体禁用 | `boolean` | `false` |
| `showToolbar` | 是否显示顶部工具栏 | `boolean` | `true` |
| `showSearch` | 是否显示搜索框 | `boolean` | `true` |
| `showSave` | 是否显示保存按钮 | `boolean` | `true` |
| `defaultExpandAll` | 是否默认展开全部 | `boolean` | `true` |
| `linkParent` | 勾选子节点时是否自动勾选父节点 | `boolean` | `true` |
| `linkContextMenu` | 勾选节点时是否自动勾选关联菜单 | `boolean` | `true` |
| `unlinkContextMenu` | 取消勾选时是否同步取消关联菜单 | `boolean` | `false` |
| `checkStrictly` | 严格模式，只勾选当前节点，不做任何联动 | `boolean` | `false` |
| `loading` | 加载状态 | `boolean` | `false` |
| `height` | 树区域最大高度 | `string \| number` | `520px` |
| `emptyText` | 空数据文案 | `string` | `暂无权限数据` |
| `saveText` | 保存按钮文字 | `string` | `保存` |
| `selectAllText` | 全选按钮文字 | `string` | `全选` |
| `clearText` | 清空按钮文字 | `string` | `清空` |

## 6. 联动规则

组件默认还原原型语义：

1. 勾选一个节点：选中该节点 + 所有子节点 + 所有权限点。
2. `linkParent = true` 时：自动勾选所有上级节点。
3. `linkContextMenu = true` 时：如果节点有 `contextMenuId`，自动勾选关联菜单。
4. 取消勾选：取消该节点 + 所有子节点；`unlinkContextMenu = true` 时同步取消关联菜单。
5. `checkStrictly = true` 时：只勾选/取消当前节点，不做父子、上级、关联菜单联动。

## 7. Events

| 事件 | 说明 | 参数 |
| --- | --- | --- |
| `update:modelValue` | 已选权限变化 | `keys: PermissionKey[]` |
| `change` | 已选权限变化，附带触发节点 | `(keys, node?, checked?)` |
| `save` | 点击保存 | `keys: PermissionKey[]` |

## 8. Slots

| 插槽 | 说明 | 作用域参数 |
| --- | --- | --- |
| `header` | 搜索框区域 | `{ checkedKeys, selectAll, clear, save }` |
| `toolbar` | 工具栏按钮区域 | 同上 |
| `node` | 自定义节点内容 | `{ data, checked }` |
| `footer` | 底部统计区域 | `{ checkedKeys, checkedCount }` |

## 9. 暴露方法

```ts
permissionTreeRef.value.getCheckedKeys()
permissionTreeRef.value.setCheckedKeys([1, 11, 111])
permissionTreeRef.value.selectAll()
permissionTreeRef.value.clear()
permissionTreeRef.value.expandAll()
permissionTreeRef.value.collapseAll()
```

## 10. 注意事项

1. 组件不请求接口，`treeData` 和已选权限由页面传入。
2. `modelValue` 中包含菜单主键和权限点主键，保存时直接提交给后端即可。
3. 权限点默认按 `menuType === 3` 判断；如果后端枚举不同，请设置 `pointType`。
4. 权限点会以内联复选框的形式显示在父菜单下面，不会单独占一层树节点。
5. 组件默认要求至少选择一项才能保存；如果业务允许空权限，请在页面自行处理 `save` 事件。
