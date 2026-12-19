import axios from 'axios'
import { useUserStore } from '@/stores/user'
import type {
  BracketNameDTO,
  DriverNameDTO,
  FleetNameDTO,
  SelectionJsonVO,
  SelectionOption,
  SelectionPageDTO,
  ShipperNameDTO,
  VehicleNameDTO
} from './type'

/**
 * 数据选择接口客户端（另一个组后端）
 *
 * 单独用 axios 实例，不走 `plugins/http`：
 * - 避免其 401 拦截器把用户踢回登录页（这些服务无 token 时返回 code 401）；
 * - 允许通过 `VITE_SELECTION_TOKEN` 临时注入联调 token。
 *
 * 联调开关：`VITE_SELECTION_API=true`；服务地址：`VITE_SELECTION_BASE`（默认同 `VITE_API_URL`）。
 * 员工 / 费用类目 / 油卡 / 银行卡接口返回 `string[]`，只适合做名称下拉。
 */

/** 是否启用真实数据选择接口 */
export const SELECTION_API_ENABLED = String(import.meta.env.VITE_SELECTION_API ?? 'false') === 'true'

/** 接口基础地址 */
const baseURL = String(import.meta.env.VITE_SELECTION_BASE ?? import.meta.env.VITE_API_URL ?? '/api')

/** 后端成功码（项目现有网关为 10000，C++ 服务兼容 0/200） */
const SUCCESS_CODES = new Set([0, 200, 10000])

/** 读取联调 token：优先 env，其次当前登录态（Bearer 前缀自动补全） */
function readToken() {
  const envToken = String(import.meta.env.VITE_SELECTION_TOKEN ?? '').trim()
  if (envToken) return envToken.startsWith('Bearer ') ? envToken : `Bearer ${envToken}`
  try {
    const token = useUserStore().getToken
    return token ? `Bearer ${token}` : ''
  } catch {
    return ''
  }
}

/** 统一 GET，失败抛错由调用方回退 */
async function selectionGet<T>(url: string, params?: Record<string, unknown>): Promise<T> {
  const token = readToken()
  const response = await axios.get<SelectionJsonVO<T>>(url, {
    baseURL,
    params,
    timeout: 10000,
    headers: token ? { Authorization: token } : undefined
  })
  const body = response.data
  if (!body || !SUCCESS_CODES.has(Number(body.code))) {
    throw new Error(body?.message || '数据选择接口返回异常')
  }
  return body.data as T
}

/** 司机名称 */
export async function fetchDriverNames(keywords?: string): Promise<DriverNameDTO[]> {
  const data = await selectionGet<SelectionPageDTO<DriverNameDTO>>('/driver/names', {
    pageIndex: 1,
    pageSize: 200,
    ...(keywords ? { keywords } : {})
  })
  return data?.rows ?? []
}

/** 货主名称 */
export async function fetchShipperNames(consignor?: string): Promise<ShipperNameDTO[]> {
  const data = await selectionGet<SelectionPageDTO<ShipperNameDTO>>('/shipper/names', {
    pageIndex: 1,
    pageSize: 200,
    ...(consignor ? { consignor } : {})
  })
  return data?.rows ?? []
}

/** 车辆名称 */
export async function fetchVehicleNames(keyword?: string): Promise<VehicleNameDTO[]> {
  const data = await selectionGet<SelectionPageDTO<VehicleNameDTO>>('/data-selection/vehicle/query-all', {
    pageIndex: 1,
    pageSize: 200,
    ...(keyword ? { keyword } : {})
  })
  return data?.rows ?? []
}

/** 挂车名称 */
export async function fetchBracketNames(keyword?: string): Promise<BracketNameDTO[]> {
  const data = await selectionGet<SelectionPageDTO<BracketNameDTO>>('/data-selection/bracket/query-all', {
    pageIndex: 1,
    pageSize: 200,
    ...(keyword ? { keyword } : {})
  })
  return data?.rows ?? []
}

/** 车队名称 */
export async function fetchFleetNames(keyword?: string): Promise<FleetNameDTO[]> {
  const data = await selectionGet<SelectionPageDTO<FleetNameDTO>>('/data-selection/fleet/query-all', {
    pageIndex: 1,
    pageSize: 200,
    ...(keyword ? { keyword } : {})
  })
  return data?.rows ?? []
}

/** 费用类目名称（返回 string[]） */
export async function fetchCostCategoryNames(costType?: number, keyword?: string): Promise<string[]> {
  const data = await selectionGet<string[]>('/data-selection/cost-category/list', {
    ...(costType != null ? { costType } : {}),
    ...(keyword ? { keyword } : {})
  })
  return Array.isArray(data) ? data : []
}

/** 司机油卡名称（返回 string[]：卡号/品牌） */
export async function fetchOilCardNames(keyword?: string, fuelType?: number): Promise<string[]> {
  const data = await selectionGet<string[]>('/data-selection/oil-card/list', {
    ...(keyword ? { keyword } : {}),
    ...(fuelType != null ? { fuelType } : {})
  })
  return Array.isArray(data) ? data : []
}

/** 人员名称（返回 string[]） */
export async function fetchEmployeeNames(keyword?: string): Promise<string[]> {
  const data = await selectionGet<string[]>('/data-selection/employee/list', {
    ...(keyword ? { keyword } : {})
  })
  return Array.isArray(data) ? data : []
}

/** 司机银行卡名称（返回 string[]） */
export async function fetchDriverBankNames(driverId?: number, keyword?: string): Promise<string[]> {
  const data = await selectionGet<string[]>('/data-selection/driver-bank/list', {
    ...(driverId != null ? { driverId } : {}),
    ...(keyword ? { keyword } : {})
  })
  return Array.isArray(data) ? data : []
}

/* ============================ 纯映射（便于单测） ============================ */

/** 司机 → 选项（值取姓名，列表按姓名过滤） */
export function toDriverOptions(rows: DriverNameDTO[]): SelectionOption[] {
  return rows
    .filter((row) => row.driverName)
    .map((row) => ({ value: row.driverName, label: row.driverName, raw: { driverId: row.driverId, telephone: row.telephone } }))
}

/** 货主 → 选项（值取全称，标签带简称） */
export function toShipperOptions(rows: ShipperNameDTO[]): SelectionOption[] {
  return rows
    .filter((row) => row.consignor)
    .map((row) => ({
      value: row.consignor,
      label: row.shortName ? `${row.consignor}（${row.shortName}）` : row.consignor,
      raw: { shipperId: row.shipperId }
    }))
}

/** 车辆 → 选项 */
export function toVehicleOptions(rows: VehicleNameDTO[]): SelectionOption[] {
  return rows.filter((row) => row.vehicleNumber).map((row) => ({ value: row.vehicleNumber, label: row.vehicleNumber }))
}

/** 挂车 → 选项 */
export function toBracketOptions(rows: BracketNameDTO[]): SelectionOption[] {
  return rows.filter((row) => row.bracketNo).map((row) => ({ value: row.bracketNo, label: row.bracketNo }))
}

/** 车队 → 选项 */
export function toFleetOptions(rows: FleetNameDTO[]): SelectionOption[] {
  return rows.filter((row) => row.fleetName).map((row) => ({ value: row.fleetName, label: row.fleetName }))
}

/** 字符串数组 → 选项 */
export function toTextOptions(rows: string[]): SelectionOption[] {
  return rows.filter(Boolean).map((text) => ({ value: text, label: text }))
}
