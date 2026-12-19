import { useHttp } from '@/plugins/http'

/**
 * 费用 / 财务模块真实接口（对齐 C++ 后端 `common` / `platform` 两个服务的在线文档）
 *
 * 已部署并验证可用的接口（2026-12 抓取 `http://121.199.27.123:8090/api-docs/oas-3.0.0.json`
 * 与 `http://47.109.157.113:8090/api-docs/oas-3.0.0.json`）：
 * - `GET  /cost/query-categories`          在途费用类目（common）
 * - `GET  /oil/query-card-names`           司机油卡名称（common）
 * - `GET  /flow/all`                       审批列表（platform）
 * - `POST /flow/audit`                     提交审核（platform）
 * - `POST /waybill/payable-settle`         应付结算（platform）
 * - `POST /waybill/oil-card-recharge`      油卡充值（platform）
 * - `GET  /waybill/fee` / `PUT /waybill/fee` 运单费用（platform）
 *
 * 其余列表/主数据接口后端尚未开放，页面默认走 `store.ts` 的本地演示数据。
 * 联调时在 `.env.development.local` 增加 `VITE_FINANCE_API=true` 并配好代理即可切换。
 */

/** 是否启用真实接口（默认关闭，避免后端未开放时页面报 401） */
export const FINANCE_API_ENABLED = String(import.meta.env.VITE_FINANCE_API ?? 'false') === 'true'

/** 后端统一响应 */
interface JsonVO<T> {
  code: number
  message: string
  data?: T
}

/** 费用类目（`CostCategoryDTO`） */
export interface CostCategoryDTO {
  categoryId: string
  costType?: number
  categoryName?: string
  payMode?: number
  sort?: number
}

/** 油卡（`OilCardDTO`） */
export interface OilCardDTO {
  oilCardId: string
  oilCardNo: string
  brand?: string
  displayName?: string
  type?: number
  fuelType?: number
  balance?: number
  driverId?: string
}

/** 审批记录（`WaitFlowListDTO`，后端字段为 snake_case） */
export interface WaitFlowDTO {
  instance_id: number
  flow_type?: number
  audit_status?: number
  current_task_name?: string
  current_handler_names?: string
  create_time?: string
  actual_name?: string
  flow_name?: string
  extend_field1?: string
  extend_field_name1?: string
  extend_field2?: string
  extend_field_name2?: string
  extend_field3?: string
  extend_field_name3?: string
  extend_field4?: string
  extend_field_name4?: string
  extend_field5?: string
  extend_field_name5?: string
}

/** 审批分页 */
export interface WaitFlowPage {
  pageIndex: number
  pageSize: number
  total: number
  pages: number
  rows: WaitFlowDTO[]
}

/** 提交审核（`FlowAuditDTO`） */
export interface FlowAuditDTO {
  instanceId: number | string
  employeeId: number | string
  auditStatus: number
  auditRemark?: string
}

/** 应付结算（`PayableSettleDTO`） */
export interface PayableSettleDTO {
  payOrderType: number
  waybillNumber: string
  bankId?: string
  oilCardId?: string
  remark?: string
}

/** 油卡充值（`FuelRechargeDTO`） */
export interface FuelRechargeDTO {
  waybillNumber?: string
  oilCardId: string
  driverId?: string
  vehicleId?: string
  amount: string
  attachment?: string
  orderType?: number
  remark?: string
}

/** 运单费用明细 */
export interface WaybillCostItemDTO {
  waybillCostId?: string
  costItemId?: string
  costItemName?: string
  costAmount?: number
  paidCostAmount?: number
  remark?: string
}

/** 运单费用（`WaybillFeeDTO`） */
export interface WaybillFeeDTO {
  waybillId: string
  waybillNumber?: string
  shipperId?: string
  shortName?: string
  vehicleId?: string
  vehicleNumber?: string
  waybillStatus?: number
  receiveCostList?: WaybillCostItemDTO[]
  payableCostList?: WaybillCostItemDTO[]
  receiveAmount?: number
  payableAmount?: number
}

/** 读取 data，失败抛错（与页面 ElMessage 统一） */
async function unwrap<T>(request: Promise<JsonVO<T>>, fallback: string): Promise<T> {
  const res = await request
  if (res?.data !== undefined && res.data !== null) return res.data
  throw new Error(res?.message || fallback)
}

/** 查询在途费用类目 */
export function fetchCostCategories(params: { payMode?: number; costType?: number; categoryName?: string } = {}) {
  return unwrap(
    useHttp().get<CostCategoryDTO[]>('/cost/query-categories', params, { showLoading: false }),
    '查询费用类目失败'
  )
}

/** 查询司机油卡名称 */
export function fetchOilCardNames(params: { fuelType?: number; type?: number; oilCardNo?: string; driverId?: string } = {}) {
  return unwrap(
    useHttp().get<OilCardDTO[]>('/oil/query-card-names', params, { showLoading: false }),
    '查询油卡失败'
  )
}

/** 查询审批列表（条件 + 分页） */
export function fetchWaitFlows(params: {
  pageIndex: number
  pageSize: number
  employeeId: number | string
  createDate?: string
  flowType?: number
}) {
  return unwrap(
    useHttp().get<WaitFlowPage>('/flow/all', params, { showLoading: false }),
    '查询审批列表失败'
  )
}

/** 提交审核 */
export function submitFlowAudit(dto: FlowAuditDTO) {
  return unwrap(useHttp().post<null>('/flow/audit', dto), '提交审核失败')
}

/** 应付结算（提交核算） */
export function submitPayableSettle(dto: PayableSettleDTO) {
  return unwrap(useHttp().post<null>('/waybill/payable-settle', dto), '提交应付结算失败')
}

/** 油卡充值 */
export function submitOilCardRecharge(dto: FuelRechargeDTO) {
  return unwrap(useHttp().post<null>('/waybill/oil-card-recharge', dto), '油卡充值失败')
}

/** 查询运单费用 */
export function fetchWaybillFee(waybillId: string) {
  return unwrap(
    useHttp().get<WaybillFeeDTO>('/waybill/fee', { waybillId }, { showLoading: false }),
    '查询运单费用失败'
  )
}
