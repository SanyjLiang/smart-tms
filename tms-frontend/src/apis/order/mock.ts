import type {
  AreaVO,
  CabinetVO,
  ContainerBusinessTypeVO,
  DriverVO,
  EmployeeVO,
  OrderAddDTO,
  OrderAssignDriverDTO,
  OrderDetailVO,
  OrderUpdateDTO,
  RouteNameVO,
  ShipperVO,
  TransportRouteDetailVO,
  VehicleVO
} from './type'
import { PATH_TYPE, TRANSPORT_TYPE } from './constants'

/**
 * 订单模块本地 mock 数据
 * 目的：后端 /order/create 目前是「空实现」，且货主查询接口尚未提供，
 * 页面需要能独立跑通。mock 只在本文件里，接口层保留真实请求分支，联调时改开关即可。
 */

/** 统一延迟，模拟网络请求 */
function delay<T>(data: T, ms = 300): Promise<T> {
  return new Promise((resolve) => setTimeout(() => resolve(data), ms))
}

/** 货主列表，字段对齐 t_shipper */
export const SHIPPERS: ShipperVO[] = [
  { shipperId: 1001, consignor: '易运科技有限公司', shortName: '易运科技', shipperPhone: '0571-88880001' },
  { shipperId: 1002, consignor: '杭州顺达物流有限公司', shortName: '顺达物流', shipperPhone: '0571-88880002' },
  { shipperId: 1003, consignor: '宁波海联进出口有限公司', shortName: '海联进出口', shipperPhone: '0574-88880003' },
  { shipperId: 1004, consignor: '浙江宏昌钢材有限公司', shortName: '宏昌钢材', shipperPhone: '0571-88880004' },
  { shipperId: 1005, consignor: '苏州金鼎机械制造有限公司', shortName: '金鼎机械', shipperPhone: '0512-88880005' },
  { shipperId: 1006, consignor: '上海远洋国际货运代理有限公司', shortName: '远洋货代', shipperPhone: '021-88880006' },
  { shipperId: 1007, consignor: '广州南方食品有限公司', shortName: '南方食品', shipperPhone: '020-88880007' },
  { shipperId: 1008, consignor: '青岛中远集装箱运输有限公司', shortName: '青岛中远', shipperPhone: '0532-88880008' }
]

/** 员工列表，字段对齐员工查询接口 */
export const EMPLOYEES: EmployeeVO[] = [
  { employeeId: 2001, actualName: '张三', phone: '13800000001', departmentName: '调度部' },
  { employeeId: 2002, actualName: '李四', phone: '13800000002', departmentName: '调度部' },
  { employeeId: 2003, actualName: '王五', phone: '13800000003', departmentName: '业务部' },
  { employeeId: 2004, actualName: '赵六', phone: '13800000004', departmentName: '调度部' },
  { employeeId: 2005, actualName: '钱七', phone: '13800000005', departmentName: '操作部' }
]

/** 柜型，字段对齐 /cabinet/query-names */
const CABINETS: CabinetVO[] = [
  { cabinetId: 9001, cabinetName: '20GP' },
  { cabinetId: 9002, cabinetName: '40HQ' },
  { cabinetId: 9003, cabinetName: '45HQ' },
  { cabinetId: 9004, cabinetName: '40GP' }
]

/** 业务类型，字段对齐 /business-type/query-names */
const BUSINESS_TYPES: ContainerBusinessTypeVO[] = [
  { businessTypeId: 8001, businessTypeName: '出口订舱', businessTypeCode: 'EXPORT_BOOKING' },
  { businessTypeId: 8002, businessTypeName: '进口订舱', businessTypeCode: 'IMPORT_BOOKING' },
  { businessTypeId: 8003, businessTypeName: '内贸海运', businessTypeCode: 'DOMESTIC_SEA' },
  { businessTypeId: 8004, businessTypeName: '拖车短驳', businessTypeCode: 'SHUTTLE' }
]

/** 运输路线，按运输类型分组 */
const ROUTES: Array<{ id: number; routeName: string; routeType: number }> = [
  { id: 7001, routeName: '上海港—杭州仓', routeType: TRANSPORT_TYPE.CONTAINER },
  { id: 7002, routeName: '宁波港—金华仓', routeType: TRANSPORT_TYPE.CONTAINER },
  { id: 7003, routeName: '青岛港—郑州仓', routeType: TRANSPORT_TYPE.CONTAINER },
  { id: 7004, routeName: '杭州—上海', routeType: TRANSPORT_TYPE.GENERAL },
  { id: 7005, routeName: '杭州—南京', routeType: TRANSPORT_TYPE.GENERAL },
  { id: 7006, routeName: '宁波—合肥', routeType: TRANSPORT_TYPE.GENERAL }
]

/** 路线详情，选中路线后用于回填四类地点与里程 */
const ROUTE_DETAILS: Record<number, TransportRouteDetailVO> = {
  7001: {
    transportRouteId: 7001,
    transportRouteName: '上海港—杭州仓',
    transportRouteType: TRANSPORT_TYPE.CONTAINER,
    mileage: 195,
    pathList: [
      { type: PATH_TYPE.PICKUP, province: '310000', provinceName: '上海市', city: '310100', cityName: '上海市', district: '310115', districtName: '浦东新区', address: '外高桥港区XX路1号', contactName: '港区值班', contactPhone: '021-58000001' },
      { type: PATH_TYPE.LOAD, province: '310000', provinceName: '上海市', city: '310100', cityName: '上海市', district: '310115', districtName: '浦东新区', address: '外高桥保税区XX路88号', contactName: '仓库主管', contactPhone: '021-58000002' },
      { type: PATH_TYPE.UNLOAD, province: '330000', provinceName: '浙江省', city: '330100', cityName: '杭州市', district: '330110', districtName: '余杭区', address: '仁和街道XX路6号', contactName: '收货组', contactPhone: '0571-86000003' },
      { type: PATH_TYPE.RETURN, province: '330000', provinceName: '浙江省', city: '330100', cityName: '杭州市', district: '330110', districtName: '余杭区', address: '杭州港XX堆场', contactName: '堆场调度', contactPhone: '0571-86000004' }
    ]
  },
  7002: {
    transportRouteId: 7002,
    transportRouteName: '宁波港—金华仓',
    transportRouteType: TRANSPORT_TYPE.CONTAINER,
    mileage: 260,
    pathList: [
      { type: PATH_TYPE.PICKUP, province: '330000', provinceName: '浙江省', city: '330200', cityName: '宁波市', district: '330206', districtName: '北仑区', address: '北仑港区XX路', contactName: '港区值班', contactPhone: '0574-86000001' },
      { type: PATH_TYPE.LOAD, province: '330000', provinceName: '浙江省', city: '330200', cityName: '宁波市', district: '330206', districtName: '北仑区', address: '保税区XX仓库', contactName: '仓库主管', contactPhone: '0574-86000002' },
      { type: PATH_TYPE.UNLOAD, province: '330000', provinceName: '浙江省', city: '330700', cityName: '金华市', district: '330703', districtName: '金东区', address: 'XX物流园3号库', contactName: '收货组', contactPhone: '0579-86000003' },
      { type: PATH_TYPE.RETURN, province: '330000', provinceName: '浙江省', city: '330200', cityName: '宁波市', district: '330206', districtName: '北仑区', address: '北仑XX堆场', contactName: '堆场调度', contactPhone: '0574-86000004' }
    ]
  },
  7003: {
    transportRouteId: 7003,
    transportRouteName: '青岛港—郑州仓',
    transportRouteType: TRANSPORT_TYPE.CONTAINER,
    mileage: 720,
    pathList: [
      { type: PATH_TYPE.PICKUP, province: '370000', provinceName: '山东省', city: '370200', cityName: '青岛市', district: '370211', districtName: '黄岛区', address: '前湾港区XX路', contactName: '港区值班', contactPhone: '0532-86000001' },
      { type: PATH_TYPE.LOAD, province: '370000', provinceName: '山东省', city: '370200', cityName: '青岛市', district: '370211', districtName: '黄岛区', address: 'XX保税仓库', contactName: '仓库主管', contactPhone: '0532-86000002' },
      { type: PATH_TYPE.UNLOAD, province: '410000', provinceName: '河南省', city: '410100', cityName: '郑州市', district: '410105', districtName: '金水区', address: 'XX物流园1号库', contactName: '收货组', contactPhone: '0371-86000003' },
      { type: PATH_TYPE.RETURN, province: '410000', provinceName: '河南省', city: '410100', cityName: '郑州市', district: '410105', districtName: '金水区', address: '郑州XX堆场', contactName: '堆场调度', contactPhone: '0371-86000004' }
    ]
  },
  7004: {
    transportRouteId: 7004,
    transportRouteName: '杭州—上海',
    transportRouteType: TRANSPORT_TYPE.GENERAL,
    mileage: 180,
    pathList: [
      { type: PATH_TYPE.LOAD, province: '330000', provinceName: '浙江省', city: '330100', cityName: '杭州市', district: '330110', districtName: '余杭区', address: 'XX产业园', contactName: '发货人', contactPhone: '0571-86000011' },
      { type: PATH_TYPE.UNLOAD, province: '310000', provinceName: '上海市', city: '310100', cityName: '上海市', district: '310115', districtName: '浦东新区', address: 'XX仓库', contactName: '收货人', contactPhone: '021-58000012' }
    ]
  },
  7005: {
    transportRouteId: 7005,
    transportRouteName: '杭州—南京',
    transportRouteType: TRANSPORT_TYPE.GENERAL,
    mileage: 270,
    pathList: [
      { type: PATH_TYPE.LOAD, province: '330000', provinceName: '浙江省', city: '330100', cityName: '杭州市', district: '330110', districtName: '余杭区', address: 'XX产业园', contactName: '发货人', contactPhone: '0571-86000021' },
      { type: PATH_TYPE.UNLOAD, province: '320000', provinceName: '江苏省', city: '320100', cityName: '南京市', district: '320115', districtName: '江宁区', address: 'XX仓库', contactName: '收货人', contactPhone: '025-86000022' }
    ]
  },
  7006: {
    transportRouteId: 7006,
    transportRouteName: '宁波—合肥',
    transportRouteType: TRANSPORT_TYPE.GENERAL,
    mileage: 460,
    pathList: [
      { type: PATH_TYPE.LOAD, province: '330000', provinceName: '浙江省', city: '330200', cityName: '宁波市', district: '330206', districtName: '北仑区', address: 'XX仓库', contactName: '发货人', contactPhone: '0574-86000031' },
      { type: PATH_TYPE.UNLOAD, province: '340000', provinceName: '安徽省', city: '340100', cityName: '合肥市', district: '340104', districtName: '蜀山区', address: 'XX仓库', contactName: '收货人', contactPhone: '0551-86000032' }
    ]
  }
}

/** 地区数据（t_area 的三级结构，前端只取需要的分支） */
const AREAS: AreaVO[] = [
  { areaCode: 330000, parentCode: 0, areaName: '浙江省', fullName: '浙江省', depth: 1, childCount: 2 },
  { areaCode: 310000, parentCode: 0, areaName: '上海市', fullName: '上海市', depth: 1, childCount: 2 },
  { areaCode: 320000, parentCode: 0, areaName: '江苏省', fullName: '江苏省', depth: 1, childCount: 1 },
  { areaCode: 370000, parentCode: 0, areaName: '山东省', fullName: '山东省', depth: 1, childCount: 1 },
  { areaCode: 410000, parentCode: 0, areaName: '河南省', fullName: '河南省', depth: 1, childCount: 1 },
  { areaCode: 340000, parentCode: 0, areaName: '安徽省', fullName: '安徽省', depth: 1, childCount: 1 },
  { areaCode: 330100, parentCode: 330000, areaName: '杭州市', fullName: '浙江省杭州市', depth: 2, childCount: 2 },
  { areaCode: 330200, parentCode: 330000, areaName: '宁波市', fullName: '浙江省宁波市', depth: 2, childCount: 2 },
  { areaCode: 330700, parentCode: 330000, areaName: '金华市', fullName: '浙江省金华市', depth: 2, childCount: 1 },
  { areaCode: 310115, parentCode: 310100, areaName: '浦东新区', fullName: '上海市浦东新区', depth: 3, childCount: 0 },
  { areaCode: 310100, parentCode: 310000, areaName: '上海市', fullName: '上海市上海市', depth: 2, childCount: 1 },
  { areaCode: 320100, parentCode: 320000, areaName: '南京市', fullName: '江苏省南京市', depth: 2, childCount: 1 },
  { areaCode: 370200, parentCode: 370000, areaName: '青岛市', fullName: '山东省青岛市', depth: 2, childCount: 1 },
  { areaCode: 410100, parentCode: 410000, areaName: '郑州市', fullName: '河南省郑州市', depth: 2, childCount: 1 },
  { areaCode: 340100, parentCode: 340000, areaName: '合肥市', fullName: '安徽省合肥市', depth: 2, childCount: 1 },
  { areaCode: 330110, parentCode: 330100, areaName: '余杭区', fullName: '浙江省杭州市余杭区', depth: 3, childCount: 0 },
  { areaCode: 330106, parentCode: 330100, areaName: '西湖区', fullName: '浙江省杭州市西湖区', depth: 3, childCount: 0 },
  { areaCode: 330206, parentCode: 330200, areaName: '北仑区', fullName: '浙江省宁波市北仑区', depth: 3, childCount: 0 },
  { areaCode: 330203, parentCode: 330200, areaName: '海曙区', fullName: '浙江省宁波市海曙区', depth: 3, childCount: 0 },
  { areaCode: 330703, parentCode: 330700, areaName: '金东区', fullName: '浙江省金华市金东区', depth: 3, childCount: 0 },
  { areaCode: 320115, parentCode: 320100, areaName: '江宁区', fullName: '江苏省南京市江宁区', depth: 3, childCount: 0 },
  { areaCode: 370211, parentCode: 370200, areaName: '黄岛区', fullName: '山东省青岛市黄岛区', depth: 3, childCount: 0 },
  { areaCode: 410105, parentCode: 410100, areaName: '金水区', fullName: '河南省郑州市金水区', depth: 3, childCount: 0 },
  { areaCode: 340104, parentCode: 340100, areaName: '蜀山区', fullName: '安徽省合肥市蜀山区', depth: 3, childCount: 0 }
]

/** 模拟保存记录，写入 localStorage 便于刷新后核对 */
const ORDER_STORAGE_KEY = 'tms:mock:order-create'

/** 模拟分配记录，写入 localStorage 便于核对调度弹窗提交 */
const ASSIGN_STORAGE_KEY = 'tms:mock:order-assign'

/** 司机列表（FIXME[ORDER_DRIVER_API]：等司机模块接口） */
const DRIVERS: DriverVO[] = [
  { driverId: 4001, driverName: '王师傅', phone: '13900000001' },
  { driverId: 4002, driverName: '李师傅', phone: '13900000002' },
  { driverId: 4003, driverName: '张师傅', phone: '13900000003' }
]

/** 车辆列表（FIXME[ORDER_VEHICLE_API]：等车辆模块接口） */
const VEHICLES: VehicleVO[] = [
  { vehicleId: 5001, plateNumber: '浙A·D12345', vehicleType: '40HQ 集装箱车' },
  { vehicleId: 5002, plateNumber: '浙A·D67890', vehicleType: '13米平板车' },
  { vehicleId: 5003, plateNumber: '浙B·F24680', vehicleType: '9.6米厢式车' }
]

/** 直接访问 /order/edit/190001 且本地无保存记录时的兜底详情，保证编辑页可独立调试 */
const SAMPLE_DETAIL: OrderDetailVO = {
  orderId: 190001,
  orderNo: 'TDD202611250001',
  shipperId: 1001,
  scheduleId: 2001,
  consignor: '易运科技有限公司',
  shortName: '易运科技',
  scheduleName: '张三',
  status: 10,
  businessTypeCode: TRANSPORT_TYPE.CONTAINER,
  orderType: 1,
  splitTransportFlag: false,
  loadTime: '2026-11-25 08:00:00',
  unloadTime: '2026-11-25 18:00:00',
  latestPackingTime: '2026-11-24 18:00:00',
  areaId: '310115',
  areaPath: ['310000', '310100', '310115'],
  distance: 195,
  taxPoint: 9,
  shipperContact: '李四',
  shipperOrderNumber: 'KH20261125001',
  singleTripReceiveAmount: 3600,
  singleTripFreightAmount: 3000,
  remark: '示例编辑数据',
  transportRouteId: 7001,
  transportRouteName: '上海港—杭州仓',
  containerBusinessTypeId: 8001,
  cabinetId: 9002,
  goodsList: [
    { orderGoodsId: 8001, goodsType: '0100', goodsName: '木材', goodsQuantity: 20, goodsUnit: 40, remark: '轻拿轻放' }
  ],
  pathList: [
    { orderPathId: 190003, type: PATH_TYPE.PICKUP, province: '310000', provinceName: '上海市', city: '310100', cityName: '上海市', district: '310115', districtName: '浦东新区', address: '外高桥港区XX路1号', contactName: '港区值班', contactPhone: '021-58000001' },
    { orderPathId: 190004, type: PATH_TYPE.LOAD, province: '310000', provinceName: '上海市', city: '310100', cityName: '上海市', district: '310115', districtName: '浦东新区', address: '外高桥保税区XX路88号', contactName: '仓库主管', contactPhone: '021-58000002' },
    { orderPathId: 190005, type: PATH_TYPE.UNLOAD, province: '330000', provinceName: '浙江省', city: '330100', cityName: '杭州市', district: '330110', districtName: '余杭区', address: '仁和街道XX路6号', contactName: '收货组', contactPhone: '0571-86000003' },
    { orderPathId: 190006, type: PATH_TYPE.RETURN, province: '330000', provinceName: '浙江省', city: '330100', cityName: '杭州市', district: '330110', districtName: '余杭区', address: '杭州港XX堆场', contactName: '堆场调度', contactPhone: '0571-86000004' }
  ]
}

/** 查询货主（分页 + 关键字） */
export function mockShippers(keyword?: string): Promise<ShipperVO[]> {
  const text = (keyword ?? '').trim()
  const list = text
    ? SHIPPERS.filter((item) => item.consignor.includes(text) || (item.shortName ?? '').includes(text))
    : SHIPPERS
  return delay(list)
}

/** 查询员工（分页 + 关键字） */
export function mockEmployees(keyword?: string): Promise<EmployeeVO[]> {
  const text = (keyword ?? '').trim()
  const list = text ? EMPLOYEES.filter((item) => item.actualName.includes(text)) : EMPLOYEES
  return delay(list)
}

/** 查询柜型 */
export function mockCabinets(): Promise<CabinetVO[]> {
  return delay(CABINETS)
}

/** 查询业务类型 */
export function mockBusinessTypes(): Promise<ContainerBusinessTypeVO[]> {
  return delay(BUSINESS_TYPES)
}

/** 按运输类型查询路线名称 */
export function mockRouteNames(routeType: number): Promise<RouteNameVO[]> {
  return delay(
    ROUTES.filter((item) => item.routeType === routeType).map((item) => ({
      id: item.id,
      routeName: item.routeName
    }))
  )
}

/** 查询路线详情 */
export function mockRouteDetail(transportRouteId: number): Promise<TransportRouteDetailVO | null> {
  return delay(ROUTE_DETAILS[transportRouteId] ?? null)
}

/** 按父级编码查询子级地区 */
export function mockAreas(parentCode: string | number): Promise<AreaVO[]> {
  const code = Number(parentCode)
  return delay(AREAS.filter((item) => item.parentCode === code))
}

/** 新增订单：模拟落库，返回订单ID */
export function mockCreateOrder(data: OrderAddDTO): Promise<number> {
  const list = readOrders()
  const orderId = 190000 + list.length + 1
  const orderNo = `TDD${new Date().toISOString().slice(0, 10).replace(/-/g, '')}${String(orderId).slice(-4)}`
  list.push({ orderId, orderNo, ...data, createTime: new Date().toISOString() })
  try {
    localStorage.setItem(ORDER_STORAGE_KEY, JSON.stringify(list))
  } catch {
    // localStorage 不可用时忽略，保持页面流程可用
  }
  return delay(orderId, 500)
}

/** 读取模拟保存的订单 */
function readOrders(): Array<Record<string, any>> {
  try {
    const raw = localStorage.getItem(ORDER_STORAGE_KEY)
    return raw ? JSON.parse(raw) : []
  } catch {
    return []
  }
}

/** 查询司机（分配弹窗下拉） */
export function mockDrivers(keyword?: string): Promise<DriverVO[]> {
  const text = (keyword ?? '').trim()
  const list = text ? DRIVERS.filter((item) => item.driverName.includes(text)) : DRIVERS
  return delay(list)
}

/** 查询车辆（分配弹窗下拉） */
export function mockVehicles(keyword?: string): Promise<VehicleVO[]> {
  const text = (keyword ?? '').trim()
  const list = text ? VEHICLES.filter((item) => item.plateNumber.includes(text)) : VEHICLES
  return delay(list)
}

/** 查询订单详情：优先读本地模拟落库记录，找不到时返回内置示例 */
export function mockGetOrderDetail(orderId: number): Promise<OrderDetailVO> {
  const record = readOrders().find((item) => Number(item.orderId) === Number(orderId))
  if (record) {
    return delay(record as OrderDetailVO)
  }
  return delay({ ...SAMPLE_DETAIL, orderId: Number(orderId) })
}

/** 修改订单：按 orderId 合并写回本地模拟记录 */
export function mockUpdateOrder(data: OrderUpdateDTO): Promise<boolean> {
  const list = readOrders()
  const index = list.findIndex((item) => Number(item.orderId) === Number(data.orderId))
  if (index >= 0) {
    list[index] = { ...list[index], ...data, updateTime: new Date().toISOString() }
  } else {
    list.push({ ...data, createTime: new Date().toISOString() })
  }
  try {
    localStorage.setItem(ORDER_STORAGE_KEY, JSON.stringify(list))
  } catch {
    // localStorage 不可用时忽略
  }
  return delay(true, 400)
}

/** 分配司机：模拟提交，写入独立存储便于核对 */
export function mockAssignDriver(data: OrderAssignDriverDTO): Promise<boolean> {
  try {
    const raw = localStorage.getItem(ASSIGN_STORAGE_KEY)
    const list = raw ? JSON.parse(raw) : []
    list.push({ ...data, assignTime: new Date().toISOString() })
    localStorage.setItem(ASSIGN_STORAGE_KEY, JSON.stringify(list))
  } catch {
    // localStorage 不可用时忽略
  }
  return delay(true, 400)
}
