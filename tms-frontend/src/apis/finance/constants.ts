import type { StatusOption } from '@/components/listpage/type'

/**
 * 自有车费用 / 财务应付应收 模块常量
 *
 * 码值全部对齐后端枚举与参考项目 SmartTMS 常量：
 * - 费用类型 / 支付方式 / 自有车模块类型：`CarCostCategoryTypeEnum` / `CarCostPayModeEnum` / `CarCostModuleTypeEnum`
 * - 审核状态：`AuditStatusEnum`（1 待审核 2 审核通过 3 审核驳回）
 * - 付款单：`PayOrderStatusEnum`（0 未申请 10 未支付 15 付款中 20 已支付 50 已作废）
 * - 收款单：`CheckStatusEnum` / `InvoiceStatusEnum`
 */

/* ============================ 费用类型 ============================ */

/** 费用类型（t_car_cost_category.cost_type） */
export const COST_TYPE = { CASH: 10, OIL: 20, ETC: 30, UREA: 40 } as const

/** 费用类型选项 */
export const COST_TYPE_OPTIONS: StatusOption[] = [
  { value: COST_TYPE.CASH, label: '现金', color: 'var(--el-color-primary)' },
  { value: COST_TYPE.OIL, label: '油费', color: 'var(--el-color-warning)' },
  { value: COST_TYPE.ETC, label: 'ETC', color: 'var(--el-color-success)' },
  { value: COST_TYPE.UREA, label: '尿素', color: 'var(--el-color-info)' }
]

/** 费用科目页签（按费用类型分组） */
export const COST_TYPE_TABS: StatusOption[] = [{ value: 'all', label: '全部' }, ...COST_TYPE_OPTIONS]

/* ============================ 支付方式 ============================ */

/** 支付方式（t_car_cost_category.pay_mode） */
export const PAY_MODE = { CASH: 1, OIL_CARD: 2, ETC_CARD: 3 } as const

/** 支付方式选项 */
export const PAY_MODE_OPTIONS: StatusOption[] = [
  { value: PAY_MODE.CASH, label: '现金' },
  { value: PAY_MODE.OIL_CARD, label: '油卡' },
  { value: PAY_MODE.ETC_CARD, label: 'ETC卡' }
]

/* ============================ 自有车模块类型 ============================ */

/** 自有车模块类型（t_car_cost_tabulation.module_type） */
export const MODULE_TYPE = {
  CASH_RECEIVE: 1,
  OIL_CARD_RECEIVE: 2,
  CASH_PAY: 3,
  OIL_PAY: 4,
  ETC_PAY: 5,
  UREA_PAY: 6
} as const

/** 模块类型选项（费用审核页签） */
export const MODULE_TYPE_OPTIONS: StatusOption[] = [
  { value: MODULE_TYPE.CASH_RECEIVE, label: '现金申请' },
  { value: MODULE_TYPE.OIL_CARD_RECEIVE, label: '油卡充值' },
  { value: MODULE_TYPE.CASH_PAY, label: '现金支出' },
  { value: MODULE_TYPE.OIL_PAY, label: '油费支出' },
  { value: MODULE_TYPE.ETC_PAY, label: 'ETC支出' },
  { value: MODULE_TYPE.UREA_PAY, label: '尿素支出' }
]

/** 模块类型 → 文案 */
export function moduleTypeText(value?: number) {
  return MODULE_TYPE_OPTIONS.find((item) => item.value === value)?.label ?? '—'
}

/** 费用类型 → 文案 */
export function costTypeText(value?: number) {
  return COST_TYPE_OPTIONS.find((item) => item.value === value)?.label ?? '—'
}

/** 支付方式 → 文案 */
export function payModeText(value?: number) {
  return PAY_MODE_OPTIONS.find((item) => item.value === value)?.label ?? '—'
}

/* ============================ 审核状态 ============================ */

/** 审核状态（费用类单据） */
export const AUDIT_STATUS = { WAIT: 1, PASS: 2, REJECT: 3 } as const

/** 审核状态选项 */
export const AUDIT_OPTIONS: StatusOption[] = [
  { value: AUDIT_STATUS.WAIT, label: '待审核', color: 'var(--el-color-warning)' },
  { value: AUDIT_STATUS.PASS, label: '审核通过', color: 'var(--el-color-success)' },
  { value: AUDIT_STATUS.REJECT, label: '审核驳回', color: 'var(--el-color-danger)' }
]

/** 费用审核页签 */
export const AUDIT_TABS: StatusOption[] = [{ value: 'all', label: '全部' }, ...AUDIT_OPTIONS]

/* ============================ 付款状态 ============================ */

/** 付款单状态（t_pay_order.pay_order_status） */
export const PAY_STATUS = { NO_APPLY: 0, NO_PAY: 10, PAYING: 15, PAID: 20, CANCEL: 50 } as const

/** 付款状态选项 */
export const PAY_STATUS_OPTIONS: StatusOption[] = [
  { value: PAY_STATUS.NO_APPLY, label: '未申请' },
  { value: PAY_STATUS.NO_PAY, label: '待付款', color: 'var(--el-color-warning)' },
  { value: PAY_STATUS.PAYING, label: '付款中', color: 'var(--el-color-primary)' },
  { value: PAY_STATUS.PAID, label: '已付款', color: 'var(--el-color-success)' },
  { value: PAY_STATUS.CANCEL, label: '已作废', color: 'var(--el-color-danger)' }
]

/** 应付现金页签 */
export const PAY_STATUS_TABS: StatusOption[] = [{ value: 'all', label: '全部' }, ...PAY_STATUS_OPTIONS]

/** 付款单类型（t_pay_order.pay_order_type） */
export const PAY_ORDER_TYPE = { CASH: 0, OIL_CARD: 10 } as const

/** 付款单类型选项 */
export const PAY_ORDER_TYPE_OPTIONS: StatusOption[] = [
  { value: PAY_ORDER_TYPE.CASH, label: '现金支付' },
  { value: PAY_ORDER_TYPE.OIL_CARD, label: '油卡支付' }
]

/** 付款单类型 → 文案 */
export function payOrderTypeText(value?: number) {
  return PAY_ORDER_TYPE_OPTIONS.find((item) => item.value === value)?.label ?? '—'
}

/* ============================ 油卡充值 ============================ */

/** 是否充值（t_waybill_oil_card_recharge_apply.recharge_flag） */
export const RECHARGE_FLAG = { NO: 0, YES: 1 } as const

/** 充值状态选项 */
export const RECHARGE_OPTIONS: StatusOption[] = [
  { value: RECHARGE_FLAG.NO, label: '待充值', color: 'var(--el-color-warning)' },
  { value: RECHARGE_FLAG.YES, label: '已充值', color: 'var(--el-color-success)' }
]

/* ============================ 应收：核算 / 开票 / 核销 ============================ */

/** 核算（对账）状态（t_receive_order.check_status） */
export const CHECK_STATUS = { WAIT: 1, CHECKED: 2, CANCEL: 3 } as const

/** 核算状态选项 */
export const CHECK_STATUS_OPTIONS: StatusOption[] = [
  { value: CHECK_STATUS.WAIT, label: '待核算', color: 'var(--el-color-warning)' },
  { value: CHECK_STATUS.CHECKED, label: '已核算', color: 'var(--el-color-success)' },
  { value: CHECK_STATUS.CANCEL, label: '已作废', color: 'var(--el-color-danger)' }
]

/** 开票状态（t_receive_order.invoice_status） */
export const INVOICE_STATUS = { WAIT: 1, INVOICED: 2, PORTION: 3, CANCEL: 4 } as const

/** 开票状态选项 */
export const INVOICE_STATUS_OPTIONS: StatusOption[] = [
  { value: INVOICE_STATUS.WAIT, label: '待开票', color: 'var(--el-color-warning)' },
  { value: INVOICE_STATUS.INVOICED, label: '已开票', color: 'var(--el-color-success)' },
  { value: INVOICE_STATUS.PORTION, label: '部分开票', color: 'var(--el-color-primary)' },
  { value: INVOICE_STATUS.CANCEL, label: '作废', color: 'var(--el-color-danger)' }
]

/** 核销状态（t_receive_order.verification_flag） */
export const VERIFY_STATUS = { NO: 0, YES: 1 } as const

/** 核销状态选项 */
export const VERIFY_OPTIONS: StatusOption[] = [
  { value: VERIFY_STATUS.NO, label: '未核销', color: 'var(--el-color-warning)' },
  { value: VERIFY_STATUS.YES, label: '已核销', color: 'var(--el-color-success)' }
]

/** 工资确认状态 */
export const SALARY_CONFIRM = { NO: 0, YES: 1 } as const

/** 工资确认状态选项 */
export const SALARY_CONFIRM_OPTIONS: StatusOption[] = [
  { value: SALARY_CONFIRM.NO, label: '未确认', color: 'var(--el-color-warning)' },
  { value: SALARY_CONFIRM.YES, label: '已确认', color: 'var(--el-color-success)' }
]

/** 发票类型 */
export const INVOICE_TYPE_OPTIONS = [
  { value: 1, label: '增值税专用发票' },
  { value: 2, label: '增值税普通发票' }
] satisfies [StatusOption, ...StatusOption[]]

/** 发票种类 */
export const INVOICE_KIND_OPTIONS = [
  { value: 1, label: '纸质发票' },
  { value: 2, label: '电子发票' }
] satisfies [StatusOption, ...StatusOption[]]

/* ============================ 提交核算 ============================ */

/** 运单核算状态 */
export const SETTLE_STATUS = { UNSUBMITTED: 0, WAIT_PAY: 1, PAID: 2 } as const

/** 核算状态选项 */
export const SETTLE_STATUS_OPTIONS: StatusOption[] = [
  { value: SETTLE_STATUS.UNSUBMITTED, label: '未提交', color: 'var(--el-color-info)' },
  { value: SETTLE_STATUS.WAIT_PAY, label: '待付款', color: 'var(--el-color-warning)' },
  { value: SETTLE_STATUS.PAID, label: '已付款', color: 'var(--el-color-success)' }
]

/** 提交核算页签 */
export const SETTLE_STATUS_TABS: StatusOption[] = [{ value: 'all', label: '全部' }, ...SETTLE_STATUS_OPTIONS]

/** 核算状态 → 文案 */
export function settleStatusText(value?: number) {
  return SETTLE_STATUS_OPTIONS.find((item) => item.value === value)?.label ?? '—'
}

/* ============================ 下拉选项（与本地演示数据一致） ============================ */

/** 司机下拉 */
export const DRIVER_OPTIONS = ['无忌', '张翠山', '成昆', '谢逊', '欧阳锋'].map((name) => ({
  value: name,
  label: name
}))

/** 车辆下拉 */
export const VEHICLE_OPTIONS = ['川GS1022', '川GS1021', '豫A88888', '豫A66666', '陕A12345'].map((plate) => ({
  value: plate,
  label: plate
}))

/** 货主下拉 */
export const SHIPPER_OPTIONS = [
  '成都锦程物流',
  '重庆长江货运',
  '西安丝路供应链',
  '昆明滇运物流',
  '贵阳黔通运输'
].map((name) => ({ value: name, label: name }))

/** 运单下拉（提交核算 / 工资填报用） */
export const WAYBILL_OPTIONS = Array.from({ length: 8 }, (_, index) => {
  const value = `YD202612010${String(index + 1).padStart(2, '0')}`
  return { value, label: value }
})
