import type { ListColumn } from '@/components/listpage/type'
import type { StatusOption } from '@/components/listpage/type'
import type { MonthlyCount, SalesTargetMonth } from '@/apis/report/type'

/** 运输方式 */
export const TRANSPORT_MODE_OPTIONS = [
  { value: 10, label: '长途' },
  { value: 20, label: '短驳（内部）' },
  { value: 30, label: '短驳（外部）' }
]

/** 客服日推进的运输类型 */
export const TRIP_TYPE_OPTIONS = TRANSPORT_MODE_OPTIONS

/** 付款状态 */
export const PAY_STATUS_OPTIONS = [
  { value: 0, label: '未申请' },
  { value: 10, label: '未支付' },
  { value: 20, label: '已支付' },
  { value: 25, label: '支付失败' },
  { value: 50, label: '已作废' }
]

/** 结算方式 */
export const SETTLE_MODE_OPTIONS = [
  { value: 10, label: '到付' },
  { value: 20, label: '挂靠车月结' },
  { value: 30, label: '自有车结算' },
  { value: 50, label: '外调车月结' }
]

/** 客户下单统计页签 */
export const STATISTIC_TABS: StatusOption[] = [
  { value: 'WAYBILL', label: '运单量' },
  { value: 'ORDER', label: '订单量' }
]

/** 当前年份 */
export function currentYear() {
  return new Date().getFullYear()
}

/** 年份下拉 */
export function yearOptions(count = 6) {
  const year = currentYear()
  return Array.from({ length: count }, (_, index) => {
    const value = year - index
    return { value, label: `${value} 年` }
  })
}

/** 月份选择值 yyyy-MM 转后端需要的 yyyy-MM-01 */
export function monthFirst(value?: string | string[]) {
  const text = Array.isArray(value) ? value[0] : value
  if (!text) return undefined
  return text.length === 7 ? `${text}-01` : text.slice(0, 10)
}

/** 日期值截取 yyyy-MM-dd */
export function dateOnly(value?: string) {
  return value ? value.slice(0, 10) : undefined
}

/** 1-12 月列 */
export function monthColumns(): ListColumn[] {
  return Array.from({ length: 12 }, (_, index) => ({
    prop: `month${index + 1}`,
    label: `${index + 1}月`,
    width: '70',
    align: 'right' as const
  }))
}

/** 1-N 日列 */
export function dayColumns(days: number): ListColumn[] {
  return Array.from({ length: days }, (_, index) => ({
    prop: `day${index + 1}`,
    label: String(index + 1),
    width: '54',
    align: 'right' as const
  }))
}

/** 把 12 个月数量拍平成 month1..month12 */
export function flattenMonthCounts(list?: MonthlyCount[]) {
  const fields: Record<string, number> = {}
  for (let index = 1; index <= 12; index += 1) fields[`month${index}`] = 0
  for (const item of list ?? []) {
    const month = Number(String(item.month ?? '').slice(5, 7))
    if (month >= 1 && month <= 12) fields[`month${month}`] = Number(item.count ?? 0)
  }
  return fields
}

/** 把 12 个月销售目标拍平成 month1..month12 */
export function flattenMonthTargets(list?: SalesTargetMonth[]) {
  const fields: Record<string, number> = {}
  for (let index = 1; index <= 12; index += 1) fields[`month${index}`] = 0
  for (const item of list ?? []) {
    const month = Number(item.month ?? 0)
    if (month >= 1 && month <= 12) fields[`month${month}`] = Number(item.target ?? 0)
  }
  return fields
}

/** 把每日数组拍平成 day1..dayN */
export function flattenDays(list: number[] | undefined, days: number) {
  const fields: Record<string, number> = {}
  for (let index = 1; index <= days; index += 1) fields[`day${index}`] = 0
  for (const [index, value] of (list ?? []).entries()) {
    if (index < days) fields[`day${index + 1}`] = Number(value ?? 0)
  }
  return fields
}

/** 汇总某行的 month1..monthN */
export function rowTotal(row: Record<string, unknown>, prefix: string, count: number) {
  let total = 0
  for (let index = 1; index <= count; index += 1) total += Number(row[`${prefix}${index}`] ?? 0)
  return total
}

/** 某月天数 */
export function daysInMonth(value?: string) {
  const [yearText, monthText] = String(value ?? '').split('-')
  const year = Number(yearText) || currentYear()
  const month = Number(monthText) || new Date().getMonth() + 1
  return new Date(year, month, 0).getDate()
}

/** 月份范围默认值（当前月） */
export function currentMonthRangeValues(): string[] {
  const now = new Date()
  const month = `${now.getFullYear()}-${String(now.getMonth() + 1).padStart(2, '0')}`
  return [month, month]
}
