/** 树节点数据 */
export type TreeNode = Record<string, any>

/** 树选择属性模型 */
export interface TreeSelectProps {
  /** 绑定值，单选为节点值，多选为节点值数组 */
  modelValue?: any
  /** 树数据 */
  data?: TreeNode[]
  /** 节点唯一字段，默认 id */
  nodeKey?: string
  /** 节点显示字段，默认 name */
  labelKey?: string
  /** 子节点字段，默认 children */
  childrenKey?: string
  /** 是否多选 */
  multiple?: boolean
  /** 是否允许选择父节点（父子不关联），默认 false */
  checkStrictly?: boolean
  /** 是否只能选择叶子节点，默认 false */
  onlyLeaf?: boolean
  /** 是否可筛选 */
  filterable?: boolean
  /** 是否可清空，默认 true */
  clearable?: boolean
  /** 是否禁用 */
  disabled?: boolean
  /** 占位文本 */
  placeholder?: string
  /** 是否默认展开全部 */
  defaultExpandAll?: boolean
  /** 组件宽度，默认 100% */
  width?: string
  /** 懒加载子节点方法，传入后自动开启 lazy */
  load?: (node: TreeNode, resolve: (data: TreeNode[]) => void) => void
  /** 父节点值的映射字段，部分后端返回 parentId 结构时使用 */
  parentKey?: string
}

/** 树选择事件 */
export interface TreeSelectEmits {
  /** 值变化 */
  (event: 'update:modelValue', value: any): void
  /** 值变化，同时回传节点对象 */
  (event: 'change', value: any, nodes: TreeNode | TreeNode[] | null): void
}
