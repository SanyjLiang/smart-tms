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
  CustomerOrderStatistics,
  CustomerServiceCostQuery,
  CustomerServiceCostRow,
  CustomerServiceDailyQuery,
  CustomerServiceDailyRow,
  CustomerWaybillCountQuery,
  CustomerWaybillCountRow,
  OilCardRateQuery,
  OilCardRateRow,
  PayFlowRow,
  ReceiveFlowRow,
  SaleAmountQuery,
  SaleAmountRow,
  SaleDayQuery,
  SaleDayRow,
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

/**
 * 统计报表演示数据
 *
 * 只在本地 Mock 模式（`MOCK_BUSINESS_ENABLED`）下使用，用于后端未启动时查看页面效果。
 * 关闭方式：`.env.development.local` 里设置 `VITE_USE_MOCK=false` / `VITE_USE_MOCK_API=false`。
 */

const pad = (value: number) => String(value).padStart(2, '0')
const now = new Date()
const CURRENT_YEAR = now.getFullYear()
const CURRENT_MONTH = now.getMonth() + 1
const TODAY = `${CURRENT_YEAR}-${pad(CURRENT_MONTH)}-${pad(now.getDate())}`
const MONTH_START = `${CURRENT_YEAR}-${pad(CURRENT_MONTH)}-01`

const CUSTOMERS = [
  { shipperId: 1001, name: '成都锦程物流有限公司', shortName: '锦程物流' },
  { shipperId: 1002, name: '重庆长江货运有限公司', shortName: '长江货运' },
  { shipperId: 1003, name: '西安丝路供应链有限公司', shortName: '丝路供应链' },
  { shipperId: 1004, name: '昆明滇运物流有限公司', shortName: '滇运物流' },
  { shipperId: 1005, name: '上海远洋集装箱运输有限公司', shortName: '远洋集运' },
  { shipperId: 1006, name: '广州南方仓储物流有限公司', shortName: '南方仓储' }
]

const EMPLOYEES = [
  { id: 1, name: '张波', departmentId: 11, department: '销售一部' },
  { id: 2, name: '李敏', departmentId: 11, department: '销售一部' },
  { id: 3, name: '王强', departmentId: 12, department: '销售二部' },
  { id: 4, name: '赵敏', departmentId: 12, department: '销售二部' },
  { id: 5, name: '陈晨', departmentId: 12, department: '销售二部' }
]

const SERVICE_EMPLOYEES = [
  { id: 21, name: '刘洋', departmentId: 21, department: '客服一部' },
  { id: 22, name: '周静', departmentId: 21, department: '客服一部' },
  { id: 23, name: '孙悦', departmentId: 22, department: '客服二部' },
  { id: 24, name: '吴磊', departmentId: 22, department: '客服二部' }
]

const VEHICLES = [
  { id: 1, number: '川GS1022', driver: '无忌' },
  { id: 2, number: '川GS1021', driver: '张翠山' },
  { id: 3, number: '豫A88888', driver: '成昆' },
  { id: 4, number: '豫A66666', driver: '谢逊' },
  { id: 5, number: '陕A12345', driver: '欧阳锋' }
]

const COMPANIES = ['零壹物流有限公司', '成都分公司', '重庆分公司']
const TRIP_TYPES = ['长途', '短驳（内部）', '短驳（外部）']
const TRIP_TYPE_VALUES = [10, 20, 30]

/** 简单可复现的伪随机数 */
function random(seed: number) {
  let state = seed % 2147483647
  if (state <= 0) state += 2147483646
  return () => {
    state = (state * 16807) % 2147483647
    return (state - 1) / 2147483646
  }
}

function pick<T>(list: T[], index: number): T {
  return list[Math.abs(index) % list.length] as T
}

function money(value: number) {
  return Number(value.toFixed(2))
}

function contains(value: string | undefined, keyword?: string) {
  return !keyword?.trim() || String(value ?? '').toLowerCase().includes(keyword.trim().toLowerCase())
}

function inDateRange(value: string | undefined, start?: string, end?: string) {
  const date = String(value ?? '').slice(0, 10)
  if (start && date < start.slice(0, 10)) return false
  if (end && date > end.slice(0, 10)) return false
  return true
}

function paginate<T>(rows: T[], pageIndex = 1, pageSize = 10) {
  const start = (Math.max(1, pageIndex) - 1) * Math.max(1, pageSize)
  return { rows: rows.slice(start, start + Math.max(1, pageSize)), total: rows.length }
}

function daysInMonth(value?: string) {
  const [yearText, monthText] = String(value ?? MONTH_START).split('-')
  const year = Number(yearText) || CURRENT_YEAR
  const month = Number(monthText) || CURRENT_MONTH
  return new Date(year, month, 0).getDate()
}

function defaultMonthRange(start?: string, end?: string) {
  return {
    start: start ? start.slice(0, 10) : MONTH_START,
    end: end ? end.slice(0, 10) : `${CURRENT_YEAR}-${pad(CURRENT_MONTH)}-${pad(daysInMonth())}`
  }
}

function dayList(count: number, seed: number) {
  const rand = random(seed)
  return Array.from({ length: count }, () => Math.round(rand() * 8))
}

/* ============================ 客户新增 / 客户下单 ============================ */

export function mockCustomerNew(query: CustomerNewQuery): CustomerNewStatistics {
  return {
    monthList: Array.from({ length: 12 }, (_, index) => ({
      month: `${query.year}-${pad(index + 1)}`,
      count: Math.round(random(query.year * 13 + index)() * 9)
    }))
  }
}

export function mockCustomerOrders(query: CustomerOrderQuery): CustomerOrderStatistics {
  const filtered = CUSTOMERS.filter((customer) => contains(customer.shortName, query.keywords))
  const monthKeys = Array.from({ length: 12 }, (_, index) => `${query.year}-${pad(index + 1)}`)
  const monthLists = filtered.map((customer, index) => {
    const rand = random(query.year * 101 + index * 17 + (query.statisticType === 'ORDER' ? 7 : 3))
    return {
      shipperId: String(customer.shipperId),
      shortName: customer.shortName,
      monthList: monthKeys.map((month) => ({ month, count: Math.round(rand() * 14) }))
    }
  })
  const page = paginate(monthLists, query.pageIndex, query.pageSize)
  const totalMonthList = monthKeys.map((month, monthIndex) => ({
    month,
    count: monthLists.reduce((sum, row) => sum + Number(row.monthList[monthIndex]?.count ?? 0), 0)
  }))
  return {
    page: {
      pageIndex: query.pageIndex ?? 1,
      pageSize: query.pageSize ?? 10,
      total: monthLists.length,
      pages: Math.ceil(monthLists.length / (query.pageSize ?? 10)),
      rows: page.rows
    },
    totalMonthList
  }
}

/* ============================ 客户毛利 ============================ */

function profitRows(filter: { shipperName?: string; managers?: string; transportMode?: number }) {
  return CUSTOMERS.filter((customer) => contains(customer.name, filter.shipperName)).map(
    (customer, index) => {
      const rand = random(customer.shipperId + (filter.transportMode ?? 0))
      const selfVehicleReceivables = money(rand() * 12000)
      const affiliatedVehicleReceivables = money(rand() * 8000)
      const outsourcedVehicleReceivables = money(rand() * 15000)
      const totalReceivables = money(
        selfVehicleReceivables + affiliatedVehicleReceivables + outsourcedVehicleReceivables
      )
      const invoicedAmount = money(totalReceivables * rand())
      const selfVehiclePayables = money(selfVehicleReceivables * (0.55 + rand() * 0.2))
      const affiliatedVehiclePayables = money(affiliatedVehicleReceivables * (0.5 + rand() * 0.2))
      const outsourcedVehiclePayables = money(outsourcedVehicleReceivables * (0.62 + rand() * 0.2))
      const totalPayables = money(
        selfVehiclePayables + affiliatedVehiclePayables + outsourcedVehiclePayables
      )
      const wages = money(rand() * 3200)
      const inTransitExpenses = money(rand() * 1800)
      const taxes = money((totalReceivables / 1.09) * 0.09)
      const grossProfit = money(totalReceivables - totalPayables - taxes)
      const row: CustomerGrossProfitRow = {
        customerName: customer.name,
        selfVehicleReceivables,
        affiliatedVehicleReceivables,
        outsourcedVehicleReceivables,
        totalReceivables,
        uninvoicedAmount: money(totalReceivables - invoicedAmount),
        invoicedAmount,
        selfVehicleWaybillCount: Math.round(rand() * 12),
        affiliatedVehicleWaybillCount: Math.round(rand() * 7),
        outsourcedVehicleWaybillCount: Math.round(rand() * 9),
        totalWaybills: 0,
        selfVehiclePayables,
        affiliatedVehiclePayables,
        outsourcedVehiclePayables,
        totalPayables,
        wages,
        inTransitExpenses,
        taxes,
        grossProfit,
        grossProfitMargin: totalReceivables ? money((grossProfit / totalReceivables) * 100) : 0,
        salesperson: pick(EMPLOYEES, index).name
      }
      row.totalWaybills = money(
        Number(row.selfVehicleWaybillCount ?? 0) +
          Number(row.affiliatedVehicleWaybillCount ?? 0) +
          Number(row.outsourcedVehicleWaybillCount ?? 0)
      )
      return row
    }
  ).filter((row) => !filter.managers?.trim() || contains(row.salesperson, filter.managers))
}

export function mockCustomerProfit(query: {
  shipperName?: string
  managers?: string
  transportMode?: number
  pageIndex?: number
  pageSize?: number
}) {
  const rows = profitRows(query)
  return paginate(rows, query.pageIndex, query.pageSize)
}

export function mockCustomerProfitSummary(filter: {
  shipperName?: string
  managers?: string
  transportMode?: number
}): CustomerGrossProfitSummary {
  const rows = profitRows(filter)
  const totalReceivables = rows.reduce((sum, row) => sum + Number(row.totalReceivables ?? 0), 0)
  const totalPayables = rows.reduce((sum, row) => sum + Number(row.totalPayables ?? 0), 0)
  const grossProfit = rows.reduce((sum, row) => sum + Number(row.grossProfit ?? 0), 0)
  return {
    totalPayables: money(totalPayables),
    totalReceivables: money(totalReceivables),
    uninvoicedAmount: money(rows.reduce((sum, row) => sum + Number(row.uninvoicedAmount ?? 0), 0)),
    totalWaybills: rows.reduce((sum, row) => sum + Number(row.totalWaybills ?? 0), 0),
    wages: money(rows.reduce((sum, row) => sum + Number(row.wages ?? 0), 0)),
    inTransitExpenses: money(
      rows.reduce((sum, row) => sum + Number(row.inTransitExpenses ?? 0), 0)
    ),
    taxes: money(rows.reduce((sum, row) => sum + Number(row.taxes ?? 0), 0)),
    grossProfit: money(grossProfit),
    grossProfitMargin: totalReceivables ? money((grossProfit / totalReceivables) * 100) : 0
  }
}

/* ============================ 客户应收 ============================ */

export function mockWaitReceiveOrders(query: WaitReceiveOrderQuery) {
  const rows = Array.from({ length: 36 }, (_, index) => {
    const rand = random(9001 + index)
    const totalAmount = money(2000 + rand() * 30000)
    const verificationAmount = money(totalAmount * rand())
    const accountPeriodDate = `2026-${pad((index % 12) + 1)}-${pad((index % 27) + 1)}`
    const row: WaitReceiveOrderRow = {
      receiveOrderNumber: `SK2026${pad((index % 12) + 1)}${String(1000 + index)}`,
      consignor: pick(CUSTOMERS, index).name,
      managerName: pick(EMPLOYEES, index).name,
      overdueDays: Math.max(0, Math.round(rand() * 30) - 5),
      totalAmount,
      verificationAmount,
      waitReceiveAmount: money(totalAmount - verificationAmount),
      accountPeriodDate
    }
    return row
  })
    .filter((row) => contains(row.consignor + row.receiveOrderNumber, query.keyWords))
    .filter((row) => inDateRange(row.accountPeriodDate, query.startDate, query.endDate))
    .filter((row) => {
      if (query.existWaitVerificationFlag == null) return true
      return query.existWaitVerificationFlag
        ? Number(row.waitReceiveAmount ?? 0) > 0
        : Number(row.waitReceiveAmount ?? 0) <= 0
    })
  return paginate(rows, query.pageIndex, query.pageSize)
}

/* ============================ 客户日报 ============================ */

export function mockCustomerDaily(query: CustomerDailyQuery) {
  const { start, end } = defaultMonthRange(query.startDate, query.endDate)
  const rows = CUSTOMERS.filter((customer) =>
    query.shipperId ? String(customer.shipperId) === String(query.shipperId) : true
  )
    .map((customer, index) => {
      const rand = random(customer.shipperId + index)
      const waybillCount = Math.round(rand() * 30)
      const receiveAmount = money(rand() * 60000)
      const freightAmount = money(receiveAmount * (0.6 + rand() * 0.2))
      const exceptionAmount = money(rand() * 1200)
      const salaryAmount = money(rand() * 5000)
      const carCostAmount = money(rand() * 3000)
      const taxRate = 9
      const profitAmount = money(receiveAmount - freightAmount - salaryAmount - carCostAmount)
      const row: CustomerDailyRow = {
        shipperId: customer.shipperId,
        consignor: customer.name,
        waybillCount,
        cancelOrderCount: Math.round(rand() * 2),
        receiveAmount,
        freightAmount,
        exceptionAmount,
        salaryAmount,
        carCostAmount,
        taxRate,
        profitAmount,
        lastYearWaybillCount: Math.max(0, waybillCount - Math.round(rand() * 6)),
        lastYearWReceiveAmount: money(receiveAmount * (0.8 + rand() * 0.2)),
        rate: money(rand() * 30 - 10),
        receiveCostAmount: receiveAmount,
        invoiceAmount: money(receiveAmount * rand()),
        waitInvoiceAmount: money(receiveAmount * 0.4),
        unRecoveredAmount: money(receiveAmount * 0.25),
        managerId: pick(EMPLOYEES, index).id,
        managerName: pick(EMPLOYEES, index).name
      }
      return { row, date: `${start.slice(0, 7)}-05` }
    })
    .filter((item) => inDateRange(item.date, start, end))
    .map((item) => item.row)
  return paginate(rows, query.pageIndex, query.pageSize)
}

/* ============================ 客服成本 / 客服日报 ============================ */

export function mockCustomerServiceCost(query: CustomerServiceCostQuery) {
  const rows = SERVICE_EMPLOYEES.filter(
    (employee) => query.employeeId == null || employee.id === query.employeeId
  ).map((employee, index) => {
    const rand = random(7001 + index)
    const receiveAmount = money(30000 + rand() * 50000)
    const payableAmount = money(receiveAmount * (0.55 + rand() * 0.15))
    const salaryAmount = money(rand() * 8000)
    const carCostAmount = money(rand() * 4000)
    const taxAmount = money(receiveAmount * 0.09)
    const expenseAmount = money(rand() * 3000)
    const profitAmount = money(receiveAmount - payableAmount - salaryAmount - taxAmount - expenseAmount)
    const row: CustomerServiceCostRow = {
      employeeName: employee.name,
      receiveAmount,
      payableAmount,
      salaryAmount,
      carCostAmount,
      taxAmount,
      expenseAmount,
      profitAmount,
      profitRate: receiveAmount ? money((profitAmount / receiveAmount) * 100) : 0
    }
    return row
  })
  return paginate(rows, query.pageIndex, query.pageSize)
}

export function mockCustomerServiceDaily(query: CustomerServiceDailyQuery) {
  const { start, end } = defaultMonthRange(query.startDate, query.endDate)
  const rows = SERVICE_EMPLOYEES.filter(
    (employee) => !query.customerServiceIdList?.length || query.customerServiceIdList.includes(employee.id)
  )
    .filter((employee) => query.departmentId == null || employee.departmentId === query.departmentId)
    .map((employee, index) => {
      const rand = random(6101 + index)
      const waybillCount = Math.round(rand() * 60)
      const row: CustomerServiceDailyRow = {
        employeeId: employee.id,
        employeeName: employee.name,
        departmentId: employee.departmentId,
        departmentName: employee.department,
        enterpriseName: pick(COMPANIES, index),
        orderCount: Math.round(rand() * 45),
        waybillCount,
        totalReceiveAmount: money(rand() * 90000),
        totalPayableAmount: money(rand() * 70000),
        cancelOrderCount: Math.round(rand() * 3),
        payOrderCount: Math.round(rand() * 30),
        payableAmount: money(rand() * 65000),
        lastYearWaybillCount: Math.max(0, waybillCount - Math.round(rand() * 8)),
        lastYearWaybillAmount: money(rand() * 80000),
        rate: money(rand() * 25 - 5)
      }
      return { row, date: `${start.slice(0, 7)}-05` }
    })
    .filter((item) => inDateRange(item.date, start, end))
    .map((item) => item.row)
  return paginate(rows, query.pageIndex, query.pageSize)
}

export function mockCustomerWaybillCount(query: CustomerWaybillCountQuery) {
  const days = daysInMonth(query.time)
  const types = TRIP_TYPE_VALUES.filter(
    (type) => !query.tripTypeList?.length || query.tripTypeList.includes(type)
  )
  const rows = SERVICE_EMPLOYEES.filter(
    (employee) => !query.employeeIdList?.length || query.employeeIdList.includes(employee.id)
  ).flatMap((employee) =>
    types.map((type, typeIndex) => {
      const counts = dayList(days, employee.id * 31 + type)
      return {
        employeeName: employee.name,
        tripType: TRIP_TYPES[typeIndex] ?? '长途',
        waybillCount: counts,
        waybillTotal: counts.reduce((sum, value) => sum + value, 0)
      } satisfies CustomerWaybillCountRow
    })
  )
  return paginate(rows, query.pageIndex, query.pageSize)
}

/* ============================ 销售成本 / 销售日报 ============================ */

export function mockSaleAmount(query: SaleAmountQuery) {
  const rows = EMPLOYEES.filter(
    (employee) => query.employeeId == null || employee.id === query.employeeId
  )
    .filter((employee) => query.departmentId == null || employee.departmentId === query.departmentId)
    .map((employee, index) => {
      const rand = random(5201 + index)
      const receiveAmount = money(40000 + rand() * 90000)
      const payableAmount = money(receiveAmount * (0.55 + rand() * 0.2))
      const expenseAmount = money(rand() * 6000)
      const taxAmount = money(receiveAmount * 0.09)
      const profitAmount = money(receiveAmount - payableAmount - expenseAmount - taxAmount)
      const row: SaleAmountRow = {
        employeeId: employee.id,
        employeeName: employee.name,
        receiveAmount,
        payableAmount,
        expenseAmount,
        taxAmount,
        profitAmount,
        profitRate: receiveAmount ? money((profitAmount / receiveAmount) * 100) : 0,
        salaryAmount: money(rand() * 6000),
        carCostAmount: money(rand() * 4000)
      }
      return row
    })
  return paginate(rows, query.pageIndex, query.pageSize)
}

export function mockSaleDaily(query: SaleDayQuery) {
  const { start, end } = defaultMonthRange(query.startDate, query.endDate)
  const rows = EMPLOYEES.filter(
    (employee) => !query.salesIdList?.length || query.salesIdList.includes(employee.id)
  )
    .filter((employee) => query.departmentId == null || employee.departmentId === query.departmentId)
    .map((employee, index) => {
      const rand = random(4101 + index)
      const targetAmount = money(50000 + rand() * 70000)
      const completedAmount = money(targetAmount * (0.4 + rand() * 0.8))
      const row: SaleDayRow = {
        employeeId: employee.id,
        employeeName: employee.name,
        departmentId: employee.departmentId,
        departmentName: employee.department,
        targetAmount,
        completedAmount,
        inCompleteAmount: money(Math.max(0, targetAmount - completedAmount)),
        completeRate: targetAmount ? money((completedAmount / targetAmount) * 100) : 0,
        lastYearTargetAmount: money(targetAmount * (0.8 + rand() * 0.2)),
        lastYearCompletedAmount: money(completedAmount * (0.75 + rand() * 0.2)),
        rate: money(rand() * 30 - 5),
        waybillCount: Math.round(rand() * 55),
        receiveAmount: money(rand() * 100000),
        freightAmount: money(rand() * 80000),
        oilCardAmount: money(rand() * 15000),
        exceptionAmount: money(rand() * 2500),
        salaryAmount: money(rand() * 6000),
        carCostAmount: money(rand() * 4500),
        profitAmount: money(rand() * 25000),
        profitRate: money(rand() * 35)
      }
      return { row, date: `${start.slice(0, 7)}-05` }
    })
    .filter((item) => inDateRange(item.date, start, end))
    .map((item) => item.row)
  return paginate(rows, query.pageIndex, query.pageSize)
}

/* ============================ 销售目标完成表 / 销售应收 ============================ */

export function mockSalesTarget(query: SalesTargetQuery) {
  const rows: SalesTargetRow[] = EMPLOYEES.filter(
    (employee) => query.employeeId == null || employee.id === query.employeeId
  ).map((employee, index) => {
    const rand = random(query.year * 37 + index)
    return {
      employeeId: employee.id,
      employeeName: employee.name,
      monthList: Array.from({ length: 12 }, (_, monthIndex) => ({
        year: query.year,
        month: monthIndex + 1,
        target: money(30000 + rand() * 70000),
        remark: monthIndex % 3 === 0 ? `${monthIndex + 1} 月销售目标` : undefined
      })),
      updateName: 'admin',
      updateTime: `${query.year}-${pad(CURRENT_MONTH)}-01 10:00:00`,
      createTime: `${query.year}-01-01 09:00:00`
    }
  })
  return paginate(rows, query.pageIndex, query.pageSize)
}

export function mockSalesReceive(query: SalesReceiveQuery) {
  const rows = EMPLOYEES.filter(
    (employee) => !query.employeeIdList?.length || query.employeeIdList.includes(employee.id)
  ).map((employee, index) => {
    const rand = random(3201 + index)
    return {
      employeeName: employee.name,
      receiveAmount: money(50000 + rand() * 150000)
    } as SalesReceiveRow & { employeeId: number }
  })
  const total = rows.reduce((sum, row) => sum + Number(row.receiveAmount ?? 0), 0)
  for (const row of rows) {
    row.receiveAmountRate = total ? money((Number(row.receiveAmount ?? 0) / total) * 100) : 0
  }
  return paginate(rows, query.pageIndex, query.pageSize)
}

/* ============================ 运营日报 ============================ */

export function mockScheduleDaily(query: ScheduleDailyQuery) {
  const { start, end } = defaultMonthRange(query.startDate, query.endDate)
  const rows = EMPLOYEES.filter(
    (employee) => !query.scheduleIdList?.length || query.scheduleIdList.includes(employee.id)
  )
    .filter((employee) => query.departmentId == null || employee.departmentId === query.departmentId)
    .map((employee, index) => {
      const rand = random(2201 + index)
      const freightAmount = money(rand() * 60000)
      const oilCardAmount = money(freightAmount * rand() * 0.4)
      const row: ScheduleDailyRow = {
        employeeId: employee.id,
        departmentId: employee.departmentId,
        employeeName: employee.name,
        departmentName: employee.department,
        enterpriseName: pick(COMPANIES, index),
        waybillCount: Math.round(rand() * 40),
        inCompleteOrderCount: Math.round(rand() * 3),
        lastYearWaybillCount: Math.round(rand() * 35),
        payableAmount: money(rand() * 70000),
        freightAmount,
        oilCardAmount,
        oilCardRate: freightAmount ? money((oilCardAmount / freightAmount) * 100) : 0,
        lastYearFreightAmount: money(rand() * 55000),
        rate: money(rand() * 25 - 5)
      }
      return { row, date: `${start.slice(0, 7)}-05` }
    })
    .filter((item) => inDateRange(item.date, start, end))
    .map((item) => item.row)
  return paginate(rows, query.pageIndex, query.pageSize)
}

/* ============================ 运单利润 ============================ */

const PROFIT_COST_ITEMS = [
  { id: 1, name: '运费' },
  { id: 2, name: '现金' },
  { id: 3, name: '油卡' },
  { id: 4, name: '过磅费' },
  { id: 5, name: '压夜费' }
]

export function mockWaybillProfit(query: WaybillProfitQuery) {
  const rows: WaybillProfitRow[] = Array.from({ length: 32 }, (_, index) => {
    const rand = random(1201 + index)
    const customer = pick(CUSTOMERS, index)
    const vehicle = pick(VEHICLES, index)
    const receiveAmount = money(6000 + rand() * 18000)
    const payableAmount = money(receiveAmount * (0.6 + rand() * 0.15))
    const salaryAmount = money(rand() * 1800)
    const carCostAmount = money(rand() * 1600)
    const taxAmount = money((receiveAmount / 1.09) * 0.09)
    const profitAmount = money(receiveAmount - payableAmount - taxAmount)
    const day = pad((index % 27) + 1)
    return {
      waybillId: 9000 + index,
      waybillNumber: `YD2026${pad(CURRENT_MONTH)}${String(1000 + index)}`,
      shortName: customer.shortName,
      profitAmount,
      taxAmount,
      receiveAmount,
      payableAmount,
      salaryAmount,
      carCostAmount,
      orderId: 7000 + index,
      orderNo: `DD2026${pad(CURRENT_MONTH)}${String(2000 + index)}`,
      orderRemark: index % 4 === 0 ? '加急运输' : '',
      containerBusinessTypeName: index % 2 === 0 ? '整箱' : '拼箱',
      receiveOrderNumber: `YS2026${String(3000 + index)}`,
      enterpriseName: pick(COMPANIES, index),
      containerNumber: `CONT${String(600000 + index * 7)}`,
      leadSealNumber: `SEAL${String(900000 + index * 3)}`,
      cabinetName: pick(['20GP', '40HQ', '45HQ'], index),
      settleMode: pick([10, 20, 30, 50], index),
      settleType: index % 2 === 0 ? 10 : 20,
      driverName: vehicle.driver,
      vehicleNumber: vehicle.number,
      deliverGoodsTime: `${CURRENT_YEAR}-${pad(CURRENT_MONTH)}-${day} 08:20:00`,
      receiveGoodsTime: `${CURRENT_YEAR}-${pad(CURRENT_MONTH)}-${day} 18:40:00`,
      loadTime: `${CURRENT_YEAR}-${pad(CURRENT_MONTH)}-${day} 08:10:00`,
      unloadTime: `${CURRENT_YEAR}-${pad(CURRENT_MONTH)}-${day} 18:30:00`,
      totalWeight: money(8000 + rand() * 22000),
      containerLocation: '成都青白江堆场',
      placingLocation: '成都双流保税仓',
      unloadingLocation: '重庆果园港',
      returnContainerLocation: '重庆寸滩堆场',
      contractCode: `HT2026${String(100 + index)}`,
      createUserName: pick(EMPLOYEES, index).name,
      shipperManagerName: pick(EMPLOYEES, index + 1).name,
      orderCreateUserName: pick(SERVICE_EMPLOYEES, index).name,
      createTime: `${CURRENT_YEAR}-${pad(CURRENT_MONTH)}-${day} 07:45:00`,
      scheduleName: pick(EMPLOYEES, index + 2).name,
      businessDate: `${CURRENT_YEAR}-${pad(CURRENT_MONTH)}-01`,
      costList: PROFIT_COST_ITEMS.slice(0, 3).map((item, costIndex) => ({
        costItemId: item.id,
        costAmount: money(rand() * (costIndex === 0 ? 9000 : 2500))
      })),
      receiveCostList: PROFIT_COST_ITEMS.slice(0, 2).map((item) => ({
        costItemId: item.id,
        costAmount: money(rand() * 12000)
      })),
      payStatus: pick([0, 10, 20], index),
      transportMode: pick(TRIP_TYPE_VALUES, index)
    }
  })
    .filter(
      (row) =>
        contains(
          [row.waybillNumber, row.orderNo, row.shortName, row.driverName, row.vehicleNumber].join(' '),
          query.keywords
        ) || !query.keywords
    )
    .filter((row) => query.transportMode == null || row.transportMode === query.transportMode)
    .filter(
      (row) =>
        query.startProfitAmount == null || Number(row.profitAmount ?? 0) >= query.startProfitAmount
    )
    .filter(
      (row) => query.endProfitAmount == null || Number(row.profitAmount ?? 0) <= query.endProfitAmount
    )
  return paginate(rows, query.pageIndex, query.pageSize)
}

/* ============================ 车辆运单 ============================ */

export function mockVehicleWaybill(query: VehicleWaybillQuery) {
  const rows = VEHICLES.map((vehicle, index) => {
    const rand = random(801 + index)
    return {
      vehicleId: vehicle.id,
      vehicleNumber: vehicle.number,
      waybillAmount: Math.round(rand() * 80) + 5,
      driverNameList: [vehicle.driver, pick(VEHICLES, index + 1).driver],
      rank: 0
    } satisfies VehicleWaybillRow
  })
    .filter((row) => !query.vehicleIdList?.length || query.vehicleIdList.includes(row.vehicleId))
    .sort((a, b) => Number(b.waybillAmount) - Number(a.waybillAmount))
    .map((row, index) => ({ ...row, rank: index + 1 }))
  return paginate(rows, query.pageIndex, query.pageSize)
}

/* ============================ 资金流水 ============================ */

export function mockReceiveFlow(query: CapitalFlowQuery) {
  const rows: ReceiveFlowRow[] = Array.from({ length: 28 }, (_, index) => {
    const rand = random(601 + index)
    const day = pad((index % 27) + 1)
    return {
      verificationTime: `${CURRENT_YEAR}-${pad(CURRENT_MONTH)}-${day}`,
      shortName: pick(CUSTOMERS, index).shortName,
      verificationAmount: money(500 + rand() * 9000),
      sequenceCode: `LS2026${String(5000 + index)}`,
      receiveOrderNumber: `SK2026${String(6000 + index)}`,
      remark: index % 3 === 0 ? '银行转账' : '',
      attachments: index % 4 === 0 ? [] : [{ fileKey: `voucher/receive-${index}.png`, fileName: `核销凭证${index + 1}.png` }],
      createUserName: pick(EMPLOYEES, index).name,
      createTime: `${CURRENT_YEAR}-${pad(CURRENT_MONTH)}-${day} 11:20:00`,
      rowKey: `receive-${index}`
    }
  }).filter((row) => inDateRange(row.verificationTime, query.businessStartDate, query.businessEndDate))
  return paginate(rows, query.pageIndex, query.pageSize)
}

export function mockPayFlow(query: CapitalFlowQuery) {
  const rows: PayFlowRow[] = Array.from({ length: 24 }, (_, index) => {
    const rand = random(501 + index)
    const day = pad((index % 27) + 1)
    return {
      payTime: `${CURRENT_YEAR}-${pad(CURRENT_MONTH)}-${day} 15:30:00`,
      payAmount: money(800 + rand() * 12000),
      sequenceCode: `LS2026${String(7000 + index)}`,
      payOrderNumber: `FK2026${String(8000 + index)}`,
      remark: index % 3 === 0 ? '对公付款' : '',
      attachments: index % 5 === 0 ? [] : [{ fileKey: `voucher/pay-${index}.png`, fileName: `付款回单${index + 1}.png` }],
      createUserName: pick(EMPLOYEES, index).name,
      createTime: `${CURRENT_YEAR}-${pad(CURRENT_MONTH)}-${day} 09:15:00`,
      rowKey: `pay-${index}`
    }
  }).filter((row) => inDateRange(row.payTime, query.businessStartDate, query.businessEndDate))
  return paginate(rows, query.pageIndex, query.pageSize)
}

export function mockCapitalFlowSummary(query: CapitalFlowQuery): CapitalFlowSummary {
  const receiveAmount = mockReceiveFlow({ ...query, pageIndex: 1, pageSize: 100000 }).rows.reduce(
    (sum, row) => sum + Number(row.verificationAmount ?? 0),
    0
  )
  const payAmount = mockPayFlow({ ...query, pageIndex: 1, pageSize: 100000 }).rows.reduce(
    (sum, row) => sum + Number(row.payAmount ?? 0),
    0
  )
  return { receiveAmount: money(receiveAmount), payAmount: money(payAmount) }
}

/* ============================ 外调车油卡比例 ============================ */

export function mockOilCardRate(query: OilCardRateQuery) {
  const rows = EMPLOYEES.filter(
    (employee) => query.employeeId == null || employee.id === query.employeeId
  ).map((employee, index) => {
    const rand = random(401 + index)
    const payableAmount = money(10000 + rand() * 40000)
    const oilCardAmount = money(payableAmount * (0.3 + rand() * 0.5))
    return {
      employeeName: employee.name,
      payableAmount,
      oilCardAmount,
      oilCardRate: payableAmount ? money((oilCardAmount / payableAmount) * 100) : 0
    } satisfies OilCardRateRow
  })
  return paginate(rows, query.pageIndex, query.pageSize)
}

/* ============================ 导出辅助 ============================ */

/** 把行数据写成 xlsx 并返回给 ExportAction */
export async function mockWorkbook(
  filename: string,
  columns: Array<{ label: string; prop: string }>,
  rows: Array<Record<string, unknown>>
) {
  const { utils, write } = await import('xlsx')
  const sheet = utils.json_to_sheet(
    rows.map((row) => Object.fromEntries(columns.map((column) => [column.label, row[column.prop] ?? ''])))
  )
  const workbook = utils.book_new()
  utils.book_append_sheet(workbook, sheet, filename.replace(/\.xlsx?$/i, '').slice(0, 31))
  const content: ArrayBuffer = write(workbook, { bookType: 'xlsx', type: 'array' })
  return {
    blob: new Blob([content], {
      type: 'application/vnd.openxmlformats-officedocument.spreadsheetml.sheet'
    }),
    filename
  }
}

export { CURRENT_YEAR, CURRENT_MONTH, TODAY, MONTH_START }
