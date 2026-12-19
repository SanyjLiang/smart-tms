import type { JsonVO, PageDTO, PageQuery } from '@/apis/type'
import type { OrderPathDTO } from '@/apis/order/type'
import { useHttp } from '@/plugins/http'

export async function transportRequest<T>(request: Promise<JsonVO<T>>, message: string) {
  try {
    const result = await request
    if (result.code === 10000 && result.data !== false) return result.data as T
    throw new Error(result.message || message)
  } catch (error) {
    const response = error as {
      data?: { message?: string }
      response?: { data?: { message?: string } }
    }
    const detail = response?.data?.message ?? response?.response?.data?.message
    throw new Error(
      detail ||
        (error instanceof Error && error.message !== 'Network Error' ? error.message : message)
    )
  }
}

export async function transportPage<T>(request: Promise<JsonVO<PageDTO<T>>>, message: string) {
  const page = await transportRequest(request, message)
  if (!page || !Number.isFinite(page.total)) throw new Error(message)
  return { rows: page.rows ?? [], total: page.total }
}

export interface RoutePlan {
  transportRouteName: string
  transportRouteType: number
  pathList: OrderPathDTO[]
}

export interface RouteForm extends RoutePlan {
  mileage?: number
  disabledFlag: boolean
}

export interface RouteDetail extends RouteForm {
  transportRouteId: string | number
}

export interface RouteRow extends Omit<RouteDetail, 'pathList'> {
  pickupAddress?: string
  loadingAddress?: string
  unloadingAddress?: string
  returnAddress?: string
  createUserName?: string
  createTime?: string
}

export type RouteFilters = {
  keyword?: string
  routeType?: number
  disabledFlag?: boolean
  createTimeStart?: string
  createTimeEnd?: string
}

export const queryRoutes = (query: RouteFilters & PageQuery) =>
  transportPage(useHttp().get<PageDTO<RouteRow>>('/j9-transport/route/page', query), '查询路线失败')

export const loadRoute = (id: RouteDetail['transportRouteId']) =>
  transportRequest(useHttp().get<RouteDetail>(`/j9-transport/route/query-route-detail/${id}`), '读取路线失败')

export const countRouteDistance = (plan: RoutePlan) =>
  transportRequest(useHttp().post<number>('/j9-transport/route/count-route-distance', plan), '计算里程失败')

export function saveRoute(form: RouteForm, id?: RouteDetail['transportRouteId']) {
  const http = useHttp()
  return id === undefined
    ? transportRequest(http.post('/j9-transport/route/add-route', form), '新增路线失败')
    : transportRequest(
        http.put('/j9-transport/route/modify-route', { ...form, transportRouteId: id }),
        '更新路线失败'
      )
}

export interface CertificateRow {
  id: string | number
  moduleType: number
  moduleId: string | number
  moduleName: string
  type: number
  status: number
  expiredTime: string
  remark?: string
  createTime?: string
  updateTime?: string
}

export type CertificateFilters = {
  searchWord?: string
  moduleType?: number
  type?: number
  status?: number
  startDate?: string
  endDate?: string
}

export interface ReminderSetting {
  type: number
  days: number
}

export const queryCertificates = (query: CertificateFilters & PageQuery) =>
  transportPage(
    useHttp().post<PageDTO<CertificateRow>>('/j9-transport/certificate/page', query),
    '查询到期证件失败'
  )

export async function loadReminders() {
  const result = await transportRequest(
    useHttp().get<{ typeList: ReminderSetting[] }>('/j9-transport/certificate/reminder-time'),
    '读取提醒设置失败'
  )
  return result?.typeList ?? []
}

export const saveReminders = (typeList: ReminderSetting[]) =>
  transportRequest(useHttp().put('/j9-transport/certificate/reminder-time', { typeList }), '保存提醒设置失败')
