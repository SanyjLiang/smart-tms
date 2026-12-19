import { expect, it, vi } from 'vitest'
import { exportCustomerDaily, exportVehicleWaybill } from '@/apis/report'

const getFile = vi.hoisted(() => vi.fn())
vi.mock('@/plugins/http', () => ({ useHttp: () => ({ getFile }) }))
vi.mock('@/mocks', () => ({ MOCK_BUSINESS_ENABLED: false }))

it('adds pagination to report exports and keeps date and vehicle filters', async () => {
  getFile.mockResolvedValue({ data: new Blob(['export']), headers: {} })
  const dates = { startDate: '2026-12-01', endDate: '2026-12-31' }
  await exportCustomerDaily(dates)
  expect(getFile).toHaveBeenCalledWith(
    expect.stringContaining('/customerDaily/statistic/export'),
    expect.objectContaining({ pageIndex: 1, pageSize: 1, ...dates }),
    expect.any(Object)
  )
  await exportVehicleWaybill({ vehicleIdList: [12, 34] })
  expect(getFile).toHaveBeenCalledWith(
    expect.stringContaining('/count-vehicle-waybill/export'),
    expect.objectContaining({ pageIndex: 1, pageSize: 1, vehicleIdList: [12, 34] }),
    expect.any(Object)
  )
})
