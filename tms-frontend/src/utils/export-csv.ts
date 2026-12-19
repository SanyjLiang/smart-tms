/**
 * 前端导出 CSV
 *
 * 为什么不用 xlsx 库：原型导出的挂车/车辆列表只是纯表格，CSV 用 Excel 直接能打开，
 * 不额外引依赖。需要带样式的表格再换成后端导出接口。
 */

/** 导出列：label 表头文字，prop 取数字段，map 可选（枚举转中文） */
export interface ExportColumn {
  label: string
  prop: string
  map?: (value: unknown, row: Record<string, any>) => string
}

/** 单元格转义：含逗号、引号、换行时用双引号包住 */
function escapeCell(value: unknown) {
  const text = value === undefined || value === null ? '' : String(value)
  if (/[",\n]/.test(text)) return `"${text.replace(/"/g, '""')}"`
  return text
}

/**
 * 导出并触发浏览器下载
 * @param filename 文件名（不带扩展名）
 * @param columns 列定义
 * @param rows 数据
 */
export function exportCsv(filename: string, columns: ExportColumn[], rows: Record<string, any>[]) {
  const header = columns.map((column) => escapeCell(column.label)).join(',')
  const body = rows.map((row) =>
    columns
      .map((column) =>
        escapeCell(column.map ? column.map(row[column.prop], row) : row[column.prop])
      )
      .join(',')
  )
  // BOM 头，避免 Excel 打开中文乱码
  const content = '\uFEFF' + [header, ...body].join('\r\n')
  const blob = new Blob([content], { type: 'text/csv;charset=utf-8' })
  const url = URL.createObjectURL(blob)
  const link = document.createElement('a')
  link.href = url
  link.download = `${filename}.csv`
  link.click()
  URL.revokeObjectURL(url)
}