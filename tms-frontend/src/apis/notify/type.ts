/**
 * 通知消息服务（J7-NOTIFY）数据类型
 *
 * 服务地址：http://114.215.187.14:10002/notify/doc.html
 */

/** 分页返回 */
export interface NotifyPage<T> {
  pageIndex: number
  pageSize: number
  total: number
  pages: number
  rows: T[]
}

/** 通知公告（列表行） */
export interface NoticeVO {
  noticeId: number
  /** 1 公告 2 动态 */
  noticeTypeId: number
  /** 1 平台推送 2 司机推送 */
  noticePushType: number
  title: string
  scheduledPublishFlag: boolean
  publishTime: string
  source: string
  author: string
  pageViewCount: number
  userViewCount: number
  createTime: string
}

/** 通知公告详情 */
export interface NoticeDetailVO extends NoticeVO {
  contentText: string
  contentHtml: string
  attachment: string
  documentNumber: string
}

/** 通知公告列表查询 */
export interface NoticeQuery {
  pageIndex: number
  pageSize: number
  noticeTypeId?: number
  noticePushType?: number
  title?: string
  publishTimeStart?: string
  publishTimeEnd?: string
}

/** 站内消息 */
export interface MsgVO {
  msgId: number
  /** 100审批 200货主 300司机 400挂车 500车辆 600订单 700合同 800应收账款 */
  msgType: number
  msgSubType: number
  /** 0 未读 1 已读 */
  readFlag: number
  title: string
  content: string
}

/** 消息列表查询 */
export interface MsgQuery {
  pageIndex: number
  pageSize: number
  keyword?: string
  msgType?: number
  msgSubType?: number
  readFlag?: number
}