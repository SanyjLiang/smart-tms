import type { TagType } from '@wot-ui/ui/components/wd-tag/types'
import type {
  CostType,
  ExpenseScene,
  ExpenseSceneMeta,
  FlowAuditStatus,
  FlowTodo,
  FlowType,
  GoodsUnit,
  ModuleType,
  PathType,
  PayMode,
  PayStatus,
  VoucherType,
  WaybillStatus,
} from './types'
import {
  COST_TYPE,
  FLOW_AUDIT_STATUS,
  FLOW_TYPE,
  GOODS_UNIT,
  MODULE_TYPE,
  PATH_TYPE,
  PAY_MODE,
  PAY_STATUS,
  VOUCHER_TYPE,
  WAYBILL_STATUS,
} from './types'

/** 状态展示元信息：文案 + wd-tag 主题 */
export interface StatusMeta<T = number> {
  value: T
  label: string
  type: TagType
}

/** 运单状态（WaybillStatusEnum） */
export const WAYBILL_STATUS_META: Record<WaybillStatus, StatusMeta<WaybillStatus>> = {
  [WAYBILL_STATUS.WAIT_RECEIVE]: { value: WAYBILL_STATUS.WAIT_RECEIVE, label: '待接单', type: 'warning' },
  [WAYBILL_STATUS.TRANSPORT]: { value: WAYBILL_STATUS.TRANSPORT, label: '运输中', type: 'primary' },
  [WAYBILL_STATUS.COMPLETE]: { value: WAYBILL_STATUS.COMPLETE, label: '运输完成', type: 'success' },
  [WAYBILL_STATUS.CANCEL]: { value: WAYBILL_STATUS.CANCEL, label: '作废', type: 'default' },
}

/** 审批状态（FlowAuditStatusEnum） */
export const FLOW_AUDIT_STATUS_META: Record<FlowAuditStatus, StatusMeta<FlowAuditStatus>> = {
  [FLOW_AUDIT_STATUS.WAIT]: { value: FLOW_AUDIT_STATUS.WAIT, label: '待审核', type: 'warning' },
  [FLOW_AUDIT_STATUS.PROCESSING]: { value: FLOW_AUDIT_STATUS.PROCESSING, label: '审核中', type: 'primary' },
  [FLOW_AUDIT_STATUS.PASS]: { value: FLOW_AUDIT_STATUS.PASS, label: '审核通过', type: 'success' },
  [FLOW_AUDIT_STATUS.REJECT]: { value: FLOW_AUDIT_STATUS.REJECT, label: '审核驳回', type: 'danger' },
  [FLOW_AUDIT_STATUS.CC]: { value: FLOW_AUDIT_STATUS.CC, label: '已抄送', type: 'lightblue' },
  [FLOW_AUDIT_STATUS.CANCEL]: { value: FLOW_AUDIT_STATUS.CANCEL, label: '审核撤销', type: 'default' },
}

/** 费用/付款状态（PayOrderStatusEnum） */
export const PAY_STATUS_META: Record<PayStatus, StatusMeta<PayStatus>> = {
  [PAY_STATUS.NO_APPLY]: { value: PAY_STATUS.NO_APPLY, label: '未申请', type: 'default' },
  [PAY_STATUS.NO_PAY]: { value: PAY_STATUS.NO_PAY, label: '未支付', type: 'warning' },
  [PAY_STATUS.PAID]: { value: PAY_STATUS.PAID, label: '已支付', type: 'success' },
  [PAY_STATUS.PAID_FAIL]: { value: PAY_STATUS.PAID_FAIL, label: '支付失败', type: 'danger' },
  [PAY_STATUS.CANCEL]: { value: PAY_STATUS.CANCEL, label: '作废', type: 'default' },
}

/** 路线类型（PathTypeEnum）：参考移动端用蓝「起」/ 橙「卸」圆标 */
export interface PathTypeMeta {
  value: PathType
  /** 圆标里的单字：起 / 卸 / 提 / 还 */
  short: string
  label: string
  type: TagType
}

export const PATH_TYPE_META: Record<PathType, PathTypeMeta> = {
  [PATH_TYPE.CONTAINER]: { value: PATH_TYPE.CONTAINER, short: '提', label: '提箱地点', type: 'primary' },
  [PATH_TYPE.PLACING]: { value: PATH_TYPE.PLACING, short: '起', label: '装货地点', type: 'primary' },
  [PATH_TYPE.UNLOADING]: { value: PATH_TYPE.UNLOADING, short: '卸', label: '卸货地点', type: 'warning' },
  [PATH_TYPE.RETURN_CONTAINER]: { value: PATH_TYPE.RETURN_CONTAINER, short: '还', label: '还箱地点', type: 'default' },
}

/** 货物单位（GoodsUnitTypeEnum） */
export const GOODS_UNIT_LABEL: Record<GoodsUnit, string> = {
  [GOODS_UNIT.CAR]: '车',
  [GOODS_UNIT.BOX]: '箱',
  [GOODS_UNIT.ITEM]: '件',
  [GOODS_UNIT.TON]: '吨',
}

/** 自有车费用类型（CarCostCategoryTypeEnum） */
export const COST_TYPE_LABEL: Record<CostType, string> = {
  [COST_TYPE.CASH]: '现金',
  [COST_TYPE.OIL]: '油卡',
  [COST_TYPE.ETC]: 'ETC',
  [COST_TYPE.UREA]: '尿素',
}

/** 费用项支付方式（CarCostCategoryPayModeEnum） */
export const PAY_MODE_LABEL: Record<PayMode, string> = {
  [PAY_MODE.CASH]: '现金',
  [PAY_MODE.OIL_CARD]: '油卡',
  [PAY_MODE.ETC_CARD]: 'ETC卡',
}

/** 燃料类型（OilCardFuelTypeEnum）：参考表单展示为「柴油 / 汽油」 */
export const FUEL_TYPE_OPTIONS: Array<{ value: 1 | 2, label: string }> = [
  { value: 1, label: '柴油' },
  { value: 2, label: '汽油' },
]

/** 自有车模块类型（CarCostModuleTypeEnum）：在途费用 6 个页签 */
export const MODULE_TYPE_LABEL: Record<ModuleType, string> = {
  [MODULE_TYPE.CASH_RECEIVE]: '现金申请',
  [MODULE_TYPE.OIL_CARD_RECEIVE]: '油卡充值',
  [MODULE_TYPE.CASH_PAY]: '现金支出',
  [MODULE_TYPE.OIL_PAY]: '油费支出',
  [MODULE_TYPE.ETC_PAY]: 'ETC支出',
  [MODULE_TYPE.UREA_PAY]: '尿素支出',
}

/** 凭证类型（WaybillVoucherTypeEnum） */
export const VOUCHER_TYPE_LABEL: Record<VoucherType, string> = {
  [VOUCHER_TYPE.LOAD]: '装货凭证',
  [VOUCHER_TYPE.UNLOAD]: '卸货凭证',
  [VOUCHER_TYPE.LOAD_CONTAINER]: '装箱凭证',
  [VOUCHER_TYPE.UNLOAD_CONTAINER]: '卸箱凭证',
}

/** 取运单状态元信息 */
export function waybillStatusMeta(status?: number): StatusMeta<number> {
  return (status != null && (WAYBILL_STATUS_META as Record<number, StatusMeta<number>>)[status])
    || { value: status ?? 0, label: '未知', type: 'default' }
}

/** 取审批状态元信息 */
export function auditStatusMeta(status?: number): StatusMeta<number> {
  return (status != null && (FLOW_AUDIT_STATUS_META as Record<number, StatusMeta<number>>)[status])
    || { value: status ?? 0, label: '未知', type: 'default' }
}

/** 取费用状态元信息 */
export function payStatusMeta(status?: number): StatusMeta<number> {
  return (status != null && (PAY_STATUS_META as Record<number, StatusMeta<number>>)[status])
    || { value: status ?? 0, label: '未知', type: 'default' }
}

/**
 * 字典值转文案。
 *
 * 后端字典字段（如油卡品牌）经 DictValueVoSerializer 序列化成数组，
 * 这里统一取第一个 valueName，同时兼容纯字符串。
 */
export function dictValueLabel(value?: unknown): string {
  if (value == null)
    return ''
  if (typeof value === 'string')
    return value
  if (Array.isArray(value)) {
    const first = value[0] as { valueName?: string, desc?: string } | undefined
    return first?.valueName || first?.desc || ''
  }
  if (typeof value === 'object') {
    const item = value as { valueName?: string, desc?: string }
    return item.valueName || item.desc || ''
  }
  return ''
}

export const EXPENSE_SCENES: Record<ExpenseScene, ExpenseSceneMeta> = {
  cash: {
    key: 'cash',
    label: '现金消费',
    kind: 'report',
    costType: COST_TYPE.CASH,
    endpoint: '/driver-cost/add-cash-pay',
    page: 'expense-cash',
    attachmentRequired: true,
    icon: 'i-carbon:money',
    desc: '修车费、违章、住宿、停车等',
  },
  oil: {
    key: 'oil',
    label: '油费',
    kind: 'report',
    costType: COST_TYPE.OIL,
    endpoint: '/driver-cost/add-oil-pay',
    page: 'expense-oil',
    attachmentRequired: false,
    icon: 'i-carbon:gas-station',
    desc: '现金加油 / 油卡加油',
  },
  etc: {
    key: 'etc',
    label: 'ETC',
    kind: 'report',
    costType: COST_TYPE.ETC,
    endpoint: '/driver-cost/add-etc-pay',
    page: 'expense-etc',
    attachmentRequired: true,
    icon: 'i-carbon:road',
    desc: 'ETC 卡支付 / 现金支付',
  },
  urea: {
    key: 'urea',
    label: '尿素',
    kind: 'report',
    costType: COST_TYPE.UREA,
    endpoint: '/driver-cost/add-urea-pay',
    page: 'expense-urea',
    attachmentRequired: true,
    icon: 'i-carbon:chemistry',
    desc: '现金支付 / 油卡支付',
  },
  advance: {
    key: 'advance',
    label: '现金出车款申请',
    kind: 'apply',
    endpoint: '/driver/expense/advance',
    page: 'expense-advance',
    attachmentRequired: false,
    icon: 'i-carbon:wallet',
    desc: '出车前申请现金',
  },
  oilRecharge: {
    key: 'oilRecharge',
    label: '油卡充值申请',
    kind: 'apply',
    endpoint: '/oil-card-recharge/apply',
    page: 'expense-oil-recharge',
    attachmentRequired: true,
    icon: 'i-carbon:purchase',
    desc: '按车辆油卡申请充值额度',
  },
}

/** 费用上报四宫格（手册 4.8.1） */
export const REPORT_SCENES: ExpenseSceneMeta[] = [
  EXPENSE_SCENES.cash,
  EXPENSE_SCENES.oil,
  EXPENSE_SCENES.etc,
  EXPENSE_SCENES.urea,
]

/** 费用申请入口（手册 4.9.1） */
export const APPLY_SCENES: ExpenseSceneMeta[] = [
  EXPENSE_SCENES.advance,
  EXPENSE_SCENES.oilRecharge,
]

/** 在途费用页签（手册 4.3.4 六个页签） */
export const MODULE_TABS: Array<{ key: ModuleType, label: string }> = [
  { key: MODULE_TYPE.CASH_RECEIVE, label: '现金收入' },
  { key: MODULE_TYPE.CASH_PAY, label: '现金支出' },
  { key: MODULE_TYPE.OIL_CARD_RECEIVE, label: '油卡充值' },
  { key: MODULE_TYPE.OIL_PAY, label: '油卡加油' },
  { key: MODULE_TYPE.ETC_PAY, label: 'ETC' },
  { key: MODULE_TYPE.UREA_PAY, label: '尿素' },
]

/** 运单列表页签：运单状态与费用状态两套维度互斥（手册 3.3.1 / 4.3.1） */
export interface WaybillTab {
  key: string
  label: string
  waybillStatus?: WaybillStatus
  payStatus?: PayStatus
}

export const WAYBILL_TABS: WaybillTab[] = [
  { key: 'all', label: '全部' },
  { key: 'waitReceive', label: '待接单', waybillStatus: WAYBILL_STATUS.WAIT_RECEIVE },
  { key: 'transport', label: '运输中', waybillStatus: WAYBILL_STATUS.TRANSPORT },
  { key: 'complete', label: '运输完成', waybillStatus: WAYBILL_STATUS.COMPLETE },
  { key: 'noApply', label: '未申请', payStatus: PAY_STATUS.NO_APPLY },
  { key: 'paid', label: '已支付', payStatus: PAY_STATUS.PAID },
  { key: 'cancel', label: '作废', waybillStatus: WAYBILL_STATUS.CANCEL },
]

/** 流程类型文案（FLOW_TYPE_ENUM） */
export const FLOW_TYPE_LABEL: Record<FlowType, string> = {
  [FLOW_TYPE.WAYBILL]: '运单审批',
  [FLOW_TYPE.OIL_CARD]: '油卡审批',
  [FLOW_TYPE.PAY]: '应付审批',
  [FLOW_TYPE.RECEIVE]: '应收审批',
}

/**
 * 审批类型（原型 approval-list 筛选抽屉的 4 个标签）。
 *
 * 后端 `flow_name` 就是这 4 个中文文案（评审 4.1：没有枚举，只能按文案归类），
 * 所以筛选值直接用文案，与后端返回同源，避免再造一套码值。
 */
export const APPROVAL_TYPES: Array<{ label: string, flowType: FlowType }> = [
  { label: '运单调度审核', flowType: FLOW_TYPE.WAYBILL },
  { label: '油卡充值审核', flowType: FLOW_TYPE.OIL_CARD },
  { label: '付款审核', flowType: FLOW_TYPE.PAY },
  { label: '收款审核', flowType: FLOW_TYPE.RECEIVE },
]

/**
 * 审批卡片字段行（原型：不同审批类型的卡片行不一样）。
 *
 * 后端 `WaitFlowDTO` 现在只给 9 个字段，原型要的「金额 / 油卡号 / 客户简称 / 处理人」
 * 都还没下发（评审 P0-1），缺失值统一渲染 `--`，卡片结构与原型保持一一对应。
 */
export function approvalFields(row: FlowTodo): Array<{ label: string, value?: string | number | null }> {
  if (row.summary?.length)
    return [...row.summary, ...(row.currentHandler ? [{ label: '当前处理人', value: row.currentHandler }] : [])]
  const text = (value?: string | number | null) => (value === undefined || value === null || value === '' ? '--' : value)
  switch (row.flowType) {
    case FLOW_TYPE.OIL_CARD:
      return [
        { label: '油卡号', value: text(row.oilCardNo) },
        { label: '运单号', value: text(row.waybillNumber) },
        { label: '充值金额', value: text(row.amount) },
        { label: '司机', value: text(row.driverName) },
        { label: '车辆', value: text(row.vehicleNumber) },
        { label: '当前处理人', value: text(row.currentHandler ?? row.currentTaskName) },
      ]
    case FLOW_TYPE.PAY:
      return [
        { label: '付款金额', value: text(row.amount) },
        { label: '司机', value: text(row.driverName) },
        { label: '车辆', value: text(row.vehicleNumber) },
        { label: '当前处理人', value: text(row.currentHandler ?? row.currentTaskName) },
      ]
    case FLOW_TYPE.RECEIVE:
      return [
        { label: '收款金额', value: text(row.amount) },
        { label: '客户简称', value: text(row.customerShortName) },
        { label: '当前处理人', value: text(row.currentHandler ?? row.currentTaskName) },
      ]
    default:
      return [
        { label: '运单号', value: text(row.waybillNumber) },
        { label: '货主简称', value: text(row.shortName) },
        { label: '司机', value: text(row.driverName) },
        { label: '车辆', value: text(row.vehicleNumber) },
        { label: '当前处理人', value: text(row.currentHandler ?? row.currentTaskName) },
      ]
  }
}

/** 支付方式选项（功能清单：ETC/油费/尿素都分「卡支付 / 现金支付」两种） */
export const PAY_MODE_OPTIONS: Array<{ value: PayMode, label: string }> = [
  { value: PAY_MODE.CASH, label: '现金支付' },
  { value: PAY_MODE.OIL_CARD, label: '油卡支付' },
  { value: PAY_MODE.ETC_CARD, label: 'ETC 卡支付' },
]
