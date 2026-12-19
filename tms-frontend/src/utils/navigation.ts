import type { Router } from 'vue-router'

/**
 * 路由可达性判断与跳转封装
 *
 * 工作台快捷入口、侧栏菜单都通过这里跳转：
 * 目标路由未注册时返回 false（页面据提示「建设中」），注册时正常跳转，避免点到 404。
 */

/**
 * 目标地址是否可路由（不是 404 兜底）
 * @param router 路由实例
 * @param path 目标地址
 */
export function isRoutable(router: Router, path: string): boolean {
  const resolved = router.resolve(path)
  return resolved.matched.length > 0 && resolved.name !== 'NotFound'
}

/**
 * 跳转到业务地址
 * @param router 路由实例
 * @param path 目标地址
 * @returns 是否已跳转（目标未注册时返回 false）
 */
export async function goBusinessTarget(router: Router, path: string): Promise<boolean> {
  if (!path || !isRoutable(router, path)) return false
  await router.push(path)
  return true
}
