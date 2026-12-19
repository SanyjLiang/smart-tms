import { businessPage, currentEnterpriseId, enterpriseRequest } from '@/apis/enterprise'
import { queryCabinets } from '@/apis/order'
import { listOilCards } from '@/apis/oilcard'
import { getShipperOptions } from '@/apis/shipper'
import { MOCK_BUSINESS_ENABLED } from '@/mocks'
import { useHttp } from '@/plugins/http'
import { mockWaybillFilterOptions } from '@/views/waybill/detail-data'

/**
 * 运单操作弹窗使用的基础数据
 *
 * 数据来源（均经由网关）：
 * - 司机：`POST /affairs/driver/page/query`
 * - 车辆：`POST /affairs/vehicle/page/query`
 * - 车队：`GET /affairs/team/fleet/page`
 * - 收款银行：`GET /enterprise/bank/query-bank-list`
 * - 油卡副卡：J7 油卡服务 `GET /oil-card/page/query`
 * - 地区：`GET /sysmanager/area/query-area-list`
 */

/** 下拉选项 */
export interface WaybillSelectOption {
  value: string | number
  label: string
}

/** 后端分页结构兼容 */
interface PageLike<T> {
  rows?: T[]
  records?: T[]
  list?: T[]
  total?: number
}

/** 取分页或数组中的行 */
function rowsOf<T>(data: PageLike<T> | T[] | null | undefined): T[] {
  if (Array.isArray(data)) return data
  return data?.rows ?? data?.records ?? data?.list ?? []
}

/** 司机下拉 */
export async function listDriverOptions(keyword?: string): Promise<WaybillSelectOption[]> {
  if (MOCK_BUSINESS_ENABLED) return mockWaybillFilterOptions.drivers
  const res = await useHttp().post<PageLike<{ driverId: string | number; driverName: string }>>(
    '/affairs/driver/page/query',
    { keyWords: keyword?.trim() || undefined, pageIndex: 1, pageSize: 100 }
  )
  if (res.code !== 10000) throw new Error(res.message || '司机列表加载失败')
  return rowsOf(res.data).map((row) => ({ value: row.driverId, label: row.driverName }))
}

/** 车辆下拉 */
export async function listVehicleOptions(): Promise<WaybillSelectOption[]> {
  if (MOCK_BUSINESS_ENABLED) return mockWaybillFilterOptions.vehicles
  const res = await useHttp().post<
    | PageLike<{ vehicleId: string | number; vehicleNumber: string }>
    | { vehicleId: string | number; vehicleNumber: string }[]
  >('/affairs/vehicle/page/query', {
    pageIndex: 1,
    pageSize: 100,
    enterpriseIdList: [],
    vehicleType: '',
    vehicleKeyWords: ''
  })
  if (res.code !== 10000) throw new Error(res.message || '车辆列表加载失败')
  return rowsOf(res.data).map((row) => ({ value: row.vehicleId, label: row.vehicleNumber }))
}

/** 货主下拉（表头筛选用，走 J8 货主服务） */
export async function listShipperFilterOptions(keyword?: string): Promise<WaybillSelectOption[]> {
  if (MOCK_BUSINESS_ENABLED) return mockWaybillFilterOptions.shippers
  const list = await getShipperOptions({ keyword: keyword?.trim() || undefined, limit: 100 })
  return list.map((item) => ({
    value: item.shipperId,
    label: item.shortName?.trim() || item.shipperName
  }))
}

/** 柜型下拉（表头筛选用） */
export async function listCabinetOptions(): Promise<WaybillSelectOption[]> {
  if (MOCK_BUSINESS_ENABLED) return mockWaybillFilterOptions.cabinets
  const list = await queryCabinets()
  return list.map((row) => ({ value: row.cabinetId, label: row.cabinetName }))
}

/** 角色下拉（创建人筛选用） */
export async function listRoleOptions(): Promise<WaybillSelectOption[]> {
  if (MOCK_BUSINESS_ENABLED) return mockWaybillFilterOptions.roles
  const data = await enterpriseRequest<Array<Record<string, any>> | null>(
    'get',
    '/enterprise-office/role/management/names'
  )
  return (Array.isArray(data) ? data : [])
    .filter((row) => row.roleId != null && row.roleName)
    .map((row) => ({ value: row.roleId as string | number, label: String(row.roleName) }))
}

/** 车队下拉 */
export async function listFleetOptions(): Promise<WaybillSelectOption[]> {
  if (MOCK_BUSINESS_ENABLED) return mockWaybillFilterOptions.fleets
  const res = await useHttp().get<PageLike<{ fleetId: string | number; fleetName: string }>>(
    '/affairs/team/fleet/page',
    { pageIndex: 1, pageSize: 100 }
  )
  if (res.code !== 10000) throw new Error(res.message || '车队列表加载失败')
  return rowsOf(res.data).map((row) => ({ value: row.fleetId, label: row.fleetName }))
}

/**
 * 角色类员工下拉使用的系统参数键，与参考项目保持一致：
 * 系统参数里保存的是对应角色的角色编码，再按角色查询员工。
 */
export const WAYBILL_ROLE_CONFIG_KEYS = {
  /** 销售角色编码 */
  sales: 'sales_role_code',
  /** 调度角色编码 */
  schedule: 'schedule_role_code',
  /** 客服角色编码 */
  customerService: 'customer_service_role_code'
} as const

/** 角色员工下拉缓存，避免三个选择器各自重复请求 */
const roleEmployeeCache = new Map<string, Promise<WaybillSelectOption[]>>()

// 多个筛选器共用角色列表，失败后允许重新加载。
let roleList: Promise<unknown> | undefined

async function resolveRoleId(code: string) {
  if (!code || /^\d+$/.test(code)) return code
  roleList ??= enterpriseRequest<unknown>('get', '/enterprise-office/role/management').catch((error) => {
    roleList = undefined
    throw error
  })
  const role = businessPage(await roleList).rows.find((row) => row.roleCode === code)
  const id = String(role?.roleId ?? '').trim()
  return /^\d+$/.test(id) ? id : ''
}

/** 读取系统参数中的角色编码 */
async function readRoleCode(configKey: string): Promise<string> {
  const config = await enterpriseRequest<{ configValue?: string } | null>(
    'get',
    `/system-config/${configKey}`
  )
  return String(config?.configValue ?? '').trim()
}

/**
 * 按角色读取员工下拉（销售 / 调度 / 客服）。
 * 角色编码来自系统参数，空值或请求失败时返回空列表，由页面决定如何提示。
 */
export function listRoleEmployeeOptions(configKey: string): Promise<WaybillSelectOption[]> {
  if (MOCK_BUSINESS_ENABLED) {
    if (configKey === WAYBILL_ROLE_CONFIG_KEYS.schedule) {
      return Promise.resolve(mockWaybillFilterOptions.schedules)
    }
    if (configKey === WAYBILL_ROLE_CONFIG_KEYS.sales) {
      return Promise.resolve(mockWaybillFilterOptions.sales)
    }
    if (configKey === WAYBILL_ROLE_CONFIG_KEYS.customerService) {
      return Promise.resolve(mockWaybillFilterOptions.customers)
    }
  }
  const cached = roleEmployeeCache.get(configKey)
  if (cached) return cached
  const task = (async () => {
    const roleId = await resolveRoleId(await readRoleCode(configKey))
    if (!roleId) return []
    const data = await enterpriseRequest<unknown>(
      'get',
      '/enterprise-office/role/employees',
      undefined,
      { roleId, pageIndex: 1, pageSize: 200 }
    )
    return businessPage(data)
      .rows.filter((row) => row.employeeId != null && row.actualName)
      .map((row) => ({
        value: row.employeeId as string | number,
        label: String(row.actualName)
      }))
  })()
  roleEmployeeCache.set(configKey, task)
  // 失败不缓存，下一次展开下拉时重试
  void task.catch(() => roleEmployeeCache.delete(configKey))
  return task
}

/** 收款银行下拉（企业办公 J4） */
export async function listBankOptions(): Promise<WaybillSelectOption[]> {
  const enterpriseId = await currentEnterpriseId()
  const data = await enterpriseRequest<unknown>(
    'get',
    '/enterprise/bank/query-bank-list',
    undefined,
    {
      enterpriseId,
      pageIndex: 1,
      pageSize: 100
    }
  )
  return rowsOf(
    data as PageLike<{ bankId: string | number; bankName: string; accountNumber?: string }>
  ).map((row) => ({
    value: row.bankId,
    label: row.accountNumber ? `${row.bankName}（${row.accountNumber}）` : row.bankName
  }))
}

/** 油卡副卡下拉 */
export async function listOilCardOptions(): Promise<WaybillSelectOption[]> {
  const page = await listOilCards({ pageIndex: 1, pageSize: 100, type: 2 })
  return page.rows
    .filter((card) => !card.disabledFlag)
    .map((card) => ({
      value: card.oilCardId,
      label: card.brand ? `${card.oilCardNo}（${card.brand}）` : card.oilCardNo
    }))
}

/** 地区节点 */
export interface AreaOption {
  /** 地区编码 */
  code: string
  /** 地区名称 */
  name: string
  /** 是否末级 */
  leaf: boolean
}

/** 读取下级地区（顶级传 '0'） */
export async function listAreaOptions(parentCode: string | number): Promise<AreaOption[]> {
  const res = await useHttp().get<
    PageLike<{ areaCode: string | number; areaName: string; childCount?: number }>
  >('/sysmanager/area/query-area-list', { parentCode, pageIndex: 1, pageSize: 500 })
  if (res.code !== 10000) throw new Error(res.message || '地区加载失败')
  return rowsOf(res.data).map((row) => ({
    code: String(row.areaCode),
    name: row.areaName,
    leaf: Number(row.childCount ?? 0) === 0
  }))
}

/** 上传文件，返回文件 Key（回单/合同附件共用） */
export async function uploadWaybillFile(file: File): Promise<{ key: string; name: string }> {
  const res = await useHttp().postWithFile<{ fileKey: string }>('/file/upload', {
    file,
    folderType: 7,
    fileType: file.name.split('.').pop()?.toLowerCase()
  })
  if (res.code !== 10000 || !res.data?.fileKey) {
    throw new Error(res.message || '文件上传失败')
  }
  return { key: res.data.fileKey, name: file.name }
}
