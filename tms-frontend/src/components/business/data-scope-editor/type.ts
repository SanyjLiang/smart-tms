/** 数据范围主键类型 */
export type DataScopeKey = string | number

/** 数据范围可选值 */
export interface DataScopeViewOption {
  /** 数据范围值 */
  viewType: DataScopeKey
  /** 数据范围名称 */
  viewTypeName: string
  [key: string]: any
}

/** 一类业务单据的数据范围配置 */
export interface DataScopeOption {
  /** 业务单据类型 */
  dataScopeType: DataScopeKey
  /** 业务单据名称 */
  dataScopeTypeName: string
  /** 业务单据说明 */
  dataScopeTypeDesc?: string
  /** 可选数据范围 */
  viewTypeList: DataScopeViewOption[]
  [key: string]: any
}

/** 已配置的数据范围 */
export interface DataScopeValue {
  /** 业务单据类型 */
  dataScopeType: DataScopeKey
  /** 数据范围值 */
  viewType: DataScopeKey
}

/**
 * 数据范围字段映射
 * 默认对应 { type: 'dataScopeType', typeName: 'dataScopeTypeName', desc: 'dataScopeTypeDesc', viewList: 'viewTypeList', viewValue: 'viewType', viewLabel: 'viewTypeName' }
 */
export interface DataScopeFieldNames {
  /** 业务单据类型字段 */
  type?: string
  /** 业务单据名称字段 */
  typeName?: string
  /** 业务单据说明字段 */
  desc?: string
  /** 可选范围列表字段 */
  viewList?: string
  /** 可选范围值字段 */
  viewValue?: string
  /** 可选范围名称字段 */
  viewLabel?: string
}

/** 数据范围编辑属性 */
export interface DataScopeEditorProps {
  /** 已配置的数据范围，支持 v-model */
  modelValue?: DataScopeValue[]
  /** 系统支持的数据范围配置 */
  scopeList?: DataScopeOption[]
  /** 字段映射 */
  fieldNames?: DataScopeFieldNames
  /** 是否禁用 */
  disabled?: boolean
  /** 加载状态 */
  loading?: boolean
  /** 是否显示顶部工具栏，默认显示 */
  showToolbar?: boolean
  /** 是否显示标题，默认不显示 */
  showTitle?: boolean
  /** 标题文字 */
  title?: string
  /** 是否要求所有业务单据都必须选择，默认不要求 */
  requireAll?: boolean
  /** 是否显示刷新按钮，默认显示 */
  showRefresh?: boolean
  /** 是否显示保存按钮，默认显示 */
  showSave?: boolean
  /** 保存按钮文字 */
  saveText?: string
  /** 刷新按钮文字 */
  refreshText?: string
  /** 空数据文案 */
  emptyText?: string
  /** 表格最大高度 */
  maxHeight?: string | number
}

/** 数据范围校验结果 */
export interface DataScopeValidationResult {
  /** 是否全部已配置 */
  valid: boolean
  /** 未配置的业务单据类型 */
  missing: DataScopeKey[]
}

/** 数据范围编辑暴露方法 */
export interface DataScopeEditorExpose {
  /** 获取当前配置 */
  getValue: () => DataScopeValue[]
  /** 设置当前配置 */
  setValue: (values: DataScopeValue[]) => void
  /** 清空当前配置 */
  reset: () => void
  /** 校验是否全部已配置 */
  validate: () => DataScopeValidationResult
}
