/**
 * 移动端业务接口的公共契约层。
 *
 * 对齐后端 `c1.openapi.json`（OpenAPI 3.0.1，44 个移动端接口）：
 * - 信封：所有 `*JsonVO` 都是 `{ code, message, data }`，示例成功码 `10000`
 * - 分页：所有 `*PageDTO` 都是 `{ pageIndex, pageSize, total, pages, rows }`
 *
 * 评审结论（`api-review/移动端44接口评审意见.md`）里定下的两条前端纪律：
 * 1. 后端字段名与前端不一致时，只做「一层显式 DTO 映射」（见 `./adapters`），
 *    绝不在组件里改名后回传（上一版凭证报错的根源）。
 * 2. 后端还没开放的接口，用 `pendingApi` 显式抛 `ApiPendingError`，
 *    页面 catch 后 toast 出「接口待接入」，不要用假数据假装成功。
 */

/** 后端统一响应结构（`*JsonVO`） */
export interface ApiResult<T> {
  code: number
  message: string
  msg?: string
  data: T
}

/** 后端成功码（`c1.openapi.json` 示例：`{"code":10000,"message":"success"}`） */
export const API_SUCCESS_CODE = 10000

/** 后端分页体（`*PageDTO`） */
export interface BackendPage<T> {
  pageIndex: number
  pageSize: number
  total: number
  pages: number
  rows: T[]
}

/** 前端分页结果（页面 / 复合组件统一使用，字段沿用 `pageNum/list`） */
export interface PageResult<T> {
  pageNum: number
  pageSize: number
  total: number
  pages?: number
  list: T[]
  emptyFlag?: boolean
}

/** 分页入参（前端口径，`pageNum` 与后端 `pageIndex` 在 api 层换算） */
export interface PageParam {
  pageNum: number
  pageSize: number
}

/**
 * Mock 开关（默认关闭，走真实后端；显式设置 VITE_USE_MOCK=true 才启用）。
 *
 * 开启后走 `src/api/business/mock-dto.ts` 的假数据；关闭后 callApi 走真实接口，
 * 未开放的接口由 pendingApi 显式抛 ApiPendingError。
 */
export const USE_MOCK = import.meta.env.VITE_USE_MOCK === 'true'

/** mock 环境的模拟延迟（毫秒） */
const MOCK_DELAY = 260

/** 深拷贝（小程序环境没有 structuredClone） */
export function clone<T>(value: T): T {
  return JSON.parse(JSON.stringify(value)) as T
}

/**
 * 接口尚未开放（后端评审 P0 / P1 缺口）。
 *
 * 与普通 Error 区分开：页面可以据此决定是 toast 还是引导用户，
 * 也便于联调时在控制台一眼看出「是后端缺接口」而不是「请求失败」。
 */
export class ApiPendingError extends Error {
  /** 对应的评审条目，例如 `P0-1 审批详情/审核提交` */
  readonly gap: string

  constructor(message: string, gap = '') {
    super(message)
    this.name = 'ApiPendingError'
    this.gap = gap
  }
}

/** 判断一个错误是不是「后端接口未开放」 */
export function isApiPendingError(error: unknown): error is ApiPendingError {
  return error instanceof ApiPendingError
}

/** 拆信封：`{code,message,data}` → `data`，失败抛后端 `message` */
export function unwrap<T>(res?: ApiResult<T> | null, fallback = '接口返回为空'): T {
  if (!res)
    throw new Error(fallback)
  if (res.code !== API_SUCCESS_CODE)
    throw new Error(res.message || res.msg || '请求失败')
  return res.data
}

/**
 * 统一调用入口：mock 分支返回本地数据，真实分支走 alova。
 *
 * mock 分支返回的应当是**后端 DTO**，再由 api 层的 adapters 映射成视图模型，
 * 保证 mock / 真实两条路径共用同一套字段映射。
 */
export async function callApi<T>(mockFactory: () => T | Promise<T>, real: () => Promise<T>): Promise<T> {
  if (!USE_MOCK)
    return real()
  await new Promise(resolve => setTimeout(resolve, MOCK_DELAY))
  return mockFactory()
}

/**
 * 只有 mock 的接口（后端还没有契约）。
 *
 * 真实模式下直接抛 `ApiPendingError`，把「缺接口」这件事暴露给用户与联调同学，
 * 而不是悄悄返回空数组让人误以为没数据。
 *
 * @param mockFactory mock 数据
 * @param pending 真实模式下的提示文案（写清缺哪个接口 / 对应评审条目）
 */
export async function pendingApi<T>(mockFactory: () => T | Promise<T>, pending: string): Promise<T> {
  if (!USE_MOCK)
    throw new ApiPendingError(pending)
  await new Promise(resolve => setTimeout(resolve, MOCK_DELAY))
  return mockFactory()
}

/** 简易分页切片（mock 用） */
export function paginate<T>(rows: T[], pageNum: number, pageSize: number): PageResult<T> {
  const start = (pageNum - 1) * pageSize
  return {
    pageNum,
    pageSize,
    total: rows.length,
    pages: Math.ceil(rows.length / pageSize) || 1,
    list: rows.slice(start, start + pageSize),
    emptyFlag: rows.length === 0,
  }
}

/**
 * 后端分页体 → 前端分页结果。
 *
 * `map` 负责逐行 DTO → 视图模型；`page` 缺失时返回空页，避免页面拿到 `undefined` 崩掉。
 */
export function toPageResult<D, V>(
  page: BackendPage<D> | undefined | null,
  map: (row: D) => V,
): PageResult<V> {
  const rows = Array.isArray(page?.rows) ? page.rows : []
  const pageIndex = Number(page?.pageIndex ?? 1) || 1
  const pageSize = Number(page?.pageSize ?? rows.length) || rows.length
  const total = Number(page?.total ?? rows.length) || 0
  return {
    pageNum: pageIndex,
    pageSize: pageSize || 10,
    total,
    pages: Number(page?.pages ?? Math.ceil(total / (pageSize || 10))) || 1,
    list: rows.map(map),
    emptyFlag: rows.length === 0,
  }
}

/** 前端分页入参 → 后端 query（`pageNum` → `pageIndex`） */
export function toPageQuery(page: PageParam): { pageIndex: number, pageSize: number } {
  return {
    pageIndex: Math.max(1, Number(page.pageNum) || 1),
    pageSize: Math.max(1, Number(page.pageSize) || 10),
  }
}
