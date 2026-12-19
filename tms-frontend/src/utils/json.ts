/**
 * 大整数（雪花 ID）JSON 解析
 *
 * 后端把主键当 JSON number 下发，例如：
 *   {"bracketId":2132281093465903105,"bracketNo":"sd"}
 * 但 JS 的 number 只有 53 位精度，JSON.parse 会把它截成 2132281093465903000，
 * 末几位直接错掉。这个值随后被当成主键回传，后端就查不到记录：
 *   · 编辑 → 更新失败 / 改错记录
 *   · 删除 → {"code":9999,"message":"挂车: ...---不存在"}
 *
 * 处理办法：在 JSON.parse 之前，把「ID 类字段上的 15 位以上整数」加上引号，
 * 让它们以字符串形式进入运行时，原值不丢。
 */

/** 单个 ID 字段：`"bracketId": 2132281093465903105` → `"bracketId": "2132281093465903105"` */
const ID_FIELD_NUMBER = /("(?:[A-Za-z0-9_]*[Ii][Dd][sS]?|[Ii][dD])"\s*:\s*)(-?\d{15,})(?=\s*[,}\]])/g

/** ID 数组字段：`"trailerIds": [1234567890123456789, 2345678901234567890]` */
const ID_FIELD_ARRAY = /("(?:[A-Za-z0-9_]*[Ii][Dd][sS]?|[Ii][dD])"\s*:\s*\[)([^\]]*)(\])/g

/** 数组里的长整数（数组结尾没有逗号，所以末尾用 $ 兜住） */
const LONG_NUMBER_IN_ARRAY = /(-?\d{15,})(?=\s*(?:,|$))/g

/**
 * 把 JSON 文本里 ID 字段上的长整数改成字符串（其余内容原样保留）
 * @param text 原始 JSON 文本
 * @returns 处理后的 JSON 文本，仍然可以正常 JSON.parse
 */
export function quoteBigIntegerIds(text: string): string {
  return text
    .replace(ID_FIELD_NUMBER, '$1"$2"')
    .replace(
      ID_FIELD_ARRAY,
      (_match, prefix: string, body: string, suffix: string) =>
        prefix + body.replace(LONG_NUMBER_IN_ARRAY, '"$1"') + suffix
    )
}

/**
 * 无损解析 JSON：ID 字段按字符串保留
 * @param text 原始 JSON 文本
 */
export function parseJsonBigIntSafe<T = unknown>(text: string): T {
  return JSON.parse(quoteBigIntegerIds(text)) as T
}
