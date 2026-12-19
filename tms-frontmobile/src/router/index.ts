/// <reference types="@uni-helper/vite-plugin-uni-pages/client" />
import { pages, subPackages } from 'virtual:uni-pages'
import { useOidcClient } from '@/composables/auth/useOidcClient'
import { TMS_ENTRIES } from '@/utils/tms-entries'

// 生成路由配置
function generateRoutes() {
  const routes = pages.map((page) => {
    const newPath = `/${page.path}`
    return { ...page, path: newPath }
  })
  if (subPackages && subPackages.length > 0) {
    subPackages.forEach((subPackage) => {
      const subRoutes = subPackage.pages.map((page: any) => {
        const newPath = `/${subPackage.root}/${page.path}`
        return { ...page, path: newPath }
      })
      routes.push(...subRoutes)
    })
  }
  return routes
}

/**
 * 由 uni-pages 生成的扁平化路由表（包含主包与分包）。
 */
const generatedRoutes = generateRoutes()

/**
 * path -> name 的索引表。
 *
 * 用途：部分场景下（例如 H5 首屏直达）可能拿不到稳定的 to.name，
 * 通过 to.path 反查 route name，确保登录校验能正确识别公共路由。
 */
const routeNameByPath = new Map<string, string>()
generatedRoutes.forEach((route: any) => {
  if (route?.path && route?.name)
    routeNameByPath.set(String(route.path), String(route.name))
})

/**
 * 公共路由白名单（无需登录即可访问）。
 */
const publicRouteNames = new Set([
  'login',
  'logincallback',
  // #ifdef H5
  'map-test',
  // #endif
])

const staffRouteNames = new Set([
  ...TMS_ENTRIES.filter(entry => entry.staffOnly).map(entry => entry.router),
  'order-form',
  'order-detail',
  'order-dispatch',
  'driver-form',
  'certificate-detail',
  'approval-detail',
  'approval-inway',
])

/**
 * 路由实例。
 */
const router = createRouter({
  routes: generatedRoutes,
})

/**
 * 首屏登录校验的执行标记，避免 afterEach 兜底逻辑重复触发。
 */
let hasInitialAuthCheck = false

/**
 * 解析目标路由的名称（优先 to.name，其次通过 to.path 反查）。
 *
 * @param to 目标路由对象
 * @returns 路由 name，无法解析时返回空字符串
 */
function resolveRouteName(to: any): string {
  if (to?.name)
    return String(to.name)
  if (to?.path)
    return routeNameByPath.get(String(to.path)) ?? ''
  return ''
}

/**
 * 校验目标路由是否需要登录；若未登录则中断当前导航并跳转到登录页。
 *
 * - beforeEach 场景：会先取消本次导航（避免 switchTab 继续执行），再 replaceAll 到登录页
 * - afterEach 场景：仅做首屏兜底校验，直接 replaceAll 到登录页
 *
 * @param to 目标路由对象
 * @param next 守卫的 next（仅 beforeEach 场景传入）
 * @returns 是否允许继续访问
 */
async function ensureAuthed(to: any, next?: (arg?: any) => void): Promise<boolean> {
  // 解析目标路由 name：优先使用 to.name，拿不到时通过 to.path 反查
  const routeName = resolveRouteName(to)
  // 无法识别路由（极端场景），直接放行，避免误伤
  if (!routeName)
    return true
  // 公共路由不做登录校验
  if (publicRouteNames.has(routeName))
    return true

  // 读取两套登录态来源：
  // - sms：由后端颁发 token，存于 userStore.token
  // - oidc：由 oidc-client-ts 管理 access_token，可通过 accessToken/ref 或 checkLogin 判定
  const userStore = useUserStore()
  const auth = useOidcClient()

  let isLoggedIn = false
  if (userStore.loginMode === 'sms') {
    // 短信登录：只要本地 token 存在即可认为已登录
    isLoggedIn = Boolean(userStore.token)
  }
  else if (userStore.loginMode === 'oidc') {
    // OIDC 登录：优先用已加载的 accessToken；否则通过 getUser 判断是否过期
    isLoggedIn = await auth.checkLogin()
  }
  // 已登录则放行
  if (isLoggedIn && userStore.role) {
    const restricted = userStore.role === 'driver' ? staffRouteNames.has(routeName) : routeName.startsWith('expense-')
    if (restricted) {
      next?.(false)
      setTimeout(() => router.pushTab({ name: 'home' }), 0)
      return false
    }
    return true
  }

  // 未登录：保存当前目标路径用于登录后跳回
  const redirect = to?.path || ''
  // beforeEach 场景：取消当前导航（避免 switchTab 继续执行导致跳转到非 tab 页报错）
  if (next)
    next(false)
  // 统一使用 replaceAll 发起跳转到登录页，避免与当前导航方式（switchTab/navigateTo）耦合
  setTimeout(() => {
    router.replaceAll({
      name: 'login',
      params: { redirect },
    } as any)
  }, 0)
  return false
}

router.beforeEach(async (to, from, next) => {
  // 演示：基本的导航日志记录
  if (to.path && from.path) {
    console.log(`📍 导航: ${from.path} → ${to.path}`)
  }

  // 校验登录状态
  const ok = await ensureAuthed(to, next)
  if (!ok) {
    console.log('🔒 未登录，跳转登录页')
    return
  }
  // 继续导航
  next()
})

router.afterEach((to) => {
  // 演示：简单的页面切换记录
  if (to.path) {
    console.log(`📄 页面切换完成: ${to.path}`)
  }

  // 首屏登录校验
  if (hasInitialAuthCheck)
    return
  hasInitialAuthCheck = true

  // 校验登录状态
  void ensureAuthed(to)
})

export default router
