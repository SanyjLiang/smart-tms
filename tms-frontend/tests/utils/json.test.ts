import { describe, expect, it } from 'vitest'
import { parseJsonBigIntSafe, quoteBigIntegerIds } from '@/utils/json'

/**
 * 雪花 ID 无损解析
 *
 * 后端把主键当 JSON number 下发，直接 JSON.parse 会截断末几位，
 * 之后拿这个 ID 去编辑/删除就会被后端判定「记录不存在」。
 */
describe('utils/json', () => {
  it('把 ID 字段上的长整数转成字符串，值不丢', () => {
    const text = '{"bracketId":2132281093465903105,"bracketNo":"sd","total":17}'
    const parsed = parseJsonBigIntSafe<{ bracketId: string; bracketNo: string; total: number }>(text)
    expect(parsed.bracketId).toBe('2132281093465903105')
    expect(parsed.bracketNo).toBe('sd')
    expect(parsed.total).toBe(17)
  })

  it('ID 数组里的每个长整数都保留原值', () => {
    const text = '{"trailerIds":[2132281093465903105,2132281065678639105]}'
    const parsed = parseJsonBigIntSafe<{ trailerIds: string[] }>(text)
    expect(parsed.trailerIds).toEqual(['2132281093465903105', '2132281065678639105'])
  })

  it('短 ID、金额、URL 文本、已是字符串的 ID 都不动', () => {
    const text =
      '{"id":123,"amount":123456789012345678,"url":"http://x/2132281093465903105.png","managerId":"1958888888888888888","vehicleId":null}'
    const parsed = parseJsonBigIntSafe<Record<string, unknown>>(text)
    expect(parsed.id).toBe(123)
    expect(parsed.amount).toBe(123456789012345678)
    expect(parsed.url).toBe('http://x/2132281093465903105.png')
    expect(parsed.managerId).toBe('1958888888888888888')
    expect(parsed.vehicleId).toBeNull()
  })

  it('处理后的文本仍然是合法 JSON', () => {
    const text = '{"code":10000,"data":{"rows":[{"bracketId":2132281093465903105}]}}'
    expect(() => JSON.parse(quoteBigIntegerIds(text))).not.toThrow()
  })
})
