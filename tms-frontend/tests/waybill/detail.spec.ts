import { beforeEach, describe, expect, it, vi } from 'vitest'
import { createPinia, setActivePinia } from 'pinia'
import {
  addLoadingVoucher,
  getWaybillDetail,
  listLoadUnloadRecords,
  modifyLoadingVoucher
} from '@/apis/waybill'
import { normalizeAttachments } from '@/apis/waybill/attachments'
import { useWaybillDetailStore } from '@/stores/waybill-detail'

const http = vi.hoisted(() => ({ get: vi.fn(), post: vi.fn(), put: vi.fn() }))
vi.mock('@/plugins/http', () => ({ useHttp: () => http }))

const success = (data?: unknown) => ({ code: 10000, data })

beforeEach(() => {
  vi.resetAllMocks()
  setActivePinia(createPinia())
})

describe('运单详情与凭证', () => {
  it('按文档查询详情与凭证，用运单 ID 保留大整数精度', async () => {
    const id = '9123456789012345678'
    const detail = { waybillId: id, waybillNumber: 'TYD-001' }
    const unloading = { type: 2, waybillVoucherId: '21' }
    http.get
      .mockResolvedValueOnce(success(detail))
      .mockResolvedValueOnce(success([unloading]))

    expect(await getWaybillDetail(id)).toEqual(detail)
    expect(await listLoadUnloadRecords(id, 2)).toEqual([unloading])
    expect(http.get.mock.calls).toEqual([
      [`/j9-transport/waybill/query-detail/${id}`],
      [`/j9-transport/waybill/voucher/get-voucher-list-by-waybill-id/${id}`]
    ])
  })

  it('新增与编辑使用各自的主键和附件字段，业务失败会抛出错误', async () => {
    const input = {
      waybillId: '1',
      type: 2 as const,
      attachment: 'pr/voucher.png',
      sceneAttachment: 'pr/scene.png',
      poundListAttachment: 'pr/pound.png',
      poundListQuantity: 38.5,
      createTime: '2026-12-03 08:00:00'
    }
    http.post.mockResolvedValueOnce(success(4))
    http.put.mockResolvedValueOnce(success(false))
    await addLoadingVoucher(input)
    await expect(
      modifyLoadingVoucher({
        waybillVoucherId: '4',
        attachment: input.attachment,
        sceneAttachment: input.sceneAttachment,
        poundListAttachment: input.poundListAttachment,
        poundListQuantity: input.poundListQuantity,
        createTime: input.createTime
      })
    ).rejects.toThrow('修改凭证失败')
    expect(http.post).toHaveBeenCalledWith('/j9-transport/waybill/voucher/add', input, {
      showLoading: true
    })
    expect(http.put).toHaveBeenCalledWith(
      '/j9-transport/waybill/voucher/modify',
      expect.objectContaining({ waybillVoucherId: '4', createTime: input.createTime }),
      { showLoading: true }
    )
  })

  it('先发出的请求晚返回时，保留重查获得的最新运单', async () => {
    let finishOld: (value: ReturnType<typeof success>) => void = () => {}
    http.get
      .mockImplementationOnce(
        () =>
          new Promise((resolve) => {
            finishOld = resolve
          })
      )
      .mockResolvedValueOnce(success([]))
      .mockResolvedValueOnce(success({ waybillId: '1', waybillNumber: 'NEW' }))
      .mockResolvedValueOnce(success([{ type: 2 }]))
    const store = useWaybillDetailStore()
    const old = store.load('1')
    await store.load('1')
    finishOld(success({ waybillId: '1', waybillNumber: 'OLD' }))
    await old
    expect(store.entries['1']?.detail?.waybillNumber).toBe('NEW')
    expect(store.entries['1']?.records).toEqual([{ type: 2 }])
  })

  it('附件区分上传 Key 与后端给出的访问 URL', () => {
    expect(
      normalizeAttachments('["pr/a.png",{"fileKey":"pr/b.png","url":"https://example.test/b.png"}]')
    ).toMatchObject([
      { fileKey: 'pr/a.png' },
      { fileKey: 'pr/b.png', fileUrl: 'https://example.test/b.png' }
    ])
    expect(
      normalizeAttachments(['javascript:alert(1)', '//example.test/a.png', '/assets/pound.png'])
    ).toEqual([
      { fileKey: 'javascript:alert(1)' },
      { fileKey: '//example.test/a.png' },
      { fileUrl: '/assets/pound.png' }
    ])
  })
})
