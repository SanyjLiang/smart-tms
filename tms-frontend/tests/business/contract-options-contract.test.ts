import { beforeEach, describe, expect, it, vi } from 'vitest'

const { http } = vi.hoisted(() => ({ http: { get: vi.fn(), post: vi.fn() } }))
vi.mock('@/plugins/http', () => ({ useHttp: () => http }))

import {
  contractSigners,
  contractTemplates,
  contractTypes,
  queryContracts
} from '@/apis/transport-management/contract'

beforeEach(() => vi.clearAllMocks())

describe('合同下拉使用 J3 业务资料网关', () => {
  it('合同类型使用 business-material 前缀并映射名称', async () => {
    http.get.mockResolvedValue({ code: 10000, data: [{ contractTypeId: 1, name: '委托运输协议' }] })
    await expect(contractTypes()).resolves.toEqual([{ value: 1, label: '委托运输协议' }])
    expect(http.get).toHaveBeenCalledWith('/business-material/contract-type/query-names')
  })

  it('合同模板使用 business-material 前缀并保留模板主键', async () => {
    http.get.mockResolvedValue({
      code: 10000,
      data: [{ templateId: '23', templateName: '标准合同' }]
    })
    await expect(contractTemplates()).resolves.toEqual([{ value: '23', label: '标准合同' }])
    expect(http.get).toHaveBeenCalledWith('/business-material/contract-template/query-names')
  })

  it('合同列表仍通过 J9 查询', async () => {
    http.get.mockResolvedValue({ code: 10000, data: { rows: [], total: 0 } })
    await expect(queryContracts({ pageIndex: 1, pageSize: 10 })).resolves.toEqual({
      rows: [],
      total: 0
    })
    expect(http.get).toHaveBeenCalledWith(
      '/j9-transport/contract/query-list',
      { pageIndex: 1, pageSize: 10 },
      { paramsSerializer: { indexes: null } }
    )
  })

  it('接口失败保留错误提示', async () => {
    http.get.mockResolvedValue({ code: 9994, message: '合同类型服务异常', data: null })
    await expect(contractTypes()).rejects.toThrow('合同类型服务异常')
  })
})

describe('J6 contract signers', () => {
  const id = '2132281093465903105'
  it('queries drivers by keyWords and preserves the ID', async () => {
    http.post.mockResolvedValue({
      code: 10000,
      data: { rows: [{ driverId: id, driverName: 'Lee' }, {}] }
    })
    await expect(contractSigners('1', ' Lee ')).resolves.toEqual([{ id, name: 'Lee' }])
    expect(http.post).toHaveBeenCalledWith(
      '/driver/page/query',
      { pageIndex: 1, pageSize: 200, keyWords: 'Lee' },
      expect.any(Object)
    )
  })

  it('queries fleets by keyword and supports teamId', async () => {
    http.get.mockResolvedValue({
      code: 10000,
      data: { rows: [{ teamId: id, fleetName: 'Fleet' }] }
    })
    await expect(contractSigners('2', 'Fleet')).resolves.toEqual([{ id, name: 'Fleet' }])
    expect(http.get).toHaveBeenCalledWith(
      '/team/fleet/page',
      { pageIndex: 1, pageSize: 200, keyword: 'Fleet' },
      expect.any(Object)
    )
  })
})
