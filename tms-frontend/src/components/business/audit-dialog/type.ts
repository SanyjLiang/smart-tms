/** 审核结果值类型 */
export type AuditResultValue = string | number

/** 审核结果配置 */
export interface AuditResultOption {
  /** 审核结果值 */
  value: AuditResultValue
  /** 审核结果文字 */
  label: string
  /** 选择该结果时是否必须填写备注，默认 false */
  requireRemark?: boolean
  /** 结果描述 */
  description?: string
}

/** 审核弹窗属性 */
export interface AuditDialogProps {
  /** 弹窗标题 */
  title?: string
  /** 弹窗宽度 */
  width?: string | number
  /** 审核结果选项，默认通过/驳回 */
  results?: AuditResultOption[]
  /** 审核结果字段名，默认 auditStatus */
  auditStatusKey?: string
  /** 审核备注字段名，默认 auditRemark */
  remarkKey?: string
  /** 审核备注标签，默认 审核备注 */
  remarkLabel?: string
  /** 审核备注占位文字 */
  remarkPlaceholder?: string
  /** 是否显示审核备注，默认显示 */
  showRemark?: boolean
  /** 是否所有结果都必须填写备注，默认 false */
  remarkRequired?: boolean
  /** 备注输入框行数，默认 4 */
  remarkRows?: number
  /** 提交按钮文字 */
  submitText?: string
  /** 取消按钮文字 */
  cancelText?: string
  /** 外部控制提交中状态 */
  submitLoading?: boolean
  /** 默认审核结果 */
  defaultStatus?: AuditResultValue
  /** 基础提交数据，和审核结果合并后一起回传 */
  basePayload?: Record<string, any>
  /** 异步提交方法；传入后组件负责 loading、成功关闭、失败提示 */
  submitHandler?: (payload: AuditPayload) => Promise<void> | void
}

/** 打开审核弹窗的配置 */
export interface AuditDialogOpenOptions {
  /** 审核模式：单条或批量 */
  mode?: 'single' | 'batch'
  /** 批量审核条数 */
  count?: number
  /** 默认审核结果 */
  defaultStatus?: AuditResultValue
  /** 默认审核备注 */
  defaultRemark?: string
  /** 本次提交附带的业务数据 */
  payload?: Record<string, any>
}

/** 点击提交时回传的数据 */
export interface AuditPayload extends Record<string, any> {
  /** 审核结果 */
  auditStatus: AuditResultValue
  /** 审核备注 */
  auditRemark: string
  /** 审核模式 */
  mode: 'single' | 'batch'
  /** 审核条数 */
  count: number
}

/** 审核弹窗暴露方法 */
export interface AuditDialogExpose {
  /** 打开弹窗 */
  openDialog: (options?: AuditDialogOpenOptions) => void
  /** 关闭弹窗 */
  closeDialog: (force?: boolean) => void
  /** 获取当前表单数据 */
  getPayload: () => Partial<AuditPayload>
  /** 设置提交中状态 */
  setLoading: (loading: boolean) => void
}
