/**
 * 自有车费用 / 财务应付应收 模块数据类型
 *
 * 字段命名尽量与后端表 / 接口保持一致（金额为 number，接口层再按后端口径转 string）。
 */

/** 费用科目（t_car_cost_category） */
export interface CostCategory {
  categoryId: string
  costType: number
  categoryName: string
  payMode: number
  sort: number
  createTime: string
}

/** 自有车费用单据（t_car_cost_tabulation） */
export interface CostApply {
  applyId: string
  applyNo: string
  moduleType: number
  waybillId?: string
  waybillNumber?: string
  driverName: string
  vehicleNumber: string
  categoryId?: string
  categoryName?: string
  oilCardNo?: string
  amount: number
  auditStatus: number
  auditRemark?: string
  applyUserId?: string
  applyUserName: string
  attachment?: string
  remark?: string
  createTime: string
}

/** 付款单（t_pay_order + 司机/车辆/货主展示字段） */
export interface PayOrder {
  payOrderId: string
  payOrderNumber: string
  waybillNumber: string
  payOrderType: number
  shipperName: string
  driverName: string
  vehicleNumber: string
  payableTotalAmount: number
  paidTotalAmount: number
  payStatus: number
  auditStatus: number
  payTime?: string
  payBankName?: string
  payAccountName?: string
  payBankAccount?: string
  attachment?: string
  remark?: string
  createTime: string
}

/** 油卡充值申请（t_waybill_oil_card_recharge_apply） */
export interface RechargeApply {
  rechargeApplyId: string
  rechargeApplyNo: string
  waybillNumber?: string
  oilCardId: string
  oilCardNo: string
  driverName: string
  vehicleNumber: string
  amount: number
  auditStatus: number
  auditRemark?: string
  rechargeFlag: number
  rechargeTime?: string
  rechargeAttachment?: string
  verificationFlag: number
  remark?: string
  createTime: string
}

/** 工资填报（t_car_cost_basic_info 工资板块，按运单填报） */
export interface SalaryRow {
  salaryId: string
  waybillId: string
  waybillNumber: string
  month: string
  driverName: string
  vehicleNumber: string
  highSpeedMileage: number
  lowSpeedMileage: number
  gpsMileage: number
  oilConsumption: number
  attendanceDays: number
  basicSalary: number
  commissionSalary: number
  allowance: number
  salaryTotal: number
  confirmFlag: number
  remark?: string
  createTime: string
}

/** 自有车日费用（车辆日报 / 费用日报 明细） */
export interface VehicleDailyRow {
  date: string
  vehicleNumber: string
  driverName: string
  highSpeedMileage: number
  lowSpeedMileage: number
  gpsMileage: number
  oilConsumption: number
  cashCost: number
  oilCost: number
  etcCost: number
  ureaCost: number
  salaryTotal: number
}

/** 提交核算（运单应付） */
export interface WaybillSettleRow {
  waybillId: string
  waybillNumber: string
  shipperName: string
  driverName: string
  vehicleNumber: string
  waybillStatus: number
  payableAmount: number
  paidAmount: number
  settleStatus: number
  payOrderType?: number
  settleTime?: string
  createTime: string
}

/** 收款单（应收核算 / 申请开票 / 应收核销共用） */
export interface ReceiveOrder {
  receiveOrderId: string
  receiveOrderNumber: string
  shipperName: string
  businessDate: string
  accountPeriodDate?: string
  totalAmount: number
  taxPoint: number
  checkStatus: number
  checkAmount?: number
  checkTime?: string
  checkRemark?: string
  checkAttachment?: string
  invoiceStatus: number
  invoiceAmount?: number
  invoiceNo?: string
  invoiceType?: number
  invoiceTime?: string
  verificationFlag: number
  verifiedAmount?: number
  verificationTime?: string
  verificationBankName?: string
  verificationAccountName?: string
  verificationAccountNumber?: string
  verificationSequenceCode?: string
  remark?: string
  createTime: string
}

/** 通用列表查询 */
export interface FinanceListQuery {
  filters: Record<string, unknown>
  status?: string | number
  pageIndex?: number
  pageSize?: number
}

/** 单个对象转 Record 便于表格通用取值 */
export type Row = Record<string, any>
