import { beforeEach, describe, expect, it, vi } from 'vitest'

const { http } = vi.hoisted(() => ({ http: { get: vi.fn(), post: vi.fn() } }))
vi.mock('@/plugins/http', () => ({ useHttp: () => http }))

import {
  listAreaOptions,
  listDriverOptions,
  listFleetOptions,
  listVehicleOptions
} from '@/apis/waybill/options'

beforeEach(() => vi.clearAllMocks())

describe('运单下拉使用当前网关服务契约', () => {
  it('司机使用 POST 分页和 keyWords，保留字符串主键', async () => {
    http.post.mockResolvedValue({
      code: 10000,
      data: { rows: [{ driverId: '9007199254740993', driverName: '司机甲' }] }
    })
    await expect(listDriverOptions(' 张 ')).resolves.toEqual([
      { value: '9007199254740993', label: '司机甲' }
    ])
    expect(http.post).toHaveBeenCalledWith('/affairs/driver/page/query', {
      keyWords: '张',
      pageIndex: 1,
      pageSize: 100
    })
  })

  it('车辆使用 POST 分页和后端要求的空筛选值', async () => {
    http.post.mockResolvedValue({
      code: 10000,
      data: { rows: [{ vehicleId: 'v1', vehicleNumber: '沪A12345' }] }
    })
    await expect(listVehicleOptions()).resolves.toEqual([{ value: 'v1', label: '沪A12345' }])
    expect(http.post).toHaveBeenCalledWith('/affairs/vehicle/page/query', {
      pageIndex: 1,
      pageSize: 100,
      enterpriseIdList: [],
      vehicleType: '',
      vehicleKeyWords: ''
    })
  })

  it('车队使用 GET 分页接口', async () => {
    http.get.mockResolvedValue({
      code: 10000,
      data: { rows: [{ fleetId: 'f1', fleetName: '车队甲' }] }
    })
    await expect(listFleetOptions()).resolves.toEqual([{ value: 'f1', label: '车队甲' }])
    expect(http.get).toHaveBeenCalledWith('/affairs/team/fleet/page', {
      pageIndex: 1,
      pageSize: 100
    })
  })

  it('地区使用 sysmanager，正确区分父节点和叶节点', async () => {
    http.get.mockResolvedValue({
      code: 10000,
      data: {
        rows: [
          { areaCode: 110000, areaName: '北京市', childCount: 1 },
          { areaCode: 110101, areaName: '东城区', childCount: '0' }
        ]
      }
    })
    await expect(listAreaOptions('0')).resolves.toEqual([
      { code: '110000', name: '北京市', leaf: false },
      { code: '110101', name: '东城区', leaf: true }
    ])
    expect(http.get).toHaveBeenCalledWith('/sysmanager/area/query-area-list', {
      parentCode: '0',
      pageIndex: 1,
      pageSize: 500
    })
  })

  it('业务失败不能伪装成空下拉', async () => {
    http.post.mockResolvedValue({ code: 9994, message: '无法获取企业信息', data: null })
    await expect(listDriverOptions()).rejects.toThrow('无法获取企业信息')
  })
})
