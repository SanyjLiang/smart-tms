import type { TreeInstance } from 'element-plus'

/** 树节点主键类型 */
export type TreeListKey = string | number

/** 树节点数据，业务字段由使用方决定 */
export interface TreeListNode {
  [key: string]: any
  children?: TreeListNode[]
}

/**
 * 树字段映射
 * 默认对应 { label: 'name', children: 'children', disabled: 'disabled' }
 */
export interface TreeListFieldNames {
  /** 节点显示文本字段，默认 name */
  label?: string
  /** 子节点字段，默认 children */
  children?: string
  /** 节点禁用字段，默认 disabled */
  disabled?: string
}

/**
 * 树列表联动布局属性
 */
export interface TreeListLayoutProps {
  /** 树数据 */
  treeData?: TreeListNode[]
  /** 树节点主键字段，默认 id */
  nodeKey?: string
  /** 树字段映射 */
  fieldNames?: TreeListFieldNames
  /** 右侧内容区标题，默认空 */
  title?: string
  /** 左侧树标题，默认 组织架构 */
  treeTitle?: string
  /** 左侧树宽度，默认 260px */
  treeWidth?: string | number
  /** 布局整体高度，默认 100% */
  height?: string | number
  /** 是否显示树搜索框，默认显示 */
  showSearch?: boolean
  /** 搜索框占位文字 */
  searchPlaceholder?: string
  /** 是否显示刷新按钮，默认显示 */
  showRefresh?: boolean
  /** 树加载状态 */
  loading?: boolean
  /** 是否默认展开全部节点，默认展开 */
  defaultExpandAll?: boolean
  /** 是否在没有选中项时自动选中第一个节点，默认开启 */
  autoSelectFirst?: boolean
  /** 当前选中的树节点主键，支持 v-model */
  modelValue?: TreeListKey | null
  /** 初始选中主键，优先级低于 modelValue */
  defaultSelectedKey?: TreeListKey | null
  /** 左侧树空数据文案 */
  emptyText?: string
  /** 左侧树空数据文案（兼容旧命名） */
  treeEmptyText?: string
  /** 自定义树节点过滤方法 */
  filterNode?: (value: string, data: TreeListNode) => boolean
  /** 是否允许折叠左侧树，默认允许 */
  collapsible?: boolean
  /** 是否默认折叠左侧树，默认不折叠 */
  defaultCollapsed?: boolean
}

/** 树列表联动布局暴露方法 */
export interface TreeListLayoutExpose {
  /** 获取当前选中的主键 */
  getSelectedKey: () => TreeListKey | null
  /** 获取当前选中的节点数据 */
  getSelectedNode: () => TreeListNode | null
  /** 设置当前选中的主键，并同步树高亮 */
  setSelectedKey: (key: TreeListKey | null) => void
  /** 按关键字过滤树 */
  filter: (keyword: string) => void
  /** 获取 el-tree 实例 */
  getTreeInstance: () => TreeInstance | undefined
}
