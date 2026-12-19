import type { OrderAddDTO, OrderPathDTO } from '@/apis/order/type'
import { GOODS_UNIT_OPTIONS, TRANSPORT_TYPE_OPTIONS } from '@/apis/order/constants'
import { SHIPPERS, EMPLOYEES } from '@/apis/order/mock'
import { recordsForOrder } from './dispatch-records'
import type { ListQuery } from '@/components/listpage/type'

export const statuses = [
  { value: 50, label: '运输中', color: 'var(--el-color-primary)' },
  { value: 60, label: '已完成', color: 'var(--el-color-success)' },
  { value: 70, label: '已取消', color: 'var(--el-text-color-secondary)' }
]

type OrderDraft = {
  consignor: string
  scheduleName: string
  transportType: string
  goodsName: string
  placingLocation: string
  unloadingLocation: string
}

type LegacyOrder = OrderDraft & {
  orderNo: string
  status: number
  createdAt: number
}

export const defaultFilters = () => ({
  orderNo: '',
  consignor: '',
  salesName: '',
  scheduleName: '',
  keyword: '',
  goodsType: '',
  dates: [] as string[],
  hideCancelled: true
})
export type Filters = ReturnType<typeof defaultFilters>
export interface Order extends LegacyOrder {
  orderId: string
  salesName: string
  payload: Partial<OrderAddDTO>
  waybills: Dispatch[]
}
export interface Dispatch {
  id: string
  driver: string
  vehicle: string
  goodsIndex: number
  quantity: number
  createdAt: number
}

// 基础页面阶段，演示订单只在开发环境显示。新建单据按账号、订单分别保存。
const exampleRoutes = [
  ['五金配件', '上海外高桥', '苏州工业园'],
  ['家用电器', '宁波北仑', '杭州钱塘'],
  ['包装材料', '深圳盐田', '东莞松山湖']
] as const

const examples: Order[] = import.meta.env.DEV
  ? Array.from({ length: 15 }, (_, i) => {
      const [goodsName, placingLocation, unloadingLocation] = exampleRoutes[i % 3]!
      return {
        orderNo: 'DEMO-' + String(15 - i).padStart(4, '0'),
        status: statuses[Math.floor(i / 3) % statuses.length]!.value,
        consignor: SHIPPERS[i % 3]!.consignor,
        goodsName,
        placingLocation,
        unloadingLocation,
        transportType: '普货运输',
        scheduleName: EMPLOYEES[0]!.actualName,
        createdAt: Date.UTC(2026, 10, 15 - i),
        orderId: 'DEMO-' + String(15 - i).padStart(4, '0'),
        salesName: ['陈晨', '林青', '周明'][i % 3]!,
        payload: {
          shipperId: 1001 + (i % 3),
          scheduleId: 2001,
          businessTypeCode: 1002996,
          loadTime: '2026-11-16 10:00:00',
          unloadTime: '2026-11-17 18:00:00',
          goodsList: [
            { goodsName, goodsQuantity: 10 + i, goodsType: i % 2 ? '0200' : '0100', goodsUnit: 30 }
          ],
          pathList: [
            { type: 2, address: placingLocation },
            { type: 3, address: unloadingLocation }
          ]
        },
        waybills: []
      }
    })
  : []

function orderPrefix(userId: string) {
  return 'tms:orders:' + encodeURIComponent(userId) + ':'
}

export function address(path: OrderPathDTO) {
  return [path.provinceName, path.cityName, path.districtName, path.address]
    .filter(Boolean)
    .join(' ')
}
function store(user: string, order: Order) {
  if (!user) throw new Error('请重新登录后操作')
  localStorage.setItem(orderPrefix(user) + order.orderNo, JSON.stringify(order))
}
function fromForm(payload: OrderAddDTO) {
  const locations = (type: number) =>
    payload.pathList
      .filter((p) => p.type === type)
      .map(address)
      .join('、')
  return {
    payload,
    consignor:
      SHIPPERS.find((s) => s.shipperId === payload.shipperId)?.consignor ??
      String(payload.shipperId),
    scheduleName:
      EMPLOYEES.find((e) => e.employeeId === payload.scheduleId)?.actualName ??
      String(payload.scheduleId),
    transportType:
      TRANSPORT_TYPE_OPTIONS.find((t) => t.value === payload.businessTypeCode)?.label ?? '—',
    goodsName: payload.goodsList.map((g) => g.goodsName).join('、'),
    placingLocation: locations(2),
    unloadingLocation: locations(3)
  }
}
export async function createFromForm(user: string, data: OrderAddDTO) {
  const create = () => {
    const createdAt = Date.now()
    let id: number
    do {
      id = createdAt * 1000 + (crypto.getRandomValues(new Uint32Array(1))[0]! % 1000)
    } while (localStorage.getItem(orderPrefix(user) + 'DD' + id))
    store(user, {
      ...fromForm(data),
      orderId: String(id),
      orderNo: 'DD' + id,
      createdAt,
      status: 50,
      salesName: '',
      waybills: []
    })
    return id
  }
  if (navigator.locks) return navigator.locks.request(orderPrefix(user) + 'create', create)
  return create()
}
function parseStoredOrder(value: string): Order | undefined {
  let order: Partial<Order> | null
  try {
    order = JSON.parse(value)
  } catch {
    return
  }
  if (
    !order ||
    typeof order.orderNo !== 'string' ||
    typeof order.consignor !== 'string' ||
    typeof order.scheduleName !== 'string' ||
    typeof order.transportType !== 'string' ||
    typeof order.goodsName !== 'string' ||
    typeof order.placingLocation !== 'string' ||
    typeof order.unloadingLocation !== 'string' ||
    typeof order.status !== 'number' ||
    typeof order.createdAt !== 'number' ||
    !Number.isFinite(new Date(order.createdAt).getTime()) ||
    (order.orderId !== undefined && typeof order.orderId !== 'string') ||
    (order.salesName !== undefined && typeof order.salesName !== 'string') ||
    (order.payload !== undefined &&
      (!order.payload ||
        typeof order.payload !== 'object' ||
        (order.payload.pathList !== undefined &&
          (!Array.isArray(order.payload.pathList) ||
            !order.payload.pathList.every((p) => p && typeof p.type === 'number'))) ||
        (order.payload.goodsList !== undefined &&
          (!Array.isArray(order.payload.goodsList) ||
            !order.payload.goodsList.every(
              (g) => g && typeof g.goodsName === 'string' && Number.isFinite(g.goodsQuantity)
            ))))) ||
    (order.waybills !== undefined &&
      (!Array.isArray(order.waybills) ||
        !order.waybills.every(
          (w) =>
            w &&
            typeof w.id === 'string' &&
            Number.isInteger(w.goodsIndex) &&
            Number.isFinite(w.quantity)
        )))
  )
    return
  return {
    orderId: order.orderNo,
    salesName: '',
    payload: {
      pathList: [
        { type: 2, address: order.placingLocation },
        { type: 3, address: order.unloadingLocation }
      ]
    },
    waybills: [],
    ...order
  } as Order
}

export function allOrders(userId: string | undefined) {
  const orders: Order[] = []
  if (userId) {
    const prefix = orderPrefix(userId)
    for (const key of Object.keys(localStorage)) {
      if (key.startsWith(prefix)) {
        const value = localStorage.getItem(key)
        const order = value && parseStoredOrder(value)
        if (order && key === prefix + order.orderNo) orders.push(order)
      }
    }
  }
  const saved = new Set(orders.map((o) => o.orderId))
  return [
    ...orders.sort((a, b) => b.createdAt - a.createdAt || b.orderNo.localeCompare(a.orderNo)),
    ...examples.filter((o) => !saved.has(o.orderId))
  ]
}
export function findOrder(user: string | undefined, id: string) {
  return allOrders(user).find((o) => o.orderId === id)
}
export function dispatchGoodsId(order: Order, index: number) {
  return order.payload.goodsList?.[index]?.orderGoodsId ?? -(index + 1)
}

function scheduledQuantity(order: Order, index: number) {
  const id = dispatchGoodsId(order, index)
  return recordsForOrder(order.orderId)
    .flatMap((record) => record.goods)
    .filter((goods) => goods.orderGoodsId === id)
    .reduce((sum, goods) => sum + goods.goodsQuantity, 0)
}

export function remaining(order: Order, index: number) {
  const total = order.payload.goodsList?.[index]?.goodsQuantity ?? 0
  if (order.status !== 50) return 0
  const assigned = order.waybills
    .filter((w) => w.goodsIndex === index)
    .reduce((sum, w) => sum + w.quantity, 0)
  return Math.max(0, Number((total - assigned - scheduledQuantity(order, index)).toFixed(3)))
}
export const unitName = (unit: number) =>
  GOODS_UNIT_OPTIONS.find((u) => u.value === unit)?.label ?? ''
export function loadOrders(user: string | undefined, query: ListQuery<Filters>) {
  const f = query.filters
  const includes = (field: string, value: string) =>
    field.toLowerCase().includes(value.trim().toLowerCase())
  const matches = allOrders(user).filter((o) => {
    const date = new Date(o.createdAt).toLocaleDateString('sv-SE')
    return (
      includes(o.orderNo, f.orderNo) &&
      includes(o.consignor, f.consignor) &&
      includes(o.salesName, f.salesName) &&
      includes(o.scheduleName, f.scheduleName) &&
      includes(
        [
          o.orderNo,
          o.goodsName,
          o.consignor,
          o.payload.shipperOrderNumber,
          o.placingLocation,
          o.unloadingLocation
        ].join(' '),
        f.keyword
      ) &&
      (!f.goodsType || o.payload.goodsList?.some((g) => g.goodsType === f.goodsType)) &&
      (!f.dates?.[0] || date >= f.dates[0]) &&
      (!f.dates?.[1] || date <= f.dates[1]) &&
      (!f.hideCancelled || o.status !== 70 || query.status === 70) &&
      (query.status === undefined || query.status === 'all' || o.status === query.status)
    )
  })
  const size = query.pageSize ?? 10,
    start = ((query.pageIndex ?? 1) - 1) * size
  return { rows: matches.slice(start, start + size), total: matches.length }
}

// 同一订单的编辑、取消、调度均在锁内重读并一次写入，避免重复扣量。
export function withOrderLock<T>(user: string, id: string, task: () => T) {
  return navigator.locks ? navigator.locks.request(orderPrefix(user) + id, task) : task()
}
async function changeOrder(user: string, id: string, change: (order: Order) => void) {
  const apply = () => {
    const order = findOrder(user, id)
    if (!order || order.status !== 50) throw new Error('订单不存在或状态已变更，请刷新后重试')
    change(order)
    store(user, order)
  }
  await withOrderLock(user, id, apply)
}
export function updateOrder(user: string, id: string, data: OrderAddDTO) {
  return changeOrder(user, id, (o) => {
    for (const [index, old] of (o.payload.goodsList ?? []).entries()) {
      const assigned = old.goodsQuantity - remaining(o, index)
      if (assigned <= 0) continue
      const next = data.goodsList[index]
      if (
        !next ||
        old.orderGoodsId !== next.orderGoodsId ||
        old.goodsName !== next.goodsName ||
        old.goodsType !== next.goodsType ||
        old.goodsUnit !== next.goodsUnit ||
        next.goodsQuantity < Number(assigned.toFixed(3))
      ) {
        throw new Error('已分配的货物须保留原位置、名称、类型和单位，总量不能少于已分配数量')
      }
    }
    Object.assign(o, fromForm(data))
  })
}
export function cancelOrder(user: string, id: string) {
  return changeOrder(user, id, (o) => {
    o.status = 70
  })
}
export function dispatchOrder(
  user: string,
  id: string,
  driver: string,
  vehicle: string,
  index: number,
  quantity: number
) {
  return changeOrder(user, id, (o) => {
    if (!driver.trim() || !vehicle.trim()) throw new Error('请填写司机和车辆')
    if (
      !o.payload.goodsList?.[index] ||
      !Number.isFinite(quantity) ||
      quantity <= 0 ||
      quantity > remaining(o, index) ||
      quantity !== Number(quantity.toFixed(3))
    )
      throw new Error('分配数量超出当前可分配范围')
    o.waybills = [
      ...o.waybills,
      {
        id: 'YD' + o.orderId + '-' + (o.waybills.length + 1),
        driver: driver.trim(),
        vehicle: vehicle.trim(),
        goodsIndex: index,
        quantity,
        createdAt: Date.now()
      }
    ]
  })
}
