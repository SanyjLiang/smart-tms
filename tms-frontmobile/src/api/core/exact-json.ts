/** Numeric identifiers from the C++ and Java services can be wider than a JS number. */
export const exactIntegerResponse = { dataType: 'text' } as const

export function parseExactJson(data: string) {
  const tokens = /"(?:[^"\\]|\\.)*"|-?(?:0|[1-9]\d*)(?:\.\d+)?(?:E[+-]?\d+)?/gi
  return JSON.parse(data.replace(tokens, (token) => {
    if (/^-?\d+$/.test(token) && !Number.isSafeInteger(Number(token)))
      return JSON.stringify(token)
    return token
  }))
}

/** Oat++ Int64 字段：按 JSON 数字输出（含超出 JS 安全整数的 ID） */
function int64Literal(value: unknown) {
  const text = String(value)
  if (!/^[1-9]\d{0,18}$/.test(text) || (text.length === 19 && text > '9223372036854775807'))
    throw new Error('后端单据或人员编号无效')
  return text
}

/** Oat++ Int64 body fields require JSON numbers, including IDs wider than a JS number. */
export function int64Body(fields: Record<string, unknown>, integerFields: string[]) {
  return `{${Object.entries(fields).filter(([, value]) => value !== undefined).map(([key, value]) => {
    const encoded = integerFields.includes(key)
      ? Array.isArray(value) ? `[${value.map(int64Literal).join(',')}]` : int64Literal(value)
      : JSON.stringify(value)
    return `${JSON.stringify(key)}:${encoded}`
  }).join(',')}}`
}

/**
 * 递归版 `int64Body`：嵌套对象 / 数组里的 Int64 字段（如费用修改的
 * `costItemList[].waybillCostId`）同样按 JSON 数字输出。
 */
export function int64Json(value: unknown, integerFields: string[]): string {
  if (Array.isArray(value))
    return `[${value.map(item => int64Json(item, integerFields)).join(',')}]`
  if (value && typeof value === 'object') {
    return `{${Object.entries(value as Record<string, unknown>)
      .filter(([, field]) => field !== undefined)
      .map(([key, field]) => {
        const encoded = integerFields.includes(key) && (typeof field === 'string' || typeof field === 'number')
          ? int64Literal(field)
          : int64Json(field, integerFields)
        return `${JSON.stringify(key)}:${encoded}`
      })
      .join(',')}}`
  }
  return value === undefined ? 'null' : JSON.stringify(value)
}
