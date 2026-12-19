import { beforeEach, describe, expect, it, vi } from 'vitest'
import { getEntityConfig } from '@/views/business/entity-configs'
import { getCostItemOptions, getFleetOptions } from '@/views/business/configs/options'

vi.mock('@/config/env', async (importOriginal) => ({
  ...(await importOriginal<typeof import('@/config/env')>()),
  USE_REAL_API: false
}))

beforeEach(() => {
  localStorage.clear()
})

describe('车务与费用基础资料配置', () => {
  it('司机、车辆、挂车提供经营方式筛选', () => {
    for (const key of ['driver', 'vehicle', 'bracket']) {
      const config = getEntityConfig(key)
      expect(config?.statusKey).toBe('businessMode')
      expect(config?.tabs?.map((tab) => tab.value)).toEqual(['all', 1, 2, 3])
      expect(config?.columns.find((column) => column.prop === 'businessMode')?.filter).toMatchObject({
        type: 'select',
        options: expect.arrayContaining([
          expect.objectContaining({ value: 1 }),
          expect.objectContaining({ value: 2 }),
          expect.objectContaining({ value: 3 })
        ])
      })
    }
  })

  it('车辆新增表单包含后端必填的 VIN', () => {
    const vehicle = getEntityConfig('vehicle')
    const items =
      typeof vehicle?.formItems === 'function' ? vehicle.formItems() : vehicle?.formItems
    expect(items?.some((item) => item.prop === 'vin' && item.required)).toBe(true)
  })

  it('耗材盘点显示盘点状态，ETC 不再直接暴露车辆 ID', () => {
    const check = getEntityConfig('consumableCheck')
    const etc = getEntityConfig('etcCard')
    expect(check?.columns.some((column) => column.prop === 'status')).toBe(true)
    expect(etc?.columns.some((column) => column.prop === 'useVehicleId')).toBe(false)
    expect(etc?.columns.some((column) => column.prop === 'vehicleNumber')).toBe(true)
  })
})

describe('业务表单选项', () => {
  it('费用项目首次读取即有示例选项，并保持排序', () => {
    const options = getCostItemOptions()
    expect(options.map((item) => item.label)).toEqual(['运费', '装货费', '过路费', '油卡充值'])
    expect(options[1]).toMatchObject({ label: '装货费', type: 1, category: 1 })
  })

  it('调度车队选项只取审核通过车队', () => {
    const options = getFleetOptions()
    expect(options.map((item) => item.label)).toEqual(['杭州运顺车队', '宁波港区车队'])
  })
})
