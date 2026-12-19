import { useHttp } from '@/plugins/http'
import type {
  InsuranceDTO,
  InsuranceQuery,
  InsuranceVO,
  MaintainPage,
  MaintenanceDTO,
  MaintenanceQuery,
  MaintenanceVO,
  RepairDTO,
  RepairPlantDTO,
  RepairPlantQuery,
  RepairPlantVO,
  RepairQuery,
  RepairVO,
  ReviewDTO,
  ReviewQuery,
  ReviewVO
} from './type'

/**
 * 维保服务 API（J7-MAINTAIN）
 *
 * 服务地址：http://8.153.91.84:10001/maintain
 * 前端通过 vite 代理 `/maintain` 访问（见 vite.config.ts），
 * 所以 baseURL 用环境变量 VITE_MAINTAIN_URL，url 只写业务路径。
 *
 * 约定：data 有值即成功，否则抛出后端 message，页面统一 ElMessage 提示。
 */

const BASE = import.meta.env.VITE_MAINTAIN_URL as string

/** 去掉 undefined / null / 空串，避免把空条件传给后端 */
function clean<T extends object>(data: T): Partial<T> {
  return Object.fromEntries(
    Object.entries(data).filter(([, value]) => value !== undefined && value !== null && value !== '')
  ) as Partial<T>
}

/**
 * 取 data，失败抛错
 *
 * 写接口成功时 data 可能是 null（如 {code:10000,message:'操作成功',data:null}），
 * 这种情况算成功，不能当失败弹红提示。所以先判 code。
 */
function unwrap<T>(res: { code?: number; data?: T; message?: string }, fallback: string): T {
  if (typeof res.code === 'number' && res.code !== 10000) {
    throw new Error(res.message || fallback)
  }
  if (res.data === undefined || res.data === null) {
    if (res.code === 10000) return {} as T
    throw new Error(res.message || fallback)
  }
  return res.data
}

/** 分页结果兜底：空表时后端可能不回 data，避免 rows 为 undefined 把页面搞崩 */
function emptySafe<T>(page: MaintainPage<T>): MaintainPage<T> {
  return { ...page, rows: page.rows ?? [], total: page.total ?? 0 }
}

/* ============================ 维修 ============================ */

/** 分页查询维修列表 */
export async function listRepairs(query: RepairQuery): Promise<MaintainPage<RepairVO>> {
  const res = await useHttp().post<MaintainPage<RepairVO>>(
    '/repair/page/query',
    clean(query),
    { baseURL: BASE, showLoading: true }
  )
  return emptySafe(unwrap(res, '查询维修列表失败'))
}

/** 新增维修 */
export async function addRepair(data: RepairDTO): Promise<number> {
  const res = await useHttp().post<number>('/repair/add', data, { baseURL: BASE, showLoading: true })
  return unwrap(res, '新增维修失败')
}

/** 修改维修 */
export async function updateRepair(data: RepairDTO): Promise<number> {
  const res = await useHttp().post<number>('/repair/update', data, {
    baseURL: BASE,
    showLoading: true
  })
  return unwrap(res, '修改维修失败')
}

/** 删除维修 */
export async function deleteRepair(repairId: string): Promise<void> {
  const res = await useHttp().get(`/repair/delete/${repairId}`, undefined, {
    baseURL: BASE,
    showLoading: true
  })
  if (res.code !== 10000) throw new Error(res.message || '删除维修失败')
}

/* ============================ 维修地点 ============================ */

/** 分页查询维修地点（分页字段是 pageNum） */
export async function listRepairPlants(
  query: RepairPlantQuery
): Promise<MaintainPage<RepairPlantVO>> {
  const res = await useHttp().post<MaintainPage<RepairPlantVO>>(
    '/repair-plant/page/query',
    clean(query),
    { baseURL: BASE, showLoading: true }
  )
  const data = unwrap(res, '查询维修地点失败')
  // 该接口返回的 pageIndex/pageSize 为 0，补一个合法值，避免分页组件异常
  return { ...data, pageIndex: data.pageIndex || query.pageNum, pageSize: data.pageSize || query.pageSize }
}

/** 新增维修地点 */
export async function addRepairPlant(data: RepairPlantDTO): Promise<number> {
  const res = await useHttp().post<number>('/repair-plant/add', data, {
    baseURL: BASE,
    showLoading: true
  })
  return unwrap(res, '新增维修地点失败')
}

/** 修改维修地点 */
export async function updateRepairPlant(data: RepairPlantDTO): Promise<number> {
  const res = await useHttp().post<number>('/repair-plant/modify', data, {
    baseURL: BASE,
    showLoading: true
  })
  return unwrap(res, '修改维修地点失败')
}

/** 删除维修地点 */
export async function deleteRepairPlant(id: string): Promise<void> {
  const res = await useHttp().get(`/repair-plant/delete/${id}`, undefined, {
    baseURL: BASE,
    showLoading: true
  })
  if (res.code !== 10000) throw new Error(res.message || '删除维修地点失败')
}

/* ============================ 保险 ============================ */

/** 分页查询保险（GET + query 参数） */
export async function listInsurances(query: InsuranceQuery): Promise<MaintainPage<InsuranceVO>> {
  const res = await useHttp().get<MaintainPage<InsuranceVO>>('/insurance/page/query', clean(query), {
    baseURL: BASE,
    showLoading: true
  })
  return emptySafe(unwrap(res, '查询保险列表失败'))
}

/** 新增保险 */
export async function addInsurance(data: InsuranceDTO): Promise<void> {
  const res = await useHttp().post('/insurance/add', data, { baseURL: BASE, showLoading: true })
  if (res.code !== 10000) throw new Error(res.message || '新增保险失败')
}

/** 修改保险 */
export async function updateInsurance(data: InsuranceDTO): Promise<void> {
  const res = await useHttp().put('/insurance/modify', data, { baseURL: BASE, showLoading: true })
  if (res.code !== 10000) throw new Error(res.message || '修改保险失败')
}

/** 批量删除保险 */
export async function deleteInsurances(insuranceIds: string[]): Promise<void> {
  const res = await useHttp().delete(
    '/insurance/delete',
    { insuranceIds },
    { baseURL: BASE, showLoading: true }
  )
  if (res.code !== 10000) throw new Error(res.message || '删除保险失败')
}

/* ============================ 审车登记 ============================ */

/** 分页查询审车 */
export async function listReviews(query: ReviewQuery): Promise<MaintainPage<ReviewVO>> {
  const res = await useHttp().post<MaintainPage<ReviewVO>>('/review/page/query', clean(query), {
    baseURL: BASE,
    showLoading: true
  })
  return emptySafe(unwrap(res, '查询审车列表失败'))
}

/** 新增审车 */
export async function addReview(data: ReviewDTO): Promise<void> {
  const res = await useHttp().post('/review/add', data, { baseURL: BASE, showLoading: true })
  if (res.code !== 10000) throw new Error(res.message || '新增审车失败')
}

/** 修改审车 */
export async function updateReview(data: ReviewDTO): Promise<void> {
  const res = await useHttp().post('/review/update', data, { baseURL: BASE, showLoading: true })
  if (res.code !== 10000) throw new Error(res.message || '修改审车失败')
}

/** 删除审车 */
export async function deleteReview(reviewId: string): Promise<void> {
  const res = await useHttp().get(`/review/delete/${reviewId}`, undefined, {
    baseURL: BASE,
    showLoading: true
  })
  if (res.code !== 10000) throw new Error(res.message || '删除审车失败')
}

/* ============================ 车辆保养 ============================ */

/** 分页查询保养 */
export async function listMaintenances(
  query: MaintenanceQuery
): Promise<MaintainPage<MaintenanceVO>> {
  const res = await useHttp().post<MaintainPage<MaintenanceVO>>(
    '/maintenance/page/query',
    clean(query),
    { baseURL: BASE, showLoading: true }
  )
  return emptySafe(unwrap(res, '查询保养列表失败'))
}

/** 新增保养 */
export async function addMaintenance(data: MaintenanceDTO): Promise<void> {
  const res = await useHttp().post('/maintenance/add', data, { baseURL: BASE, showLoading: true })
  if (res.code !== 10000) throw new Error(res.message || '新增保养失败')
}

/** 修改保养 */
export async function updateMaintenance(data: MaintenanceDTO): Promise<void> {
  const res = await useHttp().post('/maintenance/update', data, { baseURL: BASE, showLoading: true })
  if (res.code !== 10000) throw new Error(res.message || '修改保养失败')
}

/** 删除保养 */
export async function deleteMaintenance(maintenanceId: string): Promise<void> {
  const res = await useHttp().delete(
    '/maintenance/delete',
    undefined,
    { baseURL: BASE, params: { maintenanceId }, showLoading: true }
  )
  if (res.code !== 10000) throw new Error(res.message || '删除保养失败')
}