import { useHttp } from '@/plugins/http'
import type {
  BmPage,
  BusinessTypeDTO,
  BusinessTypeVO,
  CabinetDTO,
  CabinetVO,
  CompanyDTO,
  CompanyVO,
  ContractTemplateDTO,
  ContractTemplateNameVO,
  ContractTemplateVO,
  ContractTypeDTO,
  ContractTypeVO,
  CostItemDTO,
  CostItemQuery,
  CostItemVO,
  CustomsBrokerDTO,
  CustomsBrokerVO,
  GoodsDTO,
  GoodsVO,
  YardDTO,
  YardVO
} from './type'

/**
 * 业务资料服务 API（J3-BUSINESS-MATERIAL）
 *
 * 后端 context-path 就是 `/business-material`，三台实例共用同一个库，但**部署版本不一致**：
 * - 主实例（`/bm-api` → 121.41.122.88:11001）：业务类型/柜型/堆场/报关行/船公司/合同类型/费用项目都正常
 * - 备用实例（`/bm-api-alt` → 47.112.117.40:10401）：业务类型、柜型新增会 500，但合同模板能查能改
 * 所以下面 `ENDPOINTS` 里给每个域单独指定 base，谁修好了只改这一处。
 *
 * 鉴权现状：查询接口不登录也能用，新增/修改走的是「当前登录用户」，
 * 部分接口（费用项目、合同类型、货物）在 mock 登录态下会回「当前用户未登录或登录信息不完整」，
 * 需要关掉 mock 登录、用真实账号登录后才有 createUserName / createUserId。
 */

const BASE = (import.meta.env.VITE_BUSINESS_MATERIAL_URL as string) || '/bm-api'
const BASE_ALT = (import.meta.env.VITE_BUSINESS_MATERIAL_ALT_URL as string) || '/bm-api-alt'

/** 去掉 undefined / null / 空串，避免把空条件传给后端 */
function clean<T extends object>(data: T): Partial<T> {
  return Object.fromEntries(
    Object.entries(data).filter(([, value]) => value !== undefined && value !== null && value !== '')
  ) as Partial<T>
}

/** 取 data，失败抛错（写接口成功时 data 可能是 null，先判 code） */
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

/** 一个域的四个端点 */
interface Endpoints {
  base: string
  list: string
  add: string
  modify: string
  remove: string
  names?: string
}

/**
 * 每个域生成 list / add / update / remove
 *
 * - 列表：`rows` 缺失时兜底成 `[]`（后端空表确实不回 rows）
 * - 删除：后端是 `@RequestParam List<Long> ids`，只认 `ids=1,2,3`；
 *   传数组会被 qs 序列化成 `ids[0]=1`，直接报参数缺失
 */
function createCrud<VO, DTO>(endpoint: Endpoints) {
  return {
    list: async (query: Record<string, unknown>): Promise<BmPage<VO>> => {
      const res = await useHttp().get<BmPage<VO>>(endpoint.list, clean(query), {
        baseURL: endpoint.base,
        showLoading: true
      })
      const page = unwrap(res, '查询失败')
      return { ...page, rows: page.rows ?? [], total: page.total ?? 0 }
    },
    add: async (data: DTO): Promise<unknown> => {
      const res = await useHttp().post(endpoint.add, data, {
        baseURL: endpoint.base,
        showLoading: true
      })
      return unwrap(res, '新增失败')
    },
    update: async (data: DTO): Promise<unknown> => {
      const res = await useHttp().put(endpoint.modify, data, {
        baseURL: endpoint.base,
        showLoading: true
      })
      return unwrap(res, '修改失败')
    },
    remove: async (ids: string[]): Promise<void> => {
      if (!ids.length) return
      const res = await useHttp().delete(endpoint.remove, undefined, {
        baseURL: endpoint.base,
        params: { ids: ids.join(',') },
        showLoading: true
      })
      if (res.code !== 10000) throw new Error(res.message || '删除失败')
    }
  }
}

/* ============================ 各域实例 ============================ */

export const businessTypeApi = createCrud<BusinessTypeVO, BusinessTypeDTO>({
  base: BASE,
  list: '/business-type/query-list',
  add: '/business-type/add-business-type',
  modify: '/business-type/modify-business-type',
  remove: '/business-type/remove-business-type',
  names: '/business-type/query-names'
})

export const companyApi = createCrud<CompanyVO, CompanyDTO>({
  base: BASE,
  list: '/company/query-list',
  add: '/company/add-company',
  modify: '/company/modify-company',
  remove: '/company/remove-company'
})

export const customsBrokerApi = createCrud<CustomsBrokerVO, CustomsBrokerDTO>({
  base: BASE,
  list: '/customs-broker/query-list',
  add: '/customs-broker/add-customs-broker',
  modify: '/customs-broker/modify-customs-broker',
  remove: '/customs-broker/remove-customs-broker'
})

export const cabinetApi = createCrud<CabinetVO, CabinetDTO>({
  base: BASE,
  list: '/cabinet/query-list',
  add: '/cabinet/add-cabinet',
  modify: '/cabinet/modify-cabinet',
  remove: '/cabinet/remove-cabinet',
  names: '/cabinet/query-names'
})

export const yardApi = createCrud<YardVO, YardDTO>({
  base: BASE,
  list: '/yard/query-list',
  add: '/yard/add-yard',
  modify: '/yard/modify-yard',
  remove: '/yard/remove-yard',
  names: '/yard/query-names'
})

export const goodsApi = createCrud<GoodsVO, GoodsDTO>({
  base: BASE,
  list: '/goods/query-list',
  add: '/goods/add-goods',
  modify: '/goods/modify-goods',
  remove: '/goods/remove-goods'
})

export const costItemApi = createCrud<CostItemVO, CostItemDTO>({
  base: BASE,
  list: '/cost-item/query-list',
  add: '/cost-item/add-cost-item',
  modify: '/cost-item/modify-cost-item',
  remove: '/cost-item/remove-cost-item'
})

export const contractTypeApi = createCrud<ContractTypeVO, ContractTypeDTO>({
  base: BASE,
  list: '/contract-type/query-list',
  add: '/contract-type/add-contract-type',
  modify: '/contract-type/modify-contract-type',
  remove: '/contract-type/remove-contract-type',
  names: '/contract-type/query-names'
})

/**
 * 合同模板走备用实例
 *
 * 主实例（121.41.122.88）的 contract-template 查询直接回 9994 服务器错误，
 * 47.112.117.40 这台的新增/查询/详情都正常，所以这个域单独指过去。
 */
export const contractTemplateApi = createCrud<ContractTemplateVO, ContractTemplateDTO>({
  base: BASE_ALT,
  list: '/contract-template/query-list',
  add: '/contract-template/add-contract-template',
  modify: '/contract-template/modify-contract-template',
  remove: '/contract-template/remove-contract-template',
  names: '/contract-template/query-names'
})

/* ============================ 额外接口 ============================ */

/** 费用项目查询（字段名和别的域不同：name/type/category） */
export async function listCostItems(query: CostItemQuery): Promise<BmPage<CostItemVO>> {
  const res = await useHttp().get<BmPage<CostItemVO>>('/cost-item/query-list', clean(query), {
    baseURL: BASE,
    showLoading: true
  })
  const page = unwrap(res, '查询费用项目失败')
  return { ...page, rows: page.rows ?? [], total: page.total ?? 0 }
}

/** 合同模板下拉（新增合同类型时要选一个模板） */
export async function listContractTemplateNames(): Promise<ContractTemplateNameVO[]> {
  const res = await useHttp().get<ContractTemplateNameVO[]>(
    '/contract-template/query-names',
    undefined,
    { baseURL: BASE_ALT, showLoading: false }
  )
  const list = unwrap(res, '查询合同模板失败')
  return Array.isArray(list) ? list : []
}
