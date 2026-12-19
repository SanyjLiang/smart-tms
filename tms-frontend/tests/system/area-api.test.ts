import { beforeEach, describe, expect, it, vi } from 'vitest'
import { listAreaNodes, listAreasPage, saveArea, removeArea } from '@/apis/system/area-store'

const http = vi.hoisted(() => ({ get: vi.fn(), post: vi.fn(), put: vi.fn(), delete: vi.fn() }))
vi.mock('@/plugins/http', () => ({ useHttp: () => http }))

const row = {
  areaCode: 330106,
  parentCode: 330100,
  areaName: '西湖区',
  fullName: '浙江省|杭州市|西湖区',
  depth: 3,
  childCount: 0
}

beforeEach(() => vi.resetAllMocks())

describe('地区管理真实接口', () => {
  it('按上级读取目录，根节点编码为 0', async () => {
    http.get.mockResolvedValue({ code: 10000, data: [] })
    await expect(listAreaNodes(0)).resolves.toEqual([])
    expect(http.get).toHaveBeenCalledWith('/sysmanager/area/query-area-name-list', {
      parentCode: 0
    })
  })

  it('按上级、名称与页码查询，使用后端总数', async () => {
    http.get.mockResolvedValue({ code: 10000, data: { rows: [row], total: 19 } })
    await expect(listAreasPage(330100, ' 区 ', 2, 10)).resolves.toEqual({ rows: [row], total: 19 })
    expect(http.get).toHaveBeenCalledWith('/sysmanager/area/query-area-list', {
      parentCode: 330100,
      areaName: '区',
      pageIndex: 2,
      pageSize: 10
    })
  })

  it('新增提交上级，编辑仅提交编码、名称、全称', async () => {
    const { areaCode, areaName, fullName } = row
    const data = { areaCode, areaName, fullName }
    http.post.mockResolvedValue({ code: 10000, data: areaCode })
    http.put.mockResolvedValue({ code: 10000, data: areaCode })
    await saveArea(row, false)
    await saveArea(row, true)
    expect(http.post).toHaveBeenCalledWith('/sysmanager/area/add-area', {
      ...data,
      parentCode: 330100
    })
    expect(http.put).toHaveBeenCalledWith('/sysmanager/area/modify-area', data)
  })

  it('非法编码和空名称不发请求', async () => {
    await expect(saveArea({ ...row, areaCode: 4294967296 }, false)).rejects.toThrow()
    await expect(saveArea({ ...row, areaName: ' ' }, false)).rejects.toThrow()
    expect(http.post).not.toHaveBeenCalled()
  })

  it('仅允许删除没有下级的地区', async () => {
    await expect(removeArea({ ...row, childCount: 1 })).rejects.toThrow()
    expect(http.delete).not.toHaveBeenCalled()
    http.delete.mockResolvedValue({ code: 10000, data: row.areaCode })
    await removeArea(row)
    expect(http.delete).toHaveBeenCalledWith('/sysmanager/area/delete-area/330106')
  })

  it('服务报错时不回退到示例数据', async () => {
    http.get.mockResolvedValue({ code: 9994, message: '查询失败' })
    await expect(listAreasPage(0)).rejects.toThrow('查询失败')
  })
})
