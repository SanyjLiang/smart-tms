import { defineStore } from 'pinia'
import type { NoticeItem } from '@/types/Notice'
import { enterpriseMock, enterpriseRequest, plainText, recordUrl, sameId } from '@/apis/enterprise'
import { mockList, mockSave, setMockList } from '@/views/enterprise/mock'
import { listModule } from '@/views/enterprise/service'

export const useNoticeStore = defineStore('notice', {
  state: () => ({
    notices: [] as NoticeItem[],
    announcements: [] as NoticeItem[],
    unreadCount: 0,
    loaded: false,
    loadError: '',
    loading: false,
    version: 0
  }),
  actions: {
    async loadNotices(force = false) {
      if (!force && (this.loaded || this.loading)) return
      const ticket = ++this.version
      this.loading = true
      this.loadError = ''
      const outcomes = await Promise.allSettled([
        listModule('messages', {}, 1, 10),
        listModule('employeeNotices', {}, 1, 10),
        enterpriseMock
          ? Promise.resolve(mockList('messages').filter((row) => !row.readFlag).length)
          : enterpriseRequest<number | { count?: number; unreadCount?: number }>('get', '/notify/msg/unread/count')
      ])
      if (ticket !== this.version) return
      const [messages, announcements, unread] = outcomes
      if (messages.status === 'fulfilled') {
        this.notices = messages.value.rows.map((row) => ({
          id: String(row.msgId), title: row.title, summary: plainText(row.content),
          time: row.createTime, type: 'notice', read: row.readFlag === true || row.readFlag === 1
        }))
      }
      if (announcements.status === 'fulfilled') {
        this.announcements = announcements.value.rows.map((row) => ({
          id: String(row.noticeId), title: row.title, summary: plainText(row.contentText ?? row.contentHtml),
          time: row.publishTime, type: 'announcement', read: !!row.viewFlag
        }))
      }
      if (unread.status === 'fulfilled') {
        const result = unread.value
        this.unreadCount = typeof result === 'number' ? result : Number(result?.count ?? result?.unreadCount ?? 0)
      }
      this.loaded = outcomes.every((outcome) => outcome.status === 'fulfilled')
      if (!this.loaded) this.loadError = '部分通知数据加载失败'
      this.loading = false
    },
    async markRead(id: string) {
      if (enterpriseMock) {
        if (mockList('messages').some((item) => sameId(item.msgId, id))) mockSave('messages', 'msgId', { msgId: id, readFlag: true }, true)
      } else await enterpriseRequest('get', recordUrl('/msg/update/read', id))
      await this.loadNotices(true)
    },
    async markAllRead() {
      if (enterpriseMock) setMockList('messages', mockList('messages').map((row) => ({ ...row, readFlag: true })))
      else await enterpriseRequest('get', '/msg/update/all/read')
      await this.loadNotices(true)
    },
    reset() {
      this.version++
      this.notices = []
      this.announcements = []
      this.unreadCount = 0
      this.loaded = false
      this.loadError = ''
      this.loading = false
    }
  }
})
