import type { ApprovalCommentItem, ApprovalCommentProps } from '../approval-comment/type'

/** 标签类型 */
export type ApprovalTagType = 'primary' | 'success' | 'info' | 'warning' | 'danger'

/** 审核状态展示配置 */
export interface ApprovalStatusOption {
  /** 状态文字 */
  label: string
  /** 标签类型 */
  type?: ApprovalTagType
  /** 标签颜色 */
  color?: string
}

/** 任务类型展示配置 */
export interface ApprovalTaskTypeOption {
  /** 任务类型文字 */
  label: string
  /** 标签类型 */
  type?: ApprovalTagType
}

/**
 * 审批任务字段映射
 * 默认对应 {
 *   taskId: 'taskId',
 *   taskType: 'taskType',
 *   auditStatus: 'auditStatus',
 *   handlerNames: 'handlerNames',
 *   auditRecordHandlerNames: 'auditRecordHandlerNames',
 *   finishTime: 'finishTime',
 *   createTime: 'createTime',
 *   auditRemark: 'auditRemark',
 *   commentList: 'commentList',
 *   handleFlag: 'handleFlag'
 * }
 */
export interface ApprovalTimelineFieldNames {
  /** 任务主键字段 */
  taskId?: string
  /** 任务类型字段 */
  taskType?: string
  /** 审核状态字段 */
  auditStatus?: string
  /** 处理人字段 */
  handlerNames?: string
  /** 审核记录处理人字段 */
  auditRecordHandlerNames?: string
  /** 完成时间字段 */
  finishTime?: string
  /** 创建时间字段 */
  createTime?: string
  /** 审核备注字段 */
  auditRemark?: string
  /** 评论列表字段 */
  commentList?: string
  /** 是否已处理字段 */
  handleFlag?: string
}

/** 审批任务数据 */
export interface ApprovalTask {
  /** 任务主键 */
  taskId?: string | number
  /** 任务类型 */
  taskType?: string | number
  /** 审核状态 */
  auditStatus?: string | number
  /** 处理人 */
  handlerNames?: string
  /** 审核记录处理人 */
  auditRecordHandlerNames?: string
  /** 完成时间 */
  finishTime?: string
  /** 创建时间 */
  createTime?: string
  /** 审核备注 */
  auditRemark?: string
  /** 评论列表 */
  commentList?: ApprovalCommentItem[]
  /** 是否已处理 */
  handleFlag?: boolean
  /** 其他业务字段 */
  [key: string]: any
}

/** 审批时间轴属性 */
export interface ApprovalTimelineProps {
  /** 审批任务列表 */
  tasks?: ApprovalTask[]
  /** 标题 */
  title?: string
  /** 是否使用卡片样式，默认开启 */
  showCard?: boolean
  /** 加载状态 */
  loading?: boolean
  /** 是否显示审核按钮，默认不显示 */
  canAudit?: boolean
  /** 是否显示撤销按钮，默认不显示 */
  canCancel?: boolean
  /** 是否显示底部操作区，默认显示 */
  showActions?: boolean
  /** 是否显示评论按钮和评论列表，默认显示 */
  showComment?: boolean
  /** 流程是否处理中 */
  processing?: boolean
  /** 空数据文案 */
  emptyText?: string
  /** 字段映射 */
  fieldNames?: ApprovalTimelineFieldNames
  /** 审核状态展示映射 */
  auditStatusMap?: Record<string, ApprovalStatusOption>
  /** 任务类型展示映射 */
  taskTypeMap?: Record<string, ApprovalTaskTypeOption>
  /** 透传给审批评论列表的属性 */
  commentProps?: Partial<ApprovalCommentProps>
}

/** 审批时间轴暴露方法 */
export interface ApprovalTimelineExpose {
  /** 触发刷新 */
  reload: () => void
  /** 获取当前操作任务 */
  getActiveTask: () => ApprovalTask | undefined
}
