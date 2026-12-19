/** 接收范围主键类型 */
export type RecipientKey = string | number

/** 已选接收范围 */
export interface RecipientItem {
  /** 数据主键 */
  dataId: RecipientKey
  /** 数据名称 */
  dataName: string
  /** 数据类型：默认 1 员工，2 部门 */
  dataType: number
  /** 其他业务字段 */
  [key: string]: any
}

/** 接收范围树节点 */
export interface RecipientTreeNode {
  [key: string]: any
  children?: RecipientTreeNode[]
}

/** 员工数据 */
export interface RecipientEmployee {
  [key: string]: any
}

/** 接收范围类型 */
export type RecipientType = 'employee' | 'department'

/** 接收范围类型与后端枚举映射 */
export interface RecipientDataTypeMap {
  /** 员工类型值，默认 1 */
  employee: number
  /** 部门类型值，默认 2 */
  department: number
}

/**
 * 接收范围字段映射
 * 部门默认 { departmentId: 'departmentId', departmentLabel: 'name', departmentChildren: 'children' }
 * 员工默认 { employeeId: 'employeeId', employeeLabel: 'actualName', employeeDepartmentId: 'departmentId' }
 */
export interface RecipientFieldNames {
  /** 部门主键字段 */
  departmentId?: string
  /** 部门名称字段 */
  departmentLabel?: string
  /** 部门子节点字段 */
  departmentChildren?: string
  /** 员工主键字段 */
  employeeId?: string
  /** 员工名称字段 */
  employeeLabel?: string
  /** 员工所属部门字段 */
  employeeDepartmentId?: string
}

/** 接收范围选择器属性 */
export interface RecipientPickerProps {
  /** 已选接收范围，支持 v-model */
  modelValue?: RecipientItem[]
  /** 弹窗标题 */
  title?: string
  /** 弹窗宽度 */
  width?: string | number
  /** 是否以内联面板方式使用，默认 false（弹窗方式） */
  inline?: boolean
  /** 左右面板高度，默认 420px */
  height?: string | number
  /** 是否显示搜索框，默认显示 */
  showSearch?: boolean
  /** 是否禁用 */
  disabled?: boolean
  /** 加载状态（由外部控制） */
  loading?: boolean
  /** 部门树数据 */
  departmentTree?: RecipientTreeNode[]
  /** 员工列表数据 */
  employeeList?: RecipientEmployee[]
  /** 已构建好的“部门 + 员工”树，优先级高于 departmentTree + employeeList */
  employeeTree?: RecipientTreeNode[]
  /** 异步加载部门树 */
  loadDepartmentTree?: () => Promise<RecipientTreeNode[]>
  /** 异步加载员工列表 */
  loadEmployees?: () => Promise<RecipientEmployee[]>
  /** 类型枚举映射 */
  dataTypeMap?: RecipientDataTypeMap
  /** 字段映射 */
  fieldNames?: RecipientFieldNames
  /** 员工页签文字 */
  employeeTabText?: string
  /** 部门页签文字 */
  departmentTabText?: string
  /** 已选面板标题 */
  selectedTitle?: string
  /** 确认按钮文字 */
  confirmText?: string
  /** 取消按钮文字 */
  cancelText?: string
  /** 清空按钮文字 */
  clearText?: string
  /** 空数据文案 */
  emptyText?: string
  /** 是否在首次使用前自动加载数据，默认开启 */
  immediate?: boolean
  /** 确认后是否自动关闭弹窗，默认开启 */
  closeOnConfirm?: boolean
}

/** 接收范围选择器暴露方法 */
export interface RecipientPickerExpose {
  /** 打开弹窗，可传入初始已选项 */
  openDialog: (selected?: RecipientItem[]) => void
  /** 关闭弹窗 */
  closeDialog: () => void
  /** 获取当前草稿已选项 */
  getSelected: () => RecipientItem[]
  /** 设置当前草稿已选项 */
  setSelected: (items: RecipientItem[]) => void
  /** 清空当前草稿已选项 */
  clear: () => void
  /** 重新加载部门/员工数据 */
  reload: () => Promise<void>
}
