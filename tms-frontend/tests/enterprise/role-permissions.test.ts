import { beforeEach, expect, it, vi } from 'vitest'
import { resolveRolePermissions } from '@/views/enterprise/service'

const request = vi.hoisted(() => vi.fn())
vi.mock('@/plugins/http', () => ({ DataUpType: { form: 0 }, useHttp: () => ({ request }) }))
vi.mock('@/apis/login', () => ({ getEnterprise: vi.fn() }))
vi.mock('@/stores/user', () => ({ useUserStore: vi.fn() }))

const menus = [{ menuId: 1, menuName: '订单', children: [{ menuId: '2', menuName: '查询' }] }]
beforeEach(() => request.mockReset())

it('角色已返回菜单时不重复查询，允许无已选权限的角色', async () => {
  const data = await resolveRolePermissions({ menuTreeList: menus, selectedMenuId: [] })
  expect(data).toEqual({ menus, selected: [] })
  expect(request).not.toHaveBeenCalled()
})

it('空树从菜单接口补齐，兼容数字和字符串 ID', async () => {
  request.mockResolvedValue({ code: 10000, data: menus })
  const data = await resolveRolePermissions({ menuTreeList: [], selectedMenuId: ['1', 2] })
  expect(request).toHaveBeenCalledWith('get', '/system-settings/menus/tree', expect.anything())
  expect(data).toEqual({ menus, selected: ['1', 2] })
})

it('缺少已选列表时不当作空权限', async () => {
  await expect(resolveRolePermissions({ menuTreeList: menus })).rejects.toThrow('已选权限')
})

it('菜单仍为空或包含未匹配权限时拒绝加载', async () => {
  request.mockResolvedValue({ code: 10000, data: [] })
  await expect(resolveRolePermissions({ selectedMenuId: [] })).rejects.toThrow('菜单为空')
  await expect(resolveRolePermissions({ menuTreeList: menus, selectedMenuId: [3] })).rejects.toThrow('暂停保存')
})
