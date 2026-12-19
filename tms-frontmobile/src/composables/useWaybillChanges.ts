/**
 * 运单变更标记（详情页 / 凭证页 → 运单列表的「交接」约定）。
 *
 * ## 约定（提交成功后怎么刷新）
 *
 * 1. **提交成功的一方只打标记，不直接改列表数据**：
 *    凭证页保存成功 → `markWaybillChanged(waybillId)`；详情页改铅封成功 → 同样标记。
 * 2. **列表在 `onShow` 里消费标记**：
 *    - 有标记 → `refreshLoaded()`：一次请求把已加载的第 1..N 页整段刷掉，
 *      **页签、关键词、筛选、页码、滚动位置全部保持**（用户返回后还能接着看原来的运单）；
 *    - 无标记且仍停在第 1 页 → `search()` 重查第一页（顺带把别处改的状态带回来）；
 *    - 无标记且已翻到第 2 页以后 → 不动，避免把用户打回顶部。
 * 3. **失败不清空**：原地刷新失败只置 `error` 并保留旧数据，等用户下拉刷新或再进一次。
 *
 * 批注：用模块级 Set 而不是 `uni.$emit/$on`，避免页面销毁后监听泄漏、
 * 以及「事件在页面不可见时丢失」的问题；标记可跨页面累积，列表一次消费。
 * 只在内存里，杀进程即失效 —— 这一点与「列表本身就是缓存」的定位一致。
 */
const changedIds = new Set<string>()

/** 记录某个运单发生了变更（详情/凭证页提交成功后调用） */
export function markWaybillChanged(waybillId?: string | number | null): void {
  const key = String(waybillId ?? '').trim()
  if (!key)
    return
  changedIds.add(key)
}

/** 是否还有未消费的变更（页面可用来决定要不要显示刷新提示） */
export function hasWaybillChanges(): boolean {
  return changedIds.size > 0
}

/** 取出并清空全部变更 ID（列表 onShow 调用） */
export function consumeWaybillChanges(): string[] {
  const ids = [...changedIds]
  changedIds.clear()
  return ids
}

/** 测试/调试用：直接清空标记 */
export function clearWaybillChanges(): void {
  changedIds.clear()
}
