/**
 * 运单列表刷新通知。
 *
 * 调度生成运单等跨模块动作完成后，调用 `notifyWaybillRefresh()` 打标记并广播事件；
 * 运单列表在下一次 `onActivated`（从其他页面返回）或收到事件时刷新。
 *
 * 用模块级标记而不是只依赖事件：列表被 KeepAlive 缓存但未挂载监听时，
 * 标记仍会保留，激活后能被消费，避免「通知早于页面监听」导致漏刷新。
 */
export const WAYBILL_REFRESH_EVENT = 'waybill:refresh'

let dirty = false

/** 通知运单列表：数据可能已变化，需要刷新 */
export function notifyWaybillRefresh() {
  dirty = true
  if (typeof window !== 'undefined') {
    window.dispatchEvent(new CustomEvent(WAYBILL_REFRESH_EVENT))
  }
}

/** 取出并清空刷新标记 */
export function consumeWaybillRefresh(): boolean {
  const value = dirty
  dirty = false
  return value
}
