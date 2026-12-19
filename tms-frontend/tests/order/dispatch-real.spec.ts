import { createPinia, setActivePinia } from 'pinia'
import { beforeEach, expect, it, vi } from 'vitest'
import { loadDispatch, scheduleWaybill } from '@/apis/order/dispatch'
import { useUserStore } from '@/stores/user'

const http = vi.hoisted(() => ({ get: vi.fn(), post: vi.fn() }))
vi.mock('@/plugins/http', () => ({ useHttp: () => http }))
vi.mock('@/mocks', () => ({ MOCK_ENABLED: false, MOCK_BUSINESS_ENABLED: false }))

const vehiclesUrl = '/affairs/vehicle/page/query'
const assignUrl = '/j9-transport/order/assign-driver'
const orderId = '2132281093465903101'
const orderGoodsId = '2132281093465903102'
const vehicleId = '2132281093465903103'
const detail = {
  orderId,
  status: 50,
  enterpriseId: '42',
  nftEnterpriseId: 99,
  goodsList: [{ orderGoodsId, goodsName: '纸箱', goodsQuantity: 5, remainGoodsQuantity: 3 }]
}
const vehicle = { enterpriseId: '42', vehicleId, vehicleNumber: '沪A12345' }
const request = {
  orderId,
  vehicleId,
  driverId: 7,
  goodsFormList: [{ orderGoodsId, goodsQuantity: 2 }],
  businessDate: '2026-12-16',
  loadTime: '2026-12-16 08:00:00',
  unloadTime: '2026-12-16 16:00:00',
  settleMode: 10,
  transportMode: 10,
  cashAmount: 50,
  receiveAmount: 80,
  oilCardAmount: 0
}
let rows: object[]
const ok = (data: unknown) => ({ code: 10000, data })

beforeEach(() => {
  vi.clearAllMocks()
  setActivePinia(createPinia())
  useUserStore().user = {
    id: 'dispatcher',
    username: '调度员',
    userType: 'manager',
    enterpriseId: 42
  }
  rows = [vehicle]
  http.get.mockImplementation(async (url) => {
    if (url === '/j9-transport/order/query-order-detail/' + orderId) return ok(detail)
    if (url === '/affairs/team/fleet/page') return ok({ rows: [] })
    throw new Error(url)
  })
  http.post.mockImplementation(async (url, body) => {
    if (url === '/affairs/driver/page/query')
      return ok({ rows: [{ driverId: '7', driverName: '王师傅' }] })
    if (url === vehiclesUrl) {
      const start = (body.pageIndex - 1) * body.pageSize
      return ok({ rows: rows.slice(start, start + body.pageSize), total: rows.length })
    }
    if (url === assignUrl) return ok(true)
    throw new Error(url)
  })
})

it('只显示当前企业的可用车辆，保留后续分页的车辆及原始长编号', async () => {
  rows = [
    ...Array.from({ length: 98 }, () => ({ ...vehicle, enterpriseId: 99 })),
    { ...vehicle, disabledFlag: 1 },
    { ...vehicle, deletedFlag: true },
    vehicle,
    { ...vehicle, enterpriseId: undefined }
  ]
  const snapshot = await loadDispatch(orderId)
  expect(snapshot.vehicles).toEqual([{ value: vehicleId, label: '沪A12345' }])
  for (const pageIndex of [1, 2]) {
    expect(http.post).toHaveBeenCalledWith(
      vehiclesUrl,
      expect.objectContaining({
        pageIndex,
        enterpriseIdList: [42],
        disabledFlag: 0,
        vehicleType: '',
        vehicleKeyWords: ''
      })
    )
  }
})

it('正常派车只提交一次订单分配，保留货物、车辆和订单编号', async () => {
  const snapshot = await loadDispatch(orderId)
  const result = await scheduleWaybill({
    ...request,
    goodsFormList: [{ orderGoodsId: snapshot.goods[0]!.orderGoodsId, goodsQuantity: 2 }]
  })
  expect(result.goods[0]?.remaining).toBe(1)
  expect(result.waybillNumber).toBeUndefined()
  expect(http.post.mock.calls.filter(([url]) => url === assignUrl)).toHaveLength(1)
  expect(http.post).toHaveBeenCalledWith(
    assignUrl,
    expect.objectContaining({
      orderId,
      vehicleId,
      driverId: '7',
      goodsFormList: [{ orderItemId: orderGoodsId, goodsQuantity: 2 }],
      loadTime: '2026-12-16T08:00:00',
      unloadTime: '2026-12-16T16:00:00'
    }),
    expect.anything()
  )
})

it('选车后车辆转到其他企业，提交时拦截', async () => {
  await loadDispatch(orderId)
  rows = [{ ...vehicle, enterpriseId: 99 }]
  await expect(scheduleWaybill(request)).rejects.toThrow('不属于当前企业')
  expect(http.post.mock.calls.some(([url]) => url === assignUrl)).toBe(false)
})

it('订单与登录企业不一致时不查车、不派车', async () => {
  useUserStore().user!.enterpriseId = 99
  await expect(scheduleWaybill(request)).rejects.toThrow('订单不属于当前企业')
  expect(http.post.mock.calls.some(([url]) => [vehiclesUrl, assignUrl].includes(url))).toBe(false)
})

it('缺少登录和订单企业编号时不会查询全部车辆', async () => {
  useUserStore().user!.enterpriseId = undefined
  http.get.mockResolvedValueOnce(ok({ ...detail, enterpriseId: undefined }))
  await expect(loadDispatch(orderId)).rejects.toThrow('无法确认订单所属企业')
  expect(http.post.mock.calls.some(([url]) => url === vehiclesUrl)).toBe(false)
})

it('登录资料缺少企业时使用 J9 已校验的订单企业，不使用网货企业', async () => {
  useUserStore().user!.enterpriseId = undefined
  await loadDispatch(orderId)
  expect(http.post).toHaveBeenCalledWith(
    vehiclesUrl,
    expect.objectContaining({ enterpriseIdList: ['42'] })
  )
})

it('派车接口返回失败时不显示成功', async () => {
  const post = http.post.getMockImplementation()!
  http.post.mockImplementation((url, body) => (url === assignUrl ? ok(false) : post(url, body)))
  await expect(scheduleWaybill(request)).rejects.toThrow('分配司机失败')
})
