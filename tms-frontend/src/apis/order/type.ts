/**
 * 订单模块类型定义
 * 字段与《java.md》J9/订单管理中的 OrderAddDTO / OrderPathDTO / OrderGoodsDTO 保持一致，
 * 前端不再自造字段名，保存时几乎不需要做映射。
 */

/** 路线地点类型：1 提箱 2 装货 3 卸货 4 还箱，对应 t_order_path.type */
export type OrderPathType = 1 | 2 | 3 | 4

/** 订单路线地点，对应 t_order_path 与 OrderPathDTO */
export interface OrderPathDTO {
  /** 主键，新建时不传 */
  orderPathId?: number
  /** 地点类型：1 提箱 2 装货 3 卸货 4 还箱 */
  type: OrderPathType
  /** 省编码 */
  province?: string
  /** 省名称 */
  provinceName?: string
  /** 市编码 */
  city?: string
  /** 市名称 */
  cityName?: string
  /** 区县编码 */
  district?: string
  /** 区县名称 */
  districtName?: string
  /** 详细地址 */
  address?: string
  /** 联系人 */
  contactName?: string
  /** 联系电话 */
  contactPhone?: string
  /** 经度 */
  longitude?: number
  /** 纬度 */
  latitude?: number
}

/** 订单货物，对应 t_order_goods 与 OrderGoodsDTO */
export interface OrderGoodsDTO {
  /** 主键，新建时不传 */
  orderGoodsId?: number | string
  remainGoodsQuantity?: number
  /** 货物类型字典编码，如 "0100" */
  goodsType: string
  /** 货物名称 */
  goodsName: string
  /** 货物量，最多三位小数 */
  goodsQuantity: number
  /** 货物单位：10 车 20 箱 30 件 40 吨 */
  goodsUnit: number
  /** 备注 */
  remark?: string
}

/** 新增订单请求，对应 POST /order/create 的 OrderAddDTO */
export interface OrderAddDTO {
  /** 货主ID */
  shipperId: number
  /** 本单调度员ID */
  scheduleId: number
  /** 运输类型：1002998 集装箱运输，1002996 普货运输 */
  businessTypeCode: number
  /** 业务类型ID，集装箱运输时填写 */
  containerBusinessTypeId?: number
  /** 柜型ID，集装箱运输时填写 */
  cabinetId?: number
  /** 订单类型：1 普通订单 2 网络货运，默认 1 */
  orderType?: number
  /** 网络货运平台企业ID，网络订单时填写 */
  nftEnterpriseId?: number
  /** 是否分段运输，默认 false */
  splitTransportFlag: boolean
  /** 所属区域字典编码 */
  areaId?: string
  /** 运输距离，单位公里 */
  distance?: number
  /** 税点，单位百分比，最多两位小数 */
  taxPoint?: number
  /** 装货时间 */
  loadTime: string
  /** 卸货时间 */
  unloadTime: string
  /** 最迟提箱时间 */
  latestPackingTime?: string
  /** 客户联系人 */
  shipperContact?: string
  /** 客户订单号 */
  shipperOrderNumber?: string
  /** 单趟应收运价，单位元 */
  singleTripReceiveAmount: number
  /** 单趟应付运价，单位元 */
  singleTripFreightAmount: number
  /** 订单备注 */
  remark?: string
  /** 所选基础运输路线ID，具体地点以 pathList 为准 */
  transportRouteId?: number
  /** 货物列表，必填 */
  goodsList: OrderGoodsDTO[]
  /** 路线地点列表，必填且应包含装货和卸货地点 */
  pathList: OrderPathDTO[]
}

/** 运输路线名称列表项，对应 GET /route/name/list */
export interface RouteNameVO {
  /** 路线ID */
  id: number
  /** 路线名称 */
  routeName: string
}

/** 运输路线详情，对应 GET /route/query-route-detail/{transportRouteId} */
export interface TransportRouteDetailVO {
  transportRouteId: number
  transportRouteName: string
  /** 1002998 集装箱 1002996 普货 */
  transportRouteType: number
  /** 里程，公里 */
  mileage: number
  /** 路线内的地点明细，选中路线后可直接回填 */
  pathList?: OrderPathDTO[]
}

/** 柜型，对应 GET /cabinet/query-names */
export interface CabinetVO {
  cabinetId: number
  cabinetName: string
}

/** 业务类型，对应 GET /business-type/query-names */
export interface ContainerBusinessTypeVO {
  businessTypeId: number
  businessTypeName: string
  /** 业务代码，仅用于展示/对照，提交仍用 businessTypeId */
  businessTypeCode?: string
}

/** 员工，对应 GET /enterprise-office/organization/employees/query */
export interface EmployeeVO {
  employeeId: number
  actualName: string
  phone?: string
  departmentName?: string
}

/**
 * 货主
 * FIXME[ORDER_SHIPPER_API]：接口文档当前没有货主查询接口，只有订单里的 shipperId。
 * 这里按 t_shipper 字段先定义，等货主模块提供接口后直接替换 loadOptions 的实现。
 */
export interface ShipperVO {
  shipperId: number
  consignor: string
  shortName?: string
  shipperPhone?: string
}

/** 地区，对应 GET /area/query-area-list */
export interface AreaVO {
  areaCode: number
  parentCode: number
  areaName: string
  fullName: string
  /** 层级：1 省 2 市 3 县区 */
  depth: number
  childCount?: number
}

/** 分页返回结构，与项目 PageDTO 对齐 */
export interface PageDTO<T> {
  pageIndex: number
  pageSize: number
  total: number
  pages?: number
  rows: T[]
}

/** 订单分页查询请求，对应 POST /order/query-order-page */
export interface OrderPageQuery {
  pageIndex: number
  pageSize: number
  /** 关键字（订单号、创建人、货物名称，后端模糊匹配） */
  keywords?: string
  /** 订单号 */
  orderNo?: string
  /** 货主全称 */
  consignor?: string
  /** 货主ID */
  shipperId?: number
  /** 客户联系人 */
  shipperContact?: string
  /** 运输类型：1002998 集装箱 1002996 普货 */
  businessTypeCode?: number
  /** 订单状态：50 运输中 60 已完成 70 已取消（不传表示全部） */
  status?: number
  /** 创建日期开始（含） */
  startTime?: string
  /** 创建日期结束（含） */
  endTime?: string
}

/** 订单列表行，对应 POST /order/page/query 返回的 OrderPageVO */
export interface OrderPageVO {
  orderId: number
  orderNo: string
  shipperId?: number
  consignor?: string
  shortName?: string
  scheduleId?: number
  scheduleName?: string
  managerId?: number
  managerName?: string
  businessTypeCode?: number
  /** 订单状态码 */
  status?: number
  loadTime?: string
  unloadTime?: string
  createTime?: string
  containerLocation?: string
  placingLocation?: string
  unloadingLocation?: string
  returnContainerLocation?: string
}

/**
 * 订单详情，对应 GET /order/get/{orderId} 的 OrderDetailVO
 * 字段比新增 DTO 多了 orderNo、状态、名称冗余字段与各子表主键
 */
export interface OrderDetailVO {
  enterpriseId?: string | number
  orderId: number
  orderNo?: string
  shipperId?: number
  scheduleId?: number
  managerId?: number
  consignor?: string
  shortName?: string
  scheduleName?: string
  managerName?: string
  areaDesc?: string
  containerBusinessTypeName?: string
  cabinetName?: string
  createUserName?: string
  /** 订单状态码，枚举以后端字典为准 */
  status?: number
  businessTypeCode?: number
  orderType?: number
  splitTransportFlag?: boolean
  scheduleFlag?: boolean
  loadTime?: string
  unloadTime?: string
  latestPackingTime?: string
  createTime?: string
  containerLocation?: string
  placingLocation?: string
  unloadingLocation?: string
  returnContainerLocation?: string
  goodsList?: OrderGoodsDTO[]
  containerBusinessTypeId?: number
  cabinetId?: number
  nftEnterpriseId?: number
  areaId?: string
  distance?: number
  taxPoint?: number
  shipperContact?: string
  shipperOrderNumber?: string
  singleTripReceiveAmount?: number
  singleTripFreightAmount?: number
  remark?: string
  transportRouteId?: number
  transportRouteName?: string
  pathList?: OrderPathDTO[]
  /** 前端编辑回显用：所属区域省/市/区编码路径，真实接口若不返回可忽略 */
  areaPath?: string[]
}

/** 修改订单请求，对应 POST /order/update 的 OrderUpdateDTO（比新增多 orderId） */
export interface OrderUpdateDTO extends OrderAddDTO {
  /** 订单ID，必填 */
  orderId: number
}

/** 分配司机请求，对应 POST /order/assign-driver 的 OrderAssignDriverDTO */
export interface OrderAssignDriverDTO {
  orderId: number | string
  /** 司机ID */
  driverId?: number | string
  /** 车辆ID */
  vehicleId?: number | string
  /** 车队ID */
  fleetId?: number | string
  transportRouteId?: number
  /** 集装箱号 */
  containerNumber?: string
  /** 铅封号 */
  leadSealNumber?: string
  receiveAmount?: number
  cashAmount?: number
  oilCardAmount?: number
  settleMode?: number
  transportMode?: number
  businessDate?: string
  loadTime?: string
  unloadTime?: string
  remark?: string
  goodsFormList?: Array<{ orderItemId: number | string; goodsQuantity: number; remark?: string }>
}

/** 司机，分配弹窗下拉用；FIXME[ORDER_DRIVER_API]：接口文档未提供司机查询接口，先 mock */
export interface DriverVO {
  driverId: number
  driverName: string
  phone?: string
}

/** 车辆，分配弹窗下拉用；FIXME[ORDER_VEHICLE_API]：接口文档未提供车辆查询接口，先 mock */
export interface VehicleVO {
  vehicleId: number | string
  plateNumber: string
  vehicleType?: string
}
