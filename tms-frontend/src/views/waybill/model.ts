import {
  FLOW_AUDIT_STATUS,
  PAY_STATUS,
  WAYBILL_STATUS,
  type FlowAuditStatus,
  type PayStatus,
  type WaybillExportParams,
  type WaybillQuery,
  type WaybillStatus
} from '@/apis/waybill/type'
import type { HeaderValue, StatusOption, StatusValue } from '@/components/listpage/type'

/** 运单列表筛选条件 */
export interface WaybillFilters extends Record<string, unknown> {
  /** 运单/创建人/订单/箱号/铅封号关键词 */
  keywords: string
  /** 运单号，多个用英文逗号分隔 */
  waybillNumbers?: string
  /** 订单号 */
  orderNo?: string
  /** 箱号 */
  containerNumber?: string
  /** 铅封号 */
  leadSealNumber?: string
  /** 销售人员 ID 列表 */
  managerIdList: Array<string | number>
  /** 调度人员 ID 列表 */
  scheduleIdList: Array<string | number>
  /** 客服人员 ID 列表 */
  customerIdList: Array<string | number>
  /** 货主 ID */
  shipperId: number | null
  /** 车辆 ID 列表 */
  vehicleIdList: Array<string | number>
  /** 司机 ID 列表 */
  driverIdList: Array<string | number>
  /** 车辆经营方式编码列表 */
  vehicleBusinessMode: number[]
  /** 运单异常类型编码列表 */
  exceptionTypeList: number[]
  /** 是否隐藏作废单据 */
  hideCancelFlag?: boolean
  /** 业务日期范围 */
  businessDateRange: [string, string] | []
  /** 创建日期范围 */
  createDateRange: [string, string] | []
}

/** 运单列表页签值 */
export type WaybillTabValue =
  | 'all'
  | 'pending'
  | 'transporting'
  | 'completed'
  | 'unapplied'
  | 'paid'
  | 'cancelled'

/** 运单列表状态页签 */
export const WAYBILL_TABS: StatusOption[] = [
  { value: 'all', label: '全部' },
  { value: 'pending', label: '待接单' },
  { value: 'transporting', label: '运输中' },
  { value: 'completed', label: '运输完成' },
  { value: 'unapplied', label: '未申请' },
  { value: 'paid', label: '已支付' },
  { value: 'cancelled', label: '作废' }
]

/** 运单状态筛选选项 */
export const WAYBILL_STATUS_FILTERS: StatusOption[] = [
  { value: WAYBILL_STATUS.WAIT_RECEIVE, label: '待接单', color: '#b88230' },
  { value: WAYBILL_STATUS.TRANSPORTING, label: '运输中', color: '#337ecc' },
  { value: WAYBILL_STATUS.COMPLETED, label: '运输完成', color: '#337e66' },
  { value: WAYBILL_STATUS.CANCELLED, label: '作废', color: '#909399' }
]

/** 费用/付款状态筛选选项 */
export const PAY_STATUS_FILTERS: StatusOption[] = [
  { value: PAY_STATUS.NOT_APPLIED, label: '未申请', color: '#909399' },
  { value: PAY_STATUS.UNPAID, label: '未支付', color: '#b88230' },
  { value: PAY_STATUS.PAID, label: '已支付', color: '#337e66' },
  { value: PAY_STATUS.PAYMENT_FAILED, label: '支付失败', color: '#c45656' },
  { value: PAY_STATUS.CANCELLED, label: '作废', color: '#909399' }
]

/** 运单列表默认筛选条件 */
export function createWaybillFilters(): WaybillFilters {
  return {
    keywords: '',
    waybillNumbers: '',
    orderNo: '',
    containerNumber: '',
    leadSealNumber: '',
    managerIdList: [],
    scheduleIdList: [],
    customerIdList: [],
    shipperId: null,
    vehicleIdList: [],
    driverIdList: [],
    vehicleBusinessMode: [],
    exceptionTypeList: [],
    hideCancelFlag: false,
    businessDateRange: [],
    createDateRange: []
  }
}

/**
 * 将页签、表头筛选和表单条件转换为接口查询条件。
 * @param filters 已提交的搜索表单
 * @param headers 已提交的表头筛选
 * @param status 当前业务页签
 * @param pageIndex 页码
 * @param pageSize 每页条数
 * @returns 运单接口查询条件
 */
export function toWaybillQuery(
  filters: WaybillFilters,
  headers: Record<string, HeaderValue>,
  status: StatusValue | undefined,
  pageIndex: number,
  pageSize: number
): WaybillQuery {
  const query: WaybillQuery = {
    pageIndex,
    pageSize,
    keywords: filters.keywords?.trim() || undefined,
    waybillNumbers: filters.waybillNumbers?.trim() || undefined,
    orderNo: filters.orderNo?.trim() || undefined,
    containerNumber: filters.containerNumber?.trim() || undefined,
    leadSealNumber: filters.leadSealNumber?.trim() || undefined,
    managerIdList: compactIds(filters.managerIdList),
    scheduleIdList: compactIds(filters.scheduleIdList),
    customerIdList: compactIds(filters.customerIdList),
    shipperId: filters.shipperId ?? undefined,
    vehicleIdList: compactIds(filters.vehicleIdList),
    driverIdList: compactIds(filters.driverIdList),
    vehicleBusinessMode: compactNumbers(filters.vehicleBusinessMode),
    exceptionTypeList: compactNumbers(filters.exceptionTypeList),
    hideCancelFlag: filters.hideCancelFlag || undefined
  }
  const [start, end] = filters.createDateRange ?? []
  query.createTimeStart = start || undefined
  query.createTimeEnd = end || undefined
  const [businessStart, businessEnd] = filters.businessDateRange ?? []
  query.businessStartDate = businessStart || undefined
  query.businessEndDate = businessEnd || undefined

  switch (status) {
    case 'pending':
      query.waybillStatus = WAYBILL_STATUS.WAIT_RECEIVE
      break
    case 'transporting':
      query.waybillStatus = WAYBILL_STATUS.TRANSPORTING
      break
    case 'completed':
      query.waybillStatus = WAYBILL_STATUS.COMPLETED
      break
    case 'unapplied':
      // 未申请是费用状态，只传 payStatus，避免把运输状态也当成筛选条件
      query.payStatus = PAY_STATUS.NOT_APPLIED
      break
    case 'paid':
      // 已支付是费用状态，只传 payStatus
      query.payStatus = PAY_STATUS.PAID
      break
    case 'cancelled':
      query.waybillStatus = WAYBILL_STATUS.CANCELLED
      break
  }

  applyHeader(query, headers)
  return query
}

/**
 * 从当前查询条件构造导出参数，保持与列表相同的筛选口径但去掉分页。
 * @param query 当前列表查询条件
 * @returns 运单导出参数
 */
export function toWaybillExportParams(query: WaybillQuery): WaybillExportParams {
  return {
    keywords: query.keywords,
    waybillNumbers: query.waybillNumbers,
    shipperId: query.shipperId,
    vehicleIdList: query.vehicleIdList,
    driverIdList: query.driverIdList,
    managerIdList: query.managerIdList,
    scheduleIdList: query.scheduleIdList,
    customerIdList: query.customerIdList,
    vehicleBusinessMode: query.vehicleBusinessMode,
    exceptionTypeList: query.exceptionTypeList,
    hideCancelFlag: query.hideCancelFlag,
    waybillStatus: query.waybillStatus,
    payStatus: query.payStatus,
    createTimeStart: query.createTimeStart,
    createTimeEnd: query.createTimeEnd,
    businessStartDate: query.businessStartDate,
    businessEndDate: query.businessEndDate
  }
}

/** 过滤空值并保留原始 ID（雪花 ID 可能是字符串，转数字会丢精度） */
function compactIds(values: Array<string | number> | undefined) {
  const list = (values ?? []).filter((value) => value !== '' && value != null)
  return list.length ? list : undefined
}

/** 过滤空值并转为数字编码列表 */
function compactNumbers(values: number[] | undefined) {
  const list = (values ?? []).map(Number).filter((value) => Number.isFinite(value))
  return list.length ? list : undefined
}

/**
 * 将表头筛选覆盖到接口条件。
 * @param query 接口查询条件
 * @param headers 表头筛选
 */
function applyHeader(query: WaybillQuery, headers: Record<string, HeaderValue>) {
  // 运单状态：表头支持多选，兼容旧的单选值
  const statusHeader = headers.waybillStatus
  if (Array.isArray(statusHeader)) {
    const statusList = statusHeader
      .map(Number)
      .filter((value): value is WaybillStatus => isWaybillStatus(value))
    if (statusList.length) query.waybillStatusList = statusList
  } else {
    const waybillStatus = numericHeader(statusHeader)
    if (isWaybillStatus(waybillStatus)) query.waybillStatus = waybillStatus
  }

  const payStatus = numericHeader(headers.payStatus)
  if (isPayStatus(payStatus)) query.payStatus = payStatus

  // 文本条件
  const text: Array<[string, (value: string) => void]> = [
    ['waybillNumber', (value) => (query.waybillNumbers = value)],
    ['orderNo', (value) => (query.orderNo = value)],
    ['containerNumber', (value) => (query.containerNumber = value)],
    ['leadSealNumber', (value) => (query.leadSealNumber = value)],
    ['containerLocation', (value) => (query.containerLocation = value)],
    ['placingLocation', (value) => (query.placingLocation = value)],
    ['unloadingLocation', (value) => (query.unloadingLocation = value)],
    ['returnContainerLocation', (value) => (query.returnContainerLocation = value)]
  ]
  text.forEach(([prop, apply]) => {
    const value = textHeader(headers[prop])
    if (value) apply(value)
  })

  // 单值 ID / 枚举
  const shipperId = singleIdHeader(headers.shipperName)
  if (shipperId != null) query.shipperId = Number(shipperId)
  const fleetId = singleIdHeader(headers.fleetName)
  if (fleetId != null) query.fleetId = Number(fleetId)
  const cabinetId = singleIdHeader(headers.cabinetName)
  if (cabinetId != null) query.cabinetId = Number(cabinetId)
  const createUserRoleId = singleIdHeader(headers.createUserName)
  if (createUserRoleId != null) query.createUserRoleId = Number(createUserRoleId)
  const settleMode = numericHeader(headers.settleMode)
  if (settleMode != null) query.settleMode = settleMode
  const transportMode = numericHeader(headers.transportMode)
  if (transportMode != null) query.transportMode = transportMode

  // 多选 ID
  const idListMap: Array<[string, (value: Array<string | number>) => void]> = [
    ['driverName', (value) => (query.driverIdList = value)],
    ['vehicleNumber', (value) => (query.vehicleIdList = value)],
    ['scheduleName', (value) => (query.scheduleIdList = value)],
    ['orderManagerName', (value) => (query.managerIdList = value)],
    ['orderCreateUserName', (value) => (query.customerIdList = value)]
  ]
  idListMap.forEach(([prop, apply]) => {
    const value = idListHeader(headers[prop])
    if (value) apply(value)
  })

  // 日期条件
  const createRange = dateRangeHeader(headers.createTime)
  if (createRange) {
    query.createTimeStart = createRange[0]
    query.createTimeEnd = createRange[1]
  }
  const businessMonth = textHeader(headers.businessDate)
  if (businessMonth) {
    const { start, end } = monthBounds(businessMonth)
    query.businessStartDate = start
    query.businessEndDate = end
  }
}

/** 读取数字型表头值 */
function numericHeader(value: HeaderValue | undefined): number | undefined {
  if (value == null || value === '') return undefined
  if (typeof value === 'object') return undefined
  const parsed = Number(value)
  return Number.isFinite(parsed) ? parsed : undefined
}

/** 读取文本型表头值 */
function textHeader(value: HeaderValue | undefined): string | undefined {
  if (value == null || typeof value === 'object') return undefined
  const text = String(value).trim()
  return text || undefined
}

/** 读取单个 ID（字符串 ID 原样保留，避免雪花 ID 丢精度） */
function singleIdHeader(value: HeaderValue | undefined): string | number | undefined {
  if (value == null || value === '' || typeof value === 'object') return undefined
  return typeof value === 'number' ? value : String(value).trim() || undefined
}

/** 读取多选 ID 列表 */
function idListHeader(value: HeaderValue | undefined): Array<string | number> | undefined {
  if (!Array.isArray(value)) return undefined
  const list = value.filter((item) => item !== '' && item != null)
  return list.length ? list : undefined
}

/** 读取日期区间 */
function dateRangeHeader(value: HeaderValue | undefined): [string, string] | undefined {
  if (!Array.isArray(value) || value.length !== 2) return undefined
  const [start, end] = value
  if (!start || !end) return undefined
  return [String(start), String(end)]
}

/** 把 YYYY-MM 换算成当月起止日期 */
function monthBounds(month: string): { start: string; end: string } {
  const [year, monthIndex] = month.split('-').map(Number)
  if (!year || !monthIndex) return { start: month, end: month }
  const lastDay = new Date(year, monthIndex, 0).getDate()
  const padded = String(monthIndex).padStart(2, '0')
  return {
    start: `${year}-${padded}-01`,
    end: `${year}-${padded}-${String(lastDay).padStart(2, '0')}`
  }
}

/** 判断是否为已知运单状态 */
export function isWaybillStatus(value: unknown): value is WaybillStatus {
  return Object.values(WAYBILL_STATUS).includes(Number(value) as WaybillStatus)
}

/** 判断是否为已知付款状态 */
export function isPayStatus(value: unknown): value is PayStatus {
  return Object.values(PAY_STATUS).includes(Number(value) as PayStatus)
}

/** 判断是否为已知审批状态 */
export function isAuditStatus(value: unknown): value is FlowAuditStatus {
  return Object.values(FLOW_AUDIT_STATUS).includes(Number(value) as FlowAuditStatus)
}

/** 结算方式文案 */
export function settleModeLabel(value?: number) {
  const labels: Record<number, string> = { 10: '到付', 20: '月结' }
  return value == null ? '--' : (labels[Number(value)] ?? String(value))
}

/** 运输方式文案 */
export function transportModeLabel(value?: number) {
  const labels: Record<number, string> = { 10: '长途', 20: '短驳内部', 30: '短驳外部' }
  return value == null ? '--' : (labels[Number(value)] ?? String(value))
}

/** 获取运单状态展示信息 */
export function waybillStatusMeta(value?: number) {
  return (
    WAYBILL_STATUS_FILTERS.find((item) => Number(item.value) === Number(value)) ?? {
      value,
      label: value == null ? '--' : String(value),
      color: '#909399'
    }
  )
}

/** 获取付款状态展示信息 */
export function payStatusMeta(value?: number) {
  return (
    PAY_STATUS_FILTERS.find((item) => Number(item.value) === Number(value)) ?? {
      value,
      label: value == null ? '--' : String(value),
      color: '#909399'
    }
  )
}

/** 获取审批状态展示信息 */
export function auditStatusMeta(value?: number) {
  const labels: Record<number, { label: string; color: string }> = {
    [FLOW_AUDIT_STATUS.WAITING]: { label: '待审核', color: '#b88230' },
    [FLOW_AUDIT_STATUS.PROCESSING]: { label: '审核中', color: '#337ecc' },
    [FLOW_AUDIT_STATUS.PASSED]: { label: '审核通过', color: '#337e66' },
    [FLOW_AUDIT_STATUS.REJECTED]: { label: '审核驳回', color: '#c45656' },
    [FLOW_AUDIT_STATUS.COPIED]: { label: '已抄送', color: '#337ecc' },
    [FLOW_AUDIT_STATUS.CANCELLED]: { label: '审核撤销', color: '#909399' }
  }
  return (
    labels[Number(value)] ?? {
      label: value == null ? '--' : String(value),
      color: '#909399'
    }
  )
}
