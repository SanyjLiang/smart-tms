/** 审批评论数据 */
export interface ApprovalCommentItem {
  /** 评论人 */
  creatorName?: string
  /** 评论时间 */
  createTime?: string
  /** 评论内容 */
  content?: string
  /** 其他业务字段 */
  [key: string]: any
}

/**
 * 评论字段映射
 * 默认对应 { creator: 'creatorName', time: 'createTime', content: 'content' }
 */
export interface ApprovalCommentFieldNames {
  /** 评论人字段 */
  creator?: string
  /** 评论时间字段 */
  time?: string
  /** 评论内容字段 */
  content?: string
}

/** 审批评论列表属性 */
export interface ApprovalCommentProps {
  /** 评论数据 */
  comments?: ApprovalCommentItem[]
  /** 字段映射 */
  fieldNames?: ApprovalCommentFieldNames
  /** 是否显示列表头部，默认不显示 */
  showHeader?: boolean
  /** 列表标题，默认 评论 */
  title?: string
  /** 空数据文案 */
  emptyText?: string
  /** 是否使用紧凑气泡样式，默认开启 */
  compact?: boolean
  /** 最大高度，默认不限制 */
  maxHeight?: string | number
}

/** 评论弹窗属性 */
export interface ApprovalCommentDialogProps {
  /** 弹窗标题 */
  title?: string
  /** 弹窗宽度 */
  width?: string | number
  /** 输入框占位文字 */
  placeholder?: string
  /** 输入框行数 */
  rows?: number
  /** 最大字数 */
  maxLength?: number
  /** 是否必填，默认必填 */
  required?: boolean
  /** 提交按钮文字 */
  submitText?: string
  /** 取消按钮文字 */
  cancelText?: string
  /** 默认评论内容 */
  defaultContent?: string
  /** 外部控制提交中状态 */
  submitLoading?: boolean
  /** 异步提交方法；传入后组件负责 loading、成功关闭、失败提示 */
  submitHandler?: (content: string, payload: Record<string, any>) => Promise<void> | void
}

/** 打开评论弹窗的配置 */
export interface ApprovalCommentDialogOpenOptions {
  /** 初始评论内容 */
  content?: string
  /** 本次提交附带的业务数据 */
  payload?: Record<string, any>
  /** 临时标题 */
  title?: string
}

/** 评论弹窗暴露方法 */
export interface ApprovalCommentDialogExpose {
  /** 打开弹窗 */
  openDialog: (options?: ApprovalCommentDialogOpenOptions) => void
  /** 关闭弹窗 */
  closeDialog: (force?: boolean) => void
  /** 获取当前评论内容 */
  getContent: () => string
  /** 设置提交中状态 */
  setLoading: (loading: boolean) => void
}
