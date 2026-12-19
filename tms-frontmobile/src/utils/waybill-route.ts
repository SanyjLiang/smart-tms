import type { Waybill } from '../api/business/types'

/**
 * 运单列表卡片的跳转目标（纯函数，方便 `tools/verify` 直接断言参数）。
 *
 * 批注：本项目用 `@wot-ui/router`，**按 name 跳转时只有 `params` 会拼进 URL**
 * （router 内部 `finalQuery = to.params`，写 `query` 会被丢掉），
 * 目标页 `onLoad` 拿不到参数就会白屏，所以这里统一产出 `{ name, params }`。
 */

export interface WaybillRouteTarget {
  name: string
  params: Record<string, string>
}

export interface WaybillRouteTargets {
  /** 运单详情 */
  detail: WaybillRouteTarget
  /** 装卸货记录（详情/列表的「装卸货」入口，携带运单 ID） */
  voucher: WaybillRouteTarget
  /** 在途费用 */
  transit: WaybillRouteTarget
  /** 运单费用明细（原型 waybill-expense.html） */
  expense: WaybillRouteTarget
  /** 提交应付结算（原型 waybill-settle.html） */
  settle: WaybillRouteTarget
  /** 油卡充值（原型 waybill-recharge.html） */
  recharge: WaybillRouteTarget
}

export function waybillRouteTargets(row: Pick<Waybill, 'waybillId' | 'waybillNumber' | 'waybillStatus'> & {
  vehicleId?: string
  vehicleNumber?: string
  payStatus?: number
}): WaybillRouteTargets {
  const waybillId = String(row.waybillId ?? '').trim()
  const waybillNumber = String(row.waybillNumber ?? '')
  const payStatus = row.payStatus == null ? '' : String(row.payStatus)
  return {
    detail: { name: 'waybill-detail', params: { waybillId } },
    // 装卸货流程：只带运单 ID，进页面后按「运单 + 类型」加载已有记录
    voucher: { name: 'waybill-loadunload', params: { waybillId } },
    transit: {
      name: 'waybill-transit',
      params: {
        waybillId,
        waybillNumber,
        vehicleId: String(row.vehicleId ?? ''),
        vehicleNumber: String(row.vehicleNumber ?? ''),
        waybillStatus: String(row.waybillStatus ?? ''),
      },
    },
    expense: { name: 'waybill-expense', params: { waybillId, waybillNumber } },
    settle: { name: 'waybill-settle', params: { waybillId, waybillNumber, payStatus } },
    recharge: { name: 'waybill-recharge', params: { waybillId, waybillNumber } },
  }
}
