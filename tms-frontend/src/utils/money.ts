/**
 * 金额 / 数字格式化
 *
 * 与参考项目 `formatMoney` 口径一致：千分位 + 固定小数位；空值按 0 处理。
 */

/** 金额格式化（默认 2 位小数） */
export function formatMoney(value?: number | string | null, digits = 2) {
  const num = Number(value ?? 0)
  if (!Number.isFinite(num)) return '0.00'
  return num.toLocaleString('zh-CN', {
    minimumFractionDigits: digits,
    maximumFractionDigits: digits
  })
}

/** 数字格式化（不带千分位，保留小数位） */
export function formatNumber(value?: number | string | null, digits = 2) {
  const num = Number(value ?? 0)
  if (!Number.isFinite(num)) return (0).toFixed(digits)
  return num.toFixed(digits)
}

/** 百分比展示（后端已下发 0-100 的数值） */
export function formatPercent(value?: number | string | null, digits = 2) {
  return `${formatNumber(value, digits)}%`
}

/** 汇总某字段 */
export function sumBy<T extends Record<string, any>>(rows: T[], key: keyof T) {
  return rows.reduce((total, row) => total + Number(row[key] ?? 0), 0)
}
