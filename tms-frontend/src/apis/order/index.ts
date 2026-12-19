import { businessPage, parseEnterpriseResponse, sameId } from '@/apis/enterprise'
import { MOCK_BUSINESS_ENABLED } from '@/mocks'
import { useHttp } from '@/plugins/http'
import { cancelOrder, createFromForm } from '@/apis/order/order-store'
import { useUserStore } from '@/stores/user'
import { getShipperOptions } from '@/apis/shipper'
import * as mock from './mock'
import type {
  AreaVO,
  CabinetVO,
  ContainerBusinessTypeVO,
  DriverVO,
  EmployeeVO,
  OrderAddDTO,
  OrderAssignDriverDTO,
  OrderDetailVO,
  OrderPageQuery,
  OrderPageVO,
  OrderUpdateDTO,
  PageDTO,
  RouteNameVO,
  ShipperVO,
  TransportRouteDetailVO,
  VehicleVO
} from './type'

/**
 * 订单相关接口
 * 接口路径与《java.md》J9/订单管理保持一致。
 *
 * 联调开关：后端 J9 /order/* 就绪后把 ORDER_API_MOCK 改成 false，
 * 订单增改查与各类下拉即走真实接口，页面无需修改。
 */
export const ORDER_API_MOCK = false

/** 业务 mock 开关：VITE_USE_MOCK=true 且 VITE_USE_MOCK_API 未显式关闭时，各下拉才走本地假数据 */
const useRouteMock = import.meta.env.DEV && import.meta.env.VITE_USE_MOCK !== 'false'
  && import.meta.env.VITE_USE_MOCK_API !== 'false'

/** 订单模块基础路径（j9 服务网关统一挂在 /j9-transport 下） */
const BASE_URL = '/j9-transport/order'

/**
 * 新增订单
 * POST /order/add-order
 * @param data 订单数据
 * @returns 订单ID
 */
export async function createOrder(data: OrderAddDTO): Promise<number | string> {
  if (ORDER_API_MOCK) return createFromForm(useUserStore().user?.id ?? '', data)
  const http = useHttp()
  // 保存并分配时，新增接口的订单 ID 位于 data 而非 orderId 字段。
  const res = await http.post<number | string>(`${BASE_URL}/add-order`, data, {
    showLoading: true,
    transformResponse: [parseEnterpriseResponse]
  })
  if (res.code !== 10000 || res.data == null) {
    throw new Error(res.message || '创建订单失败')
  }
  return res.data
}

/**
 * 修改订单（编辑保存）
 * PUT /order/modify-order
 * @param data 订单数据，必须带 orderId，子表行带 orderPathId / orderGoodsId
 */
export async function updateOrder(data: OrderUpdateDTO): Promise<boolean> {
  if (ORDER_API_MOCK) return mock.mockUpdateOrder(data)
  const http = useHttp()
  const res = await http.put<boolean>(`${BASE_URL}/modify-order`, data, { showLoading: true })
  if (res.code !== 10000) throw new Error(res.message || '修改订单失败')
  return Boolean(res.data)
}

/**
 * 查询订单详情（编辑回填）
 * GET /order/query-order-detail/{orderId}
 */
export async function getOrderDetail(orderId: number | string): Promise<OrderDetailVO> {
  if (ORDER_API_MOCK) return mock.mockGetOrderDetail(Number(orderId))
  if (!/^[1-9]\d*$/.test(String(orderId))) throw new Error('订单编号无效')
  const http = useHttp()
  const res = await http.get<OrderDetailVO>(`${BASE_URL}/query-order-detail/${orderId}`)
  if (res.code !== 10000 || !res.data) throw new Error(res.message || '查询订单详情失败')
  return res.data
}

/**
 * 分配司机（保存并分配司机弹窗确认）
 * POST /order/assign-driver
 */
export async function assignDriver(data: OrderAssignDriverDTO): Promise<boolean> {
  if (ORDER_API_MOCK) return mock.mockAssignDriver(data)
  const http = useHttp()
  const res = await http.post<boolean>(`${BASE_URL}/assign-driver`, data, { showLoading: true })
  if (res.code !== 10000) throw new Error(res.message || '分配司机失败')
  return Boolean(res.data)
}

/**
 * 查询司机列表（分配弹窗）
 * POST /affairs/driver/page/query
 */
export async function queryDrivers(keyword?: string): Promise<DriverVO[]> {
  if (useRouteMock) return mock.mockDrivers(keyword)
  const http = useHttp()
  const res = await http.post<PageDTO<Record<string, unknown>>>('/affairs/driver/page/query', {
    keyWords: keyword?.trim() || undefined,
    pageIndex: 1,
    pageSize: 100
  })
  if (res.code !== 10000) throw new Error(res.message || '查询司机失败')
  return (res.data?.rows ?? []).map((row) => ({
    driverId: Number(row.driverId),
    driverName: String(row.driverName ?? ''),
    phone: row.phone ? String(row.phone) : undefined
  }))
}

/**
 * 查询车辆列表（分配弹窗）
 * POST /affairs/vehicle/page/query
 */
export async function queryVehicles(
  keyword?: string,
  orderEnterpriseId?: string | number
): Promise<VehicleVO[]> {
  if (MOCK_BUSINESS_ENABLED) return mock.mockVehicles(keyword)
  const userEnterpriseId = useUserStore().user?.enterpriseId
  if (
    userEnterpriseId != null &&
    orderEnterpriseId != null &&
    !sameId(userEnterpriseId, orderEnterpriseId)
  ) {
    throw new Error('订单不属于当前企业，请刷新订单列表')
  }
  // J9 的订单详情已按登录企业限定。不能回退到默认企业或传空列表查全部车辆。
  const enterpriseId = userEnterpriseId ?? orderEnterpriseId
  if (enterpriseId == null || !/^[1-9]\d*$/.test(String(enterpriseId))) {
    throw new Error('无法确认订单所属企业，请重新登录后再派车')
  }
  const http = useHttp()
  const vehicles: VehicleVO[] = []
  const pageSize = 100
  for (let pageIndex = 1; ; pageIndex++) {
    const res = await http.post('/affairs/vehicle/page/query', {
      pageIndex,
      pageSize,
      enterpriseIdList: [enterpriseId],
      disabledFlag: 0,
      vehicleType: '',
      vehicleKeyWords: keyword?.trim() || ''
    })
    if (res.code !== 10000) throw new Error(res.message || '查询车辆失败')
    const { rows, total } = businessPage(res.data)
    for (const row of rows) {
      if (!sameId(row.enterpriseId, enterpriseId)) continue
      if (Number(row.disabledFlag) || Number(row.deletedFlag)) continue
      if (row.vehicleId == null || !row.vehicleNumber) continue
      vehicles.push({
        vehicleId: row.vehicleId,
        plateNumber: row.vehicleNumber,
        vehicleType: row.vehicleType
      })
    }
    if (!rows.length || pageIndex * pageSize >= total) return vehicles
  }
}

/**
 * 查询货主列表
 * GET /Shipper/Manage/GetShipperNames（货主服务，真实接口已提供）
 * @param keyword 关键字（货主名称/简称）
 */
export async function queryShippers(keyword?: string): Promise<ShipperVO[]> {
  if (useRouteMock) return mock.mockShippers(keyword)
  const list = await getShipperOptions({ keyword: keyword?.trim() || undefined, limit: 50 })
  return list.map((item) => ({
    shipperId: item.shipperId,
    consignor: item.shipperName ?? '',
    shortName: item.shortName ?? undefined
  }))
}

/**
 * 查询员工列表（本单调度员）
 * GET /enterprise-office/organization/employees/query
 * @param keyword 姓名/手机号/登录账号
 */
export async function queryEmployees(keyword?: string): Promise<EmployeeVO[]> {
  if (ORDER_API_MOCK) return mock.mockEmployees(keyword)
  const http = useHttp()
  const res = await http.get<PageDTO<EmployeeVO>>(
    '/enterprise-office/organization/employees/query',
    { keyword, pageIndex: 1, pageSize: 50 }
  )
  if (res.code !== 10000) throw new Error(res.message || '查询员工失败')
  return res.data?.rows ?? []
}

/**
 * 查询柜型
 * GET /business-material/cabinet/query-names（J3 业务资料网关）
 */
export async function queryCabinets(): Promise<CabinetVO[]> {
  if (ORDER_API_MOCK) return mock.mockCabinets()
  const http = useHttp()
  const res = await http.get<
    Array<{ cabinetId?: number | string; cabinetName?: string; name?: string }>
  >('/business-material/cabinet/query-names')
  if (res.code !== 10000) throw new Error(res.message || '查询柜型失败')
  return (res.data ?? []).map((row) => ({
    cabinetId: Number(row.cabinetId),
    cabinetName: row.cabinetName ?? row.name ?? ''
  }))
}

/**
 * 查询业务类型
 * GET /business-material/business-type/query-names（J3 业务资料网关）
 */
export async function queryBusinessTypes(): Promise<ContainerBusinessTypeVO[]> {
  if (ORDER_API_MOCK) return mock.mockBusinessTypes()
  const http = useHttp()
  const res = await http.get<
    Array<{
      businessTypeId?: number | string
      businessTypeName?: string
      name?: string
    }>
  >('/business-material/business-type/query-names')
  if (res.code !== 10000) throw new Error(res.message || '查询业务类型失败')
  return (res.data ?? []).map((row) => ({
    businessTypeId: Number(row.businessTypeId),
    businessTypeName: row.businessTypeName ?? row.name ?? ''
  }))
}

/**
 * 按运输类型查询路线名称
 * GET /j9-transport/route/name/list
 * @param routeType 运输类型：1002998 集装箱 1002996 普货
 */
export async function queryRouteNames(routeType: number): Promise<RouteNameVO[]> {
  if (useRouteMock) return mock.mockRouteNames(routeType)
  const http = useHttp()
  const res = await http.get<RouteNameVO[]>('/j9-transport/route/name/list', { routeType })
  if (res.code !== 10000) throw new Error(res.message || '查询运输路线失败')
  return res.data ?? []
}

/**
 * 查询运输路线详情（用于回填地点与里程）
 * GET /route/query-route-detail/{transportRouteId}
 * @param transportRouteId 路线ID
 */
export async function getRouteDetail(
  transportRouteId: number
): Promise<TransportRouteDetailVO | null> {
  if (useRouteMock) return mock.mockRouteDetail(transportRouteId)
  const http = useHttp()
  const res = await http.get<TransportRouteDetailVO>(`/j9-transport/route/query-route-detail/${transportRouteId}`)
  if (res.code !== 10000) throw new Error(res.message || '查询运输路线详情失败')
  return res.data ?? null
}

/**
 * 按父级编码查询子级地区（懒加载三级联动）
 * GET /area/query-area-list
 * @param parentCode 父级地区编码，顶级传 0
 */
export async function queryAreas(parentCode: string | number): Promise<AreaVO[]> {
  if (useRouteMock) return mock.mockAreas(parentCode)
  const http = useHttp()
  const res = await http.get<PageDTO<AreaVO>>('/sysmanager/area/query-area-list', {
    parentCode,
    pageIndex: 1,
    pageSize: 100
  })
  if (res.code !== 10000) throw new Error(res.message || '查询地区失败')
  return res.data?.rows ?? []
}

/**
 * 分页查询订单
 * POST /order/query-order-page
 * @param query 查询条件（未填写的字段直接省略，避免后端把空字符串当过滤条件）
 */
export async function queryOrderPage(
  query: OrderPageQuery
): Promise<PageDTO<OrderPageVO>> {
  const http = useHttp()
  const body = Object.fromEntries(
    Object.entries(query).filter(([, value]) => value !== undefined && value !== '')
  )
  const res = await http.post<PageDTO<OrderPageVO>>(`${BASE_URL}/query-order-page`, body)
  if (res.code !== 10000) throw new Error(res.message || '查询订单失败')
  return (
    res.data ?? { pageIndex: query.pageIndex, pageSize: query.pageSize, total: 0, rows: [] }
  )
}

export async function requestOrderCancellation(userId: string, orderId: string) {
  if (ORDER_API_MOCK) return cancelOrder(userId, orderId)
  const result = await useHttp().put<boolean>(
    BASE_URL + '/cancel-order/' + encodeURIComponent(orderId)
  )
  if (result.code !== 10000 || result.data !== true)
    throw new Error(result.message || '取消订单失败')
}
