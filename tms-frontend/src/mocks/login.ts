import type {
  CaptchaVO,
  LoginDTO,
  LoginEnterpriseVO,
  LoginVO,
  Menu,
  Oauth2TokenDTO
} from '@/apis/login/type'
import { buildSidebarMenus } from '@/config/menu'

/**
 * 登录相关本地 Mock 数据与逻辑
 *
 * 仅在 `MOCK_ENABLED` 为 true 时被 `apis/login` 与 `stores/user` 调用，
 * 数据形状与 j1.openapi.json 对齐（LoginEnterpriseVO / CaptchaVO / LoginVO / MenuTreeVO / Oauth2TokenDTO）。
 */

/** Mock 企业（对应 GET /login/enterprise） */
export const MOCK_ENTERPRISE: LoginEnterpriseVO = {
  enterpriseId: 1,
  enterpriseName: '零壹物流',
  enterpriseShortName: '零壹',
  type: 1,
  websiteName: '零壹TMS',
  websiteDesc: '本地 Mock 模式（后端未联调）'
}

/** Mock 当前用户（对应 GET /login/current-user） */
export const MOCK_USER: LoginVO = {
  id: '10',
  username: 'admin',
  actualName: '零运',
  userType: 'manager',
  enterpriseId: 1,
  enterpriseName: '零壹物流',
  gender: 0,
  phone: '13700000001',
  isEnabled: '1',
  roles: ['管理员'],
  perms: []
}

/** Mock 令牌（对应 POST /login/auth-login 的 Oauth2TokenDTO） */
export const MOCK_TOKEN: Oauth2TokenDTO = {
  token: 'mock-access-token',
  refreshToken: 'mock-refresh-token',
  tokenHead: 'Bearer '
}

/** Mock 头像（内联 SVG，避免 Mock 模式还依赖外网图片） */
export const MOCK_AVATAR =
  'data:image/svg+xml;charset=utf-8,' +
  encodeURIComponent(
    '<svg xmlns="http://www.w3.org/2000/svg" width="64" height="64"><rect width="64" height="64" rx="32" fill="#409eff"/><circle cx="32" cy="25" r="11" fill="#fff"/><path d="M12 56c4-11 12-16 20-16s16 5 20 16" fill="#fff"/></svg>'
  )

/** Mock 菜单（对应 GET /login/get-menus）：完整业务菜单树（对齐参考项目 t_menu） */
export function mockMenus(): Menu[] {
  return buildSidebarMenus()
}

/** 已发放的验证码：uuid -> code */
const captchaCodes = new Map<string, string>()

/**
 * 生成 4 位数字验证码图片（SVG Data URI，无需额外依赖）
 * @param code 验证码文本
 */
function captchaImage(code: string): string {
  const chars = code.split('')
  const colors = ['#1e6ef5', '#d4380d', '#389e0d', '#722ed1']
  const items = chars
    .map((char, index) => {
      const x = 14 + index * 24
      const y = 32 + (index % 2 === 0 ? -2 : 2)
      const rotate = ((index * 17) % 21) - 10
      return `<text x="${x}" y="${y}" font-size="22" font-family="Menlo, Consolas, monospace" font-weight="700" fill="${colors[index % colors.length]}" transform="rotate(${rotate} ${x} ${y})">${char}</text>`
    })
    .join('')
  const lines = [0, 1, 2]
    .map(
      (index) =>
        `<line x1="0" y1="${12 + index * 12}" x2="116" y2="${18 + index * 11}" stroke="rgba(30,110,245,0.25)" stroke-width="1"/>`
    )
    .join('')
  const svg = `<svg xmlns="http://www.w3.org/2000/svg" width="116" height="48" viewBox="0 0 116 48"><rect width="116" height="48" rx="8" fill="#eef4ff"/>${lines}${items}</svg>`
  return `data:image/svg+xml;charset=utf-8,${encodeURIComponent(svg)}`
}

/**
 * 生成 Mock 验证码（对应 GET /login/captcha）
 * 控制台会打印当前验证码，便于快速体验
 */
export function mockCaptcha(): CaptchaVO {
  const code = String(Math.floor(1000 + Math.random() * 9000))
  const uuid = `mock-${Date.now()}-${Math.floor(Math.random() * 1000)}`
  captchaCodes.set(uuid, code)
  console.info(`[mock] 验证码：${code}`)
  return { uuid, imageBase64: captchaImage(code), expireSeconds: 120 }
}

/** Mock 登录结果 */
export interface MockLoginResult {
  /** 是否登录成功 */
  ok: boolean
  /** 失败提示 */
  message?: string
  /** 成功时的令牌 */
  token?: Oauth2TokenDTO
}

/**
 * Mock 登录（对应 POST /login/auth-login）
 * 校验规则与真实后端一致：企业ID必填、账号密码非空、验证码与 uuid 匹配
 * @param data 登录请求
 */
export function mockLogin(data: LoginDTO): MockLoginResult {
  if (!data.enterpriseId) return { ok: false, message: '未获取到企业信息，请刷新页面重试' }
  if (!data.username?.trim() || !data.password?.trim()) {
    return { ok: false, message: '请输入账号和密码' }
  }
  const expected = data.captchaUuid ? captchaCodes.get(data.captchaUuid) : undefined
  if (!expected) return { ok: false, message: '验证码已失效，请点击图片刷新' }
  if (String(data.captchaCode ?? '').trim() !== expected) {
    return { ok: false, message: '验证码错误' }
  }
  // 验证码一次性使用
  captchaCodes.delete(data.captchaUuid!)
  return { ok: true, token: MOCK_TOKEN }
}

/** 清空已发放的验证码（供单元测试使用） */
export function resetMockCaptcha() {
  captchaCodes.clear()
}

/**
 * 当前验证码（仅测试用：直接读取最新发放的验证码文本）
 * @param uuid 验证码唯一标识
 */
export function peekMockCaptchaCode(uuid: string): string | undefined {
  return captchaCodes.get(uuid)
}
