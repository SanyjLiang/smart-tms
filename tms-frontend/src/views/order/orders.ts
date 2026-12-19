import type { ListQuery } from '@/components/listpage/type'

export const statuses = [
  { value: 50, label: '运输中', color: 'var(--el-color-primary)' },
  { value: 60, label: '已完成', color: 'var(--el-color-success)' },
  { value: 70, label: '已取消', color: 'var(--el-text-color-secondary)' }
]

export type OrderDraft = {
  consignor: string
  scheduleName: string
  transportType: string
  goodsName: string
  placingLocation: string
  unloadingLocation: string
}

type Order = OrderDraft & {
  orderNo: string
  status: number
  createdAt: number
}

export const defaultFilters = () => ({ orderNo: '', consignor: '' })

// 基础页面阶段，演示订单只在开发环境显示。新建单据按账号、订单分别保存。
const exampleRoutes = [
  ['南港贸易', '五金配件', '上海外高桥', '苏州工业园'],
  ['远帆物流', '家用电器', '宁波北仑', '杭州钱塘'],
  ['新桥供应链', '包装材料', '深圳盐田', '东莞松山湖']
] as const

const examples: Order[] = import.meta.env.DEV
  ? Array.from({ length: 15 }, (_, i) => {
      const [consignor, goodsName, placingLocation, unloadingLocation] = exampleRoutes[i % 3]!
      return {
        orderNo: 'DEMO-' + String(15 - i).padStart(4, '0'),
        status: statuses[Math.floor(i / 3) % statuses.length]!.value,
        consignor,
        goodsName,
        placingLocation,
        unloadingLocation,
        transportType: '普货运输',
        scheduleName: '示例调度',
        createdAt: Date.UTC(2026, 10, 15 - i)
      }
    })
  : []

function orderPrefix(userId: string) {
  return 'tms:orders:' + encodeURIComponent(userId) + ':'
}

export function createOrder(userId: string, draft: OrderDraft) {
  const createdAt = Date.now()
  const random = crypto.getRandomValues(new Uint32Array(1))[0]!
  const orderNo = 'DD' + createdAt.toString() + random.toString(16).padStart(8, '0').toUpperCase()
  const order: Order = { ...draft, orderNo, createdAt, status: 50 }
  localStorage.setItem(orderPrefix(userId) + orderNo, JSON.stringify(order))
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
    !Number.isFinite(new Date(order.createdAt).getTime())
  )
    return
  return order as Order
}

export async function loadOrders(
  userId: string | undefined,
  query: ListQuery<ReturnType<typeof defaultFilters>>
) {
  const orders: Order[] = []
  if (userId) {
    const prefix = orderPrefix(userId)
    for (const key of Object.keys(localStorage)) {
      if (key.startsWith(prefix)) {
        const value = localStorage.getItem(key)
        const order = value && parseStoredOrder(value)
        if (order) orders.push(order)
      }
    }
  }
  orders.sort((a, b) => b.createdAt - a.createdAt || b.orderNo.localeCompare(a.orderNo))
  const orderNo = query.filters.orderNo.trim().toUpperCase()
  const consignor = query.filters.consignor.trim().toLowerCase()
  const matches = orders
    .concat(examples)
    .filter(
      (order) =>
        order.orderNo.includes(orderNo) &&
        order.consignor.toLowerCase().includes(consignor) &&
        (query.status === 'all' || query.status === undefined || order.status === query.status)
    )
  const size = query.pageSize ?? 10
  const start = ((query.pageIndex ?? 1) - 1) * size
  return { total: matches.length, rows: matches.slice(start, start + size) }
}
