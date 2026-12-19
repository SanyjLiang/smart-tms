import { beforeEach, describe, expect, it, vi } from 'vitest'

/** 文件地址查询：同时兼容 c7 的 fileId 与 j2 的 fileKey 两种回显口径 */
const { http } = vi.hoisted(() => ({ http: { get: vi.fn() } }))
vi.mock('@/plugins/http', () => ({ useHttp: () => http }))

import { queryFileUrl } from '@/apis/waybill/files'

beforeEach(() => {
  vi.clearAllMocks()
})

describe('queryFileUrl', () => {
  it('数字标识按 fileId 查询，解析 c7 的 { url } 结构', async () => {
    http.get.mockResolvedValue({
      code: 10000,
      data: { fileId: 1001, url: 'https://cdn.test/1001.png', expireTime: 0 }
    })

    await expect(queryFileUrl(1001)).resolves.toBe('https://cdn.test/1001.png')
    expect(http.get).toHaveBeenCalledWith(
      '/file/query-url',
      { fileId: 1001 },
      { showLoading: false }
    )
  })

  it('非数字标识按 fileKey 查询，解析 j2 的字符串结构', async () => {
    http.get.mockResolvedValue({
      code: 10000,
      data: 'https://cdn.test/pu-common-8f3a1c.png'
    })

    await expect(queryFileUrl('pu/common/8f3a1c.png')).resolves.toBe(
      'https://cdn.test/pu-common-8f3a1c.png'
    )
    expect(http.get).toHaveBeenCalledWith(
      '/file/query-url',
      { fileKey: 'pu/common/8f3a1c.png' },
      { showLoading: false }
    )
  })

  it('接口失败时降级返回 undefined，并允许下次重试', async () => {
    http.get.mockRejectedValueOnce(new Error('network'))

    await expect(queryFileUrl('pu/common/retry.png')).resolves.toBeUndefined()
    expect(http.get).toHaveBeenCalledTimes(1)
  })
})
