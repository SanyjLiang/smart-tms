import { useHttp } from '@/plugins/http'
import { MOCK_BUSINESS_ENABLED } from '@/mocks'
import type { PageDTO } from '../type'
import type {
  CapitalFlowQuery,
  CapitalFlowSummary,
  CustomerDailyQuery,
  CustomerDailyRow,
  CustomerGrossProfitRow,
  CustomerGrossProfitSummary,
  CustomerNewQuery,
  CustomerNewStatistics,
  CustomerOrderQuery,
  CustomerOrderRow,
  CustomerOrderStatistics,
  CustomerProfitQuery,
  CustomerServiceCostQuery,
  CustomerServiceCostRow,
  CustomerServiceDailyQuery,
  CustomerServiceDailyRow,
  CustomerWaybillCountQuery,
  CustomerWaybillCountRow,
  FlowVoucher,
  MonthlyCount,
  OilCardRateQuery,
  OilCardRateRow,
  PayFlowRow,
  ReceiveFlowRow,
  SaleAmountQuery,
  SaleAmountRow,
  SaleDayQuery,
  SaleDayRow,
  SalesReceiveFilter,
  SalesReceiveQuery,
  SalesReceiveRow,
  SalesTargetQuery,
  SalesTargetRow,
  ScheduleDailyQuery,
  ScheduleDailyRow,
  VehicleWaybillQuery,
  VehicleWaybillRow,
  WaitReceiveOrderQuery,
  WaitReceiveOrderRow,
  WaybillProfitQuery,
  WaybillProfitRow
} from './type'
import {
  mockCapitalFlowSummary,
  mockCustomerDaily,
  mockCustomerNew,
  mockCustomerOrders,
  mockCustomerProfit,
  mockCustomerProfitSummary,
  mockCustomerServiceCost,
  mockCustomerServiceDaily,
  mockCustomerWaybillCount,
  mockOilCardRate,
  mockPayFlow,
  mockReceiveFlow,
  mockSaleAmount,
  mockSaleDaily,
  mockSalesReceive,
  mockSalesTarget,
  mockScheduleDaily,
  mockVehicleWaybill,
  mockWaitReceiveOrders,
  mockWaybillProfit,
  mockWorkbook
} from './mock'

/**
 * 统计报表接口（j10 统计服务）
 *
 * 后端控制器统一挂载在 `/statistics` 下，网关/代理可直接按同前缀转发。
 * 若部署环境的报表服务前缀不同，可在环境变量 `VITE_REPORT_API_BASE` 中覆盖。
 *
 * 开发环境默认开启本地 Mock，页面使用 `mock.ts` 的演示数据；
 * 联调时在 `.env.development.local` 设置 `VITE_USE_MOCK=false`。
 */

/** 报表服务基础路径 */
const baseUrl = String(import.meta.env.VITE_REPORT_API_BASE ?? '/statistics')

/** 列表结果 */
export interface ReportList<T> {
  rows: T[]
  total: number
  /** 客户下单：筛选范围内全部客户的按月合计 */
  totalMonthList?: MonthlyCount[]
}

/** 当前筛选条件（导出时使用） */
export type ReportQuery = Record<string, unknown>

/** 清理空参数，保留 0 / false */
function compact(params: Record<string, unknown>) {
  const result: Record<string, unknown> = {}
  for (const [key, value] of Object.entries(params)) {
    if (value === undefined || value === null || value === '') continue
    if (Array.isArray(value) && value.length === 0) continue
    result[key] = value
  }
  return result
}

const getConfig = {
  showLoading: true,
  paramsSerializer: { indexes: null }
} as const

/** GET 对象 */
async function getObject<T>(path: string, params?: Record<string, unknown>): Promise<T> {
  const http = useHttp()
  const res = await http.get<T>(baseUrl + path, compact(params ?? {}), { ...getConfig })
  if (res.data !== undefined && res.data !== null) return res.data
  throw new Error(res.message || '报表加载失败')
}

/** GET 分页 */
async function getList<T>(path: string, params?: Record<string, unknown>): Promise<ReportList<T>> {
  const data = await getObject<PageDTO<T>>(path, params)
  return {
    rows: data.rows ?? [],
    total: Number(data.total ?? data.rows?.length ?? 0)
  }
}

/** 读取 Blob 中的后端错误提示 */
async function readBlobMessage(blob: Blob) {
  try {
    const data = JSON.parse(await blob.text())
    return data?.message || data?.msg || '导出失败'
  } catch {
    return '导出失败'
  }
}

/** 从 Content-Disposition 响应头解析文件名 */
function filenameFromDisposition(value?: string) {
  if (!value) return undefined
  const encoded = /filename\*=UTF-8''([^;]+)/i.exec(value)
  if (encoded?.[1]) {
    const filename = encoded[1].trim().replace(/^"|"$/g, '')
    try {
      return decodeURIComponent(filename)
    } catch {
      return filename
    }
  }
  const plain = /filename="?([^";]+)"?/i.exec(value)
  return plain?.[1]?.trim() || undefined
}

/** 下载导出文件 */
async function download(
  path: string,
  params: Record<string, unknown>,
  fallbackName: string
): Promise<{ blob: Blob; filename?: string }> {
  const http = useHttp()
  // 导出也会校验分页参数，缺省时补齐最小合法值。
  const query = { pageIndex: 1, pageSize: 1, ...compact(params) }
  const response = await http.getFile(baseUrl + path, query, {
    responseType: 'blob',
    showLoading: true,
    paramsSerializer: { indexes: null }
  })
  const blob = response?.data instanceof Blob ? response.data : undefined
  if (!blob) throw new Error('导出接口未返回有效文件')
  if (blob.type.includes('application/json')) throw new Error(await readBlobMessage(blob))
  return {
    blob,
    filename: filenameFromDisposition(response?.headers?.['content-disposition']) ?? fallbackName
  }
}

/** 月份列表转为 12 个扁平字段（month1..month12） */
function flattenMonths(list: MonthlyCount[] | undefined) {
  const fields: Record<string, number> = {}
  for (let index = 1; index <= 12; index += 1) fields[`month${index}`] = 0
  for (const item of list ?? []) {
    const month = Number(String(item.month ?? '').slice(5, 7))
    if (month >= 1 && month <= 12) fields[`month${month}`] = Number(item.count ?? 0)
  }
  return fields
}

/* ============================ 客户新增 ============================ */

export async function getCustomerNew(query: CustomerNewQuery): Promise<CustomerNewStatistics> {
  if (MOCK_BUSINESS_ENABLED) return mockCustomerNew(query)
  return getObject<CustomerNewStatistics>('/customer/new/query', {
    year: query.year,
    managerIdList: query.managerIdList
  })
}

/* ============================ 客户下单 ============================ */

export async function listCustomerOrders(query: CustomerOrderQuery): Promise<ReportList<CustomerOrderRow>> {
  if (MOCK_BUSINESS_ENABLED) {
    const data = mockCustomerOrders(query)
    return { rows: data.page.rows ?? [], total: Number(data.page.total ?? 0), totalMonthList: data.totalMonthList }
  }
  const data = await getObject<CustomerOrderStatistics>('/customer/orders/query', {
    year: query.year,
    statisticType: query.statisticType,
    keywords: query.keywords,
    pageIndex: query.pageIndex,
    pageSize: query.pageSize
  })
  return {
    rows: data.page?.rows ?? [],
    total: Number(data.page?.total ?? 0),
    totalMonthList: data.totalMonthList ?? []
  }
}

export async function exportCustomerOrders(query: Omit<CustomerOrderQuery, 'pageIndex' | 'pageSize'>) {
  if (MOCK_BUSINESS_ENABLED) {
    const data = mockCustomerOrders({ ...query, pageIndex: 1, pageSize: 100000 })
    const rows = (data.page.rows ?? []).map((row) => ({
      shortName: row.shortName,
      ...flattenMonths(row.monthList)
    }))
    return mockWorkbook(
      '客户下单统计.xlsx',
      [
        { label: '客户', prop: 'shortName' },
        ...Array.from({ length: 12 }, (_, index) => ({
          label: `${index + 1}月`,
          prop: `month${index + 1}`
        }))
      ],
      rows
    )
  }
  return download(
    '/customer/orders/export',
    {
      year: query.year,
      statisticType: query.statisticType,
      keywords: query.keywords
    },
    '客户下单统计.xlsx'
  )
}

/* ============================ 客户毛利 ============================ */

export async function listCustomerProfit(query: CustomerProfitQuery): Promise<ReportList<CustomerGrossProfitRow>> {
  if (MOCK_BUSINESS_ENABLED) return mockCustomerProfit(query)
  return getList<CustomerGrossProfitRow>('/customer-gross-profits', {
    shipperName: query.shipperName,
    transportMode: query.transportMode,
    managers: query.managers,
    startDate: query.startDate,
    endDate: query.endDate,
    pageIndex: query.pageIndex,
    pageSize: query.pageSize
  })
}

export async function getCustomerProfitSummary(
  filter: Omit<CustomerProfitQuery, 'pageIndex' | 'pageSize'>
): Promise<CustomerGrossProfitSummary> {
  if (MOCK_BUSINESS_ENABLED) return mockCustomerProfitSummary(filter)
  return getObject<CustomerGrossProfitSummary>('/customer-gross-profits/summary', {
    shipperName: filter.shipperName,
    transportMode: filter.transportMode,
    managers: filter.managers,
    startDate: filter.startDate,
    endDate: filter.endDate
  })
}

export async function exportCustomerProfit(
  filter: Omit<CustomerProfitQuery, 'pageIndex' | 'pageSize'>
) {
  if (MOCK_BUSINESS_ENABLED) {
    const rows = mockCustomerProfit({ ...filter, pageIndex: 1, pageSize: 100000 }).rows
    return mockWorkbook(
      '客户毛利表.xlsx',
      [
        { label: '客户名称', prop: 'customerName' },
        { label: '应收总计', prop: 'totalReceivables' },
        { label: '应付总计', prop: 'totalPayables' },
        { label: '未开票金额', prop: 'uninvoicedAmount' },
        { label: '总运单量', prop: 'totalWaybills' },
        { label: '司机工资', prop: 'wages' },
        { label: '在途费用', prop: 'inTransitExpenses' },
        { label: '税金', prop: 'taxes' },
        { label: '毛利润', prop: 'grossProfit' },
        { label: '毛利率(%)', prop: 'grossProfitMargin' },
        { label: '所属销售', prop: 'salesperson' }
      ],
      rows as unknown as Array<Record<string, unknown>>
    )
  }
  return download(
    '/customer-gross-profits/export',
    {
      shipperName: filter.shipperName,
      transportMode: filter.transportMode,
      managers: filter.managers,
      startDate: filter.startDate,
      endDate: filter.endDate
    },
    '客户毛利表.xlsx'
  )
}

/* ============================ 客户应收 ============================ */

export async function listWaitReceiveOrders(
  query: WaitReceiveOrderQuery
): Promise<ReportList<WaitReceiveOrderRow>> {
  if (MOCK_BUSINESS_ENABLED) return mockWaitReceiveOrders(query)
  return getList<WaitReceiveOrderRow>('/wait-receive-order', {
    keyWords: query.keyWords,
    startDate: query.startDate,
    endDate: query.endDate,
    saleIdList: query.saleIdList,
    existWaitVerificationFlag: query.existWaitVerificationFlag,
    pageIndex: query.pageIndex,
    pageSize: query.pageSize
  })
}

export async function exportWaitReceiveOrders(
  filter: Omit<WaitReceiveOrderQuery, 'pageIndex' | 'pageSize'>
) {
  if (MOCK_BUSINESS_ENABLED) {
    const rows = mockWaitReceiveOrders({ ...filter, pageIndex: 1, pageSize: 100000 }).rows
    return mockWorkbook(
      '客户应收.xlsx',
      [
        { label: '收款单号', prop: 'receiveOrderNumber' },
        { label: '货主名称', prop: 'consignor' },
        { label: '开票/应收金额', prop: 'totalAmount' },
        { label: '回款金额', prop: 'verificationAmount' },
        { label: '应收款余额', prop: 'waitReceiveAmount' },
        { label: '账期', prop: 'accountPeriodDate' },
        { label: '逾期天数', prop: 'overdueDays' },
        { label: '销售', prop: 'managerName' }
      ],
      rows as unknown as Array<Record<string, unknown>>
    )
  }
  return download(
    '/wait-receive-order/export',
    {
      keyWords: filter.keyWords,
      startDate: filter.startDate,
      endDate: filter.endDate,
      saleIdList: filter.saleIdList,
      existWaitVerificationFlag: filter.existWaitVerificationFlag
    },
    '客户应收.xlsx'
  )
}

/* ============================ 客户日报 ============================ */

export async function listCustomerDaily(query: CustomerDailyQuery): Promise<ReportList<CustomerDailyRow>> {
  if (MOCK_BUSINESS_ENABLED) return mockCustomerDaily(query)
  return getList<CustomerDailyRow>('/customerDaily/statistic/query', {
    startDate: query.startDate,
    endDate: query.endDate,
    shipperId: query.shipperId,
    managerIdList: query.managerIdList,
    pageIndex: query.pageIndex,
    pageSize: query.pageSize
  })
}

export async function exportCustomerDaily(query: Omit<CustomerDailyQuery, 'pageIndex' | 'pageSize'>) {
  if (MOCK_BUSINESS_ENABLED) {
    const rows = mockCustomerDaily({ ...query, pageIndex: 1, pageSize: 100000 }).rows
    return mockWorkbook(
      '客户日报.xlsx',
      [
        { label: '货主名称', prop: 'consignor' },
        { label: '运单数量', prop: 'waybillCount' },
        { label: '异常运单数量', prop: 'cancelOrderCount' },
        { label: '应收金额', prop: 'receiveAmount' },
        { label: '运费金额', prop: 'freightAmount' },
        { label: '异常金额', prop: 'exceptionAmount' },
        { label: '司机工资', prop: 'salaryAmount' },
        { label: '在途费用', prop: 'carCostAmount' },
        { label: '税率', prop: 'taxRate' },
        { label: '利润', prop: 'profitAmount' },
        { label: '去年同期运单数量', prop: 'lastYearWaybillCount' },
        { label: '去年同期下单金额', prop: 'lastYearWReceiveAmount' },
        { label: '比例', prop: 'rate' },
        { label: '应收账款金额', prop: 'receiveCostAmount' },
        { label: '已开票金额', prop: 'invoiceAmount' },
        { label: '未开票金额', prop: 'waitInvoiceAmount' },
        { label: '未回收金额', prop: 'unRecoveredAmount' },
        { label: '业务负责人', prop: 'managerName' }
      ],
      rows as unknown as Array<Record<string, unknown>>
    )
  }
  return download(
    '/customerDaily/statistic/export',
    {
      startDate: query.startDate,
      endDate: query.endDate,
      shipperId: query.shipperId,
      managerIdList: query.managerIdList
    },
    '客户日报.xlsx'
  )
}

/* ============================ 客服成本 ============================ */

export async function listCustomerServiceCost(
  query: CustomerServiceCostQuery
): Promise<ReportList<CustomerServiceCostRow>> {
  if (MOCK_BUSINESS_ENABLED) return mockCustomerServiceCost(query)
  return getList<CustomerServiceCostRow>('/customer-service/cost/query', {
    date: query.date,
    employeeId: query.employeeId,
    pageIndex: query.pageIndex,
    pageSize: query.pageSize
  })
}

export async function exportCustomerServiceCost(
  query: Omit<CustomerServiceCostQuery, 'pageIndex' | 'pageSize'>
) {
  if (MOCK_BUSINESS_ENABLED) {
    const rows = mockCustomerServiceCost({ ...query, pageIndex: 1, pageSize: 100000 }).rows
    return mockWorkbook(
      '客服成本明细表.xlsx',
      [
        { label: '员工姓名', prop: 'employeeName' },
        { label: '收款金额', prop: 'receiveAmount' },
        { label: '应付金额', prop: 'payableAmount' },
        { label: '工资', prop: 'salaryAmount' },
        { label: '车费', prop: 'carCostAmount' },
        { label: '税费', prop: 'taxAmount' },
        { label: '费用支出', prop: 'expenseAmount' },
        { label: '利润', prop: 'profitAmount' },
        { label: '利润率', prop: 'profitRate' }
      ],
      rows as unknown as Array<Record<string, unknown>>
    )
  }
  return download(
    '/customer-service/cost/export',
    { date: query.date, employeeId: query.employeeId },
    '客服成本明细表.xlsx'
  )
}

/* ============================ 客服日报 ============================ */

export async function listCustomerServiceDaily(
  query: CustomerServiceDailyQuery
): Promise<ReportList<CustomerServiceDailyRow>> {
  if (MOCK_BUSINESS_ENABLED) return mockCustomerServiceDaily(query)
  return getList<CustomerServiceDailyRow>('/customerService/day/statistic/query', {
    startDate: query.startDate,
    endDate: query.endDate,
    customerServiceIdList: query.customerServiceIdList,
    departmentId: query.departmentId,
    pageIndex: query.pageIndex,
    pageSize: query.pageSize
  })
}

export async function exportCustomerServiceDaily(
  query: Omit<CustomerServiceDailyQuery, 'pageIndex' | 'pageSize'>
) {
  if (MOCK_BUSINESS_ENABLED) {
    const rows = mockCustomerServiceDaily({ ...query, pageIndex: 1, pageSize: 100000 }).rows
    return mockWorkbook(
      '客服日报.xlsx',
      [
        { label: '员工', prop: 'employeeName' },
        { label: '所属部门', prop: 'departmentName' },
        { label: '业务所属公司', prop: 'enterpriseName' },
        { label: '订单量', prop: 'orderCount' },
        { label: '运单量', prop: 'waybillCount' },
        { label: '运单金额-应收', prop: 'totalReceiveAmount' },
        { label: '运单金额-应付', prop: 'totalPayableAmount' },
        { label: '异常订单量', prop: 'cancelOrderCount' },
        { label: '提交应付单量', prop: 'payOrderCount' },
        { label: '应付金额', prop: 'payableAmount' },
        { label: '去年同期运单量', prop: 'lastYearWaybillCount' },
        { label: '同期运单金额', prop: 'lastYearWaybillAmount' },
        { label: '比例', prop: 'rate' }
      ],
      rows as unknown as Array<Record<string, unknown>>
    )
  }
  return download(
    '/customerService/day/statistic/export',
    {
      startDate: query.startDate,
      endDate: query.endDate,
      customerServiceIdList: query.customerServiceIdList,
      departmentId: query.departmentId
    },
    '客服日报.xlsx'
  )
}

/* ============================ 客服日推进 ============================ */

export async function listCustomerWaybillCount(
  query: CustomerWaybillCountQuery
): Promise<ReportList<CustomerWaybillCountRow>> {
  if (MOCK_BUSINESS_ENABLED) return mockCustomerWaybillCount(query)
  return getList<CustomerWaybillCountRow>('/customer-waybill-count', {
    time: query.time,
    employeeIdList: query.employeeIdList,
    tripTypeList: query.tripTypeList,
    pageIndex: query.pageIndex,
    pageSize: query.pageSize
  })
}

export async function exportCustomerWaybillCount(
  query: Omit<CustomerWaybillCountQuery, 'pageIndex' | 'pageSize'>
) {
  if (MOCK_BUSINESS_ENABLED) {
    const rows = mockCustomerWaybillCount({ ...query, pageIndex: 1, pageSize: 100000 }).rows
    const filled = rows.map((row) => {
      const record: Record<string, unknown> = {
        employeeName: row.employeeName,
        tripType: row.tripType,
        waybillTotal: row.waybillTotal
      }
      for (let index = 1; index <= 31; index += 1) {
        record[`day${index}`] = row.waybillCount[index - 1] ?? 0
      }
      return record
    })
    return mockWorkbook(
      '客服日推进.xlsx',
      [
        { label: '客服姓名', prop: 'employeeName' },
        { label: '运输类型', prop: 'tripType' },
        ...Array.from({ length: 31 }, (_, index) => ({
          label: `第${index + 1}天`,
          prop: `day${index + 1}`
        })),
        { label: '合计', prop: 'waybillTotal' }
      ],
      filled
    )
  }
  return download(
    '/customer-waybill-count/export',
    { time: query.time, employeeIdList: query.employeeIdList, tripTypeList: query.tripTypeList },
    '客服日推进.xlsx'
  )
}

/* ============================ 销售成本 / 销售日报 ============================ */

export async function listSaleAmount(query: SaleAmountQuery): Promise<ReportList<SaleAmountRow>> {
  if (MOCK_BUSINESS_ENABLED) return mockSaleAmount(query)
  return getList<SaleAmountRow>('/sale-revenue-cost-details', {
    queryDate: query.queryDate,
    employeeId: query.employeeId,
    departmentId: query.departmentId,
    enterpriseId: query.enterpriseId,
    pageIndex: query.pageIndex,
    pageSize: query.pageSize
  })
}

export async function exportSaleAmount(query: Omit<SaleAmountQuery, 'pageIndex' | 'pageSize'>) {
  if (MOCK_BUSINESS_ENABLED) {
    const rows = mockSaleAmount({ ...query, pageIndex: 1, pageSize: 100000 }).rows
    return mockWorkbook(
      '销售成本统计.xlsx',
      [
        { label: '员工姓名', prop: 'employeeName' },
        { label: '业务应收', prop: 'receiveAmount' },
        { label: '业务应付', prop: 'payableAmount' },
        { label: '费用支出', prop: 'expenseAmount' },
        { label: '税金', prop: 'taxAmount' },
        { label: '毛利润', prop: 'profitAmount' },
        { label: '毛利率', prop: 'profitRate' },
        { label: '司机工资', prop: 'salaryAmount' },
        { label: '在途费用', prop: 'carCostAmount' }
      ],
      rows as unknown as Array<Record<string, unknown>>
    )
  }
  return download(
    '/sale-revenue-cost-details/export',
    {
      queryDate: query.queryDate,
      employeeId: query.employeeId,
      departmentId: query.departmentId,
      enterpriseId: query.enterpriseId
    },
    '销售成本统计.xlsx'
  )
}

export async function listSaleDaily(query: SaleDayQuery): Promise<ReportList<SaleDayRow>> {
  if (MOCK_BUSINESS_ENABLED) return mockSaleDaily(query)
  return getList<SaleDayRow>('/sale-daily-reports', {
    startDate: query.startDate,
    endDate: query.endDate,
    salesIdList: query.salesIdList,
    departmentId: query.departmentId,
    enterpriseId: query.enterpriseId,
    pageIndex: query.pageIndex,
    pageSize: query.pageSize
  })
}

export async function exportSaleDaily(query: Omit<SaleDayQuery, 'pageIndex' | 'pageSize'>) {
  if (MOCK_BUSINESS_ENABLED) {
    const rows = mockSaleDaily({ ...query, pageIndex: 1, pageSize: 100000 }).rows.map(
      (row, index) => ({ ...row, serialNo: index + 1 })
    )
    return mockWorkbook(
      '销售日报表.xlsx',
      [
        { label: '序号', prop: 'serialNo' },
        { label: '员工姓名', prop: 'employeeName' },
        { label: '所属部门', prop: 'departmentName' },
        { label: '月指标', prop: 'targetAmount' },
        { label: '已完成指标', prop: 'completedAmount' },
        { label: '未完成指标', prop: 'inCompleteAmount' },
        { label: '完成比例', prop: 'completeRate' },
        { label: '去年同期月指标', prop: 'lastYearTargetAmount' },
        { label: '比例', prop: 'rate' },
        { label: '运单量', prop: 'waybillCount' },
        { label: '运费金额', prop: 'freightAmount' },
        { label: '油卡金额', prop: 'oilCardAmount' },
        { label: '异常金额', prop: 'exceptionAmount' },
        { label: '司机工资', prop: 'salaryAmount' },
        { label: '在途费用', prop: 'carCostAmount' },
        { label: '税后毛利额', prop: 'profitAmount' },
        { label: '毛利率', prop: 'profitRate' }
      ],
      rows as unknown as Array<Record<string, unknown>>
    )
  }
  return download(
    '/sale-daily-reports/export',
    {
      startDate: query.startDate,
      endDate: query.endDate,
      salesIdList: query.salesIdList,
      departmentId: query.departmentId,
      enterpriseId: query.enterpriseId
    },
    '销售日报表.xlsx'
  )
}

/* ============================ 销售目标完成表 ============================ */

export async function listSalesTarget(query: SalesTargetQuery): Promise<ReportList<SalesTargetRow>> {
  if (MOCK_BUSINESS_ENABLED) return mockSalesTarget(query)
  return getList<SalesTargetRow>('/sale/query-sales-target', {
    year: query.year,
    employeeId: query.employeeId,
    pageIndex: query.pageIndex,
    pageSize: query.pageSize
  })
}

/* ============================ 销售应收 ============================ */

export async function listSalesReceive(query: SalesReceiveQuery): Promise<ReportList<SalesReceiveRow>> {
  if (MOCK_BUSINESS_ENABLED) return mockSalesReceive(query)
  return getList<SalesReceiveRow>('/sale/query-receive-amount', {
    pageIndex: query.pageIndex,
    pageSize: query.pageSize,
    'filter.businessStartDate': query.businessStartDate,
    'filter.businessEndDate': query.businessEndDate,
    'filter.employeeIdList': query.employeeIdList
  })
}

export async function exportSalesReceive(filter: SalesReceiveFilter) {
  if (MOCK_BUSINESS_ENABLED) {
    const rows = mockSalesReceive({ ...filter, pageIndex: 1, pageSize: 100000 }).rows
    return mockWorkbook(
      '销售应收统计.xlsx',
      [
        { label: '员工姓名', prop: 'employeeName' },
        { label: '应收金额', prop: 'receiveAmount' },
        { label: '应收占比', prop: 'receiveAmountRate' }
      ],
      rows as unknown as Array<Record<string, unknown>>
    )
  }
  return download(
    '/sale/export-receive-amount',
    {
      businessStartDate: filter.businessStartDate,
      businessEndDate: filter.businessEndDate,
      employeeIdList: filter.employeeIdList
    },
    '销售应收统计.xlsx'
  )
}

/* ============================ 运营日报 ============================ */

export async function listScheduleDaily(
  query: ScheduleDailyQuery
): Promise<ReportList<ScheduleDailyRow>> {
  if (MOCK_BUSINESS_ENABLED) return mockScheduleDaily(query)
  return getList<ScheduleDailyRow>('/schedule/day/statistic/query', {
    startDate: query.startDate,
    endDate: query.endDate,
    departmentId: query.departmentId,
    scheduleIdList: query.scheduleIdList,
    pageIndex: query.pageIndex,
    pageSize: query.pageSize
  })
}

export async function exportScheduleDaily(query: Omit<ScheduleDailyQuery, 'pageIndex' | 'pageSize'>) {
  if (MOCK_BUSINESS_ENABLED) {
    const rows = mockScheduleDaily({ ...query, pageIndex: 1, pageSize: 100000 }).rows.map(
      (row, index) => ({ ...row, serialNo: index + 1 })
    )
    return mockWorkbook(
      '运营日报.xlsx',
      [
        { label: '序号', prop: 'serialNo' },
        { label: '员工姓名', prop: 'employeeName' },
        { label: '所属部门', prop: 'departmentName' },
        { label: '业务所属公司', prop: 'enterpriseName' },
        { label: '运单量', prop: 'waybillCount' },
        { label: '派车金额', prop: 'freightAmount' },
        { label: '油卡金额', prop: 'oilCardAmount' },
        { label: '油卡占比', prop: 'oilCardRate' },
        { label: '异常数量', prop: 'inCompleteOrderCount' },
        { label: '去年同期派车量', prop: 'lastYearWaybillCount' },
        { label: '去年同期运单金额', prop: 'lastYearFreightAmount' },
        { label: '比例', prop: 'rate' }
      ],
      rows as unknown as Array<Record<string, unknown>>
    )
  }
  return download(
    '/schedule/day/statistic/export',
    {
      startDate: query.startDate,
      endDate: query.endDate,
      departmentId: query.departmentId,
      scheduleIdList: query.scheduleIdList
    },
    '运营日报.xlsx'
  )
}

/* ============================ 运单利润 ============================ */

export async function listWaybillProfit(
  query: WaybillProfitQuery
): Promise<ReportList<WaybillProfitRow>> {
  if (MOCK_BUSINESS_ENABLED) return mockWaybillProfit(query)
  return getList<WaybillProfitRow>('/waybill/profit/query', {
    keywords: query.keywords,
    driverId: query.driverId,
    vehicleIdList: query.vehicleIdList,
    managerIdList: query.managerIdList,
    scheduleIdList: query.scheduleIdList,
    customerIdList: query.customerIdList,
    transportMode: query.transportMode,
    startTime: query.startTime,
    endTime: query.endTime,
    businessStartDate: query.businessStartDate,
    businessEndDate: query.businessEndDate,
    startLoadTime: query.startLoadTime,
    endLoadTime: query.endLoadTime,
    startUnloadTime: query.startUnloadTime,
    endUnloadTime: query.endUnloadTime,
    startProfitAmount: query.startProfitAmount,
    endProfitAmount: query.endProfitAmount,
    pageIndex: query.pageIndex,
    pageSize: query.pageSize
  })
}

export async function exportWaybillProfit(
  query: Omit<WaybillProfitQuery, 'pageIndex' | 'pageSize'>
) {
  if (MOCK_BUSINESS_ENABLED) {
    const rows = mockWaybillProfit({ ...query, pageIndex: 1, pageSize: 100000 }).rows
    return mockWorkbook(
      '运单利润.xlsx',
      [
        { label: '运单号', prop: 'waybillNumber' },
        { label: '订单号', prop: 'orderNo' },
        { label: '货主简称', prop: 'shortName' },
        { label: '结算单位', prop: 'enterpriseName' },
        { label: '业务时间', prop: 'businessDate' },
        { label: '装货时间', prop: 'loadTime' },
        { label: '卸货时间', prop: 'unloadTime' },
        { label: '车牌号', prop: 'vehicleNumber' },
        { label: '司机姓名', prop: 'driverName' },
        { label: '应收金额', prop: 'receiveAmount' },
        { label: '应付金额', prop: 'payableAmount' },
        { label: '司机工资', prop: 'salaryAmount' },
        { label: '在途费用', prop: 'carCostAmount' },
        { label: '税金', prop: 'taxAmount' },
        { label: '利润', prop: 'profitAmount' }
      ],
      rows as unknown as Array<Record<string, unknown>>
    )
  }
  return download(
    '/waybill/profit/export',
    {
      keywords: query.keywords,
      driverId: query.driverId,
      vehicleIdList: query.vehicleIdList,
      managerIdList: query.managerIdList,
      scheduleIdList: query.scheduleIdList,
      customerIdList: query.customerIdList,
      transportMode: query.transportMode,
      startTime: query.startTime,
      endTime: query.endTime,
      businessStartDate: query.businessStartDate,
      businessEndDate: query.businessEndDate,
      startLoadTime: query.startLoadTime,
      endLoadTime: query.endLoadTime,
      startUnloadTime: query.startUnloadTime,
      endUnloadTime: query.endUnloadTime,
      startProfitAmount: query.startProfitAmount,
      endProfitAmount: query.endProfitAmount
    },
    '运单利润.xlsx'
  )
}

/* ============================ 车辆运单 ============================ */

export async function listVehicleWaybill(
  query: VehicleWaybillQuery
): Promise<ReportList<VehicleWaybillRow>> {
  if (MOCK_BUSINESS_ENABLED) return mockVehicleWaybill(query)
  return getList<VehicleWaybillRow>('/count-vehicle-waybill', {
    businessStartDate: query.businessStartDate,
    businessEndDate: query.businessEndDate,
    vehicleIdList: query.vehicleIdList,
    waybillSettleMode: query.waybillSettleMode,
    pageIndex: query.pageIndex,
    pageSize: query.pageSize
  })
}

export async function exportVehicleWaybill(
  query: Omit<VehicleWaybillQuery, 'pageIndex' | 'pageSize'>
) {
  if (MOCK_BUSINESS_ENABLED) {
    const rows = mockVehicleWaybill({ ...query, pageIndex: 1, pageSize: 100000 }).rows.map(
      (row) => ({ ...row, driverNameList: (row.driverNameList ?? []).join(',') })
    )
    return mockWorkbook(
      '车辆运单统计.xlsx',
      [
        { label: '车牌号', prop: 'vehicleNumber' },
        { label: '运单数量', prop: 'waybillAmount' },
        { label: '司机姓名', prop: 'driverNameList' },
        { label: '排行', prop: 'rank' }
      ],
      rows as unknown as Array<Record<string, unknown>>
    )
  }
  return download(
    '/count-vehicle-waybill/export',
    {
      businessStartDate: query.businessStartDate,
      businessEndDate: query.businessEndDate,
      vehicleIdList: query.vehicleIdList,
      waybillSettleMode: query.waybillSettleMode
    },
    '车辆运单统计.xlsx'
  )
}

/* ============================ 资金流水 ============================ */

export async function listReceiveFlow(query: CapitalFlowQuery): Promise<ReportList<ReceiveFlowRow>> {
  if (MOCK_BUSINESS_ENABLED) return mockReceiveFlow(query)
  const result = await getList<ReceiveFlowRow>('/capital-flows/receivable', {
    businessStartDate: query.businessStartDate,
    businessEndDate: query.businessEndDate,
    createStartDate: query.createStartDate,
    createEndDate: query.createEndDate,
    pageIndex: query.pageIndex,
    pageSize: query.pageSize
  })
  return {
    rows: result.rows.map((row, index) => ({
      ...row,
      rowKey: `${row.receiveOrderNumber ?? 'receive'}-${row.verificationTime ?? ''}-${index}`
    })),
    total: result.total
  }
}

export async function listPayFlow(query: CapitalFlowQuery): Promise<ReportList<PayFlowRow>> {
  if (MOCK_BUSINESS_ENABLED) return mockPayFlow(query)
  const result = await getList<PayFlowRow>('/capital-flows/payable', {
    businessStartDate: query.businessStartDate,
    businessEndDate: query.businessEndDate,
    createStartDate: query.createStartDate,
    createEndDate: query.createEndDate,
    pageIndex: query.pageIndex,
    pageSize: query.pageSize
  })
  return {
    rows: result.rows.map((row, index) => ({
      ...row,
      rowKey: `${row.payOrderNumber ?? 'pay'}-${row.payTime ?? ''}-${index}`
    })),
    total: result.total
  }
}

export async function getCapitalFlowSummary(query: CapitalFlowQuery): Promise<CapitalFlowSummary> {
  if (MOCK_BUSINESS_ENABLED) return mockCapitalFlowSummary(query)
  return getObject<CapitalFlowSummary>('/capital-flows/summary', {
    businessStartDate: query.businessStartDate,
    businessEndDate: query.businessEndDate,
    createStartDate: query.createStartDate,
    createEndDate: query.createEndDate
  })
}

/* ============================ 外调车油卡比例 ============================ */

export async function listOilCardRate(query: OilCardRateQuery): Promise<ReportList<OilCardRateRow>> {
  if (MOCK_BUSINESS_ENABLED) return mockOilCardRate(query)
  return getList<OilCardRateRow>('/oil-card-rate', {
    queryDate: query.queryDate,
    employeeId: query.employeeId,
    pageIndex: query.pageIndex,
    pageSize: query.pageSize
  })
}

export async function exportOilCardRate(query: Omit<OilCardRateQuery, 'pageIndex' | 'pageSize'>) {
  if (MOCK_BUSINESS_ENABLED) {
    const rows = mockOilCardRate({ ...query, pageIndex: 1, pageSize: 100000 }).rows
    return mockWorkbook(
      '外调车油卡比例.xlsx',
      [
        { label: '员工姓名', prop: 'employeeName' },
        { label: '外调车运费成本', prop: 'payableAmount' },
        { label: '分配外调车油卡', prop: 'oilCardAmount' },
        { label: '油卡比例', prop: 'oilCardRate' }
      ],
      rows as unknown as Array<Record<string, unknown>>
    )
  }
  return download('/oil-card-rate/export', { queryDate: query.queryDate, employeeId: query.employeeId }, '外调车油卡比例.xlsx')
}

/** 文件凭证归一化（兼容后端 fileKey / fileUrl 两种返回） */
export function normalizeFlowVoucher(voucher?: FlowVoucher) {
  if (!voucher) return undefined
  return {
    fileKey: voucher.fileKey,
    fileName: voucher.fileName,
    fileUrl: voucher.fileUrl
  }
}
