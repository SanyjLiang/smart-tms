import { beforeEach, describe, expect, it, vi } from 'vitest'
import { LOAD_UNLOAD_TYPE, type WaybillVoucherDTO } from '@/apis/waybill/type'

/**
 * 与 j9 管理端接口契约对齐的测试。
 *
 * 契约来源：Apifox tms2611 / tms-java j9 分支
 * - GET  /j9-transport/waybill/query-detail/{waybillId}
 * - GET  /j9-transport/waybill/voucher/get-voucher-list-by-waybill-id/{waybillId}
 * - GET  /j9-transport/waybill/voucher/detail/{waybillVoucherId}
 * - POST /j9-transport/waybill/voucher/add
 * - PUT  /j9-transport/waybill/voucher/modify
 * - PUT  /j9-transport/waybill/modify-lead-seal-container
 */
const { http } = vi.hoisted(() => ({
  http: {
    get: vi.fn(),
    post: vi.fn(),
    put: vi.fn(),
    getFile: vi.fn()
  }
}))

vi.mock('@/plugins/http', () => ({ useHttp: () => http }))

import {
  getWaybillDetail,
  listLoadUnloadRecords,
  getLoadUnloadRecord,
  addLoadingVoucher,
  modifyLoadingVoucher,
  modifyLeadSealNumber
} from '@/apis/waybill'

beforeEach(() => {
  vi.clearAllMocks()
})

describe('运单接口与 j9 契约', () => {
  it('详情：GET /j9-transport/waybill/query-detail/{waybillId}', async () => {
    http.get.mockResolvedValue({
      code: 10000,
      data: {
        waybillId: 10001,
        waybillNumber: 'YD20261101001',
        waybillStatus: 20,
        routeName: '洛阳-郑州',
        leadSealNumber: 'SEAL-01',
        driverName: '张师傅',
        vehicleNumber: '豫A12345'
      }
    })

    const detail = await getWaybillDetail(10001)

    expect(http.get).toHaveBeenCalledWith('/j9-transport/waybill/query-detail/10001')
    expect(detail.waybillNumber).toBe('YD20261101001')
    expect(detail.waybillStatus).toBe(20)
    expect(detail.driverName).toBe('张师傅')
  })

  it('详情：data 为空时抛出可读错误', async () => {
    http.get.mockResolvedValue({ code: 10000, data: null })
    await expect(getWaybillDetail(10001)).rejects.toThrow('运单详情加载失败')
  })

  it('装卸货记录：GET /j9-transport/waybill/voucher/get-voucher-list-by-waybill-id/{waybillId}', async () => {
    http.get.mockResolvedValue({
      code: 10000,
      data: [
        {
          waybillVoucherId: 2001,
          type: 1,
          location: '洛阳仓库',
          createTime: '2026-11-20 09:00:00'
        }
      ]
    })

    const rows = await listLoadUnloadRecords(10001, LOAD_UNLOAD_TYPE.LOADING)

    expect(http.get).toHaveBeenCalledWith('/j9-transport/waybill/voucher/get-voucher-list-by-waybill-id/10001')
    expect(rows).toHaveLength(1)
    expect(rows[0]?.waybillVoucherId).toBe(2001)
  })

  it('装卸货详情：GET /j9-transport/waybill/voucher/detail/{waybillVoucherId}', async () => {
    http.get.mockResolvedValue({
      code: 10000,
      data: { waybillVoucherId: 2001, waybillId: 10001, type: 1, location: '洛阳仓库' }
    })

    const record = await getLoadUnloadRecord(2001)

    expect(http.get).toHaveBeenCalledWith('/j9-transport/waybill/voucher/detail/2001')
    expect(record?.location).toBe('洛阳仓库')
  })

  it('新增装卸货：POST /j9-transport/waybill/voucher/add', async () => {
    http.post.mockResolvedValue({ code: 10000, data: 2001 })
    const dto: WaybillVoucherDTO = {
      waybillId: 10001,
      type: LOAD_UNLOAD_TYPE.LOADING,
      createTime: '2026-11-20 09:00:00',
      location: '洛阳仓库',
      longitude: 116.4,
      latitude: 39.9,
      poundListQuantity: 38.5
    }

    await addLoadingVoucher(dto)

    expect(http.post).toHaveBeenCalledWith('/j9-transport/waybill/voucher/add', dto, {
      showLoading: true
    })
  })

  it('修改装卸货：PUT /j9-transport/waybill/voucher/modify，使用 waybillVoucherId', async () => {
    http.put.mockResolvedValue({ code: 10000, data: true })
    const dto = {
      waybillVoucherId: 2001,
      attachment: 'pr/voucher.png',
      createTime: '2026-11-20 09:00:00'
    } as const

    await modifyLoadingVoucher(dto)

    expect(http.put).toHaveBeenCalledWith('/j9-transport/waybill/voucher/modify', dto, {
      showLoading: true
    })
  })

  it('修改箱号/铅封号：PUT /j9-transport/waybill/modify-lead-seal-container', async () => {
    http.put.mockResolvedValue({ code: 10000, data: null })
    const dto = { waybillId: 10001, containerNumber: 'TCLU1234567', leadSealNumber: 'SEAL-02' }

    await modifyLeadSealNumber(dto)

    expect(http.put).toHaveBeenCalledWith('/j9-transport/waybill/modify-lead-seal-container', dto, {
      showLoading: true
    })
  })
})
