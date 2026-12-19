import type { LocationQuery, LocationQueryRaw } from 'vue-router'
import { defaultFilters, statuses } from '@/apis/order/order-store'

export function readQuery(query: LocationQuery) {
  const text = (key: string) => (typeof query[key] === 'string' ? query[key] : '')
  const filters = {
    ...defaultFilters(),
    orderNo: text('orderNo'),
    consignor: text('consignor'),
    keyword: text('keyword'),
    scheduleName: text('scheduleName'),
    salesName: text('salesName'),
    goodsType: text('goodsType'),
    hideCancelled: query.hideCancelled !== '0',
    dates: text('from') && text('to') ? [text('from'), text('to')] : []
  }
  const status = statuses.find((s) => s.value === Number(query.status))?.value ?? 'all'
  const page = Number(query.page)
  return {
    filters,
    status,
    pageIndex: Number.isSafeInteger(page) && page > 0 ? page : 1,
    pageSize: [10, 20, 50].includes(Number(query.size)) ? Number(query.size) : 10
  }
}
export function writeQuery(state: ReturnType<typeof readQuery>): LocationQueryRaw {
  const { dates, hideCancelled, ...fields } = state.filters
  const query: LocationQueryRaw = Object.fromEntries(Object.entries(fields).filter(([, v]) => v))
  if (dates?.length) [query.from, query.to] = dates
  if (!hideCancelled) query.hideCancelled = '0'
  if (state.status !== 'all') query.status = state.status
  if (state.pageIndex > 1) query.page = state.pageIndex
  if (state.pageSize !== 10) query.size = state.pageSize
  return query
}
