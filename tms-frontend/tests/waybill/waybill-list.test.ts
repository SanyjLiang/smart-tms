import { describe, expect, it } from 'vitest'
import { PAY_STATUS, WAYBILL_STATUS } from '@/apis/waybill/type'
import {
  createWaybillFilters,
  toWaybillExportParams,
  toWaybillQuery,
  type WaybillFilters
} from '@/views/waybill/model'

function makeFilters(overrides: Partial<WaybillFilters> = {}): WaybillFilters {
  return { ...createWaybillFilters(), ...overrides }
}

describe('运单列表查询条件映射', () => {
  it('全部页签不带状态条件', () => {
    const query = toWaybillQuery(makeFilters(), {}, 'all', 1, 10)
    expect(query.waybillStatus).toBeUndefined()
    expect(query.payStatus).toBeUndefined()
  })

  it.each([
    ['pending', WAYBILL_STATUS.WAIT_RECEIVE],
    ['transporting', WAYBILL_STATUS.TRANSPORTING],
    ['completed', WAYBILL_STATUS.COMPLETED],
    ['cancelled', WAYBILL_STATUS.CANCELLED]
  ])('运输状态页签 %s 只传 waybillStatus', (tab, status) => {
    const query = toWaybillQuery(makeFilters(), {}, tab, 1, 10)
    expect(query.waybillStatus).toBe(status)
    expect(query.payStatus).toBeUndefined()
  })

  it.each([
    ['unapplied', PAY_STATUS.NOT_APPLIED],
    ['paid', PAY_STATUS.PAID]
  ])('费用状态页签 %s 只传 payStatus', (tab, status) => {
    const query = toWaybillQuery(makeFilters(), {}, tab, 1, 10)
    expect(query.payStatus).toBe(status)
    expect(query.waybillStatus).toBeUndefined()
  })

  it('运单号、订单号、关键字等条件按接口字段传参', () => {
    const query = toWaybillQuery(
      makeFilters({
        waybillNumbers: ' YD001,YD002 ',
        orderNo: ' TDD001 ',
        keywords: ' 张三 ',
        containerNumber: ' TCLU1234567 ',
        leadSealNumber: ' SF001 '
      }),
      {},
      'all',
      2,
      20
    )
    expect(query.waybillNumbers).toBe('YD001,YD002')
    expect(query.orderNo).toBe('TDD001')
    expect(query.keywords).toBe('张三')
    expect(query.containerNumber).toBe('TCLU1234567')
    expect(query.leadSealNumber).toBe('SF001')
    expect(query.pageIndex).toBe(2)
    expect(query.pageSize).toBe(20)
  })

  it('人员、货主、车辆和枚举条件按接口字段传参', () => {
    const query = toWaybillQuery(
      makeFilters({
        managerIdList: ['101', '102'],
        scheduleIdList: [201],
        customerIdList: ['301'],
        shipperId: 4001,
        vehicleIdList: ['501'],
        driverIdList: [601, 602],
        vehicleBusinessMode: [1, 3],
        exceptionTypeList: [10, 20]
      }),
      {},
      'all',
      1,
      10
    )
    expect(query.managerIdList).toEqual(['101', '102'])
    expect(query.scheduleIdList).toEqual([201])
    expect(query.customerIdList).toEqual(['301'])
    expect(query.shipperId).toBe(4001)
    expect(query.vehicleIdList).toEqual(['501'])
    expect(query.driverIdList).toEqual([601, 602])
    expect(query.vehicleBusinessMode).toEqual([1, 3])
    expect(query.exceptionTypeList).toEqual([10, 20])
  })

  it('空的人员/车辆条件不下发', () => {
    const query = toWaybillQuery(makeFilters(), {}, 'all', 1, 10)
    expect(query.managerIdList).toBeUndefined()
    expect(query.scheduleIdList).toBeUndefined()
    expect(query.customerIdList).toBeUndefined()
    expect(query.shipperId).toBeUndefined()
    expect(query.vehicleIdList).toBeUndefined()
    expect(query.driverIdList).toBeUndefined()
    expect(query.vehicleBusinessMode).toBeUndefined()
    expect(query.exceptionTypeList).toBeUndefined()
  })

  it('表头筛选：人员、车辆、货主、枚举和日期映射到接口条件', () => {
    const query = toWaybillQuery(
      makeFilters(),
      {
        shipperName: 1001,
        driverName: ['3001'],
        vehicleNumber: [4001],
        fleetName: 5001,
        cabinetName: 9001,
        waybillStatus: [WAYBILL_STATUS.TRANSPORTING, WAYBILL_STATUS.COMPLETED],
        settleMode: 20,
        transportMode: 10,
        scheduleName: ['6001'],
        orderManagerName: ['7001'],
        orderCreateUserName: ['8001'],
        createUserName: 2,
        createTime: ['2026-03-01', '2026-03-31'],
        businessDate: '2026-02',
        containerNumber: ' TCLU1000000 ',
        placingLocation: '洛阳'
      },
      'all',
      1,
      10
    )
    expect(query.shipperId).toBe(1001)
    expect(query.driverIdList).toEqual(['3001'])
    expect(query.vehicleIdList).toEqual([4001])
    expect(query.fleetId).toBe(5001)
    expect(query.cabinetId).toBe(9001)
    expect(query.waybillStatusList).toEqual([WAYBILL_STATUS.TRANSPORTING, WAYBILL_STATUS.COMPLETED])
    expect(query.settleMode).toBe(20)
    expect(query.transportMode).toBe(10)
    expect(query.scheduleIdList).toEqual(['6001'])
    expect(query.managerIdList).toEqual(['7001'])
    expect(query.customerIdList).toEqual(['8001'])
    expect(query.createUserRoleId).toBe(2)
    expect(query.createTimeStart).toBe('2026-03-01')
    expect(query.createTimeEnd).toBe('2026-03-31')
    expect(query.businessStartDate).toBe('2026-02-01')
    expect(query.businessEndDate).toBe('2026-02-28')
    expect(query.containerNumber).toBe('TCLU1000000')
    expect(query.placingLocation).toBe('洛阳')
  })

  it('业务时间与创建时间分别映射', () => {
    const query = toWaybillQuery(
      makeFilters({
        businessDateRange: ['2026-03-01', '2026-03-31'],
        createDateRange: ['2026-02-01', '2026-02-28']
      }),
      {},
      'all',
      1,
      10
    )
    expect(query.businessStartDate).toBe('2026-03-01')
    expect(query.businessEndDate).toBe('2026-03-31')
    expect(query.createTimeStart).toBe('2026-02-01')
    expect(query.createTimeEnd).toBe('2026-02-28')
  })

  it('导出沿用当前页签与筛选口径，只去掉分页', () => {
    const query = toWaybillQuery(
      makeFilters({
        waybillNumbers: 'YD001',
        orderNo: 'TDD001',
        managerIdList: ['101'],
        vehicleBusinessMode: [2],
        exceptionTypeList: [10],
        businessDateRange: ['2026-03-01', '2026-03-31'],
        createDateRange: ['2026-03-01', '2026-03-31']
      }),
      {},
      'paid',
      3,
      50
    )
    const params = toWaybillExportParams(query)
    expect(params.waybillNumbers).toBe('YD001')
    expect(params.payStatus).toBe(PAY_STATUS.PAID)
    expect(params.waybillStatus).toBeUndefined()
    expect(params.managerIdList).toEqual(['101'])
    expect(params.vehicleBusinessMode).toEqual([2])
    expect(params.exceptionTypeList).toEqual([10])
    expect(params.createTimeStart).toBe('2026-03-01')
    expect(params.createTimeEnd).toBe('2026-03-31')
    expect(params.businessStartDate).toBe('2026-03-01')
    expect(params.businessEndDate).toBe('2026-03-31')
    expect('pageIndex' in params).toBe(false)
  })
})
