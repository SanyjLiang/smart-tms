import { useHttp } from '@/plugins/http'
import type {
  EtcDTO,
  EtcQuery,
  EtcVO,
  MasterCardNoVO,
  OilCardDTO,
  OilCardQuery,
  OilCardVO,
  OilPage
} from './type'

/**
 * 油卡 / ETC 服务 API（J7-OILCARD）
 *
 * 服务地址：http://114.215.187.14:10003/oilcard
 * 前端通过 vite 代理 `/oilcard` 访问（见 vite.config.ts）。
 *
 * 注意：ETC 的新增/修改接口把字段放在 query 上（不是 JSON body），
 *      这里按文档如实拼接，后端改成 body 后只需改这一处。
 */

const BASE = import.meta.env.VITE_OILCARD_URL as string

/** 去掉 undefined / null / 空串 */
function clean<T extends object>(data: T): Partial<T> {
  return Object.fromEntries(
    Object.entries(data).filter(([, value]) => value !== undefined && value !== null && value !== '')
  ) as Partial<T>
}

/** 取 data，失败抛错（写接口成功时 data 可能为 null，先判 code） */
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

/* ============================ 油卡 ============================ */

/** 分页查询油卡 */
export async function listOilCards(query: OilCardQuery): Promise<OilPage<OilCardVO>> {
  const res = await useHttp().get<OilPage<OilCardVO>>('/oil-card/page/query', clean(query), {
    baseURL: BASE,
    showLoading: true
  })
  const page = unwrap(res, '查询油卡列表失败')
  return { ...page, rows: page.rows ?? [], total: page.total ?? 0 }
}

/** 新增油卡 */
export async function addOilCard(data: OilCardDTO): Promise<void> {
  const res = await useHttp().post('/oil-card/add', data, { baseURL: BASE, showLoading: true })
  if (res.code !== 10000) throw new Error(res.message || '新增油卡失败')
}

/** 修改油卡 */
export async function updateOilCard(data: OilCardDTO): Promise<void> {
  const res = await useHttp().put('/oil-card/modify', data, { baseURL: BASE, showLoading: true })
  if (res.code !== 10000) throw new Error(res.message || '修改油卡失败')
}

/** 删除油卡（支持批量） */
export async function deleteOilCards(ids: string[]): Promise<void> {
  if (!ids.length) return
  const res = await useHttp().delete('/oil-card/delete', undefined, {
    baseURL: BASE,
    /*
     * 后端是 @RequestParam List<Long> ids，只认 `ids=1,2,3`（或 ids=1&ids=2）。
     * 直接传数组会被 qs 序列化成 `ids[0]=1&ids[1]=2`，Spring 收不到，报「ids[]为空」。
     */
    params: { ids: ids.join(',') },
    showLoading: true
  })
  if (res.code !== 10000) throw new Error(res.message || '删除油卡失败')
}

/** 主卡下拉（新增副卡时选主卡） */
export async function listMasterCards(): Promise<MasterCardNoVO[]> {
  const res = await useHttp().get<MasterCardNoVO[]>('/oil-card/master-card-no-list', undefined, {
    baseURL: BASE,
    showLoading: false
  })
  return res.data ?? []
}

/* ============================ ETC ============================ */

/** 分页查询 ETC */
export async function listEtcs(query: EtcQuery): Promise<OilPage<EtcVO>> {
  const res = await useHttp().get<OilPage<EtcVO>>('/etcm', clean(query), {
    baseURL: BASE,
    showLoading: true
  })
  const page = unwrap(res, '查询 ETC 列表失败')
  return { ...page, rows: page.rows ?? [], total: page.total ?? 0 }
}

/** 新增 ETC（字段走 query） */
export async function addEtc(data: EtcDTO): Promise<void> {
  const res = await useHttp().post('/etcm', undefined, {
    baseURL: BASE,
    params: data,
    showLoading: true
  })
  if (res.code !== 10000) throw new Error(res.message || '新增 ETC 失败')
}

/** 修改 ETC（文档目前只声明了 etcId，其余字段等后端补） */
export async function updateEtc(data: Partial<EtcDTO> & { etcId: number | string }): Promise<void> {
  const res = await useHttp().put('/etcm', undefined, {
    baseURL: BASE,
    params: data,
    showLoading: true
  })
  if (res.code !== 10000) throw new Error(res.message || '修改 ETC 失败')
}

/** 删除 ETC（支持批量） */
export async function deleteEtcs(ids: string[]): Promise<void> {
  if (!ids.length) return
  const res = await useHttp().delete('/etcm', undefined, {
    baseURL: BASE,
    // 同 deleteOilCards：数组会被序列化成 ids[0]=…，后端 List<Long> 收不到
    params: { ids: ids.join(',') },
    showLoading: true
  })
  if (res.code !== 10000) throw new Error(res.message || '删除 ETC 失败')
}