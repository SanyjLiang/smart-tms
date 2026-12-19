import type { FlowAuditStatus, PayStatus, WaybillStatus } from './types'
import { FLOW_AUDIT_STATUS, PAY_STATUS, WAYBILL_STATUS } from './types'

/** 徽章色调（对应 components/detail/status-badge.vue 的 CSS 类） */
export type BadgeTone = 'wait' | 'transit' | 'done' | 'apply' | 'paid' | 'cancel' | 'pass' | 'pending' | 'reject'

/** 运单状态 → 徽章色调（列表用 plain 变体、详情用 bordered 变体，配色由组件区分） */
export function waybillBadgeTone(status?: WaybillStatus): BadgeTone {
  switch (status) {
    case WAYBILL_STATUS.WAIT_RECEIVE:
      return 'wait'
    case WAYBILL_STATUS.TRANSPORT:
      return 'transit'
    case WAYBILL_STATUS.COMPLETE:
      return 'done'
    case WAYBILL_STATUS.CANCEL:
      return 'cancel'
    default:
      return 'cancel'
  }
}

/** 费用/付款状态 → 徽章色调（未申请紫、已支付绿） */
export function payBadgeTone(status?: PayStatus): BadgeTone {
  switch (status) {
    case PAY_STATUS.NO_APPLY:
      return 'apply'
    case PAY_STATUS.PAID:
      return 'paid'
    case PAY_STATUS.NO_PAY:
      return 'wait'
    case PAY_STATUS.PAID_FAIL:
      return 'reject'
    default:
      return 'cancel'
  }
}

/** 审核状态 → 徽章/文字色调 */
export function auditBadgeTone(status?: FlowAuditStatus): BadgeTone {
  switch (status) {
    case FLOW_AUDIT_STATUS.WAIT:
    case FLOW_AUDIT_STATUS.PROCESSING:
      return 'pending'
    case FLOW_AUDIT_STATUS.PASS:
      return 'pass'
    case FLOW_AUDIT_STATUS.REJECT:
      return 'reject'
    default:
      return 'cancel'
  }
}
