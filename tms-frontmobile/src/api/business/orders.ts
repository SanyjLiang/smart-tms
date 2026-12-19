import type { ApiResult, BackendPage } from './http'
import type { PageQuery } from '@/types/mobile'
import { commonGet } from '@/api/core/endpoint-probe'
import { exactIntegerResponse } from '@/api/core/exact-json'
import alova from '@/api/core/instance'
import { callApi, clone, paginate, unwrap } from './http'

export interface Choice { label: string, value: string }

export interface OrderGoods {
  orderGoodsId?: string
  goodsName: string
  goodsType: string
  goodsQuantity: number
  remainGoodsQuantity?: number
  goodsUnit: number
  remark?: string
}

export interface OrderPath {
  type: number
  province: string
  provinceName: string
  city: string
  cityName: string
  district?: string
  districtName?: string
  address: string
  contactName?: string
  contactPhone?: string
  longitude?: number
  latitude?: number
}

export interface OrderDraft {
  shipperId: string
  scheduleId: string
  businessTypeCode: number
  containerBusinessTypeId?: string
  cabinetId?: string
  orderType?: number
  nftEnterpriseId?: string
  splitTransportFlag?: boolean
  areaId?: string
  distance?: number
  taxPoint?: number
  latestPackingTime?: string
  transportRouteId?: string
  shipperContact?: string
  shipperOrderNumber?: string
  loadTime: string
  unloadTime: string
  singleTripReceiveAmount: number
  singleTripFreightAmount: number
  remark?: string
  goodsList: OrderGoods[]
  pathList: OrderPath[]
}

export interface MobileOrder extends Partial<OrderDraft> {
  orderId: string
  orderNo?: string
  consignor?: string
  shortName?: string
  scheduleName?: string
  status: number
  scheduleFlag?: boolean
  createTime?: string
}

export interface OrderDispatch {
  orderId: string
  driverId: string
  vehicleId: string
  businessDate: string
  settleMode: number
  transportMode: number
  loadTime: string
  unloadTime: string
  receiveAmount: number
  cashAmount: number
  oilCardAmount: number
  containerNumber?: string
  leadSealNumber?: string
  remark?: string
  goodsFormList: { orderItemId: string, goodsQuantity: number }[]
}

export const ORDER_STATUS_LABEL: Record<number, string> = { 50: '运输中', 60: '已完成', 70: '已取消' }
export const ORDER_PATH_LABEL: Record<number, string> = { 1: '提箱', 2: '装货', 3: '卸货', 4: '还箱' }
export const GOODS_TYPES: Choice[] = [
  { label: '普货', value: '0100' },
  { label: '冷藏货物', value: '0200' },
  { label: '危险品', value: '0300' },
  { label: '大件货物', value: '0400' },
]
export const GOODS_UNITS: Choice[] = [
  { label: '车', value: '10' },
  { label: '箱', value: '20' },
  { label: '件', value: '30' },
  { label: '吨', value: '40' },
]

const initialOrders: MobileOrder[] = [{
  orderId: '1001',
  orderNo: 'DD1001',
  status: 50,
  shipperId: '101',
  consignor: '零壹物流',
  scheduleId: '201',
  scheduleName: '李调度',
  businessTypeCode: 1002996,
  loadTime: '2026-12-08 09:00:00',
  unloadTime: '2026-12-08 15:00:00',
  singleTripReceiveAmount: 500,
  singleTripFreightAmount: 350,
  pathList: [
    { type: 2, province: '440000', provinceName: '广东省', city: '440300', cityName: '深圳市', address: '深圳物流园' },
    { type: 3, province: '440000', provinceName: '广东省', city: '440100', cityName: '广州市', address: '广州配送中心' },
  ],
  goodsList: [{ orderGoodsId: '10011', goodsName: '纸箱', goodsType: '0100', goodsQuantity: 20, remainGoodsQuantity: 20, goodsUnit: 30 }],
}]

function seedChoices(kind: 'shipper' | 'employee') {
  return kind === 'shipper' ? [{ value: '101', label: '零壹物流' }] : [{ value: '201', label: '李调度' }]
}

function mockOrders() {
  const key = `tms-mobile-orders:${useUserStore().userInfo?.id || 'preview'}`
  const rows = clone((uni.getStorageSync(key) as MobileOrder[] || initialOrders))
  return { rows, save: () => uni.setStorageSync(key, rows) }
}

function requireOrder(rows: MobileOrder[], id: string) {
  const row = rows.find(order => order.orderId === id)
  if (!row)
    throw new Error('订单不存在')
  return row
}

function normalizeOrder(row: MobileOrder): MobileOrder {
  if (row?.orderId == null)
    throw new Error('接口未返回订单编号')
  return {
    ...row,
    orderId: String(row.orderId),
    shipperId: row.shipperId == null ? undefined : String(row.shipperId),
    scheduleId: row.scheduleId == null ? undefined : String(row.scheduleId),
    goodsList: row.goodsList?.map(item => ({
      ...item,
      orderGoodsId: item.orderGoodsId == null ? undefined : String(item.orderGoodsId),
    })),
  }
}

export function fetchOrders(query: PageQuery, keyword: string, status?: number) {
  return callApi(() => {
    const { rows } = mockOrders()
    const filtered = rows.filter(row => (status == null || row.status === status)
      && [row.orderNo, row.consignor, row.shortName].some(value => value?.includes(keyword)))
    const result = paginate(filtered, query.pageIndex, query.pageSize)
    return { rows: result.list, total: result.total }
  }, async () => {
    // C8 平台：订单分页是 GET `/app/platform/order/query-all`
    const result = unwrap(await alova.Get<ApiResult<BackendPage<MobileOrder>>>('/app/platform/order/query-all', {
      ...exactIntegerResponse,
      params: {
        ...query,
        keywords: keyword || undefined,
        status,
        hideCancelFlag: false,
      },
    }))
    return { rows: (result?.rows ?? []).map(normalizeOrder), total: result?.total ?? 0 }
  })
}

export function fetchOrder(id: string): Promise<MobileOrder> {
  return callApi(
    () => requireOrder(mockOrders().rows, id),
    // C8 平台：订单详情是 GET `/app/platform/order/query-one?orderId=`
    async () => normalizeOrder(unwrap(await alova.Get<ApiResult<MobileOrder>>('/app/platform/order/query-one', {
      ...exactIntegerResponse,
      params: { orderId: id },
    }))),
  )
}

export function publishOrder(payload: OrderDraft): Promise<string> {
  return callApi(() => {
    const { rows, save } = mockOrders()
    const orderId = String(Math.max(Date.now(), Number(rows[0]?.orderId ?? 0) + 1))
    rows.unshift({
      ...clone(payload),
      orderId,
      orderNo: `DD${orderId}`,
      status: 50,
      consignor: seedChoices('shipper').find(item => item.value === payload.shipperId)?.label,
      scheduleName: seedChoices('employee').find(item => item.value === payload.scheduleId)?.label,
      goodsList: payload.goodsList.map((goods, index) => ({
        ...goods,
        orderGoodsId: `${orderId}${index + 1}`,
        remainGoodsQuantity: goods.goodsQuantity,
      })),
    })
    save()
    return orderId
  }, async () => {
    const id = unwrap(await alova.Post<ApiResult<string | number>>('/app/platform/order/add-order', payload, exactIntegerResponse))
    if (id == null || !/^\d+$/.test(String(id)) || Number(id) <= 0)
      throw new Error('接口未返回新订单编号，请在列表核对发布结果')
    return String(id)
  })
}

// 与管理端 requestOrderCancellation 共用订单服务。
export function cancelOrder(id: string) {
  return callApi(() => {
    const { rows, save } = mockOrders()
    const row = requireOrder(rows, id)
    if (row.status !== 50 || row.scheduleFlag)
      throw new Error('当前订单不可取消')
    row.status = 70
    save()
  }, async () => {
    if (!id)
      throw new Error('缺少订单编号')
    const result = await alova.Put<ApiResult<boolean>>(`/order/cancel-order/${encodeURIComponent(id)}`)
    if (unwrap(result) !== true)
      throw new Error('取消订单失败')
  })
}

export function dispatchOrder(payload: OrderDispatch) {
  return callApi(() => {
    const { rows, save } = mockOrders()
    const row = requireOrder(rows, payload.orderId)
    if (row.status !== 50 || !row.goodsList?.length)
      throw new Error('当前订单不可分配')
    for (const allocation of payload.goodsFormList) {
      const goods = row.goodsList.find(item => item.orderGoodsId === allocation.orderItemId)
      if (!goods || allocation.goodsQuantity <= 0 || allocation.goodsQuantity > (goods.remainGoodsQuantity ?? goods.goodsQuantity))
        throw new Error('货物数量已变更，请刷新订单后再指派')
      goods.remainGoodsQuantity = Number(((goods.remainGoodsQuantity ?? goods.goodsQuantity) - allocation.goodsQuantity).toFixed(3))
    }
    row.scheduleFlag = true
    save()
  }, async () => {
    if (unwrap(await alova.Post<ApiResult<boolean>>('/app/platform/order/assign-driver', payload)) !== true)
      throw new Error('指派司机失败')
  })
}

interface AreaChoice { areaCode: string | number, areaName: string }

export function fetchOrderAreas(parentCode: string, keyword: string): Promise<Choice[]> {
  return callApi(() => {
    const areas: Record<string, Choice[]> = {
      0: [{ value: '440000', label: '广东省' }],
      440000: [{ value: '440300', label: '深圳市' }, { value: '440100', label: '广州市' }],
      440300: [{ value: '440305', label: '南山区' }],
      440100: [{ value: '440106', label: '天河区' }],
    }
    return (areas[parentCode] ?? []).filter(item => item.label.includes(keyword))
  }, async () => {
    const data = unwrap(await alova.Get<ApiResult<BackendPage<AreaChoice>>>('/area/query-area-list', {
      params: { parentCode, pageIndex: 1, pageSize: 100 },
    }))
    return (data?.rows ?? []).filter(item => item.areaName.includes(keyword)).map(item => ({ value: String(item.areaCode), label: item.areaName }))
  })
}

export function fetchOrderChoices(kind: 'shipper' | 'employee' | 'cabinet' | 'business', keyword: string): Promise<Choice[]> {
  return callApi(() => {
    const options = kind === 'cabinet'
      ? [{ value: '301', label: '40尺高柜' }]
      : kind === 'business' ? [{ value: '401', label: '集装箱业务' }] : seedChoices(kind)
    return options.filter(item => item.label.includes(keyword))
  }, async () => {
    if (kind === 'shipper') {
      // 按 C8 规范走 data-selection/query-shipper
      const res = await commonGet<BackendPage<{ shipperId: string, consignor: string, shortName?: string }>>(
        'shipperNames',
        { keyword, pageIndex: 1, pageSize: 30 },
        exactIntegerResponse,
      )
      const data = unwrap(res)
      return (data?.rows ?? []).map(item => ({ value: String(item.shipperId), label: item.shortName || item.consignor }))
    }
    if (kind === 'employee') {
      // 按 C8 规范走 data-selection/query-employee
      interface Employee { employeeId: string, actualName: string }
      const res = await commonGet<BackendPage<Employee> | Employee[]>(
        'employeeNames',
        { keyword, pageIndex: 1, pageSize: 30 },
        exactIntegerResponse,
      )
      const data = unwrap(res)
      return (Array.isArray(data) ? data : data?.rows ?? []).map(item => ({ value: String(item.employeeId), label: item.actualName }))
    }
    // C8 平台：柜型 / 业务类型是 GET `/app/platform/order/query-cabinet-types`、`query-business-types`
    const data = kind === 'cabinet'
      ? unwrap(await alova.Get<ApiResult<{ cabinetId: string, cabinetName: string }[]>>('/app/platform/order/query-cabinet-types', exactIntegerResponse))
          .map(item => ({ value: String(item.cabinetId), label: item.cabinetName }))
      : unwrap(await alova.Get<ApiResult<{ businessTypeId: string, businessTypeName: string }[]>>('/app/platform/order/query-business-types', exactIntegerResponse))
          .map(item => ({ value: String(item.businessTypeId), label: item.businessTypeName }))
    return data.filter(item => item.label.includes(keyword))
  })
}
