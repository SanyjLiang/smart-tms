import { sameId } from '@/apis/enterprise'
import { listDriverOptions, listFleetOptions } from '@/apis/waybill/options'
import { PAY_STATUS, WAYBILL_STATUS } from '@/apis/waybill/type'
import { getEntityConfig } from '@/views/business/entity-configs'
import { findOrderForDispatch, type OrderVO } from '@/views/order/order-data'
import { nowText } from '@/utils/local-store'
import { GOODS_UNIT_OPTIONS, TRANSPORT_TYPE_OPTIONS } from './constants'
import { dispatchRecords } from './dispatch-records'
import { assignDriver, getOrderDetail, queryVehicles } from './index'
import { MOCK_BUSINESS_ENABLED } from '@/mocks'
import { useUserStore } from '@/stores/user'
import { dispatchGoodsId, findOrder, remaining, unitName, withOrderLock } from './order-store'
import { getCostItemOptions, getFleetOptions } from '@/views/business/configs/options'
import type { OrderAddDTO, OrderDetailVO } from './type'

export const SETTLEMENT_MODES = [
  { value: 10, label: '到付' },
  { value: 20, label: '月结' }
]

export const TRANSPORT_MODES = [
  { value: 10, label: '长途' },
  { value: 20, label: '短驳内部' },
  { value: 30, label: '短驳外部' }
]

export interface DispatchGoods {
  orderGoodsId: number | string
  name: string
  unit: string
  total: number
  remaining: number
  remark?: string
}

export interface DispatchOption {
  value: string | number
  label: string
}

/** 弹窗分配参数。提交 J9 时将货物主键映射为 orderItemId。 */
export interface DispatchRequest {
  orderId: number | string
  goodsFormList: { orderGoodsId: number | string; goodsQuantity: number; remark?: string }[]
  driverId: string | number
  vehicleId: string | number
  fleetId?: string | number
  businessDate: string
  settleMode: number
  transportMode: number
  loadTime: string
  unloadTime: string
  cashAmount: number
  oilCardAmount: number
  receiveAmount: number
  costItemId?: string | number
  costAmount?: number
  remark?: string
}

const fallbackFleets: DispatchOption[] = [
  { value: 3001, label: '零壹物流车队' },
  { value: 3002, label: '华东运输车队' }
]

function availableFleets(): DispatchOption[] {
  const options = getFleetOptions()
  return options.length
    ? options.map((item) => ({ value: item.value, label: item.label }))
    : fallbackFleets
}

export function getDispatchGoods(order: OrderVO, records = dispatchRecords.all()): DispatchGoods[] {
  const source = order.sourceOrder?.goodsList
  const goods = source?.length
    ? source.map((item, index) => ({
        orderGoodsId: item.orderGoodsId ?? -(index + 1),
        name: item.goodsName,
        unit: GOODS_UNIT_OPTIONS.find(({ value }) => value === item.goodsUnit)?.label ?? '',
        total: item.goodsQuantity,
        remark: item.remark
      }))
    : [
        {
          orderGoodsId: -1,
          name: order.goodsName,
          unit: order.goodsUnit,
          total: order.goodsQuantity,
          remark: undefined
        }
      ]

  const allocated = new Map<number | string, number>()
  const orderId = order.orderId ?? order.orderNo
  for (const record of records.filter(
    ({ waybill }) => String(waybill.orderId) === String(orderId)
  )) {
    for (const item of record.goods) {
      const total = allocated.get(item.orderGoodsId) ?? 0
      allocated.set(item.orderGoodsId, total + Math.round(item.goodsQuantity * 1000))
    }
  }
  return goods.map((item) => ({
    ...item,
    remaining:
      Math.max(0, Math.round(item.total * 1000) - (allocated.get(item.orderGoodsId) ?? 0)) / 1000
  }))
}

function getOrderSnapshot(orderId: DispatchRequest['orderId'], userId?: string) {
  if (!MOCK_BUSINESS_ENABLED) throw new Error('当前环境尚未接通订单调度数据')
  const local = findOrder(userId, String(orderId))
  if (local) {
    if (local.status !== 50) throw new Error('当前订单状态不可分配司机')
    return {
      order: {
        ...local,
        sourceOrder: local.payload,
        loadTime: local.payload.loadTime,
        unloadTime: local.payload.unloadTime,
        freightAmount: local.payload.singleTripFreightAmount,
        receiveAmount: local.payload.singleTripReceiveAmount
      },
      goods: (local.payload.goodsList ?? []).map((item, index) => ({
        orderGoodsId: dispatchGoodsId(local, index),
        name: item.goodsName,
        unit: unitName(item.goodsUnit),
        total: item.goodsQuantity,
        remaining: remaining(local, index),
        remark: item.remark
      }))
    }
  }
  const order = findOrderForDispatch(orderId)
  if (!order) throw new Error('订单不存在或已删除')
  if (order.status !== 50) throw new Error('当前订单状态不可分配司机')
  return { order, goods: getDispatchGoods(order) }
}

/** 真实订单详情 → DispatchDialog 需要的订单快照（字段对齐 OrderVO） */
function toDispatchOrderVO(detail: OrderDetailVO): OrderVO {
  const first = detail.goodsList?.[0]
  return {
    orderId: detail.orderId,
    sourceOrder: detail as unknown as OrderAddDTO,
    orderNo: detail.orderNo ?? '',
    status: detail.status ?? 0,
    scheduleName: detail.scheduleName ?? '',
    consignor: detail.consignor ?? '',
    goodsName: first?.goodsName ?? '',
    goodsUnit: GOODS_UNIT_OPTIONS.find(({ value }) => value === first?.goodsUnit)?.label ?? '',
    goodsQuantity: first?.goodsQuantity ?? 0,
    transportType:
      TRANSPORT_TYPE_OPTIONS.find(({ value }) => value === detail.businessTypeCode)?.label ?? '',
    placingLocation: detail.placingLocation ?? '',
    unloadingLocation: detail.unloadingLocation ?? '',
    loadTime: detail.loadTime ?? '',
    unloadTime: detail.unloadTime ?? '',
    receiveAmount: detail.singleTripReceiveAmount ?? 0,
    freightAmount: detail.singleTripFreightAmount ?? 0,
    taxPoint: detail.taxPoint ?? 0,
    remark: detail.remark ?? '',
    createUserName: detail.createUserName ?? '',
    createTime: detail.createTime ?? ''
  }
}

/** 打开弹窗和提交前都按订单所属企业重新取车，防止使用已转出的车辆。 */
async function loadRealDispatch(orderId: DispatchRequest['orderId']) {
  const user = useUserStore()
  const userId = user.user?.id
  const enterpriseId = user.user?.enterpriseId
  const detail = await getOrderDetail(orderId)
  if (!detail) throw new Error('订单不存在或已删除')
  if (detail.status !== 50) throw new Error('当前订单状态不可分配司机')
  const goods: DispatchGoods[] = (detail.goodsList ?? []).map((item) => {
    if (item.orderGoodsId == null) throw new Error('订单货物缺少编号，无法派车')
    return {
      orderGoodsId: item.orderGoodsId,
      name: item.goodsName,
      unit: GOODS_UNIT_OPTIONS.find(({ value }) => value === item.goodsUnit)?.label ?? '',
      total: item.goodsQuantity,
      remaining: item.remainGoodsQuantity ?? item.goodsQuantity,
      remark: item.remark
    }
  })
  const [drivers, rows, fleets] = await Promise.all([
    listDriverOptions(),
    queryVehicles(undefined, detail.enterpriseId),
    listFleetOptions()
  ])
  if (userId !== user.user?.id || enterpriseId !== user.user?.enterpriseId) {
    throw new Error('登录账号或企业已变更，请重新打开')
  }
  const vehicles = rows.map(({ vehicleId, plateNumber }) => ({ value: vehicleId, label: plateNumber }))
  return { order: toDispatchOrderVO(detail), goods, drivers, vehicles, fleets }
}

async function listOptions(entity: 'driver' | 'vehicle', key: 'driverName' | 'vehicleNumber') {
  const config = getEntityConfig(entity)!
  const { rows } = await config.list({ filters: {}, status: 2, pageSize: Number.MAX_SAFE_INTEGER })
  return rows.flatMap((row): DispatchOption[] =>
    typeof row.id === 'string' && typeof row[key] === 'string'
      ? [{ value: row.id, label: row[key] }]
      : []
  )
}

export async function loadDispatch(orderId: DispatchRequest['orderId']) {
  if (MOCK_BUSINESS_ENABLED) {
    const snapshot = getOrderSnapshot(orderId, useUserStore().user?.id)
    const [drivers, vehicles] = await Promise.all([
      listOptions('driver', 'driverName'),
      listOptions('vehicle', 'vehicleNumber')
    ])
    return { ...snapshot, drivers, vehicles, fleets: availableFleets() }
  }
  return loadRealDispatch(orderId)
}

export function isDispatchNumber(value: unknown, decimals: number): value is number {
  return (
    typeof value === 'number' &&
    Number.isFinite(value) &&
    value >= 0 &&
    Number.isSafeInteger(Math.round(value * 10 ** decimals)) &&
    Number(value.toFixed(decimals)) === value
  )
}

/** 订单派车由 J9 一次完成企业校验、生成运单、关联货物和更新订单状态。 */
async function scheduleWaybillReal(request: DispatchRequest) {
  const snapshot = await loadRealDispatch(request.orderId)
  const driver = snapshot.drivers.find(({ value }) => sameId(value, request.driverId))
  const vehicle = snapshot.vehicles.find(({ value }) => sameId(value, request.vehicleId))
  const fleet = snapshot.fleets.find(({ value }) => sameId(value, request.fleetId))
  if (!vehicle) throw new Error('所选车辆已不可用或不属于当前企业，请重新打开后选择')
  if (!driver || (request.fleetId != null && !fleet)) {
    throw new Error('司机或车队已不可用，请重新打开后选择')
  }
  if (
    ![request.cashAmount, request.oilCardAmount, request.receiveAmount].every((value) =>
      isDispatchNumber(value, 2)
    )
  ) {
    throw new Error('金额必须为非负数，最多两位小数')
  }
  if (
    !request.businessDate ||
    !request.loadTime ||
    !request.unloadTime ||
    request.unloadTime < request.loadTime ||
    !SETTLEMENT_MODES.some(({ value }) => value === request.settleMode) ||
    !TRANSPORT_MODES.some(({ value }) => value === request.transportMode)
  ) {
    throw new Error('请核对业务日期、装卸时间、结算方式和运输方式')
  }
  const entries = request.goodsFormList
  if (
    !entries.length ||
    new Set(entries.map(({ orderGoodsId }) => String(orderGoodsId))).size !== entries.length
  ) {
    throw new Error('请选择至少一项货物，每项只能分配一次')
  }
  for (const entry of entries) {
    const item = snapshot.goods.find(({ orderGoodsId }) => sameId(orderGoodsId, entry.orderGoodsId))
    if (!item || !isDispatchNumber(entry.goodsQuantity, 3) || entry.goodsQuantity <= 0) {
      throw new Error('本单货物量必须为正数，最多三位小数')
    }
    if (entry.goodsQuantity > item.remaining) {
      throw new Error(`${item.name}剩余量 ${item.remaining} ${item.unit}，请调整分配量`)
    }
  }

  const assigned = await assignDriver({
    orderId: request.orderId,
    receiveAmount: request.receiveAmount,
    cashAmount: request.cashAmount,
    oilCardAmount: request.oilCardAmount,
    goodsFormList: entries.map(({ orderGoodsId, goodsQuantity, remark }) => ({
      orderItemId: orderGoodsId,
      goodsQuantity,
      remark
    })),
    transportMode: request.transportMode,
    businessDate: request.businessDate,
    loadTime: request.loadTime.replace(' ', 'T'),
    unloadTime: request.unloadTime.replace(' ', 'T'),
    settleMode: request.settleMode,
    driverId: driver.value,
    vehicleId: vehicle.value,
    fleetId: fleet?.value,
    remark: request.remark
  })
  if (!assigned) throw new Error('分配司机失败，请刷新订单后重试')
  const goods = snapshot.goods.map((item) => {
    const used = entries
      .filter(({ orderGoodsId }) => sameId(orderGoodsId, item.orderGoodsId))
      .reduce((sum, entry) => sum + entry.goodsQuantity, 0)
    return { ...item, remaining: Math.max(0, Number((item.remaining - used).toFixed(3))) }
  })
  // 订单派车只返回成功标志，不返回运单号。
  return { waybillId: undefined, waybillNumber: undefined, orderNo: snapshot.order.orderNo, goods }
}

export async function scheduleWaybill(request: DispatchRequest) {
  if (!MOCK_BUSINESS_ENABLED) {
    return scheduleWaybillReal(request)
  }

  const user = useUserStore()
  const userId = user.user?.id
  const [drivers, vehicles] = await Promise.all([
    listOptions('driver', 'driverName'),
    listOptions('vehicle', 'vehicleNumber')
  ])
  const driver = drivers.find(({ value }) => value === request.driverId)
  const vehicle = vehicles.find(({ value }) => value === request.vehicleId)
  const fleets = availableFleets()
  const fleet = fleets.find(({ value }) => value === request.fleetId)
  if (!driver || !vehicle || (request.fleetId != null && !fleet)) {
    throw new Error('司机、车辆或车队已不可用，请重新打开后选择')
  }
  if (
    ![request.cashAmount, request.oilCardAmount, request.receiveAmount].every((value) =>
      isDispatchNumber(value, 2)
    )
  ) {
    throw new Error('金额必须为非负数，最多两位小数')
  }
  const costAmount = Number(request.costAmount ?? 0)
  const costItem = request.costItemId
    ? getCostItemOptions().find((item) => String(item.value) === String(request.costItemId))
    : undefined
  if (!isDispatchNumber(costAmount, 2) || (costAmount > 0 && !costItem)) {
    throw new Error('请选择有效的费用项目，并填写非负费用金额')
  }
  if (
    !request.businessDate ||
    !request.loadTime ||
    !request.unloadTime ||
    request.unloadTime < request.loadTime ||
    !SETTLEMENT_MODES.some(({ value }) => value === request.settleMode) ||
    !TRANSPORT_MODES.some(({ value }) => value === request.transportMode)
  ) {
    throw new Error('请核对业务日期、装卸时间、结算方式和运输方式')
  }

  const commit = () => {
    if (userId !== user.user?.id) throw new Error('登录账号已变更，请重新打开')
    const { order, goods } = getOrderSnapshot(request.orderId, userId)
    const entries = request.goodsFormList
    if (
      !entries.length ||
      new Set(entries.map(({ orderGoodsId }) => orderGoodsId)).size !== entries.length
    ) {
      throw new Error('请选择至少一项货物，每项只能分配一次')
    }

    const allocations = entries.map((entry) => {
      const item = goods.find(({ orderGoodsId }) => orderGoodsId === entry.orderGoodsId)
      if (!item || !isDispatchNumber(entry.goodsQuantity, 3) || entry.goodsQuantity <= 0) {
        throw new Error('本单货物量必须为正数，最多三位小数')
      }
      if (entry.goodsQuantity > item.remaining) {
        throw new Error(`${item.name}当前剩余 ${item.remaining} ${item.unit}，请调整分配量`)
      }
      return { ...entry, name: item.name, unit: item.unit }
    })
    const records = dispatchRecords.all()
    const waybillId = Math.max(Date.now(), Number(records[0]?.waybill.waybillId ?? 0) + 1)
    const waybillNumber = `TYD${waybillId}`
    dispatchRecords.replace([
      {
        waybill: {
          waybillId,
          waybillNumber,
          waybillStatus: WAYBILL_STATUS.WAIT_RECEIVE,
          payStatus: PAY_STATUS.NOT_APPLIED,
          orderId: request.orderId,
          orderNo: order.orderNo,
          shipperId: order.sourceOrder?.shipperId,
          shipperName: order.consignor,
          dispatcherName: order.scheduleName,
          driverId: driver.value,
          driverName: driver.label,
          vehicleId: vehicle.value,
          vehicleNumber: vehicle.label,
          fleetId: fleet?.value,
          fleetName: fleet?.label,
          placingLocation: order.placingLocation,
          unloadingLocation: order.unloadingLocation,
          loadTime: request.loadTime,
          unloadTime: request.unloadTime,
          businessDate: request.businessDate,
          transportMode: request.transportMode,
          settleMode: request.settleMode,
          payableCashAmount: request.cashAmount,
          payableOilCardAmount: request.oilCardAmount,
          payableAmount: Number((request.cashAmount + request.oilCardAmount).toFixed(2)),
          receiveAmount: request.receiveAmount,
          costList:
            costItem && costAmount > 0
              ? [
                  {
                    costName: costItem.label,
                    costType: costItem.type === 2 ? '应付' : '应收',
                    costAmount
                  }
                ]
              : [],
          remark: request.remark,
          createTime: nowText()
        },
        goods: allocations
      },
      ...records
    ])
    return {
      waybillId,
      waybillNumber,
      orderNo: order.orderNo,
      goods: getOrderSnapshot(request.orderId, userId).goods
    }
  }

  const save = () => (userId ? withOrderLock(userId, String(request.orderId), commit) : commit())
  return navigator.locks ? navigator.locks.request('tms:dispatch', save) : save()
}
