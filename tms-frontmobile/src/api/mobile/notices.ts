import type { BackendPage } from '@/api/business/http'
import type { PageQuery } from '@/types/mobile'
import { callApi, paginate, unwrap } from '@/api/business/http'
import { commonGet } from '@/api/core/endpoint-probe'
import { exactIntegerResponse } from '@/api/core/exact-json'
import { useUserStore } from '@/store/userStore'

export interface MobileNotice {
  noticeId: string
  title: string
  noticeTypeName?: string
  publishTime?: string
  publisher?: string
  contentHtml?: string
  contentText?: string
  content?: string[]
  attachments?: string[]
}

const samples: MobileNotice[] = [
  { noticeId: '1', title: '运输安全提醒', noticeTypeName: '通知', publishTime: '2026-12-07 09:00:00', publisher: '运输管理部', contentText: '出车前请核对车辆和驾驶证件，检查货物固定情况。' },
  { noticeId: '2', title: '平台维护安排', noticeTypeName: '公告', publishTime: '2026-12-06 16:30:00', publisher: '平台运营', contentText: '请在业务结束后及时提交运输凭证，维护期间可保留纸质单据。' },
]

export function fetchNotices(query: PageQuery, keyword: string) {
  return callApi(() => {
    const page = paginate(samples.filter(item => item.title.includes(keyword)), query.pageIndex, query.pageSize)
    return { rows: page.list, total: page.total }
  }, async () => {
    // 公告列表：C8 必填 noticePushType（1=平台端/员工，2=司机端），服务端会校验它等于当前用户类型
    const pushType = useUserStore().role === 'driver' ? 2 : 1
    const data = unwrap(await commonGet<BackendPage<MobileNotice>>(
      'noticeList',
      { ...query, keyword, noticePushType: pushType },
      exactIntegerResponse,
    ))
    return { rows: (data?.rows ?? []).map(row => ({ ...row, noticeId: String(row.noticeId) })), total: data?.total ?? 0 }
  })
}

export function fetchNotice(noticeId: string) {
  return callApi(() => {
    const item = samples.find(row => row.noticeId === noticeId)
    if (!item)
      throw new Error('通知公告不存在')
    return item
  }, async () => {
    const item = unwrap(await commonGet<MobileNotice>('noticeDetail', { noticeId }, exactIntegerResponse))
    if (!item)
      throw new Error('通知公告不存在')
    return item
  })
}
