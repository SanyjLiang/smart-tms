import { assert, beforeEach, describe, expect, it } from 'vitest'
import {
  AUDIT_STATUS,
  CHECK_STATUS,
  INVOICE_STATUS,
  PAY_STATUS,
  RECHARGE_FLAG,
  SALARY_CONFIRM,
  SETTLE_STATUS,
  VERIFY_STATUS
} from '@/apis/finance/constants'
import {
  applyInvoice,
  cancelPayOrder,
  checkReceiveOrder,
  confirmSalary,
  listCategories,
  listCostApplies,
  listCostReport,
  listCostMonthlyByVehicle,
  listPayOrders,
  listReceiveOrders,
  listRechargeApplies,
  listSalaries,
  listSettleWaybills,
  listVehicleReport,
  payPayOrder,
  rechargeOilCard,
  removeCategories,
  resetFinanceData,
  reviewCostApply,
  reviewRechargeApply,
  saveCategory,
  saveSalary,
  settleWaybill,
  writeOffReceiveOrder
} from '@/apis/finance/store'
import businessRoutes from '@/router/main/business/index'

/**
 * 费用 / 财务模块本地链路验收：
 * 科目 → 费用审核 → 应付现金 / 应付油卡 → 付款 / 充值；
 * 运单 → 提交核算 → 应收核算 → 申请开票 → 应收核销。
 */

beforeEach(() => {
  resetFinanceData()
})

describe('费用科目', () => {
  it('查询、新增、去重、删除', async () => {
    const first = await listCategories({ filters: { keyword: '' } })
    expect(first.total).toBe(11)

    await saveCategory({ categoryName: '测试科目', costType: 10, payMode: 1, sort: 5 })
    const afterCreate = await listCategories({ filters: {} })
    expect(afterCreate.total).toBe(12)

    await expect(
      saveCategory({ categoryName: '测试科目', costType: 10, payMode: 1 })
    ).rejects.toThrow('同名科目')

    const created = afterCreate.rows.find((row) => row.categoryName === '测试科目')!
    await removeCategories([created.categoryId])
    expect((await listCategories({ filters: {} })).total).toBe(11)
  })
})

describe('费用审核 → 应付现金 / 应付油卡', () => {
  it('通过现金支出后生成待付款应付单，驳回不生成', async () => {
    const before = (await listPayOrders({ filters: {} })).total
    await reviewCostApply(['CA10008'], true, '同意')
    const after = await listPayOrders({ filters: {} })
    expect(after.total).toBe(before + 1)
    const created = after.rows.find((row) => row.remark?.includes('FY2026120008'))
    expect(created?.payStatus).toBe(PAY_STATUS.NO_PAY)
    expect(created?.payableTotalAmount).toBe(980)

    await reviewCostApply(['CA10005'], false, '票据不清晰')
    const rejected = (await listCostApplies({ filters: {} })).rows.find((row) => row.applyId === 'CA10005')
    expect(rejected?.auditStatus).toBe(AUDIT_STATUS.REJECT)
    expect((await listPayOrders({ filters: {} })).total).toBe(before + 1)
  })

  it('油卡充值申请审核通过后可充值，未通过不可充值', async () => {
    await expect(
      rechargeOilCard('RC60001', { amount: 1000, rechargeAttachment: 'a.png' })
    ).rejects.toThrow('审核通过后才能充值')

    await reviewRechargeApply('RC60001', true, '同意')
    await rechargeOilCard('RC60001', { amount: 1000, rechargeAttachment: 'a.png' })
    const row = (await listRechargeApplies({ filters: {} })).rows.find(
      (item) => item.rechargeApplyId === 'RC60001'
    )
    expect(row?.rechargeFlag).toBe(RECHARGE_FLAG.YES)
    expect(row?.rechargeAttachment).toBe('a.png')
  })
})

describe('应付现金付款', () => {
  it('付款后置为已付款并回写已付金额，已付款不可作废', async () => {
    const pending = (await listPayOrders({ filters: {}, status: PAY_STATUS.NO_PAY })).rows[0]
    assert(pending, '查询应返回一条测试记录')
    await payPayOrder(pending.payOrderId, {
      payBankName: '中国工商银行',
      payAccountName: '无忌',
      payBankAccount: '6222020202020201',
      payTime: '2026-12-07 10:00:00'
    })
    const paid = (await listPayOrders({ filters: {} })).rows.find(
      (row) => row.payOrderId === pending.payOrderId
    )
    expect(paid?.payStatus).toBe(PAY_STATUS.PAID)
    expect(paid?.paidTotalAmount).toBe(pending.payableTotalAmount)

    await expect(cancelPayOrder(pending.payOrderId)).rejects.toThrow('不能作废')
  })
})

describe('数据选择筛选口径', () => {
  it('司机/货主/油卡/车辆筛选按名称精确匹配', async () => {
    const applies = await listCostApplies({ filters: { driverName: '无忌' } })
    expect(applies.total).toBeGreaterThan(0)
    expect(applies.rows.every((row) => row.driverName === '无忌')).toBe(true)

    const payOrders = await listPayOrders({ filters: { shipperName: '成都锦程物流' } })
    expect(payOrders.total).toBeGreaterThan(0)
    expect(payOrders.rows.every((row) => row.shipperName === '成都锦程物流')).toBe(true)

    const recharges = await listRechargeApplies({ filters: { oilCardNo: '6100123450' } })
    expect(recharges.total).toBeGreaterThan(0)
    expect(recharges.rows.every((row) => row.oilCardNo === '6100123450')).toBe(true)

    const waybills = await listSettleWaybills({ filters: { driverName: '张翠山' } })
    expect(waybills.total).toBeGreaterThan(0)
    expect(waybills.rows.every((row) => row.driverName === '张翠山')).toBe(true)

    const report = await listVehicleReport({
      filters: { vehicleNumber: '川GS1022', dateRange: ['2026-12-01', '2026-12-06'] },
      status: 'day'
    })
    expect(report.total).toBe(6)
    expect(report.rows.every((row) => row.vehicleNumber === '川GS1022')).toBe(true)
  })
})

describe('工资填报', () => {
  it('按月查询、填报、确认后禁止修改', async () => {
    const december = await listSalaries({ filters: { month: '2026-12' } })
    expect(december.total).toBe(8)

    await saveSalary({
      month: '2027-01',
      waybillNumber: 'YD20261201009',
      driverName: '无忌',
      vehicleNumber: '川GS1022',
      highSpeedMileage: 300,
      lowSpeedMileage: 60,
      gpsMileage: 366,
      oilConsumption: 111.6,
      basicSalary: 7000,
      commissionSalary: 1200,
      allowance: 300,
      attendanceDays: 26
    })
    const created = (await listSalaries({ filters: { month: '2027-01' } })).rows[0]
    assert(created, '查询应返回一条测试记录')
    expect(created.salaryTotal).toBe(8500)
    expect(created.confirmFlag).toBe(SALARY_CONFIRM.NO)

    await confirmSalary(created.salaryId)
    await expect(
      saveSalary({ month: '2027-01', waybillNumber: 'YD20261201009', basicSalary: 8000 }, created.salaryId)
    ).rejects.toThrow('已确认的工资不能修改')
  })
})

describe('车辆 / 费用报表', () => {
  const range = { dateRange: ['2026-12-01', '2026-12-06'] }

  it('车辆日报 30 行、月报 5 行，费用合计一致', async () => {
    const day = await listVehicleReport({ filters: range, status: 'day' })
    expect(day.total).toBe(30)
    const month = await listVehicleReport({ filters: range, status: 'month' })
    expect(month.total).toBe(5)
    const dayTotal = day.rows.reduce((total, row) => total + row.totalCost, 0)
    const monthTotal = month.rows.reduce((total, row) => total + row.totalCost, 0)
    expect(Number(dayTotal.toFixed(2))).toBe(Number(monthTotal.toFixed(2)))
  })

  it('费用日报 6 行、按车辆月报 5 行', async () => {
    expect((await listCostReport({ filters: range, status: 'day' })).total).toBe(6)
    expect((await listCostMonthlyByVehicle({ filters: range, status: 'month' })).total).toBe(5)
  })
})

describe('提交核算', () => {
  it('提交后生成应付单并回写运单状态，重复提交报错', async () => {
    const pending = (await listSettleWaybills({ filters: {}, status: SETTLE_STATUS.UNSUBMITTED })).rows[0]
    assert(pending, '查询应返回一条测试记录')
    const before = (await listPayOrders({ filters: {} })).total
    await settleWaybill(pending.waybillId, { payOrderType: 0, remark: '提交核算' })
    expect((await listPayOrders({ filters: {} })).total).toBe(before + 1)
    const row = (await listSettleWaybills({ filters: {} })).rows.find(
      (item) => item.waybillId === pending.waybillId
    )
    expect(row?.settleStatus).toBe(SETTLE_STATUS.WAIT_PAY)
    await expect(settleWaybill(pending.waybillId, { payOrderType: 0 })).rejects.toThrow('已提交核算')
  })
})

describe('应收核算 → 申请开票 → 应收核销', () => {
  it('核算后才能开票，核销累计到总额后置为已核销', async () => {
    await expect(
      writeOffReceiveOrder('RO80002', {
        amount: 100,
        bankName: '中国银行',
        accountName: '成都锦程物流',
        accountNumber: '123',
        verificationTime: '2026-12-07',
        sequenceCode: 'SN1'
      })
    ).rejects.toThrow('核算完成后才能核销')

    await checkReceiveOrder('RO80002', { checkAmount: 9800, checkRemark: '对账一致' })
    const checked = (await listVerifyRow('RO80002'))!
    expect(checked.checkStatus).toBe(CHECK_STATUS.CHECKED)

    await applyInvoice('RO80002', {
      invoiceType: 1,
      invoiceKind: 1,
      invoiceAmount: 4900,
      invoiceNo: 'FP001'
    })
    expect((await listVerifyRow('RO80002'))?.invoiceStatus).toBe(INVOICE_STATUS.PORTION)
    await applyInvoice('RO80002', {
      invoiceType: 1,
      invoiceKind: 1,
      invoiceAmount: 4900,
      invoiceNo: 'FP002'
    })
    expect((await listVerifyRow('RO80002'))?.invoiceStatus).toBe(INVOICE_STATUS.INVOICED)

    await writeOffReceiveOrder('RO80002', {
      amount: 5000,
      bankName: '中国银行',
      accountName: '成都锦程物流',
      accountNumber: '123',
      verificationTime: '2026-12-07',
      sequenceCode: 'SN1'
    })
    expect((await listVerifyRow('RO80002'))?.verificationFlag).toBe(VERIFY_STATUS.NO)
    await writeOffReceiveOrder('RO80002', {
      amount: 4800,
      bankName: '中国银行',
      accountName: '成都锦程物流',
      accountNumber: '123',
      verificationTime: '2026-12-07',
      sequenceCode: 'SN2'
    })
    expect((await listVerifyRow('RO80002'))?.verificationFlag).toBe(VERIFY_STATUS.YES)
  })
})

/** 应收核销维度查询（status 全部） */
async function listVerifyRow(receiveOrderId: string) {
  const result = await listReceiveOrders({ filters: {}, status: 'all' }, 'verify')
  return result.rows.find((row) => row.receiveOrderId === receiveOrderId)
}

describe('路由接线', () => {
  const expected = [
    '/car-cost/subject',
    '/car-cost/cost-review/cost-review-list',
    '/car-cost/salary/salary-list',
    '/car-cost/report/day-stastics',
    '/car-cost/report/month-statistic',
    '/menu/car-cost/day-or-month-statistic',
    '/pay/pay-order-list',
    '/pay/oil-card-recharge-list',
    '/waybill/waybill-pay-list',
    '/finance/receive-order-check',
    '/invoice/apply-invoice',
    '/receive-order/list'
  ]

  it('12 个费用/财务菜单均注册了真实页面组件', () => {
    const map = new Map(businessRoutes.map((route) => [route.path, route]))
    for (const path of expected) {
      const route = map.get(path)
      expect(route, `缺少路由 ${path}`).toBeTruthy()
      expect(route?.component, `路由 ${path} 未挂载组件`).toBeTruthy()
      expect(route?.meta?.label, `路由 ${path} 缺少 meta.label`).toBeTruthy()
    }
  })
})
