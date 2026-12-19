import type { ApiResult, BackendPage } from '@/api/business/http'
import { unwrap, USE_MOCK } from '@/api/business/http'
import { exactIntegerResponse, int64Body } from '@/api/core/exact-json'
import api from '@/api/core/instance'

export interface Fleet {
  fleetId?: string
  teamId?: string
  id?: string
  fleetName?: string
  captainName?: string
  captainPhone?: string
  captainIdCard?: string
  managerName?: string
  managerId?: string
  shorthandCode?: string
  remark?: string
  createTime?: string
  bankList?: Array<{ bankName: string, accountNo?: string }>
}
export interface Member {
  fleetItemId?: string
  driverId?: string
  vehicleId?: string
  vehicleNumber?: string
  vehicleCard?: string
  driverName?: string
  telephone?: string
}

function base() {
  if (useUserStore().role !== 'staff' || USE_MOCK)
    throw new Error('车队管理需使用平台账号连接业务服务')
  return '/affairs/team'
}
async function get<T>(path: string, params: Record<string, unknown>) {
  return unwrap(await api.Get<ApiResult<T>>(base() + path, { ...exactIntegerResponse, params }))
}
async function post(path: string, body: Record<string, unknown>) {
  unwrap(await api.Post<ApiResult<unknown>>(base() + path, int64Body(body, ['fleetId', 'teamId', 'managerId', 'teamIds'])))
}
export function listFleets(pageIndex: number, pageSize: number, keyword: string) {
  return get<BackendPage<Fleet>>('/fleet/page', { pageIndex, pageSize, fleetName: keyword || undefined })
}
export function fleetDetail(id: string) {
  return get<Fleet>(`/fleet/detail/${encodeURIComponent(id)}`, {})
}
export function saveFleet(id: string, data: Fleet) {
  const { fleetName, captainName, captainPhone, captainIdCard, managerId, shorthandCode, remark } = data
  return post(id ? '/fleet/update' : '/fleet/add', { fleetId: id || undefined, fleetName: fleetName?.trim(), captainName, captainPhone, captainIdCard, managerId: managerId || undefined, shorthandCode, remark })
}
export function deleteFleet(id: string) {
  return post('/modify/remove-teams', { teamIds: [id] })
}
export function listMembers(id: string, driver: boolean, pageIndex: number, pageSize: number) {
  return get<BackendPage<Member>>(driver ? '/fleet/driver/page' : '/bind/vehicle/query-list', { [driver ? 'fleetId' : 'teamId']: id, pageIndex, pageSize })
}
export function bindMembers(id: string, driver: boolean, ids: string[]) {
  return driver ? post('/fleet/driver/add', { fleetId: id, driverIdList: ids }) : post('/bind/vehicle/add-vehicles', { teamId: id, vehicleIds: ids })
}
export async function removeMember(id: string, driver: boolean, row: Member) {
  if (!driver && row.vehicleId)
    return post('/bind/vehicle/remove-vehicles', { teamId: id, vehicleIds: [String(row.vehicleId)] })
  if (!driver || !row.fleetItemId)
    throw new Error('缺少绑定记录编号')
  unwrap(await api.Delete<ApiResult<unknown>>(`${base()}/fleet/driver/remove`, undefined, { params: { fleetItemId: row.fleetItemId } }))
}
