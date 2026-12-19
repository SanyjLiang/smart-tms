/**
 * 通知与公告相关的公用类型定义
 * 布局族的 HeaderNotice 与首页族的 NoticeList 共用这里的模型
 */

/**
 * 通知条目类型
 */
export type NoticeType = 'notice' | 'announcement' | 'todo'

/**
 * 通知/公告条目数据模型
 */
export interface NoticeItem {
  /** 唯一标识 */
  id: string
  /** 标题 */
  title: string
  /** 摘要或正文内容 */
  summary?: string
  /** 发布时间文案 */
  time?: string
  /** 条目类型 */
  type?: NoticeType
  /** 是否已读 */
  read?: boolean
  /** 点击跳转的路由地址 */
  path?: string
}
