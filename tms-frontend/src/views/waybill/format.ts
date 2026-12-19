/** 运单模块统一的展示格式：列表与详情共用，避免两处各写一套。 */

/** 金额：无效或缺失显示 --，否则人民币两位小数 */
export function formatMoney(value?: number | string | null): string {
  if (value == null || value === '') return '--'
  const amount = Number(value)
  if (!Number.isFinite(amount)) return '--'
  return amount.toLocaleString('zh-CN', {
    style: 'currency',
    currency: 'CNY',
    minimumFractionDigits: 2
  })
}

/** 日期：只保留 YYYY-MM-DD，缺失显示 -- */
export function formatDate(value?: string | null): string {
  if (!value) return '--'
  return value.slice(0, 10)
}

/** 日期时间：统一为本地 YYYY/MM/DD HH:mm，无法解析时原样返回 */
export function formatDateTime(value?: string | null): string {
  if (!value) return '--'
  const date = new Date(value)
  if (Number.isNaN(date.getTime())) return value
  return new Intl.DateTimeFormat('zh-CN', {
    year: 'numeric',
    month: '2-digit',
    day: '2-digit',
    hour: '2-digit',
    minute: '2-digit',
    hour12: false
  }).format(date)
}
