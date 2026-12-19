import { beforeEach, describe, expect, it, vi } from 'vitest'
import { PAY_STATUS, WAYBILL_STATUS, type WaybillQuery } from '@/apis/waybill/type'

/** 运单列表 / 导出接口契约测试（对应仓库后端 WaybillPageQuery、WaybillExportQuery） */
const { http } = vi.hoisted(() => ({
  http: {
    get: vi.fn(),
    post: vi.fn(),
    put: vi.fn(),
    getFile: vi.fn()
  }
}))

vi.mock('@/plugins/http', () => ({ useHttp: () => http }))

import { exportWaybills, listWaybills } from '@/apis/waybill'

beforeEach(() => {
  vi.clearAllMocks()
})

describe('运单列表 / 导出接口契约', () => {
  it('列表：POST /j9-transport/waybill/query，分页与创建时间字段名与 j9 一致', async () => {
    http.post.mockResolvedValue({
      code: 10000,
      data: {
        rows: [{ waybillId: 1, waybillNumber: 'YD001', waybillStatus: 20, payStatus: 10 }],
        total: 1
      }
    })
    const query: WaybillQuery = {
      pageIndex: 2,
      pageSize: 20,
      waybillStatus: 20,
      payStatus: 10,
      orderNo: 'TDD001',
      businessStartDate: '2026-11-01',
      businessEndDate: '2026-11-30',
      createTimeStart: '2026-11-01',
      createTimeEnd: '2026-11-30'
    }

    const page = await listWaybills(query)

    expect(http.post).toHaveBeenCalledWith(
      '/j9-transport/waybill/query',
      expect.objectContaining({
        pageIndex: 2,
        pageSize: 20,
        waybillStatus: 20,
        payStatus: 10,
        orderNo: 'TDD001',
        businessStartDate: '2026-11-01',
        businessEndDate: '2026-11-30',
        startTime: '2026-11-01',
        endTime: '2026-11-30'
      })
    )
    const body = http.post.mock.calls[0]?.[1] as Record<string, unknown>
    expect(body).not.toHaveProperty('pageNum')
    expect(body).not.toHaveProperty('createTimeStart')
    for (const name of [
      'shipperName',
      'vehicleNumber',
      'driverName',
      'salespersonName',
      'dispatcherName',
      'customerServiceName'
    ]) {
      expect(body).not.toHaveProperty(name)
    }
    expect(page.total).toBe(1)
    expect(page.rows?.[0]?.waybillNumber).toBe('YD001')
  })

  it('列表：兼容后端 records/list 分页字段名', async () => {
    http.post.mockResolvedValue({
      code: 10000,
      data: {
        records: [{ waybillId: 2, waybillNumber: 'YD002', waybillStatus: 30 }],
        pageNum: 1,
        pageSize: 10,
        total: 1
      }
    })

    const page = await listWaybills({ pageIndex: 1, pageSize: 10 })

    expect(page.rows).toHaveLength(1)
    expect(page.pageIndex).toBe(1)
    expect(page.total).toBe(1)
  })

  it('列表：data 为空时抛出可读错误', async () => {
    http.post.mockResolvedValue({ code: 10000, data: null })
    await expect(listWaybills({ pageIndex: 1, pageSize: 10 })).rejects.toThrow('运单列表加载失败')
  })

  it('导出：GET /j9-transport/waybill/export，创建日期范围必填并解析文件名', async () => {
    http.getFile.mockResolvedValue({
      data: new Blob(['xlsx'], {
        type: 'application/vnd.openxmlformats-officedocument.spreadsheetml.sheet'
      }),
      headers: { 'content-disposition': 'attachment; filename="waybill-list.xlsx"' }
    })
    const params = {
      waybillStatus: WAYBILL_STATUS.COMPLETED,
      payStatus: PAY_STATUS.PAID,
      businessStartDate: '2026-11-01',
      businessEndDate: '2026-11-30',
      createTimeStart: '2026-11-01',
      createTimeEnd: '2026-11-30'
    }

    const file = await exportWaybills(params)

    expect(http.getFile).toHaveBeenCalledWith(
      '/j9-transport/waybill/export',
      expect.objectContaining({
        createTimeStart: '2026-11-01',
        createTimeEnd: '2026-11-30'
      }),
      {
        responseType: 'blob',
        showLoading: true,
        paramsSerializer: { indexes: null }
      }
    )
    const query = http.getFile.mock.calls[0]?.[1] as Record<string, unknown>
    expect(query).not.toHaveProperty('waybillStatus')
    expect(query).not.toHaveProperty('payStatus')
    expect(query).not.toHaveProperty('businessStartDate')
    expect(file.filename).toBe('waybill-list.xlsx')
  })

  it('导出：未选择创建日期时直接拦截，不发请求', async () => {
    await expect(exportWaybills({ waybillStatus: 30 })).rejects.toThrow('请选择创建日期后再导出')
    expect(http.getFile).not.toHaveBeenCalled()
  })
})
