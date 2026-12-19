import type { TreeInstance } from 'element-plus'

/** 权限主键类型 */
export type PermissionKey = string | number

/** 权限节点，业务字段由使用方决定 */
export interface PermissionNode {
  [key: string]: any
  children?: PermissionNode[]
}

/**
 * 权限树字段映射
 * 默认对应 { id: 'menuId', label: 'menuName', children: 'children', parentId: 'parentId', type: 'menuType', contextMenuId: 'contextMenuId', disabled: 'disabled' }
 */
export interface PermissionFieldNames {
  /** 主键字段，默认 menuId */
  id?: string
  /** 显示文本字段，默认 menuName */
  label?: string
  /** 子节点字段，默认 children */
  children?: string
  /** 父节点字段，默认 parentId */
  parentId?: string
  /** 节点类型字段，默认 menuType */
  type?: string
  /** 关联菜单字段，默认 contextMenuId */
  contextMenuId?: string
  /** 禁用字段，默认 disabled */
  disabled?: string
}

/** 标签类型 */
export type PermissionTagType = 'primary' | 'success' | 'info' | 'warning' | 'danger'

/**
 * 权限树属性
 */
export interface PermissionTreeProps {
  /** 权限树数据 */
  treeData?: PermissionNode[]
  /** 已选权限主键，支持 v-model */
  modelValue?: PermissionKey[]
  /** 字段映射 */
  fieldNames?: PermissionFieldNames
  /** 权限点类型值，默认 3（按钮权限点）；也支持自定义判断函数 */
  pointType?: PermissionKey | ((node: PermissionNode) => boolean)
  /** 权限点标签类型，默认 info */
  pointTagType?: PermissionTagType
  /** 是否整体禁用 */
  disabled?: boolean
  /** 是否显示顶部工具栏，默认显示 */
  showToolbar?: boolean
  /** 是否显示搜索框，默认显示 */
  showSearch?: boolean
  /** 是否显示保存按钮，默认显示 */
  showSave?: boolean
  /** 是否默认展开全部节点，默认展开 */
  defaultExpandAll?: boolean
  /** 勾选子节点时是否自动勾选父节点，默认开启（还原原型语义） */
  linkParent?: boolean
  /** 勾选节点时是否自动勾选关联菜单，默认开启（还原原型语义） */
  linkContextMenu?: boolean
  /** 取消勾选时是否同步取消关联菜单，默认关闭（与原型保持一致） */
  unlinkContextMenu?: boolean
  /** 是否严格模式：只勾选当前节点，不做任何联动 */
  checkStrictly?: boolean
  /** 加载状态 */
  loading?: boolean
  /** 内容最大高度，默认 520px */
  height?: string | number
  /** 空数据文案 */
  emptyText?: string
  /** 保存按钮文字 */
  saveText?: string
  /** 全选按钮文字 */
  selectAllText?: string
  /** 清空按钮文字 */
  clearText?: string
}

/** 权限树暴露方法 */
export interface PermissionTreeExpose {
  /** 获取已勾选主键 */
  getCheckedKeys: () => PermissionKey[]
  /** 设置已勾选主键 */
  setCheckedKeys: (keys: PermissionKey[]) => void
  /** 全选 */
  selectAll: () => void
  /** 清空 */
  clear: () => void
  /** 展开全部 */
  expandAll: () => void
  /** 收起全部 */
  collapseAll: () => void
  /** 获取 el-tree 实例 */
  getTreeInstance: () => TreeInstance | undefined
}
