import { beforeEach, describe, expect, it, vi } from 'vitest'
import {
  FLOW_AUDIT_STATUS,
  SETTLE_MODE,
  SETTLE_TYPE,
  TRANSPORT_MODE,
  WAYBILL_EXCEPTION_TYPE,
  type WaybillAddDTO,
  type WaybillAuditUpdateDTO,
  type WaybillCashSettleDTO,
  type WaybillContractCreateDTO,
  type WaybillCostDTO,
  type WaybillExceptionAddDTO,
  type WaybillOilCardSettleDTO,
  type WaybillUpdateDTO
} from '@/apis/waybill/type'

/**
 * 运单操作类接口契约测试（对应 Apifox tms2611 / J9 运单管理）。
 *
 * - DELETE /j9-transport/waybill/voucher/remove/{id}
 * - PUT    /j9-transport/waybill/update
 * - PUT    /j9-transport/waybill/modify-cancel-status/{waybillId}
 * - PUT    /j9-transport/waybill/finish-transport
 * - PUT    /j9-transport/waybill/audit/update
 * - POST   /j9-transport/waybill/add
 * - POST   /j9-transport/waybill/add-contract
 * - PUT    /j9-transport/waybill/modify-route
 * - POST   /j9-transport/waybill/upload-receipt
 * - GET    /j9-transport/waybill/path/info
 * - GET    /j9-transport/waybill/cost/detail/{waybillId}
 * - PUT    /j9-transport/waybill/modify-cost
 * - POST   /j9-transport/waybill/count-fee-statistics
 * - POST   /j9-transport/waybill/add-oil-card-settlement
 * - POST   /j9-transport/waybill/add-cash-settlement
 * - POST   /j9-transport/waybill/exception/add
 * - GET    /j9-transport/waybill/exception/query-list
 */
const { http } = vi.hoisted(() => ({
  http: {
    get: vi.fn(),
    post: vi.fn(),
    put: vi.fn(),
    delete: vi.fn(),
    getFile: vi.fn()
  }
}))

vi.mock('@/plugins/http', () => ({ useHttp: () => http }))

import {
  addCashSettlement,
  addOilCardSettlement,
  addWaybill,
  addWaybillException,
  cancelWaybill,
  countWaybillFeeStatistics,
  createWaybillContract,
  finishWaybillTransport,
  getWaybillCostDetail,
  getWaybillPathInfo,
  listWaybillExceptions,
  modifyWaybillCost,
  modifyWaybillRoute,
  removeLoadingVoucher,
  updateWaybill,
  updateWaybillAuditStatus,
  uploadWaybillReceipt
} from '@/apis/waybill'

beforeEach(() => {
  vi.clearAllMocks()
})

describe('运单凭证 / 运单管理接口与 j9 契约', () => {
  it('删除凭证：DELETE /j9-transport/waybill/voucher/remove/{id}', async () => {
    http.delete.mockResolvedValue({ code: 10000, data: true })

    await expect(removeLoadingVoucher(2001)).resolves.toBe(true)

    expect(http.delete).toHaveBeenCalledWith(
      '/j9-transport/waybill/voucher/remove/2001',
      undefined,
      {
        showLoading: true
      }
    )
  })

  it('修改运单：PUT /j9-transport/waybill/update', async () => {
    http.put.mockResolvedValue({ code: 10000, data: '修改成功' })
    const dto: WaybillUpdateDTO = {
      waybillId: 10001,
      settleMode: SETTLE_MODE.MONTHLY,
      settleType: SETTLE_TYPE.DRIVER,
      transportMode: TRANSPORT_MODE.LONG_DISTANCE,
      driverId: 301,
      vehicleId: 401,
      businessDate: '2026-12-01',
      loadTime: '2026-12-01 08:00:00',
      unloadTime: '2026-12-01 18:00:00',
      remark: '改派司机'
    }

    await expect(updateWaybill(dto)).resolves.toBe('修改成功')

    expect(http.put).toHaveBeenCalledWith('/j9-transport/waybill/update', dto, {
      showLoading: true
    })
  })

  it('作废运单：PUT /j9-transport/waybill/modify-cancel-status/{waybillId}', async () => {
    http.put.mockResolvedValue({ code: 10000, data: '作废成功' })

    await expect(cancelWaybill(10001)).resolves.toBe('作废成功')

    expect(http.put).toHaveBeenCalledWith(
      '/j9-transport/waybill/modify-cancel-status/10001',
      undefined,
      {
        showLoading: true
      }
    )
  })

  it('完成运输：PUT /j9-transport/waybill/finish-transport', async () => {
    http.put.mockResolvedValue({
      code: 10000,
      data: { waybillId: 10001, waybillStatus: 30, completeTime: '2026-12-01 18:30:00' }
    })

    const result = await finishWaybillTransport(10001)

    expect(http.put).toHaveBeenCalledWith(
      '/j9-transport/waybill/finish-transport',
      { waybillId: 10001 },
      { showLoading: true }
    )
    expect(result.waybillStatus).toBe(30)
  })

  it('修改审核状态：PUT /j9-transport/waybill/audit/update', async () => {
    http.put.mockResolvedValue({ code: 10000, data: '审核通过' })
    const dto: WaybillAuditUpdateDTO = {
      waybillId: 10001,
      auditStatus: FLOW_AUDIT_STATUS.PASSED
    }

    await updateWaybillAuditStatus(dto)

    expect(http.put).toHaveBeenCalledWith('/j9-transport/waybill/audit/update', dto, {
      showLoading: true
    })
  })

  it('新增运单：POST /j9-transport/waybill/add', async () => {
    http.post.mockResolvedValue({ code: 10000, data: '新增成功' })
    const dto: WaybillAddDTO = {
      orderId: 9001,
      receiveAmount: 8600,
      cashAmount: 5200,
      oilCardAmount: 1600,
      goodsFormList: [{ orderGoodsId: 9101, goodsQuantity: 12, remark: '首批' }],
      transportMode: TRANSPORT_MODE.LONG_DISTANCE,
      businessDate: '2026-12-01',
      loadTime: '2026-12-01 08:00:00',
      unloadTime: '2026-12-01 18:00:00',
      settleMode: SETTLE_MODE.MONTHLY,
      driverId: 301,
      vehicleId: 401
    }

    await expect(addWaybill(dto)).resolves.toBe('新增成功')

    expect(http.post).toHaveBeenCalledWith('/j9-transport/waybill/add', dto, { showLoading: true })
  })

  it('生成合同：POST /j9-transport/waybill/add-contract，返回合同主键', async () => {
    http.post.mockResolvedValue({ code: 10000, data: 5001 })
    const dto: WaybillContractCreateDTO = {
      waybillId: 10001,
      signType: 1,
      contractName: '运输合同',
      contractType: 1,
      templateId: 2,
      expirationDate: '2027-12-01 00:00:00'
    }

    await expect(createWaybillContract(dto)).resolves.toBe(5001)

    expect(http.post).toHaveBeenCalledWith('/j9-transport/waybill/add-contract', dto, {
      showLoading: true
    })
  })
})

describe('运单路线 / 回单 / 费用 / 异常接口与 j9 契约', () => {
  it('修改路线：PUT /j9-transport/waybill/modify-route', async () => {
    const data = {
      waybillId: 10001,
      routeName: '洛阳-郑州',
      distance: 160,
      pathList: [
        {
          type: 2 as const,
          province: '410000',
          provinceName: '河南省',
          city: '410300',
          cityName: '洛阳市',
          address: '仓库 A'
        }
      ]
    }
    http.put.mockResolvedValue({
      code: 10000,
      data: { waybillId: 10001, routeName: '洛阳-郑州', distance: 160, pathList: [] }
    })

    const result = await modifyWaybillRoute(data)

    expect(http.put).toHaveBeenCalledWith('/j9-transport/waybill/modify-route', data, {
      showLoading: true
    })
    expect(result.routeName).toBe('洛阳-郑州')
  })

  it('上传回单：POST /j9-transport/waybill/upload-receipt', async () => {
    const data = { waybillId: 10001, receiptAttachment: 'pr/receipt.png' }
    http.post.mockResolvedValue({ code: 10000, data })

    const result = await uploadWaybillReceipt(data)

    expect(http.post).toHaveBeenCalledWith('/j9-transport/waybill/upload-receipt', data, {
      showLoading: true
    })
    expect(result.receiptAttachment).toBe('pr/receipt.png')
  })

  it('路线信息：GET /j9-transport/waybill/path/info', async () => {
    http.get.mockResolvedValue({
      code: 10000,
      data: { waybillId: 10001, distance: 160, pathList: [] }
    })

    const result = await getWaybillPathInfo(10001)

    expect(http.get).toHaveBeenCalledWith('/j9-transport/waybill/path/info', { waybillId: 10001 })
    expect(result.distance).toBe(160)
  })

  it('费用详情：GET /j9-transport/waybill/cost/detail/{waybillId}', async () => {
    http.get.mockResolvedValue({
      code: 10000,
      data: { waybillId: 10001, waybillNumber: 'YD001', costList: [], receiveCostList: [] }
    })

    const result = await getWaybillCostDetail(10001)

    expect(http.get).toHaveBeenCalledWith('/j9-transport/waybill/cost/detail/10001')
    expect(result.waybillNumber).toBe('YD001')
  })

  it('修改费用：PUT /j9-transport/waybill/modify-cost', async () => {
    http.put.mockResolvedValue({ code: 10000, data: '保存成功' })
    const dto: WaybillCostDTO = {
      waybillId: 10001,
      costItemList: [{ waybillCostId: 6001, costAmount: 5200, remark: '现金' }],
      receiveCostItemList: [{ waybillReceiveCostId: 6101, costAmount: 8600 }]
    }

    await modifyWaybillCost(dto)

    expect(http.put).toHaveBeenCalledWith('/j9-transport/waybill/modify-cost', dto, {
      showLoading: true
    })
  })

  it('费用统计：POST /j9-transport/waybill/count-fee-statistics，复用列表筛选字段', async () => {
    http.post.mockResolvedValue({
      code: 10000,
      data: {
        receiveAmount: 8600,
        salaryAmount: 3000,
        carCostAmount: 1600,
        payableAmount: 5200,
        profitAmount: 3400
      }
    })

    const result = await countWaybillFeeStatistics({
      pageIndex: 1,
      pageSize: 20,
      orderNo: ' DD001 ',
      createTimeStart: '2026-12-01',
      createTimeEnd: '2026-12-31'
    })

    expect(http.post).toHaveBeenCalledWith(
      '/j9-transport/waybill/count-fee-statistics',
      expect.objectContaining({
        pageIndex: 1,
        pageSize: 20,
        orderNo: 'DD001',
        startTime: '2026-12-01',
        endTime: '2026-12-31'
      }),
      { showLoading: true }
    )
    const body = http.post.mock.calls[0]?.[1] as Record<string, unknown>
    expect(body).not.toHaveProperty('pageNum')
    expect(body).not.toHaveProperty('createTimeStart')
    expect(result.profitAmount).toBe(3400)
  })

  it('油卡充值申请：POST /j9-transport/waybill/add-oil-card-settlement', async () => {
    http.post.mockResolvedValue({ code: 10000, data: '申请成功' })
    const dto: WaybillOilCardSettleDTO = { waybillId: 10001, oilCardId: 7001, remark: '加油' }

    await addOilCardSettlement(dto)

    expect(http.post).toHaveBeenCalledWith('/j9-transport/waybill/add-oil-card-settlement', dto, {
      showLoading: true
    })
  })

  it('现金费用结算：POST /j9-transport/waybill/add-cash-settlement', async () => {
    http.post.mockResolvedValue({ code: 10000, data: '提交成功' })
    const dto: WaybillCashSettleDTO = { waybillId: 10001, bankId: 8001 }

    await addCashSettlement(dto)

    expect(http.post).toHaveBeenCalledWith('/j9-transport/waybill/add-cash-settlement', dto, {
      showLoading: true
    })
  })

  it('新增运单异常：POST /j9-transport/waybill/exception/add，返回异常主键', async () => {
    http.post.mockResolvedValue({ code: 10000, data: 9001 })
    const dto: WaybillExceptionAddDTO = {
      waybillId: 10001,
      exceptionType: WAYBILL_EXCEPTION_TYPE.LOADING_LOCATION,
      exceptionMessage: '装货地点偏移 500 米'
    }

    await expect(addWaybillException(dto)).resolves.toBe(9001)

    expect(http.post).toHaveBeenCalledWith('/j9-transport/waybill/exception/add', dto, {
      showLoading: true
    })
  })

  it('运单异常列表：GET /j9-transport/waybill/exception/query-list', async () => {
    http.get.mockResolvedValue({
      code: 10000,
      data: [
        {
          exceptionId: 9001,
          waybillId: 10001,
          exceptionType: 10,
          exceptionTypeName: '装货地点位置异常',
          exceptionMessage: '装货地点偏移 500 米'
        }
      ]
    })

    const rows = await listWaybillExceptions(10001)

    expect(http.get).toHaveBeenCalledWith('/j9-transport/waybill/exception/query-list', {
      waybillId: 10001
    })
    expect(rows).toHaveLength(1)
    expect(rows[0]?.exceptionTypeName).toBe('装货地点位置异常')
  })
})
