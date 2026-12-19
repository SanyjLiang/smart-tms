import { beforeEach, describe, expect, it, vi } from 'vitest'

const { http } = vi.hoisted(() => ({ http: { post: vi.fn() } }))
vi.mock('@/plugins/http', () => ({ useHttp: () => http }))

import { listVehicles } from '@/apis/affairs'

beforeEach(() => {
  vi.clearAllMocks()
  http.post.mockResolvedValue({ code: 10000, data: { rows: [], total: 0 } })
})

describe('车辆查询可选筛选字段兜底', () => {
  it.each([undefined, null])('关键字为 %s 时仍发送空字符串', async (vehicleKeyWords) => {
    await listVehicles({ pageIndex: 1, pageSize: 15, vehicleKeyWords })
    expect(http.post).toHaveBeenCalledWith(
      '/vehicle/page/query',
      {
        pageIndex: 1,
        pageSize: 15,
        vehicleKeyWords: '',
        vehicleType: '',
        enterpriseIdList: []
      },
      expect.any(Object)
    )
  })

  it('车队选车未提供关键字时也补齐字段，不修改调用方对象', async () => {
    const query = { pageIndex: 1, pageSize: 200, enterpriseIdList: [], vehicleType: '' }
    await listVehicles(query)
    expect(http.post.mock.calls[0]![1]).toEqual({ ...query, vehicleKeyWords: '' })
    expect(query).not.toHaveProperty('vehicleKeyWords')
  })

  it('保留已填写的关键字、车辆类型及企业筛选', async () => {
    const query = {
      pageIndex: 2,
      pageSize: 15,
      vehicleKeyWords: '沪A',
      vehicleType: 'Q11',
      enterpriseIdList: [1],
      disabledFlag: 0
    }
    await listVehicles(query)
    expect(http.post.mock.calls[0]![1]).toEqual(query)
  })
})
