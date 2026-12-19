import { beforeEach, expect, it, vi } from 'vitest'
import { createPinia, setActivePinia } from 'pinia'
import { loadDispatch, scheduleWaybill } from '@/apis/order/dispatch'
import { createFromForm, findOrder, remaining, updateOrder } from '@/apis/order/order-store'
import type { OrderAddDTO } from '@/apis/order/type'
import { getWaybillDetail, listWaybills } from '@/apis/waybill'
import { useUserStore } from '@/stores/user'

vi.mock('@/mocks', () => ({ MOCK_ENABLED: true, MOCK_BUSINESS_ENABLED: true }))
vi.mock('@/views/business/entity-configs', () => ({
  getEntityConfig: (entity: string) => ({
    list: async () => ({
      rows:
        entity === 'driver'
          ? [{ id: 'driver-1', driverName: '王师傅' }]
          : [{ id: 'vehicle-1', vehicleNumber: '沪A12345' }]
    })
  })
}))

vi.mock('@/config/env', async (importOriginal) => ({
  ...(await importOriginal<typeof import('@/config/env')>()),
  USE_REAL_API: false
}))

beforeEach(() => {
  localStorage.clear()
  setActivePinia(createPinia())
})

it('调度使用当前账号的订单，扣减余量并在运单列表与详情显示新运单', async () => {
  const user = useUserStore()
  user.user = { id: 'dispatch-test', username: '调度员', userType: 'manager' }
  const payload: OrderAddDTO = {
    shipperId: 1001,
    scheduleId: 2001,
    businessTypeCode: 1002996,
    splitTransportFlag: false,
    loadTime: '2026-12-05 08:00:00',
    unloadTime: '2026-12-06 17:00:00',
    singleTripReceiveAmount: 300,
    singleTripFreightAmount: 150,
    goodsList: [{ goodsName: '验收货物', goodsType: '0100', goodsQuantity: 8, goodsUnit: 30 }],
    pathList: [
      { type: 2, address: '发货仓' },
      { type: 3, address: '收货仓' }
    ]
  }
  const orderId = await createFromForm(user.user.id, payload)
  const snapshot = await loadDispatch(orderId)
  const [goods] = snapshot.goods
  expect(goods?.remaining).toBe(8)

  const request = {
    orderId,
    goodsFormList: [{ orderGoodsId: goods!.orderGoodsId, goodsQuantity: 5 }],
    driverId: 'driver-1',
    vehicleId: 'vehicle-1',
    businessDate: '2026-12-05',
    settleMode: 10,
    transportMode: 10,
    loadTime: payload.loadTime,
    unloadTime: payload.unloadTime,
    cashAmount: 150,
    oilCardAmount: 0,
    receiveAmount: 300,
    costItemId: 'FY10002',
    costAmount: 20
  }
  const result = await scheduleWaybill(request)
  expect(result.goods[0]?.remaining).toBe(3)
  expect(remaining(findOrder(user.user.id, String(orderId))!, 0)).toBe(3)
  await expect(scheduleWaybill(request)).rejects.toThrow('当前剩余 3')
  await expect(
    updateOrder(user.user.id, String(orderId), {
      ...payload,
      goodsList: [{ ...payload.goodsList[0]!, goodsQuantity: 4 }]
    })
  ).rejects.toThrow('总量不能少于已分配数量')

  const page = await listWaybills({ pageIndex: 1, pageSize: 10, orderNo: result.orderNo })
  expect(page.rows?.map((row) => row.waybillId)).toEqual([result.waybillId])
  if (result.waybillId == null) throw new Error('模拟派车未返回运单 ID')
  await expect(getWaybillDetail(result.waybillId)).resolves.toMatchObject({
    orderNo: result.orderNo,
    driverName: '王师傅',
    goodsList: [{ goodsName: '验收货物', goodsQuantity: 5 }],
    costList: [{ costName: '装货费', costType: '应收', costAmount: 20 }]
  })
})
