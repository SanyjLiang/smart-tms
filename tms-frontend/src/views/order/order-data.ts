import type { ListQuery, StatusOption } from '@/components/listpage/type'
import { createLocalTable, createNo, nowText, slicePage } from '@/utils/local-store'
import type { OrderAddDTO } from '@/apis/order/type'

/**
 * 订单本地数据层
 *
 * 字段对齐数据库 `t_order`（订单号 / 货主 / 调度员 / 运输类型 / 装货地点 / 卸货地点 / 运价 / 状态）。
 * TODO 后端接口就绪后改为调用 `GET /order/query-all`、`POST /order`、`PUT /order`、`DELETE /order/{id}`，
 *      本文件其余逻辑可删除。
 */

/** 订单状态选项（与参考首页/筛选页签一致） */
export const ORDER_STATUS_OPTIONS: StatusOption[] = [
  { value: 50, label: '运输中', color: 'var(--el-color-primary)' },
  { value: 60, label: '已完成', color: 'var(--el-color-success)' },
  { value: 70, label: '已取消', color: 'var(--el-color-text-secondary)' }
]

/** 列表页状态页签 */
export const ORDER_TABS: StatusOption[] = [{ value: 'all', label: '全部' }, ...ORDER_STATUS_OPTIONS]

/** 运输类型选项 */
export const ORDER_TRANSPORT_TYPES = ['普货运输', '集装箱运输', '冷藏运输', '大件运输'] as const

/** 订单数据模型（对应 t_order 主要字段） */
export interface OrderVO {
  orderId?: number
  sourceOrder?: OrderAddDTO
  /** 订单编号 */
  orderNo: string
  /** 订单状态：50 运输中 60 已完成 70 已取消 */
  status: number
  /** 调度员 */
  scheduleName: string
  /** 货主全称 */
  consignor: string
  /** 货物名称 */
  goodsName: string
  /** 货物单位 */
  goodsUnit: string
  /** 货物量 */
  goodsQuantity: number
  /** 运输类型 */
  transportType: string
  /** 装货地点 */
  placingLocation: string
  /** 卸货地点 */
  unloadingLocation: string
  /** 装货时间 */
  loadTime: string
  /** 卸货时间 */
  unloadTime: string
  /** 单趟应收金额 */
  receiveAmount: number
  /** 单趟应付金额 */
  freightAmount: number
  /** 税点（%） */
  taxPoint: number
  /** 备注 */
  remark: string
  /** 创建人 */
  createUserName: string
  /** 创建时间 */
  createTime: string
}

/** 新增 / 编辑订单提交字段 */
export type OrderDraft = Omit<
  OrderVO,
  'orderId' | 'sourceOrder' | 'orderNo' | 'status' | 'createUserName' | 'createTime'
>

/** 订单列表查询条件 */
export type OrderQuery = {
  /** 订单号 */
  orderNo: string
  /** 货主名称 */
  consignor: string
}

/** 查询条件默认值 */
export const defaultOrderFilters = (): OrderQuery => ({ orderNo: '', consignor: '' })

/** 示例数据：仅开发环境写入 */
function seedOrders(): OrderVO[] {
  const routes: Array<[string, string, string, string, string, string]> = [
    ['速运科技', '五金配件', '上海外高桥', '苏州工业园', '华东', '张伟'],
    ['易运科技', '家用电器', '宁波北仑', '杭州钱塘', '华东', '王强'],
    ['中达物流', '包装材料', '深圳盐田', '东莞松山湖', '华南', '刘洋'],
    ['华铁供应链', '钢材卷板', '天津港', '石家庄正定', '华北', '陈刚'],
    ['顺通货运', '服装面料', '广州南沙', '长沙望城', '华中', '杨帆'],
    ['远达国际', '化工原料', '青岛前湾', '郑州航空港', '华中', '黄磊']
  ]
  return Array.from({ length: 12 }, (_, index) => {
    const [consignor, goodsName, placing, unloading, , scheduleName] = routes[index % routes.length]!
    const status = [50, 50, 60, 70][index % 4] ?? 50
    const day = String(28 - (index % 20)).padStart(2, '0')
    return {
      orderNo: `DD202611${day}${String(1001 + index)}`,
      status,
      scheduleName,
      consignor,
      goodsName,
      goodsUnit: '吨',
      goodsQuantity: 12 + index * 3,
      transportType: index % 3 === 0 ? '集装箱运输' : '普货运输',
      placingLocation: placing,
      unloadingLocation: unloading,
      loadTime: `2026-11-${day} 08:30:00`,
      unloadTime: `2026-11-${day} 18:00:00`,
      receiveAmount: 8600 + index * 420,
      freightAmount: 6800 + index * 350,
      taxPoint: 9,
      remark: index % 4 === 3 ? '客户取消，已作废' : '',
      createUserName: '系统管理员',
      createTime: `2026-11-${day} 07:${String(15 + index).padStart(2, '0')}:00`
    }
  })
}

const table = createLocalTable<OrderVO>('tms:order:v1', seedOrders)

/**
 * 分页查询订单
 * @param query 列表查询条件（含状态页签、分页）
 */
export async function listOrders(query: ListQuery<OrderQuery>) {
  const orderNo = query.filters.orderNo.trim().toUpperCase()
  const consignor = query.filters.consignor.trim().toLowerCase()
  const status = query.status
  const rows = table
    .all()
    .filter(
      (item) =>
        (!orderNo || item.orderNo.toUpperCase().includes(orderNo)) &&
        (!consignor || item.consignor.toLowerCase().includes(consignor)) &&
        (status === undefined || status === 'all' || item.status === status)
    )
    .sort((a, b) => b.createTime.localeCompare(a.createTime))
  return slicePage(rows, query.pageIndex, query.pageSize)
}

/**
 * 读取订单详情
 * @param orderNo 订单号
 */
export function getOrder(orderNo: string) {
  return table.all().find((item) => item.orderNo === orderNo)
}

export function findOrderForDispatch(orderId: number | string) {
  return table.all().find((item) => String(item.orderId ?? item.orderNo) === String(orderId))
}

/**
 * 按订单 ID 查询本地订单（仅 dev/mock 使用）
 * 正式联调时由订单详情接口替代。
 * @param orderId 订单 ID
 */
export function getOrderById(orderId: number) {
  return table.all().find((item) => item.orderId === orderId)
}

/**
 * 新增订单
 * @param draft 表单数据
 */
export async function createOrder(draft: OrderDraft, sourceOrder?: OrderAddDTO) {
  const orderNo = createNo('DD')
  const orderId = Math.max(Date.now(), ...table.all().map((order) => order.orderId ?? 0)) + 1
  table.insert({
    ...draft,
    orderId,
    sourceOrder,
    orderNo,
    status: 50,
    createUserName: '当前用户',
    createTime: nowText()
  })
  return orderNo
}

/**
 * 修改订单
 * @param orderNo 订单号
 * @param draft 表单数据
 */
export async function updateOrder(orderNo: string, draft: OrderDraft) {
  const current = getOrder(orderNo)
  if (!current) throw new Error('订单不存在或已被删除')
  table.update({ ...current, ...draft }, 'orderNo')
}

/**
 * 整页编辑订单：同时更新完整 sourceOrder 与列表摘要
 * @param orderId 订单 ID
 * @param sourceOrder 完整订单提交数据
 * @param draft 列表摘要字段
 */
export async function updateOrderFromSource(
  orderId: number,
  sourceOrder: OrderAddDTO,
  draft: OrderDraft
) {
  const current = getOrderById(orderId)
  if (!current) throw new Error('订单不存在或已被删除')
  table.update({ ...current, ...draft, sourceOrder }, 'orderNo')
}

/**
 * 修改订单状态（完成 / 取消）
 * @param orderNo 订单号
 * @param status 目标状态：60 已完成 70 已取消
 */
export async function changeOrderStatus(orderNo: string, status: number) {
  const current = getOrder(orderNo)
  if (!current) throw new Error('订单不存在或已被删除')
  table.update({ ...current, status }, 'orderNo')
}

/**
 * 批量删除订单
 * @param orderNos 订单号集合
 */
export async function removeOrders(orderNos: string[]) {
  table.remove(orderNos, 'orderNo')
}

/** 恢复示例数据（供开发调试使用） */
export function resetOrders() {
  table.reset()
}
