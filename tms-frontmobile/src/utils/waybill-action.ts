import type { AppRole, PayStatus, Waybill } from '../api/business/types'
import type { RecordAction } from '../types/mobile'
import { PAY_STATUS, WAYBILL_STATUS } from '../api/business/types'

/**
 * 运单动作上下文。
 *
 * 按钮矩阵严格对齐两份运单列表原型：
 * - 平台端 `pages/platform/waybill/waybill.html`（`buildOps`）：
 *   待接单 = 作废；
 *   运输中 = 装卸货 / 完成 / 费用 / 作废；
 *   运输完成 = （未申请应付结算：油卡充值[应付明细含油卡且未充值] / 应付结算 / 费用；已提交：费用）+ 作废；
 *   作废 = 无操作按钮。
 * - 司机端 `pages/driver/waybill/waybill.html`（`buildOps`）：
 *   待接单 = 接单；运输中 = 装卸货 / 完成 / 在途费用；其余（运输完成、作废）= 在途费用。
 *
 * `allowedActions` 为后端下发时的首选依据；未下发时退回「状态 + 角色 + 权限」兜底。
 */
export interface WaybillActionContext {
  /** 当前角色；不传时兼容旧调用，按「司机 + 员工」都允许处理 */
  role?: AppRole
  /** 付款状态：0 未申请 / 10 未支付 / 20 已支付 */
  payStatus?: PayStatus
  /** 发车时间（历史字段，原型已无「发车」按钮，仅保留兼容） */
  departTime?: string
  /** 后端下发的可执行动作；有值时优先使用 */
  allowedActions?: string[]
  /** 应付明细里是否含「油卡」费用项（列表页按费用数据前置查询） */
  hasOilCardFee?: boolean
  /** 油卡是否已充值（本地提交记录 / 费用已支付金额覆盖） */
  oilRecharged?: boolean
  canAccept?: boolean
  canDepart?: boolean
  canVoucher?: boolean
  canFinish?: boolean
  canTransit?: boolean
  canEditFee?: boolean
  canSettle?: boolean
  canVoid?: boolean
}

/** 动作 key 与后端 allowedActions 的对应关系 */
const ALLOWED_ACTION_ALIAS: Record<string, string[]> = {
  receive: ['accept', 'receive'],
  depart: ['depart'],
  voucher: ['voucher', 'load', 'unload'],
  finish: ['finish'],
  transit: ['transit'],
  expense: ['fee', 'expense', 'editFee'],
  settle: ['settle', 'settlePayable', 'payableSettlement'],
  recharge: ['oilCardRecharge', 'recharge', 'oilRecharge'],
  void: ['void', 'cancel'],
}

/**
 * 生成运单按钮矩阵（纯函数，列表卡片使用）。
 *
 * @param row 至少包含运单状态
 * @param ctx 角色、付款状态、油卡费用标记与权限
 */
export function buildWaybillActions(
  row: Pick<Waybill, 'waybillStatus'> & { payStatus?: PayStatus, departTime?: string },
  ctx: WaybillActionContext = {},
): RecordAction[] {
  const actions: RecordAction[] = []
  const isDriver = ctx.role !== 'staff'
  const isStaff = ctx.role !== 'driver'
  const enabled = (flag?: boolean) => flag !== false

  /** 后端 allowedActions 存在时按它收口，否则放行给状态/角色判断 */
  function backendAllows(key: string): boolean {
    if (!ctx.allowedActions?.length)
      return true
    const aliases = ALLOWED_ACTION_ALIAS[key] ?? [key]
    return aliases.some(alias => ctx.allowedActions?.includes(alias))
  }

  function add(key: string, label: string, type: RecordAction['type'] = 'default', allowed = true) {
    if (!allowed || !backendAllows(key))
      return
    actions.push({ key, label, type })
  }

  switch (row.waybillStatus) {
    case WAYBILL_STATUS.WAIT_RECEIVE:
      // 平台端待接单只有「作废」；司机端待接单只有「接单」
      add('receive', '接单', 'primary', isDriver && enabled(ctx.canAccept))
      add('void', '作废', 'danger', isStaff && enabled(ctx.canVoid))
      break

    case WAYBILL_STATUS.TRANSPORT:
      // 原型：装卸货（蓝）/ 完成（平台端蓝、司机端素色）/ 费用（平台端）/ 在途费用（司机端）/ 作废（平台端）
      add('voucher', '装卸货', 'primary', enabled(ctx.canVoucher))
      add('finish', '完成', isStaff ? 'primary' : 'default', enabled(ctx.canFinish))
      add('expense', '费用', 'default', isStaff && enabled(ctx.canEditFee))
      add('transit', '在途费用', 'default', isDriver && enabled(ctx.canTransit))
      add('void', '作废', 'danger', isStaff && enabled(ctx.canVoid))
      break

    case WAYBILL_STATUS.COMPLETE: {
      if (isStaff) {
        const unpaid = ctx.payStatus == null || ctx.payStatus === PAY_STATUS.NO_APPLY
        if (unpaid) {
          // 原型：油卡充值从应付结算剥离；应付明细含油卡且未充值时显示
          add('recharge', '油卡充值', 'primary', enabled(ctx.canSettle) && !!ctx.hasOilCardFee && !ctx.oilRecharged)
          add('settle', '应付结算', 'primary', enabled(ctx.canSettle) || enabled(ctx.canEditFee))
        }
        add('expense', '费用', 'default', enabled(ctx.canEditFee))
        add('void', '作废', 'danger', enabled(ctx.canVoid))
      }
      else {
        add('transit', '在途费用', 'default', enabled(ctx.canTransit))
      }
      break
    }

    case WAYBILL_STATUS.CANCEL:
      // 平台端作废运单无操作按钮；司机端仍有「在途费用」入口
      add('transit', '在途费用', 'default', isDriver && enabled(ctx.canTransit))
      break

    default:
      add('transit', '在途费用', 'default', isDriver && enabled(ctx.canTransit))
      break
  }

  return actions
}
