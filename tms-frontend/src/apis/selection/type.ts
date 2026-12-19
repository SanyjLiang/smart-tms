/**
 * 数据选择接口（另一个组后端：公用接口文档 http://43.140.212.133:8090/swagger/ui）
 *
 * 这几个接口只返回「名称」，不返回完整档案，正适合下拉/筛选；
 * 未带 token 时后端返回 HTTP 200 + `{code:401,message:"empty token"}`，调用方需捕获并回退本地选项。
 */

/** 后端统一响应 */
export interface SelectionJsonVO<T> {
  code: number
  message: string
  data?: T
}

/** 分页结构 */
export interface SelectionPageDTO<T> {
  pageIndex: number
  pageSize: number
  total: number
  pages: number
  rows: T[]
}

/** 司机名称（`/driver/names`） */
export interface DriverNameDTO {
  driverId: number
  driverName: string
  telephone?: string
}

/** 货主名称（`/shipper/names`） */
export interface ShipperNameDTO {
  shipperId: number
  consignor: string
  shortName?: string
}

/** 车辆名称（`/data-selection/vehicle/query-all`） */
export interface VehicleNameDTO {
  vehicleId: string
  vehicleNumber: string
}

/** 挂车名称（`/data-selection/bracket/query-all`） */
export interface BracketNameDTO {
  bracketId: string
  bracketNo: string
  type?: string
}

/** 车队名称（`/data-selection/fleet/query-all`） */
export interface FleetNameDTO {
  fleetId: string
  fleetName: string
  captainName?: string
}

/** 下拉选项 */
export interface SelectionOption {
  value: string
  label: string
  raw?: Record<string, unknown>
}
