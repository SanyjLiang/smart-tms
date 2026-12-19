/**
 * 通用格式化工具（业务层使用）。
 */

/** 金额：后端 decimal(20,4)，展示保留 2 位；空值显示 `-` */
export function formatMoney(value?: number | string | null): string {
  if (value === null || value === undefined || value === '')
    return '-'
  const num = Number(value)
  if (Number.isNaN(num))
    return '-'
  return num.toLocaleString('zh-CN', { minimumFractionDigits: 2, maximumFractionDigits: 2 })
}

/** 带单位的金额，如 `¥1,200.00` */
export function formatAmount(value?: number | string | null, symbol = '¥'): string {
  const text = formatMoney(value)
  return text === '-' ? text : `${symbol}${text}`
}

/** 时间：兼容 `2026-11-20 08:30:00` 与 ISO 字符串，空值显示 `-` */
export function formatDateTime(value?: string | null): string {
  if (!value)
    return '-'
  return value.replace('T', ' ').slice(0, 16)
}

/** 手机号脱敏（手册「信息脱敏」） */
export function maskPhone(value?: string | null): string {
  if (!value)
    return '-'
  return /^1\d{10}$/.test(value) ? value.replace(/^(\d{3})\d{4}(\d{4})$/, '$1****$2') : value
}

export function maskName(value?: string | null): string {
  const letters = Array.from(value?.trim() ?? '')
  return letters.length ? `${letters[0]}${'*'.repeat(letters.length - 1)}` : '-'
}

/** 车牌脱敏，如 `豫C****3S` */
export function maskPlate(value?: string | null): string {
  if (!value)
    return '-'
  return value.length >= 7 ? `${value.slice(0, 2)}****${value.slice(-2)}` : value
}

/** 后端以逗号/英文逗号分隔存储附件，统一解析为数组 */
export function splitAttachments(value?: string | null): string[] {
  if (!value)
    return []
  return value.split(',').map(item => item.trim()).filter(Boolean)
}

/** 数组 -> 逗号分隔字符串（与 splitAttachments 对称） */
export function joinAttachments(list?: string[]): string {
  return (list ?? []).filter(Boolean).join(',')
}

function pad(num: number): string {
  return num < 10 ? `0${num}` : String(num)
}

/** 日期：默认 YYYY-MM-DD；withTime 时补 HH:mm */
export function formatDate(value?: string | number | Date | null, withTime = false): string {
  if (!value)
    return '--'
  const date = value instanceof Date ? value : new Date(value)
  if (Number.isNaN(date.getTime()))
    return '--'
  const day = `${date.getFullYear()}-${pad(date.getMonth() + 1)}-${pad(date.getDate())}`
  if (!withTime)
    return day
  return `${day} ${pad(date.getHours())}:${pad(date.getMinutes())}`
}
