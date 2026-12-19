import type { ApiResult, BackendPage } from '@/api/business/http'
import type { PageQuery } from '@/types/mobile'
import { callApi, clone, paginate, unwrap } from '@/api/business/http'
import { exactIntegerResponse, int64Body } from '@/api/core/exact-json'
import alova from '@/api/core/instance'

export interface DriverProfile {
  driverId: string
  driverName: string
  telephone: string
  vehicleClass?: string
  vehicleNames?: string
  drivingLicense?: string
  drivingLicenseNo?: string
  drivingLicenseFrontPic?: string
  drivingLicenseBackPic?: string
  drivingLicenseFrontPicUrl?: string
  drivingLicenseBackPicUrl?: string
  idCardFrontPic?: string
  idCardBackPic?: string
  idCardFrontPicUrl?: string
  idCardBackPicUrl?: string
  qualificationCertificate?: string
  qualificationCertificatePic?: string
  qualificationCertificatePicUrl?: string
  validPeriodTo?: string
  qualificationCertificateEndDate?: string
  businessMode?: number
  shorthandCode?: string
  remark?: string
  auditStatus?: number
  status?: number
}

const SAMPLE_DRIVERS: DriverProfile[] = [
  { driverId: '301', driverName: '陈师傅', telephone: '13800000101', vehicleClass: 'A2', drivingLicenseNo: 'DEMO-301', validPeriodTo: '2030-06-30', auditStatus: 2, status: 1 },
  { driverId: '302', driverName: '刘师傅', telephone: '13800000102', vehicleClass: 'B2', drivingLicenseNo: 'DEMO-302', validPeriodTo: '2030-09-30', auditStatus: 1, status: 1 },
]

function driverStore() {
  const key = `tms-mobile-drivers:${useUserStore().userInfo?.id || 'preview'}`
  const rows = clone((uni.getStorageSync(key) as DriverProfile[] || SAMPLE_DRIVERS))
  return { rows, save: () => uni.setStorageSync(key, rows) }
}

function findDriver(rows: DriverProfile[], id: string) {
  const item = rows.find(row => row.driverId === id)
  if (!item)
    throw new Error('司机档案不存在')
  return item
}

export function driverAuditStatus(status?: number) {
  return ({ 1: 'pending', 2: 'approved', 3: 'rejected' } as Record<number, string>)[Number(status)] ?? ''
}

export function fetchDrivers(query: PageQuery, keyword: string, auditStatus?: number) {
  return callApi(() => {
    const rows = driverStore().rows.filter(row => (auditStatus == null || row.auditStatus === auditStatus)
      && (row.driverName.includes(keyword) || row.telephone.includes(keyword)))
    const result = paginate(rows, query.pageIndex, query.pageSize)
    return { rows: result.list, total: result.total }
  }, async () => {
    const data = unwrap(await alova.Get<ApiResult<BackendPage<DriverProfile>>>('/driver/query-all', {
      ...exactIntegerResponse,
      params: { ...query, keywords: keyword || undefined, auditStatus },
    }))
    return { rows: (data?.rows ?? []).map(row => ({ ...row, driverId: String(row.driverId) })), total: data?.total ?? 0 }
  })
}

export function fetchDriver(id: string) {
  return callApi(() => findDriver(driverStore().rows, id), async () => {
    const data = unwrap(await alova.Get<ApiResult<DriverProfile>>('/driver/query-one', { ...exactIntegerResponse, params: { DriverId: id } }))
    if (!data)
      throw new Error('司机档案不存在')
    const profile = { ...data, driverId: String(data.driverId) }
    if (profile.auditStatus != null || !profile.telephone)
      return profile
    // C2 detail omits auditStatus. Refresh the list value so an edit shows the new review state.
    const list = await fetchDrivers({ pageIndex: 1, pageSize: 20 }, profile.telephone).catch(() => undefined)
    return { ...profile, auditStatus: list?.rows.find(row => row.driverId === profile.driverId)?.auditStatus }
  })
}

export function saveDriver(profile: DriverProfile): Promise<void> {
  return callApi(() => {
    const { rows, save } = driverStore()
    if (rows.some(row => row.telephone === profile.telephone && row.driverId !== profile.driverId))
      throw new Error('该手机号已存在')
    if (profile.driverId)
      Object.assign(findDriver(rows, profile.driverId), profile, { auditStatus: 1 })
    else
      rows.unshift({ ...clone(profile), driverId: String(Date.now()), auditStatus: 1, status: 1 })
    save()
  }, async () => {
    if (profile.driverId) {
      const { driverId, driverName, telephone, vehicleClass, drivingLicenseNo, businessMode, status, shorthandCode, remark } = profile
      unwrap(await alova.Put<ApiResult<unknown>>('/driver/modify', {
        driverId,
        driverName,
        telephone,
        vehicleClass,
        drivingLicenseNo,
        businessMode,
        status,
        shorthandCode,
        remark,
      }))
      return
    }
    const { driverId: _, ...payload } = profile
    unwrap(await alova.Post<ApiResult<unknown>>('/driver/add-driver', payload))
  })
}

export function auditDriver(id: string, auditStatus: 2 | 3, auditRemark: string) {
  return callApi(() => {
    const { rows, save } = driverStore()
    const row = findDriver(rows, id)
    if (row.auditStatus !== 1)
      throw new Error('证件审核状态已变更，请刷新列表')
    row.auditStatus = auditStatus
    save()
  }, async () => {
    unwrap(await alova.Put<ApiResult<unknown>>('/driver/audit', int64Body({ driverId: id, auditStatus, auditRemark }, ['driverId'])))
  })
}
