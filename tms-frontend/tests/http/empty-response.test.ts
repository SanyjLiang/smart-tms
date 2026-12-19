import { afterEach, beforeEach, describe, expect, it, vi } from 'vitest'
import type { AxiosAdapter } from 'axios'
import { withSetup } from '../test-apis-settings'
import { useHttp, type HttpClient } from '@/plugins/http'

let app: ReturnType<typeof withSetup>[1]
let http: HttpClient

function respond(data: unknown, status = 200) {
  const adapter: AxiosAdapter = async (config) => ({
    data,
    status,
    statusText: 'OK',
    headers: {},
    config
  })
  http.getInstance().defaults.adapter = adapter
}

beforeEach(() => {
  vi.spyOn(console, 'warn').mockImplementation(() => {})
  ;[, app] = withSetup()
  http = useHttp()
})
afterEach(() => {
  app?.unmount()
  vi.restoreAllMocks()
})

describe('HTTP 空响应处理', () => {
  it.each(['', ' \r\n ', null, undefined])('空 JSON 响应 %j 返回明确错误', async (body) => {
    respond(body)
    await expect(http.get('/j9-transport/route/page')).rejects.toThrow('服务返回空响应')
  })

  it('合法空列表保持成功', async () => {
    const body = { code: 10000, data: { rows: [], total: 0 } }
    respond(body)
    await expect(http.get('/j9-transport/route/page')).resolves.toEqual(body)
  })

  it('文本格式的 JSON 不触发 in 运算符异常', async () => {
    respond('{"code":10000,"data":[]}')
    await expect(http.get('/enterprise', undefined, { responseType: 'text' })).resolves.toBe(
      '{"code":10000,"data":[]}'
    )
  })

  it('保留文件下载响应', async () => {
    const blob = new Blob(['合同内容'], { type: 'application/pdf' })
    respond(blob)
    const result = await http.getFile('/contract/file', undefined, { responseType: 'blob' })
    expect(result.data).toBe(blob)
  })

  it('显式 arraybuffer 下载不按 JSON 空体处理', async () => {
    const buffer = new ArrayBuffer(0)
    respond(buffer)
    const result = await http.getFile('/export', undefined, { responseType: 'arraybuffer' })
    expect(result.data).toBe(buffer)
  })

  it('保留 204 无内容响应', async () => {
    respond('', 204)
    await expect(http.get('/no-content')).resolves.toBe('')
  })

  it('保留 HEAD 响应', async () => {
    respond('')
    await expect(http.request('head', '/status')).resolves.toBe('')
  })
})
