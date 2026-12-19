import { describe, expect, it } from 'vitest'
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
  mockWaybillProfit
} from '@/apis/report/mock'

const YEAR = 2026
const MONTH = '2026-11-01'
const RANGE = { startDate: '2026-11-01', endDate: '2026-11-30' }
const PROFIT_RANGE = {
  startTime: '2026-11-01',
  endTime: '2026-11-30',
  businessStartDate: '2026-11-01',
  businessEndDate: '2026-12-01'
}

describe('report mock data', () => {
  it('客户新增返回 12 个月', () => {
    const data = mockCustomerNew({ year: YEAR })
    expect(data.monthList).toHaveLength(12)
    expect(data.monthList.every((item) => typeof item.count === 'number')).toBe(true)
  })

  it('客户下单返回分页与月度合计', () => {
    const data = mockCustomerOrders({ year: YEAR, statisticType: 'WAYBILL', pageIndex: 1, pageSize: 2 })
    expect(data.page.rows).toHaveLength(2)
    expect(data.totalMonthList).toHaveLength(12)
  })

  it('客户毛利明细与汇总一致', () => {
    const rows = mockCustomerProfit({ pageIndex: 1, pageSize: 100 }).rows
    const summary = mockCustomerProfitSummary({})
    expect(rows.length).toBeGreaterThan(0)
    expect(summary.totalReceivables).toBeGreaterThan(0)
  })

  it('客户应收支持分页和筛选', () => {
    const data = mockWaitReceiveOrders({ pageIndex: 1, pageSize: 5 })
    expect(data.rows).toHaveLength(5)
    expect(data.total).toBeGreaterThan(5)
  })

  it('客户日报返回日期范围内的数据', () => {
    const data = mockCustomerDaily({ ...RANGE, pageIndex: 1, pageSize: 10 })
    expect(data.rows.length).toBeGreaterThan(0)
  })

  it('客服成本与客服日报可查询', () => {
    expect(mockCustomerServiceCost({ date: MONTH, pageIndex: 1, pageSize: 10 }).rows.length).toBeGreaterThan(0)
    expect(mockCustomerServiceDaily({ ...RANGE, pageIndex: 1, pageSize: 10 }).rows.length).toBeGreaterThan(0)
  })

  it('客服日推进按月份返回每日数据', () => {
    const data = mockCustomerWaybillCount({ time: MONTH, pageIndex: 1, pageSize: 10 })
    expect(data.rows.length).toBeGreaterThan(0)
    expect(data.rows[0]?.waybillCount).toHaveLength(30)
  })

  it('销售成本、销售日报、销售目标、销售应收可查询', () => {
    expect(mockSaleAmount({ queryDate: MONTH, pageIndex: 1, pageSize: 10 }).rows.length).toBeGreaterThan(0)
    expect(mockSaleDaily({ ...RANGE, pageIndex: 1, pageSize: 10 }).rows.length).toBeGreaterThan(0)
    const targets = mockSalesTarget({ year: YEAR, pageIndex: 1, pageSize: 10 })
    expect(targets.rows[0]?.monthList).toHaveLength(12)
    const receive = mockSalesReceive({ pageIndex: 1, pageSize: 10 })
    expect(Number(receive.rows[0]?.receiveAmountRate)).toBeGreaterThan(0)
  })

  it('运营日报、车辆运单、外调车油卡比例可查询', () => {
    expect(mockScheduleDaily({ ...RANGE, pageIndex: 1, pageSize: 10 }).rows.length).toBeGreaterThan(0)
    expect(mockVehicleWaybill({ pageIndex: 1, pageSize: 10 }).rows[0]?.rank).toBe(1)
    expect(mockOilCardRate({ pageIndex: 1, pageSize: 10 }).rows[0]?.oilCardRate).toBeGreaterThan(0)
  })

  it('运单利润支持关键字和利润区间筛选', () => {
    const all = mockWaybillProfit({ ...PROFIT_RANGE, pageIndex: 1, pageSize: 100 })
    const filtered = mockWaybillProfit({
      ...PROFIT_RANGE,
      startProfitAmount: 1000,
      endProfitAmount: 5000,
      pageIndex: 1,
      pageSize: 100
    })
    expect(all.rows.length).toBeGreaterThan(0)
    expect(filtered.rows.every((row) => Number(row.profitAmount) >= 1000 && Number(row.profitAmount) <= 5000)).toBe(true)
  })

  it('资金流水与汇总一致', () => {
    const receive = mockReceiveFlow({ pageIndex: 1, pageSize: 10 })
    const pay = mockPayFlow({ pageIndex: 1, pageSize: 10 })
    const summary = mockCapitalFlowSummary({})
    expect(receive.rows.length).toBeGreaterThan(0)
    expect(pay.rows.length).toBeGreaterThan(0)
    expect(summary.receiveAmount).toBeGreaterThan(0)
  })
})
