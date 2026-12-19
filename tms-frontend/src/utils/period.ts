/**
 * 日期区间工具（默认查询本月，避免硬编码演示日期）
 */

const pad = (value: number) => String(value).padStart(2, '0')

/** 今天 YYYY-MM-DD */
export function todayText() {
  const now = new Date()
  return `${now.getFullYear()}-${pad(now.getMonth() + 1)}-${pad(now.getDate())}`
}

/** 本月第一天 YYYY-MM-01 */
export function monthStartText(date = new Date()) {
  return `${date.getFullYear()}-${pad(date.getMonth() + 1)}-01`
}

/** 本月区间 [月初, 今天] */
export function currentMonthRange(): [string, string] {
  return [monthStartText(), todayText()]
}

/** 当前月份 YYYY-MM */
export function currentMonthText() {
  const now = new Date()
  return `${now.getFullYear()}-${pad(now.getMonth() + 1)}`
}
