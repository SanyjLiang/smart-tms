import { beforeEach, describe, expect, it, vi } from 'vitest'
import { flushPromises, mount } from '@vue/test-utils'
import { createPinia, setActivePinia } from 'pinia'
import ElementPlus from 'element-plus'

const mocks = vi.hoisted(() => ({
  getCustomerNew: vi.fn<(query: Record<string, unknown>) => Promise<unknown>>(),
  queryFileUrl: vi.fn<(fileId: string | number) => Promise<string | undefined>>(),
  listReceiveFlow: vi.fn<(query: Record<string, unknown>) => Promise<unknown>>(),
  listPayFlow: vi.fn<(query: Record<string, unknown>) => Promise<unknown>>(),
  getCapitalFlowSummary: vi.fn<(query: Record<string, unknown>) => Promise<unknown>>()
}))

vi.mock('@/apis/report', () => ({
  getCustomerNew: mocks.getCustomerNew,
  listReceiveFlow: mocks.listReceiveFlow,
  listPayFlow: mocks.listPayFlow,
  getCapitalFlowSummary: mocks.getCapitalFlowSummary
}))
vi.mock('@/apis/waybill/files', async (importOriginal) => {
  const actual = await importOriginal<typeof import('@/apis/waybill/files')>()
  return { ...actual, queryFileUrl: mocks.queryFileUrl }
})

import CustomerNew from '@/views/report/CustomerNew.vue'
import CapitalFlow from '@/views/report/CapitalFlow.vue'
import WaybillAttachmentList from '@/views/waybill/WaybillAttachmentList.vue'

describe('统计报表页面', () => {
  beforeEach(() => {
    setActivePinia(createPinia())
    mocks.getCustomerNew.mockReset()
    mocks.queryFileUrl.mockReset()
    mocks.listReceiveFlow.mockReset()
    mocks.listPayFlow.mockReset()
    mocks.getCapitalFlowSummary.mockReset()
  })

  it('客户新增按接口返回渲染 12 个月', async () => {
    mocks.getCustomerNew.mockResolvedValue({
      monthList: Array.from({ length: 12 }, (_, index) => ({
        month: `2026-${String(index + 1).padStart(2, '0')}`,
        count: index + 1
      }))
    })
    const wrapper = mount(CustomerNew, { global: { plugins: [ElementPlus] } })
    await flushPromises()
    await flushPromises()
    expect(mocks.getCustomerNew).toHaveBeenCalled()
    expect(wrapper.text()).toContain('2026-01')
    expect(wrapper.text()).toContain('2026-12')
    expect(wrapper.text()).toContain('全年新增客户')
  })

  it('手机上传的 fileId 在 PC 端换取访问地址后回显', async () => {
    mocks.queryFileUrl.mockResolvedValue('/api/file/download/123')
    const wrapper = mount(WaybillAttachmentList, {
      props: {
        attachments: [{ fileKey: '123', fileName: '装货磅单.png' }]
      },
      global: { plugins: [ElementPlus] }
    })
    await flushPromises()
    await flushPromises()
    expect(mocks.queryFileUrl).toHaveBeenCalledWith('123')
    const link = wrapper.find('a')
    expect(link.exists()).toBe(true)
    expect(link.attributes('href')).toBe('/api/file/download/123')
    expect(link.text()).toContain('装货磅单.png')
  })

  it('资金流水应收/应付页签使用各自列和汇总', async () => {
    mocks.listReceiveFlow.mockResolvedValue({
      rows: [
        {
          verificationTime: '2026-12-01',
          shortName: '锦程物流',
          verificationAmount: 400,
          receiveOrderNumber: 'SK2026120001',
          rowKey: 'receive-1'
        }
      ],
      total: 1
    })
    mocks.listPayFlow.mockResolvedValue({ rows: [], total: 0 })
    mocks.getCapitalFlowSummary.mockResolvedValue({ receiveAmount: 400, payAmount: 1000 })
    const wrapper = mount(CapitalFlow, { global: { plugins: [ElementPlus] } })
    await flushPromises()
    await flushPromises()
    expect(mocks.listReceiveFlow).toHaveBeenCalled()
    expect(wrapper.text()).toContain('应收已核销')
    expect(wrapper.text()).toContain('锦程物流')
    expect(wrapper.text()).toContain('SK2026120001')
  })
})
