/**
 * 油卡充值提交记录（原型 `waybill-recharge.html` → 列表页的交接）。
 *
 * 原型口径：油卡充值从应付结算里剥离成独立流程，「运输完成且未提交应付结算」的运单，
 * 只要应付明细含油卡费用项且没提交过充值，列表卡片就显示「油卡充值」；提交成功后不再显示。
 *
 * 批注：C8 平台只有提交接口（`POST /app/platform/waybill/oil-card-recharge`），没有
 * 「油卡充值申请列表」查询接口，所以这里按原型做法本地记一份已提交的运单 ID；
 * 已提交审核通过后，费用明细里的油卡项 `paidCostAmount` 会覆盖 `costAmount`，
 * 列表页同时用这个口径判断已充值（见 `pages/waybill/index.vue`）。
 */
const STORAGE_KEY = 'tms:waybill-oil-recharged'

function readIds(): string[] {
  try {
    const raw = uni.getStorageSync(STORAGE_KEY)
    const data = typeof raw === 'string' ? JSON.parse(raw) : raw
    return Array.isArray(data) ? data.map(item => String(item)) : []
  }
  catch {
    return []
  }
}

/** 记一次油卡充值提交（充值页提交成功后调用） */
export function markOilRecharged(waybillId?: string | number | null): void {
  const key = String(waybillId ?? '').trim()
  if (!key)
    return
  try {
    const ids = readIds()
    if (!ids.includes(key)) {
      ids.push(key)
      uni.setStorageSync(STORAGE_KEY, JSON.stringify(ids))
    }
  }
  catch {
    // 存储不可用时忽略：只是少隐藏一次按钮，后端仍会校验重复提交
  }
}

/** 该运单是否已提交过油卡充值 */
export function isOilRecharged(waybillId?: string | number | null): boolean {
  const key = String(waybillId ?? '').trim()
  if (!key)
    return false
  return readIds().includes(key)
}

/** 调试用：清空记录 */
export function clearOilRecharged(): void {
  try {
    uni.removeStorageSync(STORAGE_KEY)
  }
  catch {
    // ignore
  }
}
