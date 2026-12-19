/**
 * 网关服务前缀。
 *
 * 统一网关 `39.106.163.202:10001`（Nacos namespace `tms-test`，35 个已注册服务）上，
 * **每个微服务挂在 `/tms-{服务名}/` 前缀下**；只有 j1 的几个服务用裸业务前缀。
 * 下面的映射全部经过实测（返回 `{"code":401,"message":"empty token"}` 即路由存在且实例在线）：
 *
 * | 业务路径 | 网关实际路径 | 服务（Nacos） |
 * | --- | --- | --- |
 * | `/app/common/**` | `/tms-c8-common/app/common/**` | tms-c8-common |
 * | `/app/platform/**` | `/tms-c8-platform/app/platform/**` | tms-c8-platform |
 * | `/vehicle`、`/bracket/**`、`/driver/**`（司机档案） | `/tms-c2-platform/...` | tms-c2-platform |
 * | `/car/cost/tabulation/**`（费用） | `/tms-c3-platform/...` | tms-c3-platform |
 * | `/area/**`（地区） | `/tms-c2-common/...` | tms-c2-common |
 * | `/login/**` | 原样 | LOGIN |
 * | `/profile/**` | 原样 | J1-PROFILE |
 * | `/enterprise-office/**` | 原样 | J1-EMPLOYEE 等 |
 *
 * 未命中任何规则时**保持原样**（宁可 404 也不乱加前缀，加错会把本来能通的接口弄挂）。
 *
 * 换环境只改环境变量，不用改代码；某个服务若由 nginx 直接暴露，把对应变量设成空字符串。
 */

const PREFIX = {
  /** c8 公用 */
  c8Common: import.meta.env.VITE_C8_COMMON_PREFIX ?? '/tms-c8-common',
  /** c8 平台 */
  c8Platform: import.meta.env.VITE_C8_PLATFORM_PREFIX ?? '/tms-c8-platform',
  /** c2 平台：车辆 / 挂车 / 司机档案 */
  c2Platform: import.meta.env.VITE_C2_PLATFORM_PREFIX ?? '/tms-c2-platform',
  /** C4 司机费用与 C3 平台费用台账分别注册。 */
  c4Driver: import.meta.env.VITE_C4_DRIVER_PREFIX ?? '/c4-driver',
  c3Platform: import.meta.env.VITE_C3_PLATFORM_PREFIX ?? '/tms-c3-platform',
  /** c2 公用：地区等 */
  c2Common: import.meta.env.VITE_C2_COMMON_PREFIX ?? '/tms-c2-common',
}

/** 按顺序匹配，先命中先用 */
const RULES: Array<{ test: RegExp, prefix: string }> = [
  { test: /^\/app\/common(\/|$)/, prefix: PREFIX.c8Common },
  { test: /^\/app\/platform(\/|$)/, prefix: PREFIX.c8Platform },
  // /driver/expense 需要先于 /driver 匹配。
  { test: /^\/(driver-cost|driver\/expense|oil-card-recharge)(\/|$)/, prefix: PREFIX.c4Driver },
  { test: /^\/(vehicle|bracket|driver)(\/|$)/, prefix: PREFIX.c2Platform },
  { test: /^\/(car\/cost\/tabulation)(\/|$)/, prefix: PREFIX.c3Platform },
  { test: /^\/(area|data-selection)(\/|$)/, prefix: PREFIX.c2Common },
]

/** 绝对地址不动 */
const ABSOLUTE = /^https?:\/\//
/** 已经加过前缀（防重复） */
const ALREADY_PREFIXED = /^\/tms-[\w-]+\//

/**
 * 给请求路径补上网关服务前缀。
 *
 * @example
 * withServicePrefix('/app/common/notice/query-all')          // '/tms-c8-common/app/common/notice/query-all'
 * withServicePrefix('/app/platform/waybill/query-all')       // '/tms-c8-platform/app/platform/waybill/query-all'
 * withServicePrefix('/vehicle')                              // '/tms-c2-platform/vehicle'
 * withServicePrefix('/bracket/list')                         // '/tms-c2-platform/bracket/list'
 * withServicePrefix('/driver-cost/page')                     // '/c4-driver/driver-cost/page'
 * withServicePrefix('/profile/mine')                         // '/profile/mine'（原样）
 * withServicePrefix('/login/auth-login')                     // '/login/auth-login'（原样）
 */
export function withServicePrefix(url: string): string {
  if (!url || !url.startsWith('/'))
    return url
  if (ABSOLUTE.test(url) || ALREADY_PREFIXED.test(url))
    return url
  for (const rule of RULES) {
    if (rule.test.test(url) && rule.prefix)
      return `${rule.prefix}${url}`
  }
  return url
}

/** 调试用：打印当前生效的前缀规则 */
export function logServicePrefix(): void {
  console.info('[tms-mobile] 网关服务前缀', PREFIX)
}
