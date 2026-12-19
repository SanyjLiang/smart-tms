import { dispatchRecords } from '@/apis/order/dispatch-records'
import { getWaybillDetail, waybills } from '@/views/waybill/detail-data'
import type { WaybillVoucherDTO, WaybillVoucherModifyDTO, WaybillVoucherVO } from './type'

const storagePrefix = 'tms:waybill-vouchers:'
const storageKey = (id: string) => `${storagePrefix}${id}`

export function readMockVouchers(id: string): WaybillVoucherVO[] {
  const raw = localStorage.getItem(storageKey(id))
  if (raw) {
    try {
      const records = JSON.parse(raw)
      if (Array.isArray(records)) return records
    } catch {
      // 本地记录损坏时仍可查看示例凭证。
    }
  }
  const waybill = getWaybillDetail(id)
  if (!waybill) return []
  return [waybill.loadingVoucher, waybill.unloadingVoucher].flatMap((record, index) => {
    if (!record) return []
    return [
      {
        waybillVoucherId: `${id}-${index + 1}`,
        waybillId: id,
        type: index === 0 ? (1 as const) : (2 as const),
        createTime: record.submittedAt,
        createUserName: record.submitter,
        attachment: record.images.map((image) => ({ fileName: image.name, fileUrl: image.url }))
      }
    ]
  })
}

export function saveMockVoucher(
  data: WaybillVoucherDTO | WaybillVoucherModifyDTO,
  voucherId?: string | number
) {
  const id = String(data.waybillId ?? '')
  if (!getWaybillDetail(id)) throw new Error('运单不存在')
  const records = readMockVouchers(id)
  const index =
    voucherId == null
      ? -1
      : records.findIndex((record) => String(record.waybillVoucherId) === String(voucherId))
  if (voucherId != null && index < 0) throw new Error('凭证不存在')
  const changes = Object.fromEntries(
    Object.entries(data).filter(([, value]) => value !== undefined)
  )
  const record: WaybillVoucherVO = {
    createUserName: '当前用户',
    ...records[index],
    ...changes,
    waybillVoucherId: voucherId ?? crypto.randomUUID(),
    createTime: data.createTime
  }
  if (index < 0) records.push(record)
  else records[index] = record
  localStorage.setItem(storageKey(id), JSON.stringify(records))
}

/**
 * 删除本地 Mock 凭证（真实模式由 j9 `DELETE /waybill/voucher/remove/{id}` 处理）。
 * @param voucherId 凭证主键
 * @returns 是否找到并删除
 */
export function removeMockVoucher(voucherId: string | number): boolean {
  // 示例运单的凭证未写入 localStorage，需要按运单 ID 逐个比对
  const ids = new Set<string>([
    ...waybills.map((item) => String(item.waybillId)),
    ...dispatchRecords.all().map(({ waybill }) => String(waybill.waybillId))
  ])
  for (let index = 0; index < localStorage.length; index += 1) {
    const key = localStorage.key(index)
    if (key?.startsWith(storagePrefix)) ids.add(key.slice(storagePrefix.length))
  }
  for (const id of ids) {
    const records = readMockVouchers(id)
    const index = records.findIndex(
      (record) => String(record.waybillVoucherId) === String(voucherId)
    )
    if (index < 0) continue
    records.splice(index, 1)
    localStorage.setItem(storageKey(id), JSON.stringify(records))
    return true
  }
  return false
}
