import { createLocalTable, createNo, nowText, slicePage } from '@/utils/local-store'
import {
  AUDIT_STATUS,
  CHECK_STATUS,
  COST_TYPE,
  INVOICE_STATUS,
  MODULE_TYPE,
  PAY_MODE,
  PAY_ORDER_TYPE,
  PAY_STATUS,
  RECHARGE_FLAG,
  SALARY_CONFIRM,
  VERIFY_STATUS
} from './constants'
import type {
  CostApply,
  CostCategory,
  FinanceListQuery,
  PayOrder,
  ReceiveOrder,
  RechargeApply,
  SalaryRow,
  VehicleDailyRow,
  WaybillSettleRow
} from './type'

/**
 * 自有车费用 / 财务应付应收 本地联调数据层
 *
 * 说明：
 * - 后端目前只开放了 `GET /cost/query-categories`、`GET /oil/query-card-names`、
 *   `POST /waybill/payable-settle`、`POST /waybill/oil-card-recharge`、`POST /flow/audit`
 *   等少量接口，列表/单据主数据还没开放，因此这里用 localStorage 承载演示数据，
 *   并把「审核 → 应付 → 付款/充值」「核算 → 开票 → 核销」串成一条可点的链路。
 * - 接口就绪后把本文件的函数替换为 `@/apis/finance/api` 调用即可，页面不用改。
 */

/* ============================ 示例数据 ============================ */

const VEHICLES = ['川GS1022', '川GS1021', '豫A88888', '豫A66666', '陕A12345'] as const
const DRIVERS = ['无忌', '张翠山', '成昆', '谢逊', '欧阳锋'] as const
const SHIPPERS = ['成都锦程物流', '重庆长江货运', '西安丝路供应链', '昆明滇运物流', '贵阳黔通运输'] as const
const WAYBILLS = ['YD20261201001', 'YD20261201002', 'YD20261202003', 'YD20261202004', 'YD20261203005'] as const
const OPERATORS = ['admin', 'caiwu', 'diaodu', 'kefu'] as const

function cycle<T>(values: readonly [T, ...T[]], index: number): T {
  return values[index % values.length] ?? values[0]
}

const categorySeed = (): CostCategory[] => [
  { categoryId: 'CC1001', costType: COST_TYPE.CASH, categoryName: '停车费', payMode: PAY_MODE.CASH, sort: 10, createTime: '2026-11-20 09:10:00' },
  { categoryId: 'CC1002', costType: COST_TYPE.CASH, categoryName: '过路费', payMode: PAY_MODE.CASH, sort: 20, createTime: '2026-11-20 09:11:00' },
  { categoryId: 'CC1003', costType: COST_TYPE.CASH, categoryName: '洗车费', payMode: PAY_MODE.CASH, sort: 30, createTime: '2026-11-20 09:12:00' },
  { categoryId: 'CC1004', costType: COST_TYPE.CASH, categoryName: '维修费', payMode: PAY_MODE.CASH, sort: 40, createTime: '2026-11-20 09:13:00' },
  { categoryId: 'CC2001', costType: COST_TYPE.OIL, categoryName: '柴油加油费', payMode: PAY_MODE.OIL_CARD, sort: 10, createTime: '2026-11-21 10:00:00' },
  { categoryId: 'CC2002', costType: COST_TYPE.OIL, categoryName: '汽油加油费', payMode: PAY_MODE.OIL_CARD, sort: 20, createTime: '2026-11-21 10:01:00' },
  { categoryId: 'CC2003', costType: COST_TYPE.OIL, categoryName: '现金加油', payMode: PAY_MODE.CASH, sort: 30, createTime: '2026-11-21 10:02:00' },
  { categoryId: 'CC3001', costType: COST_TYPE.ETC, categoryName: 'ETC通行费', payMode: PAY_MODE.ETC_CARD, sort: 10, createTime: '2026-11-22 11:00:00' },
  { categoryId: 'CC3002', costType: COST_TYPE.ETC, categoryName: 'ETC服务费', payMode: PAY_MODE.CASH, sort: 20, createTime: '2026-11-22 11:01:00' },
  { categoryId: 'CC4001', costType: COST_TYPE.UREA, categoryName: '车用尿素液', payMode: PAY_MODE.OIL_CARD, sort: 10, createTime: '2026-11-23 12:00:00' },
  { categoryId: 'CC4002', costType: COST_TYPE.UREA, categoryName: '尿素加注服务', payMode: PAY_MODE.CASH, sort: 20, createTime: '2026-11-23 12:01:00' }
]

const costApplySeed = (): CostApply[] => {
  const rows: CostApply[] = []
  const push = (
    index: number,
    moduleType: number,
    amount: number,
    auditStatus: number,
    overrides: Partial<CostApply> = {}
  ) => {
    const vehicle = cycle(VEHICLES, index)
    const driver = cycle(DRIVERS, index)
    const waybillNumber = index % 4 === 3 ? '' : cycle(WAYBILLS, index)
    rows.push({
      applyId: `CA${String(10001 + index)}`,
      applyNo: `FY${String(2026120001 + index)}`,
      moduleType,
      waybillId: waybillNumber ? `WB${String(9001 + index)}` : '',
      waybillNumber,
      driverName: driver,
      vehicleNumber: vehicle,
      categoryId: '',
      categoryName: '',
      oilCardNo: moduleType === MODULE_TYPE.OIL_CARD_RECEIVE || moduleType === MODULE_TYPE.OIL_PAY ? '6100123456' : '',
      amount,
      auditStatus,
      auditRemark: auditStatus === AUDIT_STATUS.REJECT ? '票据不清晰，请重新提交' : '',
      applyUserId: String(300 + index),
      applyUserName: cycle(OPERATORS, index),
      remark: index % 3 === 0 ? '高速服务区发生' : '',
      createTime: `2026-12-${String(1 + (index % 6)).padStart(2, '0')} ${String(8 + (index % 9)).padStart(2, '0')}:${String(10 + index).padStart(2, '0')}:00`,
      ...overrides
    })
  }
  // 6 种单据各若干条，状态覆盖待审核 / 通过 / 驳回
  push(0, MODULE_TYPE.CASH_RECEIVE, 800, AUDIT_STATUS.WAIT)
  push(1, MODULE_TYPE.CASH_RECEIVE, 1200, AUDIT_STATUS.PASS)
  push(2, MODULE_TYPE.OIL_CARD_RECEIVE, 3000, AUDIT_STATUS.WAIT)
  push(3, MODULE_TYPE.OIL_CARD_RECEIVE, 2500, AUDIT_STATUS.PASS)
  push(4, MODULE_TYPE.CASH_PAY, 320, AUDIT_STATUS.WAIT, { categoryId: 'CC1001', categoryName: '停车费' })
  push(5, MODULE_TYPE.CASH_PAY, 460, AUDIT_STATUS.PASS, { categoryId: 'CC1002', categoryName: '过路费' })
  push(6, MODULE_TYPE.CASH_PAY, 150, AUDIT_STATUS.REJECT, { categoryId: 'CC1003', categoryName: '洗车费' })
  push(7, MODULE_TYPE.CASH_PAY, 980, AUDIT_STATUS.WAIT, { categoryId: 'CC1004', categoryName: '维修费' })
  push(8, MODULE_TYPE.OIL_PAY, 1860, AUDIT_STATUS.PASS, { categoryId: 'CC2001', categoryName: '柴油加油费' })
  push(9, MODULE_TYPE.OIL_PAY, 720, AUDIT_STATUS.WAIT, { categoryId: 'CC2002', categoryName: '汽油加油费' })
  push(10, MODULE_TYPE.OIL_PAY, 430, AUDIT_STATUS.REJECT, { categoryId: 'CC2003', categoryName: '现金加油' })
  push(11, MODULE_TYPE.OIL_PAY, 1250, AUDIT_STATUS.PASS, { categoryId: 'CC2001', categoryName: '柴油加油费' })
  push(12, MODULE_TYPE.ETC_PAY, 610, AUDIT_STATUS.WAIT, { categoryId: 'CC3001', categoryName: 'ETC通行费' })
  push(13, MODULE_TYPE.ETC_PAY, 305, AUDIT_STATUS.PASS, { categoryId: 'CC3001', categoryName: 'ETC通行费' })
  push(14, MODULE_TYPE.ETC_PAY, 88, AUDIT_STATUS.WAIT, { categoryId: 'CC3002', categoryName: 'ETC服务费' })
  push(15, MODULE_TYPE.UREA_PAY, 240, AUDIT_STATUS.PASS, { categoryId: 'CC4001', categoryName: '车用尿素液' })
  push(16, MODULE_TYPE.UREA_PAY, 120, AUDIT_STATUS.WAIT, { categoryId: 'CC4002', categoryName: '尿素加注服务' })
  push(17, MODULE_TYPE.UREA_PAY, 360, AUDIT_STATUS.REJECT, { categoryId: 'CC4001', categoryName: '车用尿素液' })
  return rows
}

const payOrderSeed = (): PayOrder[] => {
  const rows: PayOrder[] = []
  const samples = [
    [800, PAY_STATUS.NO_PAY], [1200, PAY_STATUS.PAID], [3000, PAY_STATUS.PAYING],
    [2500, PAY_STATUS.NO_PAY], [460, PAY_STATUS.CANCEL], [1860, PAY_STATUS.PAID]
  ] as const
  for (const [index, [amount, payStatus]] of samples.entries()) {
    const paid = payStatus === PAY_STATUS.PAID ? amount : 0
    rows.push({
      payOrderId: `PO${String(50001 + index)}`,
      payOrderNumber: `FK${String(2026120001 + index)}`,
      waybillNumber: index % 3 === 2 ? '' : cycle(WAYBILLS, index),
      payOrderType: index % 2 === 0 ? PAY_ORDER_TYPE.CASH : PAY_ORDER_TYPE.OIL_CARD,
      shipperName: cycle(SHIPPERS, index),
      driverName: cycle(DRIVERS, index),
      vehicleNumber: cycle(VEHICLES, index),
      payableTotalAmount: amount,
      paidTotalAmount: paid,
      payStatus,
      auditStatus: AUDIT_STATUS.PASS,
      payTime: payStatus === PAY_STATUS.PAID ? `2026-12-0${index + 1} 15:20:00` : '',
      payBankName: payStatus === PAY_STATUS.PAID ? '中国工商银行成都分行' : '',
      payAccountName: payStatus === PAY_STATUS.PAID ? cycle(DRIVERS, index) : '',
      payBankAccount: payStatus === PAY_STATUS.PAID ? '622202020202020' + index : '',
      remark: index === 4 ? '重复申请，已作废' : '',
      createTime: `2026-12-0${index + 1} 10:0${index}:00`
    })
  }
  return rows
}

const rechargeApplySeed = (): RechargeApply[] => {
  const rows: RechargeApply[] = []
  const samples = [
    [1000, AUDIT_STATUS.WAIT, RECHARGE_FLAG.NO],
    [1500, AUDIT_STATUS.PASS, RECHARGE_FLAG.NO],
    [2000, AUDIT_STATUS.PASS, RECHARGE_FLAG.YES],
    [1800, AUDIT_STATUS.REJECT, RECHARGE_FLAG.NO],
    [2500, AUDIT_STATUS.WAIT, RECHARGE_FLAG.NO],
    [3200, AUDIT_STATUS.PASS, RECHARGE_FLAG.YES]
  ] as const
  for (const [index, [amount, auditStatus, rechargeFlag]] of samples.entries()) {
    rows.push({
      rechargeApplyId: `RC${String(60001 + index)}`,
      rechargeApplyNo: `CZ${String(2026120001 + index)}`,
      waybillNumber: index % 3 === 2 ? '' : cycle(WAYBILLS, index),
      oilCardId: `OC${String(70001 + index)}`,
      oilCardNo: '610012345' + index,
      driverName: cycle(DRIVERS, index),
      vehicleNumber: cycle(VEHICLES, index),
      amount,
      auditStatus,
      auditRemark: auditStatus === AUDIT_STATUS.REJECT ? '充值金额超出本月预算' : '',
      rechargeFlag,
      rechargeTime: rechargeFlag === RECHARGE_FLAG.YES ? `2026-12-0${index + 1} 16:40:00` : '',
      rechargeAttachment: rechargeFlag === RECHARGE_FLAG.YES ? 'recharge-20261201.png' : '',
      verificationFlag: rechargeFlag === RECHARGE_FLAG.YES ? VERIFY_STATUS.YES : VERIFY_STATUS.NO,
      remark: '',
      createTime: `2026-12-0${index + 1} 09:${String(20 + index).padStart(2, '0')}:00`
    })
  }
  return rows
}

const salarySeed = (): SalaryRow[] => {
  const rows: SalaryRow[] = []
  for (let index = 0; index < 8; index++) {
    const waybillIndex = index
    const waybillNumber = `YD202612010${String(waybillIndex + 1).padStart(2, '0')}`
    const month = '2026-12'
    const high = 210 + waybillIndex * 12
    const low = 46 + waybillIndex * 3
    const basicSalary = 6000 + (waybillIndex % 5) * 300
    const commissionSalary = 1200 + (waybillIndex % 5) * 260
    const allowance = 400 + (waybillIndex % 5) * 50
    rows.push({
      salaryId: `SL${month.replace('-', '')}${String(waybillIndex + 1).padStart(2, '0')}`,
      waybillId: `WB${String(9001 + waybillIndex)}`,
      waybillNumber,
      month,
      driverName: cycle(DRIVERS, waybillIndex),
      vehicleNumber: cycle(VEHICLES, waybillIndex),
      highSpeedMileage: high,
      lowSpeedMileage: low,
      gpsMileage: high + low + 6,
      oilConsumption: Number(((high + low) * 0.31).toFixed(2)),
      attendanceDays: 26 - (waybillIndex % 3),
      basicSalary,
      commissionSalary,
      allowance,
      salaryTotal: basicSalary + commissionSalary + allowance,
      confirmFlag: waybillIndex % 2 === 0 ? SALARY_CONFIRM.YES : SALARY_CONFIRM.NO,
      remark: '',
      createTime: `${month}-28 17:00:00`
    })
  }
  return rows
}

const vehicleDailySeed = (): VehicleDailyRow[] => {
  const rows: VehicleDailyRow[] = []
  for (let dateIndex = 0; dateIndex < 6; dateIndex++) {
    for (const [index, vehicleNumber] of VEHICLES.entries()) {
      const high = 210 + dateIndex * 12 + index * 8
      const low = 46 + dateIndex * 3 + index * 2
      rows.push({
        date: `2026-12-${String(dateIndex + 1).padStart(2, '0')}`,
        vehicleNumber,
        driverName: cycle(DRIVERS, index),
        highSpeedMileage: high,
        lowSpeedMileage: low,
        gpsMileage: high + low + 6,
        oilConsumption: Number((((high + low) * 0.31).toFixed(2))),
        cashCost: 120 + dateIndex * 10 + index * 15,
        oilCost: 480 + dateIndex * 20 + index * 25,
        etcCost: 96 + dateIndex * 6 + index * 4,
        ureaCost: 24 + index * 2,
        salaryTotal: 300 + index * 25 + dateIndex * 5
      })
    }
  }
  return rows
}

const waybillSeed = (): WaybillSettleRow[] => {
  const rows: WaybillSettleRow[] = []
  const samples = [
    [2680, 0], [3120, 1], [1890, 2], [4250, 0], [2360, 2], [1580, 1], [5200, 0], [1980, 2]
  ] as const
  for (const [index, [amount, settleStatus]] of samples.entries()) {
    rows.push({
      waybillId: `WB${String(9001 + index)}`,
      waybillNumber: `YD202612010${String(index + 1).padStart(2, '0')}`,
      shipperName: cycle(SHIPPERS, index),
      driverName: cycle(DRIVERS, index),
      vehicleNumber: cycle(VEHICLES, index),
      waybillStatus: 30,
      payableAmount: amount,
      paidAmount: settleStatus === 2 ? amount : 0,
      settleStatus,
      payOrderType: settleStatus === 0 ? undefined : index % 2 === 0 ? PAY_ORDER_TYPE.CASH : PAY_ORDER_TYPE.OIL_CARD,
      settleTime: settleStatus === 0 ? '' : `2026-12-0${(index % 6) + 1} 14:30:00`,
      createTime: `2026-12-0${(index % 6) + 1} 08:30:00`
    })
  }
  return rows
}

const receiveOrderSeed = (): ReceiveOrder[] => {
  const rows: ReceiveOrder[] = []
  const samples = [
    [12600, CHECK_STATUS.CHECKED, INVOICE_STATUS.INVOICED, VERIFY_STATUS.YES],
    [9800, CHECK_STATUS.WAIT, INVOICE_STATUS.WAIT, VERIFY_STATUS.NO],
    [15600, CHECK_STATUS.CHECKED, INVOICE_STATUS.PORTION, VERIFY_STATUS.YES],
    [7300, CHECK_STATUS.WAIT, INVOICE_STATUS.WAIT, VERIFY_STATUS.NO],
    [22400, CHECK_STATUS.CHECKED, INVOICE_STATUS.INVOICED, VERIFY_STATUS.NO],
    [5400, CHECK_STATUS.WAIT, INVOICE_STATUS.WAIT, VERIFY_STATUS.NO],
    [18900, CHECK_STATUS.CHECKED, INVOICE_STATUS.INVOICED, VERIFY_STATUS.YES],
    [11200, CHECK_STATUS.CHECKED, INVOICE_STATUS.PORTION, VERIFY_STATUS.NO],
    [8600, CHECK_STATUS.CANCEL, INVOICE_STATUS.CANCEL, VERIFY_STATUS.NO],
    [30500, CHECK_STATUS.WAIT, INVOICE_STATUS.WAIT, VERIFY_STATUS.NO]
  ] as const
  for (const [index, [amount, checkStatus, invoiceStatus, verificationFlag]] of samples.entries()) {
    const checkAmount = checkStatus === CHECK_STATUS.CHECKED ? amount : undefined
    const invoiceAmount = invoiceStatus === INVOICE_STATUS.INVOICED
      ? amount
      : invoiceStatus === INVOICE_STATUS.PORTION ? Math.round(amount / 2) : undefined
    rows.push({
      receiveOrderId: `RO${String(80001 + index)}`,
      receiveOrderNumber: `SK${String(2026120001 + index)}`,
      shipperName: cycle(SHIPPERS, index),
      businessDate: `2026-11-${String(20 + index).padStart(2, '0')}`,
      accountPeriodDate: '2026-12-10',
      totalAmount: amount,
      taxPoint: 9,
      checkStatus,
      checkAmount,
      checkTime: checkStatus === CHECK_STATUS.CHECKED ? `2026-12-0${(index % 6) + 1} 11:00:00` : undefined,
      checkRemark: '',
      invoiceStatus,
      invoiceAmount,
      invoiceNo: invoiceAmount ? `FP202612000${index}` : undefined,
      invoiceType: invoiceAmount ? 1 : undefined,
      invoiceTime: invoiceAmount ? `2026-12-0${(index % 6) + 1} 15:00:00` : undefined,
      verificationFlag,
      verifiedAmount: verificationFlag === VERIFY_STATUS.YES ? amount : 0,
      verificationTime: verificationFlag === VERIFY_STATUS.YES ? `2026-12-0${(index % 6) + 1} 16:20:00` : undefined,
      remark: '',
      createTime: `2026-11-${String(20 + index).padStart(2, '0')} 09:00:00`
    })
  }
  return rows
}

/* ============================ 本地表 ============================ */

const categories = createLocalTable<CostCategory>('tms:finance:category:v1', categorySeed)
const costApplies = createLocalTable<CostApply>('tms:finance:cost-apply:v1', costApplySeed)
const payOrders = createLocalTable<PayOrder>('tms:finance:pay-order:v1', payOrderSeed)
const rechargeApplies = createLocalTable<RechargeApply>('tms:finance:recharge:v1', rechargeApplySeed)
const salaries = createLocalTable<SalaryRow>('tms:finance:salary:v1', salarySeed)
const vehicleDaily = createLocalTable<VehicleDailyRow>('tms:finance:vehicle-daily:v1', vehicleDailySeed)
const waybills = createLocalTable<WaybillSettleRow>('tms:finance:waybill:v1', waybillSeed)
const receiveOrders = createLocalTable<ReceiveOrder>('tms:finance:receive-order:v1', receiveOrderSeed)

/** 清空并恢复所有费用/财务示例数据（测试与「重置演示数据」用） */
export function resetFinanceData() {
  categories.reset()
  costApplies.reset()
  payOrders.reset()
  rechargeApplies.reset()
  salaries.reset()
  vehicleDaily.reset()
  waybills.reset()
  receiveOrders.reset()
}

/* ============================ 查询工具 ============================ */

function text(value: unknown) {
  return String(value ?? '').toLowerCase()
}

function matchKeyword<T extends object>(row: T, keyword: string, keys: string[]) {
  if (!keyword) return true
  const lower = keyword.toLowerCase()
  const record = row as Record<string, unknown>
  return keys.some((key) => text(record[key]).includes(lower))
}

/** 日期范围过滤：range 为 ['YYYY-MM-DD','YYYY-MM-DD'] 或空 */
function matchDate(value: string | undefined, range: unknown) {
  if (!Array.isArray(range) || range.length !== 2 || !range[0] || !range[1]) return true
  if (!value) return false
  const day = String(value).slice(0, 10)
  return day >= String(range[0]) && day <= String(range[1])
}

function filterStatus(rows: Record<string, any>[], status: unknown, key: string) {
  if (status === undefined || status === 'all' || status === '') return rows
  return rows.filter((row) => String(row[key]) === String(status))
}

function sortDesc(rows: Record<string, any>[], key: string) {
  return [...rows].sort((a, b) => String(b[key] ?? '').localeCompare(String(a[key] ?? '')))
}

/* ============================ 费用科目 ============================ */

export async function listCategories(query: FinanceListQuery) {
  const keyword = String(query.filters.keyword ?? '').trim()
  const payMode = query.filters.payMode
  const rows = filterStatus(categories.all(), query.status, 'costType')
    .filter((row) => matchKeyword(row, keyword, ['categoryName', 'categoryId']))
    .filter((row) => payMode === undefined || payMode === '' || String(row.payMode) === String(payMode))
    .sort((a, b) => a.costType - b.costType || a.sort - b.sort)
  return slicePage(rows, query.pageIndex, query.pageSize)
}

export async function saveCategory(draft: Record<string, unknown>, id?: string) {
  const name = String(draft.categoryName ?? '').trim()
  if (!name) throw new Error('请输入费用科目名称')
  const duplicated = categories
    .all()
    .some((row) => row.categoryName === name && row.costType === Number(draft.costType) && row.categoryId !== id)
  if (duplicated) throw new Error('同一费用类型下已存在同名科目')
  if (id) {
    const current = categories.all().find((row) => row.categoryId === id)
    if (!current) throw new Error('费用科目不存在或已被删除')
    categories.update(
      {
        ...current,
        categoryName: name,
        costType: Number(draft.costType ?? current.costType),
        payMode: Number(draft.payMode ?? current.payMode),
        sort: Number(draft.sort ?? current.sort)
      },
      'categoryId'
    )
    return id
  }
  const created: CostCategory = {
    categoryId: createNo('CC'),
    categoryName: name,
    costType: Number(draft.costType ?? COST_TYPE.CASH),
    payMode: Number(draft.payMode ?? PAY_MODE.CASH),
    sort: Number(draft.sort ?? 10),
    createTime: nowText()
  }
  categories.insert(created)
  return created.categoryId
}

export async function removeCategories(ids: string[]) {
  categories.remove(ids, 'categoryId')
}

/* ============================ 费用审核 ============================ */

export async function listCostApplies(query: FinanceListQuery) {
  const filters = query.filters
  const keyword = String(filters.keyword ?? '').trim()
  const moduleType = filters.moduleType
  const driverName = String(filters.driverName ?? '')
  const vehicleNumber = String(filters.vehicleNumber ?? '')
  const categoryName = String(filters.categoryName ?? '')
  const rows = filterStatus(costApplies.all(), query.status, 'auditStatus')
    .filter((row) => matchKeyword(row, keyword, ['applyNo', 'driverName', 'vehicleNumber', 'waybillNumber', 'applyUserName']))
    .filter((row) => moduleType === undefined || moduleType === '' || String(row.moduleType) === String(moduleType))
    .filter((row) => !driverName || row.driverName === driverName)
    .filter((row) => !vehicleNumber || row.vehicleNumber === vehicleNumber)
    .filter((row) => !categoryName || row.categoryName === categoryName)
    .filter((row) => matchDate(row.createTime, filters.dateRange))
  return slicePage(sortDesc(rows, 'createTime'), query.pageIndex, query.pageSize)
}

/**
 * 审核费用单据（联调 `POST /flow/audit` 的本地等价实现）
 * 审核通过后：
 * - 现金申请/现金支出 → 生成待付款的应付现金单
 * - 油卡充值 → 生成待充值的应付油卡单
 */
export async function reviewCostApply(ids: string[], pass: boolean, remark = '') {
  const targets = costApplies.all().filter((row) => ids.includes(row.applyId) && row.auditStatus === AUDIT_STATUS.WAIT)
  if (!targets.length) throw new Error('只有待审核的单据可以审核')
  const next = costApplies.all().map((row) =>
    ids.includes(row.applyId) && row.auditStatus === AUDIT_STATUS.WAIT
      ? { ...row, auditStatus: pass ? AUDIT_STATUS.PASS : AUDIT_STATUS.REJECT, auditRemark: remark }
      : row
  )
  costApplies.replace(next)
  if (pass) {
    for (const apply of targets) ensureFollowUpOrder(apply)
  }
  return targets.length
}

/** 审核通过后的下游单据（应付现金 / 应付油卡） */
function ensureFollowUpOrder(apply: CostApply) {
  if (apply.moduleType === MODULE_TYPE.CASH_RECEIVE || apply.moduleType === MODULE_TYPE.CASH_PAY) {
    const exists = payOrders
      .all()
      .some((row) => row.remark?.includes(`来源费用单 ${apply.applyNo}`) && row.payStatus !== PAY_STATUS.CANCEL)
    if (exists) return
    payOrders.insert({
      payOrderId: createNo('PO'),
      payOrderNumber: createNo('FK'),
      waybillNumber: apply.waybillNumber ?? '',
      payOrderType: PAY_ORDER_TYPE.CASH,
      shipperName: SHIPPERS[0],
      driverName: apply.driverName,
      vehicleNumber: apply.vehicleNumber,
      payableTotalAmount: apply.amount,
      paidTotalAmount: 0,
      payStatus: PAY_STATUS.NO_PAY,
      auditStatus: AUDIT_STATUS.PASS,
      remark: `来源费用单 ${apply.applyNo}`,
      createTime: nowText()
    })
    return
  }
  if (apply.moduleType === MODULE_TYPE.OIL_CARD_RECEIVE) {
    const exists = rechargeApplies
      .all()
      .some((row) => row.remark?.includes(`来源费用单 ${apply.applyNo}`))
    if (exists) return
    rechargeApplies.insert({
      rechargeApplyId: createNo('RC'),
      rechargeApplyNo: createNo('CZ'),
      waybillNumber: apply.waybillNumber ?? '',
      oilCardId: '',
      oilCardNo: apply.oilCardNo || '6100123456',
      driverName: apply.driverName,
      vehicleNumber: apply.vehicleNumber,
      amount: apply.amount,
      auditStatus: AUDIT_STATUS.PASS,
      rechargeFlag: RECHARGE_FLAG.NO,
      verificationFlag: VERIFY_STATUS.NO,
      remark: `来源费用单 ${apply.applyNo}`,
      createTime: nowText()
    })
  }
}

/* ============================ 应付现金 ============================ */

export async function listPayOrders(query: FinanceListQuery) {
  const filters = query.filters
  const keyword = String(filters.keyword ?? '').trim()
  const payOrderType = filters.payOrderType
  const driverName = String(filters.driverName ?? '')
  const shipperName = String(filters.shipperName ?? '')
  const rows = filterStatus(payOrders.all(), query.status, 'payStatus')
    .filter((row) => matchKeyword(row, keyword, ['payOrderNumber', 'waybillNumber', 'driverName', 'vehicleNumber', 'shipperName']))
    .filter((row) => payOrderType === undefined || payOrderType === '' || String(row.payOrderType) === String(payOrderType))
    .filter((row) => !driverName || row.driverName === driverName)
    .filter((row) => !shipperName || row.shipperName === shipperName)
    .filter((row) => matchDate(row.createTime, filters.dateRange))
  return slicePage(sortDesc(rows, 'createTime'), query.pageIndex, query.pageSize)
}

/** 付款（应付现金 → 已付款） */
export async function payPayOrder(
  id: string,
  payload: { payBankName: string; payAccountName: string; payBankAccount: string; payTime: string; remark?: string }
) {
  const current = payOrders.all().find((row) => row.payOrderId === id)
  if (!current) throw new Error('付款单不存在或已被删除')
  if (current.payStatus === PAY_STATUS.PAID) throw new Error('该付款单已付款')
  if (current.payStatus === PAY_STATUS.CANCEL) throw new Error('已作废的付款单不能付款')
  payOrders.update(
    {
      ...current,
      payStatus: PAY_STATUS.PAID,
      paidTotalAmount: current.payableTotalAmount,
      payTime: payload.payTime,
      payBankName: payload.payBankName,
      payAccountName: payload.payAccountName,
      payBankAccount: payload.payBankAccount,
      remark: payload.remark ?? current.remark
    },
    'payOrderId'
  )
  // 回写运单结算状态
  const waybill = waybills
    .all()
    .find((row) => row.waybillNumber === current.waybillNumber && row.settleStatus !== 0)
  if (waybill) {
    waybills.update({ ...waybill, paidAmount: current.payableTotalAmount, settleStatus: 2 }, 'waybillId')
  }
}

/** 作废付款单 */
export async function cancelPayOrder(id: string) {
  const current = payOrders.all().find((row) => row.payOrderId === id)
  if (!current) throw new Error('付款单不存在')
  if (current.payStatus === PAY_STATUS.PAID) throw new Error('已付款的付款单不能作废')
  payOrders.update({ ...current, payStatus: PAY_STATUS.CANCEL }, 'payOrderId')
}

/* ============================ 付款记录（/payable/payment） ============================ */

/**
 * 付款流水视图
 *
 * `/payable/payment` 在后端是「本模块公用接口」分组（t_pay_order_payment 等），
 * 前端以付款记录页面承载：从应付单派生付款信息，提供流水查询与待付款单据的付款入口。
 */
export interface PaymentRecord {
  paymentId: string
  payOrderId: string
  payOrderNumber: string
  waybillNumber: string
  shipperName: string
  driverName: string
  vehicleNumber: string
  payableTotalAmount: number
  paidTotalAmount: number
  payStatus: number
  payTime?: string
  payBankName?: string
  payAccountName?: string
  payBankAccount?: string
  remark?: string
  createTime: string
}

function toPaymentRecord(row: PayOrder): PaymentRecord {
  return {
    paymentId: `PAY-${row.payOrderId}`,
    payOrderId: row.payOrderId,
    payOrderNumber: row.payOrderNumber,
    waybillNumber: row.waybillNumber,
    shipperName: row.shipperName,
    driverName: row.driverName,
    vehicleNumber: row.vehicleNumber,
    payableTotalAmount: row.payableTotalAmount,
    paidTotalAmount: row.paidTotalAmount,
    payStatus: row.payStatus,
    payTime: row.payTime,
    payBankName: row.payBankName,
    payAccountName: row.payAccountName,
    payBankAccount: row.payBankAccount,
    remark: row.remark,
    createTime: row.createTime
  }
}

/** 付款记录列表：支持状态标签页、关键字、付款银行与时间范围筛选 */
export async function listPaymentRecords(query: FinanceListQuery) {
  const filters = query.filters
  const keyword = String(filters.keyword ?? '').trim()
  const payBankName = String(filters.payBankName ?? '').trim()
  const rows = (filterStatus(payOrders.all(), query.status, 'payStatus') as PayOrder[])
    .filter((row) =>
      matchKeyword(row, keyword, ['payOrderNumber', 'waybillNumber', 'driverName', 'vehicleNumber', 'shipperName'])
    )
    .filter((row) => !payBankName || String(row.payBankName ?? '').includes(payBankName))
    .filter((row) => matchDate(row.payTime || row.createTime, filters.dateRange))
    .map(toPaymentRecord)
    .sort((a, b) => String(b.payTime ?? b.createTime).localeCompare(String(a.payTime ?? a.createTime)))
  return slicePage(rows, query.pageIndex, query.pageSize)
}

/** 付款概览：待付 / 付款中 / 已付金额 */
export function paymentStats() {
  const rows = payOrders.all()
  const waiting = rows.filter((row) => row.payStatus === PAY_STATUS.NO_PAY)
  const paying = rows.filter((row) => row.payStatus === PAY_STATUS.PAYING)
  const paid = rows.filter((row) => row.payStatus === PAY_STATUS.PAID)
  return {
    waitingCount: waiting.length,
    payingCount: paying.length,
    paidCount: paid.length,
    waitingAmount: waiting.reduce((sum, row) => sum + row.payableTotalAmount - row.paidTotalAmount, 0),
    paidAmount: paid.reduce((sum, row) => sum + row.paidTotalAmount, 0)
  }
}

/* ============================ 应付油卡 ============================ */

export async function listRechargeApplies(query: FinanceListQuery) {
  const filters = query.filters
  const keyword = String(filters.keyword ?? '').trim()
  const rechargeFlag = filters.rechargeFlag
  const oilCardNo = String(filters.oilCardNo ?? '')
  const rows = filterStatus(rechargeApplies.all(), query.status, 'auditStatus')
    .filter((row) => matchKeyword(row, keyword, ['rechargeApplyNo', 'oilCardNo', 'driverName', 'vehicleNumber', 'waybillNumber']))
    .filter((row) => rechargeFlag === undefined || rechargeFlag === '' || String(row.rechargeFlag) === String(rechargeFlag))
    .filter((row) => !oilCardNo || row.oilCardNo === oilCardNo)
    .filter((row) => matchDate(row.createTime, filters.dateRange))
  return slicePage(sortDesc(rows, 'createTime'), query.pageIndex, query.pageSize)
}

/** 审核油卡充值申请 */
export async function reviewRechargeApply(id: string, pass: boolean, remark = '') {
  const current = rechargeApplies.all().find((row) => row.rechargeApplyId === id)
  if (!current) throw new Error('充值申请不存在')
  if (current.auditStatus !== AUDIT_STATUS.WAIT) throw new Error('只有待审核的充值申请可以审核')
  rechargeApplies.update(
    { ...current, auditStatus: pass ? AUDIT_STATUS.PASS : AUDIT_STATUS.REJECT, auditRemark: remark },
    'rechargeApplyId'
  )
}

/** 油卡充值（联调 `POST /waybill/oil-card-recharge` 的本地等价实现） */
export async function rechargeOilCard(
  id: string,
  payload: { amount: number; rechargeAttachment: string; remark?: string }
) {
  const current = rechargeApplies.all().find((row) => row.rechargeApplyId === id)
  if (!current) throw new Error('充值申请不存在')
  if (current.auditStatus !== AUDIT_STATUS.PASS) throw new Error('审核通过后才能充值')
  if (current.rechargeFlag === RECHARGE_FLAG.YES) throw new Error('该充值申请已充值')
  rechargeApplies.update(
    {
      ...current,
      amount: payload.amount,
      rechargeFlag: RECHARGE_FLAG.YES,
      rechargeTime: nowText(),
      rechargeAttachment: payload.rechargeAttachment,
      verificationFlag: VERIFY_STATUS.YES,
      remark: payload.remark ?? current.remark
    },
    'rechargeApplyId'
  )
}

/* ============================ 工资填报 ============================ */

export async function listSalaries(query: FinanceListQuery) {
  const filters = query.filters
  const keyword = String(filters.keyword ?? '').trim()
  const month = String(filters.month ?? '').trim()
  const rows = filterStatus(salaries.all(), query.status, 'confirmFlag')
    .filter((row) => matchKeyword(row, keyword, ['driverName', 'vehicleNumber', 'waybillNumber']))
    .filter((row) => !month || row.month === month)
    .sort((a, b) => b.month.localeCompare(a.month) || a.waybillNumber.localeCompare(b.waybillNumber))
  return slicePage(rows, query.pageIndex, query.pageSize)
}

export async function saveSalary(draft: Record<string, unknown>, id?: string) {
  const month = String(draft.month ?? '').trim()
  const waybillNumber = String(draft.waybillNumber ?? '').trim()
  if (!month) throw new Error('请选择工资月份')
  if (!waybillNumber) throw new Error('请选择运单')
  const basic = Number(draft.basicSalary ?? 0)
  const commission = Number(draft.commissionSalary ?? 0)
  const allowance = Number(draft.allowance ?? 0)
  const total = basic + commission + allowance
  if (id) {
    const current = salaries.all().find((row) => row.salaryId === id)
    if (!current) throw new Error('工资记录不存在')
    if (current.confirmFlag === SALARY_CONFIRM.YES) throw new Error('已确认的工资不能修改')
    salaries.update(
      {
        ...current,
        month,
        waybillNumber,
        driverName: String(draft.driverName ?? current.driverName),
        vehicleNumber: String(draft.vehicleNumber ?? current.vehicleNumber),
        highSpeedMileage: Number(draft.highSpeedMileage ?? current.highSpeedMileage),
        lowSpeedMileage: Number(draft.lowSpeedMileage ?? current.lowSpeedMileage),
        gpsMileage: Number(draft.gpsMileage ?? current.gpsMileage),
        oilConsumption: Number(draft.oilConsumption ?? current.oilConsumption),
        basicSalary: basic,
        commissionSalary: commission,
        allowance,
        attendanceDays: Number(draft.attendanceDays ?? current.attendanceDays),
        salaryTotal: total,
        remark: String(draft.remark ?? '')
      },
      'salaryId'
    )
    return id
  }
  const duplicated = salaries.all().some((row) => row.waybillNumber === waybillNumber)
  if (duplicated) throw new Error('该运单工资已填报')
  const created: SalaryRow = {
    salaryId: createNo('SL'),
    waybillId: String(draft.waybillId ?? ''),
    waybillNumber,
    month,
    driverName: String(draft.driverName ?? ''),
    vehicleNumber: String(draft.vehicleNumber ?? ''),
    highSpeedMileage: Number(draft.highSpeedMileage ?? 0),
    lowSpeedMileage: Number(draft.lowSpeedMileage ?? 0),
    gpsMileage: Number(draft.gpsMileage ?? 0),
    oilConsumption: Number(draft.oilConsumption ?? 0),
    basicSalary: basic,
    commissionSalary: commission,
    allowance,
    attendanceDays: Number(draft.attendanceDays ?? 26),
    salaryTotal: total,
    confirmFlag: SALARY_CONFIRM.NO,
    remark: String(draft.remark ?? ''),
    createTime: nowText()
  }
  salaries.insert(created)
  return created.salaryId
}

/** 确认工资 */
export async function confirmSalary(id: string) {
  const current = salaries.all().find((row) => row.salaryId === id)
  if (!current) throw new Error('工资记录不存在')
  salaries.update({ ...current, confirmFlag: SALARY_CONFIRM.YES }, 'salaryId')
}

/* ============================ 报表（车辆日/月报、费用日报/月报） ============================ */

export interface ReportRow {
  key: string
  period: string
  vehicleNumber?: string
  driverName?: string
  highSpeedMileage: number
  lowSpeedMileage: number
  gpsMileage: number
  oilConsumption: number
  cashCost: number
  oilCost: number
  etcCost: number
  ureaCost: number
  salaryTotal: number
  totalCost: number
}

function emptyReportRow(period: string, key = period): ReportRow {
  return {
    key,
    period,
    highSpeedMileage: 0,
    lowSpeedMileage: 0,
    gpsMileage: 0,
    oilConsumption: 0,
    cashCost: 0,
    oilCost: 0,
    etcCost: 0,
    ureaCost: 0,
    salaryTotal: 0,
    totalCost: 0
  }
}

function addReportRow(target: ReportRow, row: VehicleDailyRow) {
  target.highSpeedMileage += row.highSpeedMileage
  target.lowSpeedMileage += row.lowSpeedMileage
  target.gpsMileage += row.gpsMileage
  target.oilConsumption += row.oilConsumption
  target.cashCost += row.cashCost
  target.oilCost += row.oilCost
  target.etcCost += row.etcCost
  target.ureaCost += row.ureaCost
  target.salaryTotal += row.salaryTotal
  target.totalCost = target.cashCost + target.oilCost + target.etcCost + target.ureaCost + target.salaryTotal
}

function roundRow(row: ReportRow): ReportRow {
  return {
    ...row,
    highSpeedMileage: Number(row.highSpeedMileage.toFixed(2)),
    lowSpeedMileage: Number(row.lowSpeedMileage.toFixed(2)),
    gpsMileage: Number(row.gpsMileage.toFixed(2)),
    oilConsumption: Number(row.oilConsumption.toFixed(2)),
    cashCost: Number(row.cashCost.toFixed(2)),
    oilCost: Number(row.oilCost.toFixed(2)),
    etcCost: Number(row.etcCost.toFixed(2)),
    ureaCost: Number(row.ureaCost.toFixed(2)),
    salaryTotal: Number(row.salaryTotal.toFixed(2)),
    totalCost: Number(row.totalCost.toFixed(2))
  }
}

function filterDaily(query: FinanceListQuery) {
  const filters = query.filters
  const keyword = String(filters.keyword ?? '').trim()
  const vehicleNumber = String(filters.vehicleNumber ?? '')
  return vehicleDaily
    .all()
    .filter((row) => matchDate(row.date, filters.dateRange))
    .filter((row) => matchKeyword(row, keyword, ['vehicleNumber', 'driverName']))
    .filter((row) => !vehicleNumber || row.vehicleNumber === vehicleNumber)
}

/** 车辆日报/月报：按车辆汇总 */
export async function listVehicleReport(query: FinanceListQuery) {
  const mode = query.status === 'month' ? 'month' : 'day'
  const rows = filterDaily(query)
  const grouped = new Map<string, ReportRow>()
  for (const row of rows) {
    const period = mode === 'month' ? row.date.slice(0, 7) : row.date
    const key = period + '|' + row.vehicleNumber
    if (!grouped.has(key)) {
      grouped.set(key, { ...emptyReportRow(period, key), vehicleNumber: row.vehicleNumber, driverName: row.driverName })
    }
    addReportRow(grouped.get(key)!, row)
  }
  const result = [...grouped.values()]
    .map(roundRow)
    .sort((a, b) => b.period.localeCompare(a.period) || String(a.vehicleNumber).localeCompare(String(b.vehicleNumber)))
  return { rows: result, total: result.length }
}

/** 费用日报/月报：按日期（或月份）汇总 */
export async function listCostReport(query: FinanceListQuery) {
  const mode = query.status === 'month' ? 'month' : 'day'
  const rows = filterDaily(query)
  const grouped = new Map<string, ReportRow>()
  for (const row of rows) {
    const period = mode === 'month' ? row.date.slice(0, 7) : row.date
    if (!grouped.has(period)) grouped.set(period, emptyReportRow(period))
    addReportRow(grouped.get(period)!, row)
  }
  const result = [...grouped.values()].map(roundRow).sort((a, b) => b.period.localeCompare(a.period))
  return { rows: result, total: result.length }
}

/* ============================ 费用周报 ============================ */

const DAY_MS = 24 * 60 * 60 * 1000

/** 解析 YYYY-MM-DD 为 UTC 零点，避免本地时区影响周次计算 */
function parseDateText(value: string) {
  const [year, month, day] = value.slice(0, 10).split('-').map(Number)
  return new Date(Date.UTC(year ?? 1970, (month ?? 1) - 1, day ?? 1))
}

export interface IsoWeek {
  /** 2026-W50 */
  key: string
  year: number
  week: number
  /** 周一 */
  start: string
  /** 周日 */
  end: string
}

/** ISO 8601 自然周（周一为第一天），用于费用周报聚合 */
export function isoWeekOf(date: string): IsoWeek {
  const target = parseDateText(date)
  const weekday = target.getUTCDay() || 7
  const thursday = new Date(target.getTime() + (4 - weekday) * DAY_MS)
  const year = thursday.getUTCFullYear()
  const yearStart = Date.UTC(year, 0, 1)
  const week = Math.floor((thursday.getTime() - yearStart) / (7 * DAY_MS)) + 1
  const monday = new Date(target.getTime() - (weekday - 1) * DAY_MS)
  return {
    key: `${year}-W${String(week).padStart(2, '0')}`,
    year,
    week,
    start: monday.toISOString().slice(0, 10),
    end: new Date(monday.getTime() + 6 * DAY_MS).toISOString().slice(0, 10)
  }
}

/** 周次在表格中的展示文案：2026-W50 12-07~12-13 */
export function weekPeriodText(week: IsoWeek) {
  return `${week.key} ${week.start.slice(5)}~${week.end.slice(5)}`
}

/** 车辆费用明细中最新日期，作为周次下拉的基准 */
function latestDailyDate() {
  const dates = vehicleDaily.all().map((row) => row.date)
  const sorted = [...dates].sort()
  return sorted[sorted.length - 1] ?? nowText().slice(0, 10)
}

/** 最近 N 个自然周（含本周），用于周次筛选下拉 */
export function recentWeekOptions(count = 12, baseDate = latestDailyDate()) {
  const options: Array<{ value: string; label: string }> = []
  const base = parseDateText(baseDate)
  for (let index = 0; index < count; index += 1) {
    const current = isoWeekOf(new Date(base.getTime() - index * 7 * DAY_MS).toISOString().slice(0, 10))
    options.push({ value: current.key, label: `${weekPeriodText(current)}（第${current.week}周）` })
  }
  return options
}

/** 费用周报：按自然周汇总 */
export async function listCostWeekReport(query: FinanceListQuery) {
  const weekFilter = String(query.filters.week ?? '').trim()
  const rows = filterDaily(query).filter((row) => !weekFilter || isoWeekOf(row.date).key === weekFilter)
  const grouped = new Map<string, ReportRow>()
  for (const row of rows) {
    const week = isoWeekOf(row.date)
    if (!grouped.has(week.key)) grouped.set(week.key, emptyReportRow(weekPeriodText(week), week.key))
    addReportRow(grouped.get(week.key)!, row)
  }
  const result = [...grouped.values()].map(roundRow).sort((a, b) => b.key.localeCompare(a.key))
  return { rows: result, total: result.length }
}

/** 费用周报：按车辆维度汇总（可选指定周） */
export async function listCostWeeklyByVehicle(query: FinanceListQuery) {
  const weekFilter = String(query.filters.week ?? '').trim()
  const rows = filterDaily(query).filter((row) => !weekFilter || isoWeekOf(row.date).key === weekFilter)
  const grouped = new Map<string, ReportRow>()
  for (const row of rows) {
    const week = isoWeekOf(row.date)
    const key = `${week.key}|${row.vehicleNumber}`
    if (!grouped.has(key)) {
      grouped.set(key, {
        ...emptyReportRow(weekPeriodText(week), key),
        vehicleNumber: row.vehicleNumber,
        driverName: row.driverName
      })
    }
    addReportRow(grouped.get(key)!, row)
  }
  const result = [...grouped.values()]
    .map(roundRow)
    .sort((a, b) => b.key.localeCompare(a.key) || String(a.vehicleNumber).localeCompare(String(b.vehicleNumber)))
  return { rows: result, total: result.length }
}

/** 费用月报：按车辆汇总（可选月份区间） */
export async function listCostMonthlyByVehicle(query: FinanceListQuery) {
  const rows = filterDaily(query)
  const grouped = new Map<string, ReportRow>()
  for (const row of rows) {
    const key = row.vehicleNumber
    if (!grouped.has(key)) {
      grouped.set(key, { ...emptyReportRow(row.date.slice(0, 7), key), vehicleNumber: row.vehicleNumber, driverName: row.driverName })
    }
    addReportRow(grouped.get(key)!, row)
  }
  const result = [...grouped.values()]
    .map(roundRow)
    .sort((a, b) => String(a.vehicleNumber).localeCompare(String(b.vehicleNumber)))
  return { rows: result, total: result.length }
}

/* ============================ 提交核算（运单应付） ============================ */

export async function listSettleWaybills(query: FinanceListQuery) {
  const filters = query.filters
  const keyword = String(filters.keyword ?? '').trim()
  const shipperName = String(filters.shipperName ?? '')
  const driverName = String(filters.driverName ?? '')
  const rows = filterStatus(waybills.all(), query.status, 'settleStatus')
    .filter((row) => matchKeyword(row, keyword, ['waybillNumber', 'shipperName', 'driverName', 'vehicleNumber']))
    .filter((row) => !shipperName || row.shipperName === shipperName)
    .filter((row) => !driverName || row.driverName === driverName)
    .filter((row) => matchDate(row.createTime, filters.dateRange))
  return slicePage(sortDesc(rows, 'createTime'), query.pageIndex, query.pageSize)
}

/**
 * 提交核算（联调 `POST /waybill/payable-settle` 的本地等价实现）
 * 提交后生成待付款的应付现金单，并回写运单结算状态。
 */
export async function settleWaybill(
  waybillId: string,
  payload: { payOrderType: number; bankName?: string; oilCardId?: string; remark?: string }
) {
  const current = waybills.all().find((row) => row.waybillId === waybillId)
  if (!current) throw new Error('运单不存在')
  if (current.settleStatus !== 0) throw new Error('该运单已提交核算')
  waybills.update(
    {
      ...current,
      settleStatus: 1,
      payOrderType: payload.payOrderType,
      settleTime: nowText()
    },
    'waybillId'
  )
  payOrders.insert({
    payOrderId: createNo('PO'),
    payOrderNumber: createNo('FK'),
    waybillNumber: current.waybillNumber,
    payOrderType: payload.payOrderType,
    shipperName: current.shipperName,
    driverName: current.driverName,
    vehicleNumber: current.vehicleNumber,
    payableTotalAmount: current.payableAmount,
    paidTotalAmount: 0,
    payStatus: PAY_STATUS.NO_PAY,
    auditStatus: AUDIT_STATUS.PASS,
    remark: payload.remark ?? (payload.oilCardId ? `油卡充值：${payload.oilCardId}` : ''),
    createTime: nowText()
  })
}

/* ============================ 应收核算 / 申请开票 / 应收核销 ============================ */

export async function listReceiveOrders(query: FinanceListQuery, dimension: 'check' | 'invoice' | 'verify') {
  const filters = query.filters
  const keyword = String(filters.keyword ?? '').trim()
  const shipper = String(filters.shipperName ?? '').trim()
  const statusKey = dimension === 'check' ? 'checkStatus' : dimension === 'invoice' ? 'invoiceStatus' : 'verificationFlag'
  const rows = filterStatus(receiveOrders.all(), query.status, statusKey)
    .filter((row) => matchKeyword(row, keyword, ['receiveOrderNumber', 'shipperName']))
    .filter((row) => !shipper || row.shipperName.includes(shipper))
    .filter((row) => matchDate(row.createTime, filters.dateRange))
  return slicePage(sortDesc(rows, 'createTime'), query.pageIndex, query.pageSize)
}

/** 应收核算（对账） */
export async function checkReceiveOrder(
  id: string,
  payload: { checkAmount: number; checkRemark?: string; checkAttachment?: string }
) {
  const current = receiveOrders.all().find((row) => row.receiveOrderId === id)
  if (!current) throw new Error('收款单不存在')
  if (current.checkStatus !== CHECK_STATUS.WAIT) throw new Error('只有待核算的收款单可以核算')
  if (!(payload.checkAmount > 0)) throw new Error('请输入本次核算金额')
  receiveOrders.update(
    {
      ...current,
      checkStatus: CHECK_STATUS.CHECKED,
      checkAmount: payload.checkAmount,
      checkTime: nowText(),
      checkRemark: payload.checkRemark ?? '',
      checkAttachment: payload.checkAttachment ?? ''
    },
    'receiveOrderId'
  )
}

/** 核算完成后再作废（仅待核算可作废，已核算需先反核算，本期不做） */
export async function cancelReceiveOrder(id: string, remark = '') {
  const current = receiveOrders.all().find((row) => row.receiveOrderId === id)
  if (!current) throw new Error('收款单不存在')
  if (current.checkStatus !== CHECK_STATUS.WAIT) throw new Error('只有待核算的收款单可以作废')
  receiveOrders.update(
    { ...current, checkStatus: CHECK_STATUS.CANCEL, checkRemark: remark || current.checkRemark },
    'receiveOrderId'
  )
}

/** 申请开票 */
export async function applyInvoice(
  id: string,
  payload: { invoiceType: number; invoiceKind: number; invoiceAmount: number; invoiceNo: string; remark?: string }
) {
  const current = receiveOrders.all().find((row) => row.receiveOrderId === id)
  if (!current) throw new Error('收款单不存在')
  if (current.checkStatus !== CHECK_STATUS.CHECKED) throw new Error('核算完成后才能申请开票')
  if (current.invoiceStatus === INVOICE_STATUS.INVOICED) throw new Error('该收款单已开票')
  if (!(payload.invoiceAmount > 0)) throw new Error('请输入开票金额')
  const total = Number(current.invoiceAmount ?? 0) + payload.invoiceAmount
  receiveOrders.update(
    {
      ...current,
      invoiceStatus: total >= current.totalAmount ? INVOICE_STATUS.INVOICED : INVOICE_STATUS.PORTION,
      invoiceAmount: total,
      invoiceNo: payload.invoiceNo,
      invoiceType: payload.invoiceType,
      invoiceTime: nowText(),
      remark: payload.remark ?? current.remark
    },
    'receiveOrderId'
  )
}

/** 应收核销 */
export async function writeOffReceiveOrder(
  id: string,
  payload: {
    amount: number
    bankName: string
    accountName: string
    accountNumber: string
    verificationTime: string
    sequenceCode: string
    remark?: string
  }
) {
  const current = receiveOrders.all().find((row) => row.receiveOrderId === id)
  if (!current) throw new Error('收款单不存在')
  if (current.checkStatus !== CHECK_STATUS.CHECKED) throw new Error('核算完成后才能核销')
  if (current.verificationFlag === VERIFY_STATUS.YES) throw new Error('该收款单已核销')
  if (!(payload.amount > 0)) throw new Error('请输入核销金额')
  const verified = Number(current.verifiedAmount ?? 0) + payload.amount
  receiveOrders.update(
    {
      ...current,
      verifiedAmount: verified,
      verificationFlag: verified >= current.totalAmount ? VERIFY_STATUS.YES : VERIFY_STATUS.NO,
      verificationTime: payload.verificationTime,
      verificationBankName: payload.bankName,
      verificationAccountName: payload.accountName,
      verificationAccountNumber: payload.accountNumber,
      verificationSequenceCode: payload.sequenceCode,
      remark: payload.remark ?? current.remark
    },
    'receiveOrderId'
  )
}
