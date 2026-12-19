import { expect, it, vi } from 'vitest'
import { parseJsonBigIntSafe } from '@/utils/json'
import {
  addFleetDrivers,
  addFleetVehicles,
  deleteFleets,
  getFleetDetail,
  removeFleetDriver,
  removeFleetVehicles,
  saveFleet
} from '@/apis/affairs'

const request = vi.hoisted(() => vi.fn())
vi.mock('@/plugins/http', () => ({
  useHttp: () => ({ get: request, post: request, delete: request })
}))
vi.mock('@/config/env', () => ({ USE_REAL_API: true }))
vi.mock('@/stores/user', () => ({ useUserStore: vi.fn() }))

it('preserves distinct long IDs through fleet detail, editing and bindings', async () => {
  const id = '2132281093465903105'
  const other = '2132281093465903107'
  const data = parseJsonBigIntSafe(`{"fleetId":${id},"managerId":${other}}`)
  request.mockResolvedValue({ code: 10000, data })
  const row = await getFleetDetail(id)
  expect(request.mock.lastCall?.[0]).toBe(`/team/fleet/detail/${id}`)
  await saveFleet(row, row.id)
  expect(request.mock.lastCall?.[1]).toMatchObject({ fleetId: id, managerId: other })
  await addFleetDrivers(id, [other, id])
  expect(request.mock.lastCall?.[1]).toEqual({ fleetId: id, driverIdList: [other, id] })
  await removeFleetDriver(other)
  expect(request.mock.lastCall?.[1]).toEqual({ fleetItemId: other })
  for (const fn of [addFleetVehicles, removeFleetVehicles]) {
    await fn(id, [other, id])
    expect(request.mock.lastCall?.[1]).toEqual({ teamId: id, vehicleIds: [other, id] })
  }
  await deleteFleets([id, other])
  expect(request.mock.lastCall?.[1]).toEqual({ teamIds: [id, other] })
})
