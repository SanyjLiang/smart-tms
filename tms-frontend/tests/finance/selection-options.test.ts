import { describe, expect, it } from 'vitest'
import {
  toBracketOptions,
  toDriverOptions,
  toFleetOptions,
  toShipperOptions,
  toTextOptions,
  toVehicleOptions
} from '@/apis/selection'
import {
  categoryOptions,
  driverOptions,
  loadSelectionOptions,
  oilCardOptions,
  selectionLoaded,
  shipperOptions,
  vehicleOptions
} from '@/apis/selection/options'

/**
 * 数据选择（另一个组后端）：
 * - 映射函数保证「名称 → 下拉值」口径与列表过滤一致；
 * - 未开启接口开关时保持本地兜底选项，页面不空白、不报错。
 */

describe('数据选择映射', () => {
  it('司机/车辆/货主/挂车/车队映射为名称选项', () => {
    expect(toDriverOptions([{ driverId: 1, driverName: '无忌' }])).toEqual([
      { value: '无忌', label: '无忌', raw: { driverId: 1, telephone: undefined } }
    ])
    expect(toVehicleOptions([{ vehicleId: '9', vehicleNumber: '川GS1022' }])).toEqual([
      { value: '川GS1022', label: '川GS1022' }
    ])
    expect(
      toShipperOptions([{ shipperId: 2, consignor: '成都锦程物流', shortName: '锦程' }])[0]
    ).toMatchObject({ value: '成都锦程物流', label: '成都锦程物流（锦程）' })
    expect(toBracketOptions([{ bracketId: '3', bracketNo: '豫R1001挂' }])[0]?.value).toBe('豫R1001挂')
    expect(toFleetOptions([{ fleetId: '4', fleetName: '成都车队' }])[0]?.value).toBe('成都车队')
  })

  it('字符串数组映射为选项并过滤空值', () => {
    expect(toTextOptions(['停车费', '', '过路费'])).toEqual([
      { value: '停车费', label: '停车费' },
      { value: '过路费', label: '过路费' }
    ])
  })

  it('缺失名称的行被丢弃', () => {
    expect(toDriverOptions([{ driverId: 1, driverName: '' }])).toHaveLength(0)
    expect(toVehicleOptions([{ vehicleId: '1', vehicleNumber: '' }])).toHaveLength(0)
  })
})

describe('下拉兜底', () => {
  it('未开启 VITE_SELECTION_API 时使用本地选项且不触发加载', async () => {
    await loadSelectionOptions()
    expect(selectionLoaded.value).toBe(false)
    expect(driverOptions.length).toBeGreaterThan(0)
    expect(vehicleOptions.length).toBeGreaterThan(0)
    expect(shipperOptions.length).toBeGreaterThan(0)
    expect(categoryOptions.length).toBeGreaterThan(0)
    expect(oilCardOptions.length).toBeGreaterThan(0)
  })
})
