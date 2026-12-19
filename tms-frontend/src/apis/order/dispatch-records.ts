import type { WaybillDetailVO } from '@/apis/waybill/type'
import { createLocalTable } from '@/utils/local-store'

export interface DispatchedGoods {
  orderGoodsId: number | string
  name: string
  unit: string
  goodsQuantity: number
  remark?: string
}

export interface DispatchRecord {
  waybill: WaybillDetailVO
  goods: DispatchedGoods[]
}

// 余量由运单反算，模拟提交只需要一次持久化写入。
export const dispatchRecords = createLocalTable<DispatchRecord>('tms:dispatch:v1', () => [])

export function recordsForOrder(orderId: number | string) {
  return dispatchRecords.all().filter(({ waybill }) => String(waybill.orderId) === String(orderId))
}
