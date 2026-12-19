import { useHttp } from '@/plugins/http'
import type { MsgQuery, MsgVO, NoticeDetailVO, NoticeQuery, NoticeVO, NotifyPage } from './type'

/**
 * 通知消息 API（J7-NOTIFY）
 *
 * 服务地址：http://114.215.187.14:10002/notify
 * 前端通过 vite 代理 `/notify` 访问（见 vite.config.ts）。
 */

const BASE = import.meta.env.VITE_NOTIFY_URL as string

/** 去掉 undefined / null / 空串 */
function clean<T extends object>(data: T): Partial<T> {
  return Object.fromEntries(
    Object.entries(data).filter(([, value]) => value !== undefined && value !== null && value !== '')
  ) as Partial<T>
}

/** 取 data，失败抛错 */
function unwrap<T>(res: { data?: T; message?: string }, fallback: string): T {
  if (res.data === undefined || res.data === null) throw new Error(res.message || fallback)
  return res.data
}

/* ============================ 通知公告 ============================ */

/** 分页查询通知公告 */
export async function listNotices(query: NoticeQuery): Promise<NotifyPage<NoticeVO>> {
  const res = await useHttp().post<NotifyPage<NoticeVO>>('/notice/page/query', clean(query), {
    baseURL: BASE,
    showLoading: true
  })
  return unwrap(res, '查询通知公告失败')
}

/** 通知公告详情 */
export async function getNoticeDetail(noticeId: number): Promise<NoticeDetailVO> {
  const res = await useHttp().get<NoticeDetailVO>(`/notice/detail/${noticeId}`, undefined, {
    baseURL: BASE,
    showLoading: true
  })
  return unwrap(res, '查询通知公告详情失败')
}

/** 标记通知公告已读（会累计阅读次数，详情抽屉打开时调用） */
export async function readNotice(noticeId: number): Promise<void> {
  await useHttp().get(`/notice/read/${noticeId}`, undefined, { baseURL: BASE, showLoading: false })
}

/* ============================ 站内消息 ============================ */

/** 分页查询消息 */
export async function listMsgs(query: MsgQuery): Promise<NotifyPage<MsgVO>> {
  const res = await useHttp().post<NotifyPage<MsgVO>>('/msg/page/query', clean(query), {
    baseURL: BASE,
    showLoading: true
  })
  return unwrap(res, '查询消息失败')
}

/** 未读消息数量（顶栏红点用） */
export async function getUnreadMsgCount(): Promise<number> {
  const res = await useHttp().get<number>('/msg/unread/count', undefined, {
    baseURL: BASE,
    showLoading: false
  })
  return res.data ?? 0
}

/** 标记消息已读 */
export async function readMsg(msgId: number): Promise<void> {
  await useHttp().post('/msg/read', { msgId }, { baseURL: BASE, showLoading: false })
}