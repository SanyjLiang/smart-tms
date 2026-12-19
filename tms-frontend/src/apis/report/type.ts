import type { PageDTO } from '../type'

/**
 * 统计报表数据类型
 *
 * 字段与 j10 `tms-j10-statistics` 服务的 Query / VO 保持一致，
 * 接口统一挂在网关 `/statistics` 前缀下。
 */

/** 单月数量（客户新增 / 客户下单） */
export interface MonthlyCount {
  /** 月份，格式 yyyy-MM */
  month: string
  /** 数量，无数据时为 0 */
  count: number
}

/** 单月销售目标 */
export interface SalesTargetMonth {
  /** 年份 */
  year: number
  /** 月份，1-12 */
  month: number
  /** 目标金额 */
  target: number
  /** 备注 */
  remark?: string
}

/** 客户新增查询条件 */
export interface CustomerNewQuery {
  /** 统计年份 */
  year: number
  /** 销售负责人 ID 列表，可选 */
  managerIdList?: string[]
}

/** 客户下单统计类型：订单量 / 运单量 */
export type CustomerStatisticType = 'ORDER' | 'WAYBILL'

/** 客户下单查询条件 */
export interface CustomerOrderQuery {
  /** 统计年份 */
  year: number
  /** 统计类型 */
  statisticType: CustomerStatisticType
  /** 客户名称关键字 */
  keywords?: string
  /** 页码 */
  pageIndex?: number
  /** 每页条数 */
  pageSize?: number
}

/** 客户毛利筛选条件 */
export interface CustomerProfitFilter {
  /** 客户名称关键字 */
  shipperName?: string
  /** 运输类型：10 长途，20 短驳（内部），30 短驳（外部） */
  transportMode?: number
  /** 所属销售（业务负责人） */
  managers?: string
  /** 业务开始月份，yyyy-MM-dd */
  startDate?: string
  /** 业务结束月份，yyyy-MM-dd */
  endDate?: string
}

/** 客户毛利分页查询 */
export interface CustomerProfitQuery extends CustomerProfitFilter {
  /** 页码 */
  pageIndex?: number
  /** 每页条数 */
  pageSize?: number
}

/** 客户应收（待收款订单）查询 */
export interface WaitReceiveOrderQuery {
  /** 货主 / 收款单号 */
  keyWords?: string
  /** 账期开始日期 */
  startDate?: string
  /** 账期结束日期 */
  endDate?: string
  /** 销售人 ID 列表 */
  saleIdList?: number[]
  /** 是否存在待核销数据 */
  existWaitVerificationFlag?: boolean
  /** 页码 */
  pageIndex?: number
  /** 每页条数 */
  pageSize?: number
}

/** 客户日报查询 */
export interface CustomerDailyQuery {
  /** 开始日期，必填 */
  startDate: string
  /** 结束日期，必填 */
  endDate: string
  /** 货主 ID */
  shipperId?: string
  /** 销售 ID 集合 */
  managerIdList?: number[]
  /** 页码 */
  pageIndex?: number
  /** 每页条数 */
  pageSize?: number
}

/** 客服成本查询 */
export interface CustomerServiceCostQuery {
  /** 查询月份，传该月任意一天 */
  date: string
  /** 员工 ID */
  employeeId?: number
  /** 页码 */
  pageIndex?: number
  /** 每页条数 */
  pageSize?: number
}

/** 客服日报查询 */
export interface CustomerServiceDailyQuery {
  /** 开始日期，必填 */
  startDate: string
  /** 结束日期，必填 */
  endDate: string
  /** 客服 ID 列表 */
  customerServiceIdList?: number[]
  /** 部门 ID */
  departmentId?: number
  /** 页码 */
  pageIndex?: number
  /** 每页条数 */
  pageSize?: number
}

/** 客服日推进（每日运单数量）查询 */
export interface CustomerWaybillCountQuery {
  /** 业务时间，传该月任意一天 */
  time: string
  /** 客服 ID 列表 */
  employeeIdList?: number[]
  /** 运输方式列表：10 长途，20 短驳（内部），30 短驳（外部） */
  tripTypeList?: number[]
  /** 页码 */
  pageIndex?: number
  /** 每页条数 */
  pageSize?: number
}

/** 销售成本（销售收入成本明细）查询 */
export interface SaleAmountQuery {
  /** 业务月份，传该月任意一天 */
  queryDate: string
  /** 业务负责人 ID */
  employeeId?: number
  /** 部门 ID */
  departmentId?: number
  /** 企业 ID，不传查询全部企业 */
  enterpriseId?: number
  /** 页码 */
  pageIndex?: number
  /** 每页条数 */
  pageSize?: number
}

/** 销售日报查询 */
export interface SaleDayQuery {
  /** 开始日期，必填 */
  startDate: string
  /** 结束日期，必填 */
  endDate: string
  /** 销售 ID 列表 */
  salesIdList?: number[]
  /** 部门 ID */
  departmentId?: number
  /** 企业 ID，不传查询全部企业 */
  enterpriseId?: number
  /** 页码 */
  pageIndex?: number
  /** 每页条数 */
  pageSize?: number
}

/** 销售目标完成表查询 */
export interface SalesTargetQuery {
  /** 查询年份 */
  year: number
  /** 销售人员 ID */
  employeeId?: number
  /** 页码 */
  pageIndex?: number
  /** 每页条数 */
  pageSize?: number
}

/** 销售应收筛选条件 */
export interface SalesReceiveFilter {
  /** 业务开始月份，yyyy-MM-dd */
  businessStartDate?: string
  /** 业务结束月份，yyyy-MM-dd */
  businessEndDate?: string
  /** 销售人员 ID 列表 */
  employeeIdList?: number[]
}

/** 销售应收查询 */
export interface SalesReceiveQuery extends SalesReceiveFilter {
  /** 页码 */
  pageIndex?: number
  /** 每页条数 */
  pageSize?: number
}

/** 运营日报查询 */
export interface ScheduleDailyQuery {
  /** 开始日期，必填 */
  startDate: string
  /** 结束日期，必填 */
  endDate: string
  /** 部门 ID */
  departmentId?: number
  /** 调度员 ID 列表 */
  scheduleIdList?: number[]
  /** 页码 */
  pageIndex?: number
  /** 每页条数 */
  pageSize?: number
}

/** 运单利润查询 */
export interface WaybillProfitQuery {
  /** 运单号 / 订单号 / 货主名称关键字 */
  keywords?: string
  /** 司机 ID */
  driverId?: number
  /** 车辆 ID 列表 */
  vehicleIdList?: number[]
  /** 销售员 ID 列表 */
  managerIdList?: number[]
  /** 调度员 ID 列表 */
  scheduleIdList?: number[]
  /** 客服 ID 列表 */
  customerIdList?: number[]
  /** 运输方式 */
  transportMode?: number
  /** 运单创建开始日期，必填 */
  startTime: string
  /** 运单创建结束日期，必填 */
  endTime: string
  /** 业务开始月份，必填 */
  businessStartDate: string
  /** 业务结束月份，必填 */
  businessEndDate: string
  /** 装货开始日期 */
  startLoadTime?: string
  /** 装货结束日期 */
  endLoadTime?: string
  /** 卸货开始日期 */
  startUnloadTime?: string
  /** 卸货结束日期 */
  endUnloadTime?: string
  /** 利润区间开始金额 */
  startProfitAmount?: number
  /** 利润区间结束金额 */
  endProfitAmount?: number
  /** 页码 */
  pageIndex?: number
  /** 每页条数 */
  pageSize?: number
}

/** 车辆运单统计查询 */
export interface VehicleWaybillQuery {
  /** 业务开始月份，yyyy-MM-dd */
  businessStartDate?: string
  /** 业务结束月份，yyyy-MM-dd */
  businessEndDate?: string
  /** 车辆 ID 列表 */
  vehicleIdList?: number[]
  /** 经营/结算方式 */
  waybillSettleMode?: number
  /** 页码 */
  pageIndex?: number
  /** 每页条数 */
  pageSize?: number
}

/** 资金流水查询 */
export interface CapitalFlowQuery {
  /** 业务开始日期 */
  businessStartDate?: string
  /** 业务结束日期 */
  businessEndDate?: string
  /** 创建开始日期 */
  createStartDate?: string
  /** 创建结束日期 */
  createEndDate?: string
  /** 页码 */
  pageIndex?: number
  /** 每页条数 */
  pageSize?: number
}

/** 外调车油卡比例查询 */
export interface OilCardRateQuery {
  /** 月份，传该月任意一天 */
  queryDate?: string
  /** 员工 ID */
  employeeId?: number
  /** 页码 */
  pageIndex?: number
  /** 每页条数 */
  pageSize?: number
}

/** 客户下单行（接口原始结构） */
export interface CustomerOrderRow {
  /** 客户（货主）ID */
  shipperId: string
  /** 客户简称 */
  shortName: string
  /** 12 个月数量 */
  monthList: MonthlyCount[]
}

/** 客户下单分页结果 */
export interface CustomerOrderStatistics {
  /** 客户分页数据 */
  page: PageDTO<CustomerOrderRow>
  /** 筛选范围内全部客户的按月合计 */
  totalMonthList: MonthlyCount[]
}

/** 客户新增统计结果 */
export interface CustomerNewStatistics {
  /** 按月份升序的 12 个月新增客户数量 */
  monthList: MonthlyCount[]
}

/** 客户毛利明细行 */
export interface CustomerGrossProfitRow {
  /** 客户名称 */
  customerName: string
  /** 自有车应收 */
  selfVehicleReceivables?: number
  /** 挂靠车应收 */
  affiliatedVehicleReceivables?: number
  /** 外派车应收 */
  outsourcedVehicleReceivables?: number
  /** 应收总计 */
  totalReceivables?: number
  /** 未开票金额 */
  uninvoicedAmount?: number
  /** 已开票金额 */
  invoicedAmount?: number
  /** 自有车单量 */
  selfVehicleWaybillCount?: number
  /** 挂靠车单量 */
  affiliatedVehicleWaybillCount?: number
  /** 外派车单量 */
  outsourcedVehicleWaybillCount?: number
  /** 总运单量 */
  totalWaybills?: number
  /** 自有车应付 */
  selfVehiclePayables?: number
  /** 挂靠车应付 */
  affiliatedVehiclePayables?: number
  /** 外派车应付 */
  outsourcedVehiclePayables?: number
  /** 应付总计 */
  totalPayables?: number
  /** 司机工资 */
  wages?: number
  /** 在途费用 */
  inTransitExpenses?: number
  /** 税金 */
  taxes?: number
  /** 毛利润 */
  grossProfit?: number
  /** 毛利率（%） */
  grossProfitMargin?: number
  /** 所属销售 */
  salesperson?: string
}

/** 客户毛利合计 */
export interface CustomerGrossProfitSummary {
  /** 应付总计 */
  totalPayables?: number
  /** 应收总计 */
  totalReceivables?: number
  /** 未开票金额 */
  uninvoicedAmount?: number
  /** 总运单量 */
  totalWaybills?: number
  /** 工资 */
  wages?: number
  /** 在途费用 */
  inTransitExpenses?: number
  /** 税金 */
  taxes?: number
  /** 毛利润 */
  grossProfit?: number
  /** 毛利率（%） */
  grossProfitMargin?: number
}

/** 客户应收（待收款订单）行 */
export interface WaitReceiveOrderRow {
  /** 收款单号 */
  receiveOrderNumber: string
  /** 货主名称 */
  consignor: string
  /** 负责人 */
  managerName?: string
  /** 逾期天数 */
  overdueDays?: number
  /** 应收合计 */
  totalAmount?: number
  /** 已销金额 */
  verificationAmount?: number
  /** 未销金额 */
  waitReceiveAmount?: number
  /** 账期 */
  accountPeriodDate?: string
}

/** 客户日报行 */
export interface CustomerDailyRow {
  /** 货主 ID */
  shipperId?: number
  /** 货主名称 */
  consignor: string
  /** 运单数量 */
  waybillCount?: number
  /** 异常运单数量 */
  cancelOrderCount?: number
  /** 应收金额 */
  receiveAmount?: number
  /** 运费金额 */
  freightAmount?: number
  /** 异常金额 */
  exceptionAmount?: number
  /** 司机工资 */
  salaryAmount?: number
  /** 在途费用 */
  carCostAmount?: number
  /** 税率 */
  taxRate?: number
  /** 利润 */
  profitAmount?: number
  /** 去年同期运单数量 */
  lastYearWaybillCount?: number
  /** 去年同期下单金额（j10 字段名） */
  lastYearWReceiveAmount?: number
  /** 比例 */
  rate?: number
  /** 应收账款金额 */
  receiveCostAmount?: number
  /** 已开票金额 */
  invoiceAmount?: number
  /** 未开票金额 */
  waitInvoiceAmount?: number
  /** 未回收金额 */
  unRecoveredAmount?: number
  /** 业务负责人 ID */
  managerId?: number
  /** 业务负责人 */
  managerName?: string
}

/** 客服成本行 */
export interface CustomerServiceCostRow {
  /** 员工姓名 */
  employeeName: string
  /** 收款金额 */
  receiveAmount?: number
  /** 应付金额 */
  payableAmount?: number
  /** 工资 */
  salaryAmount?: number
  /** 车费 */
  carCostAmount?: number
  /** 税费 */
  taxAmount?: number
  /** 费用支出 */
  expenseAmount?: number
  /** 利润 */
  profitAmount?: number
  /** 利润率（%） */
  profitRate?: number
}

/** 客服日报行 */
export interface CustomerServiceDailyRow {
  /** 员工 ID */
  employeeId?: number
  /** 员工姓名 */
  employeeName: string
  /** 所属部门 ID */
  departmentId?: number
  /** 所属部门名称 */
  departmentName?: string
  /** 业务所属公司 */
  enterpriseName?: string
  /** 订单量 */
  orderCount?: number
  /** 运单量 */
  waybillCount?: number
  /** 运单应收金额 */
  totalReceiveAmount?: number
  /** 运单应付金额 */
  totalPayableAmount?: number
  /** 异常订单量 */
  cancelOrderCount?: number
  /** 提交应付单量 */
  payOrderCount?: number
  /** 应付金额 */
  payableAmount?: number
  /** 去年同期运单量 */
  lastYearWaybillCount?: number
  /** 去年同期运单金额 */
  lastYearWaybillAmount?: number
  /** 比例（%） */
  rate?: number
}

/** 客服日推进行 */
export interface CustomerWaybillCountRow {
  /** 客服名字 */
  employeeName: string
  /** 运输类型 */
  tripType: string
  /** 每日运单数量 */
  waybillCount: number[]
  /** 合计 */
  waybillTotal?: number
}

/** 销售成本行 */
export interface SaleAmountRow {
  /** 员工 ID */
  employeeId?: number
  /** 员工姓名 */
  employeeName: string
  /** 业务应收 */
  receiveAmount?: number
  /** 业务应付 */
  payableAmount?: number
  /** 费用支出 */
  expenseAmount?: number
  /** 税金 */
  taxAmount?: number
  /** 毛利润 */
  profitAmount?: number
  /** 毛利率 */
  profitRate?: number
  /** 司机工资 */
  salaryAmount?: number
  /** 在途费用 */
  carCostAmount?: number
}

/** 销售日报行 */
export interface SaleDayRow {
  /** 序号（查询时为空） */
  serialNo?: string
  /** 员工 ID */
  employeeId?: number
  /** 员工姓名 */
  employeeName: string
  /** 所属部门 ID */
  departmentId?: number
  /** 所属部门 */
  departmentName?: string
  /** 月指标 */
  targetAmount?: number
  /** 已完成指标 */
  completedAmount?: number
  /** 未完成指标 */
  inCompleteAmount?: number
  /** 完成比例 */
  completeRate?: number
  /** 去年同期月指标 */
  lastYearTargetAmount?: number
  /** 去年同期已完成指标 */
  lastYearCompletedAmount?: number
  /** 同比比例 */
  rate?: number
  /** 运单量 */
  waybillCount?: number
  /** 应收金额 */
  receiveAmount?: number
  /** 运费金额 */
  freightAmount?: number
  /** 油卡金额 */
  oilCardAmount?: number
  /** 异常金额 */
  exceptionAmount?: number
  /** 司机工资 */
  salaryAmount?: number
  /** 在途费用 */
  carCostAmount?: number
  /** 税后毛利额 */
  profitAmount?: number
  /** 毛利率 */
  profitRate?: number
}

/** 销售目标完成表行 */
export interface SalesTargetRow {
  /** 员工 ID */
  employeeId?: number
  /** 员工姓名 */
  employeeName: string
  /** 该员工的月目标列表 */
  monthList: SalesTargetMonth[]
  /** 更新人 */
  updateName?: string
  /** 更新时间 */
  updateTime?: string
  /** 创建时间 */
  createTime?: string
}

/** 销售应收行 */
export interface SalesReceiveRow {
  /** 员工姓名 */
  employeeName: string
  /** 应收金额 */
  receiveAmount?: number
  /** 应收占比（%） */
  receiveAmountRate?: number
}

/** 运营日报行 */
export interface ScheduleDailyRow {
  /** 员工 ID */
  employeeId?: number
  /** 所属部门 ID */
  departmentId?: number
  /** 员工姓名 */
  employeeName: string
  /** 所属部门 */
  departmentName?: string
  /** 业务所属企业 */
  enterpriseName?: string
  /** 运单量 */
  waybillCount?: number
  /** 异常数量 */
  inCompleteOrderCount?: number
  /** 去年同期派车量 */
  lastYearWaybillCount?: number
  /** 应付金额 */
  payableAmount?: number
  /** 派车金额 */
  freightAmount?: number
  /** 油卡金额 */
  oilCardAmount?: number
  /** 油卡占比 */
  oilCardRate?: number
  /** 去年同期运单金额 */
  lastYearFreightAmount?: number
  /** 比例 */
  rate?: number
}

/** 运单利润费用明细 */
export interface WaybillProfitCostRow {
  /** 费用项 ID */
  costItemId?: number
  /** 费用金额 */
  costAmount?: number
}

/** 运单利润行 */
export interface WaybillProfitRow {
  /** 运单 ID */
  waybillId?: number
  /** 运单号 */
  waybillNumber?: string
  /** 货主简称 */
  shortName?: string
  /** 利润金额 */
  profitAmount?: number
  /** 税额 */
  taxAmount?: number
  /** 应收金额 */
  receiveAmount?: number
  /** 应付金额 */
  payableAmount?: number
  /** 司机工资 */
  salaryAmount?: number
  /** 在途费用 */
  carCostAmount?: number
  /** 订单 ID */
  orderId?: number
  /** 订单号 */
  orderNo?: string
  /** 订单备注 */
  orderRemark?: string
  /** 业务类型 */
  containerBusinessTypeName?: string
  /** 应收单号 */
  receiveOrderNumber?: string
  /** 所属公司名称 */
  enterpriseName?: string
  /** 箱号 */
  containerNumber?: string
  /** 铅封号 */
  leadSealNumber?: string
  /** 柜型名称 */
  cabinetName?: string
  /** 结算方式 */
  settleMode?: number
  /** 结算类型 */
  settleType?: number
  /** 司机名称 */
  driverName?: string
  /** 车牌号 */
  vehicleNumber?: string
  /** 发货时间 */
  deliverGoodsTime?: string
  /** 收货时间 */
  receiveGoodsTime?: string
  /** 装货时间 */
  loadTime?: string
  /** 卸货时间 */
  unloadTime?: string
  /** 重量（kg） */
  totalWeight?: number
  /** 提箱地点 */
  containerLocation?: string
  /** 装货地点 */
  placingLocation?: string
  /** 卸货地点 */
  unloadingLocation?: string
  /** 还箱地点 */
  returnContainerLocation?: string
  /** 合同编号 */
  contractCode?: string
  /** 创建人名称 */
  createUserName?: string
  /** 货主业务负责人名称 */
  shipperManagerName?: string
  /** 客服（订单创建人名称） */
  orderCreateUserName?: string
  /** 创建时间 */
  createTime?: string
  /** 订单调度 */
  scheduleName?: string
  /** 业务时间 */
  businessDate?: string
  /** 应付费用明细 */
  costList?: WaybillProfitCostRow[]
  /** 应收费用明细 */
  receiveCostList?: WaybillProfitCostRow[]
  /** 付款状态 */
  payStatus?: number
  /** 运输方式 */
  transportMode?: number
}

/** 车辆运单统计行 */
export interface VehicleWaybillRow {
  /** 车辆 ID */
  vehicleId?: number
  /** 车牌号 */
  vehicleNumber: string
  /** 运单数量 */
  waybillAmount?: number
  /** 司机姓名 */
  driverNameList?: string[]
  /** 排行 */
  rank?: number
}

/** 资金流水凭证 */
export interface FlowVoucher {
  /** 文件存储标识 */
  fileKey?: string
  /** 展示文件名 */
  fileName?: string
  /** 文件访问地址（后端可能返回） */
  fileUrl?: string
}

/** 应收流水行 */
export interface ReceiveFlowRow {
  /** 核销日期 */
  verificationTime?: string
  /** 货主简称 */
  shortName?: string
  /** 本次核销金额 */
  verificationAmount?: number
  /** 流水单号 */
  sequenceCode?: string
  /** 收款单号 */
  receiveOrderNumber?: string
  /** 核销记录备注 */
  remark?: string
  /** 核销凭证列表 */
  attachments?: FlowVoucher[]
  /** 创建人姓名 */
  createUserName?: string
  /** 创建时间 */
  createTime?: string
  /** 页面行标识（本地生成） */
  rowKey?: string
}

/** 应付流水行 */
export interface PayFlowRow {
  /** 付款时间 */
  payTime?: string
  /** 付款金额 */
  payAmount?: number
  /** 流水单号 */
  sequenceCode?: string
  /** 付款单号 */
  payOrderNumber?: string
  /** 付款单备注 */
  remark?: string
  /** 付款凭证列表 */
  attachments?: FlowVoucher[]
  /** 创建人姓名 */
  createUserName?: string
  /** 创建时间 */
  createTime?: string
  /** 页面行标识（本地生成） */
  rowKey?: string
}

/** 资金流水汇总 */
export interface CapitalFlowSummary {
  /** 应收已核销金额合计 */
  receiveAmount?: number
  /** 应付已核销金额合计 */
  payAmount?: number
}

/** 外调车油卡比例行 */
export interface OilCardRateRow {
  /** 员工姓名 */
  employeeName: string
  /** 应付金额（外调车运费成本） */
  payableAmount?: number
  /** 油卡金额（分配外调车油卡） */
  oilCardAmount?: number
  /** 油卡比例（%） */
  oilCardRate?: number
}
