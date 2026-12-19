import { beforeEach, describe, expect, it } from 'vitest'
import { MOCK_ENTERPRISE, MOCK_USER, mockCaptcha, mockLogin, peekMockCaptchaCode, resetMockCaptcha } from '@/mocks/login'
import { mergeBusinessMenu, collectMenuHrefs, BUSINESS_ROUTE_PATHS } from '@/config/business'

/**
 * 本地 Mock 模式用例
 * 测试指令 pnpm test:unit mock-login
 *
 * 覆盖：后端未联调时，登录页（企业/验证码）→ 登录校验 → 当前用户 → 菜单 全链路可用
 */
describe('本地 Mock 登录链路', () => {
  beforeEach(() => {
    resetMockCaptcha()
  })

  // 企业信息：登录页据此拿到 enterpriseId 并展示企业名
  it('提供企业信息（零壹物流）', () => {
    expect(MOCK_ENTERPRISE.enterpriseId).toBe(1)
    expect(MOCK_ENTERPRISE.enterpriseName).toBe('零壹物流')
  })

  // 验证码：返回 uuid + 可直接渲染的图片地址
  it('生成验证码（uuid + Data URI 图片）', () => {
    const captcha = mockCaptcha()
    expect(captcha.uuid).toBeTruthy()
    expect(captcha.imageBase64.startsWith('data:')).toBe(true)
    expect(peekMockCaptchaCode(captcha.uuid)).toMatch(/^\d{4}$/)
  })

  // 登录校验：验证码错误要拦住；验证码正确才签发令牌
  it('验证码错误时登录失败', () => {
    const captcha = mockCaptcha()
    const result = mockLogin({
      enterpriseId: 1,
      username: 'admin',
      password: '123456',
      captchaUuid: captcha.uuid,
      captchaCode: '0000'
    })
    expect(result.ok).toBe(false)
    expect(result.message).toContain('验证码')
  })

  it('验证码正确时登录成功并返回令牌', () => {
    const captcha = mockCaptcha()
    const code = peekMockCaptchaCode(captcha.uuid)!
    const result = mockLogin({
      enterpriseId: 1,
      username: 'admin',
      password: '123456',
      captchaUuid: captcha.uuid,
      captchaCode: code
    })
    expect(result.ok).toBe(true)
    expect(result.token?.token).toBeTruthy()
  })

  // 同一个验证码只能用一次，失败后需刷新
  it('验证码使用后失效', () => {
    const captcha = mockCaptcha()
    const code = peekMockCaptchaCode(captcha.uuid)!
    const first = mockLogin({
      enterpriseId: 1,
      username: 'admin',
      password: '123456',
      captchaUuid: captcha.uuid,
      captchaCode: code
    })
    expect(first.ok).toBe(true)
    const second = mockLogin({
      enterpriseId: 1,
      username: 'admin',
      password: '123456',
      captchaUuid: captcha.uuid,
      captchaCode: code
    })
    expect(second.ok).toBe(false)
  })

  // 未拿到企业信息时不允许登录
  it('缺少企业ID时登录失败', () => {
    const result = mockLogin({ enterpriseId: 0, username: 'admin', password: '123456' })
    expect(result.ok).toBe(false)
  })

  // 用户信息带姓名与企业，顶栏/工作台直接可用
  it('提供当前用户（管理员 零运 / 零壹物流）', () => {
    expect(MOCK_USER.actualName).toBe('零运')
    expect(MOCK_USER.enterpriseName).toBe('零壹物流')
    expect(MOCK_USER.roles).toContain('管理员')
  })

  // Mock 菜单经合并后仍是业务管理的三项，且地址都能对上路由
  it('Mock 菜单包含业务管理三个入口', () => {
    const merged = mergeBusinessMenu([
      { id: 'biz-manage', text: '业务管理', menuType: 1, children: undefined }
    ])
    const hrefs = collectMenuHrefs(merged)
    for (const path of BUSINESS_ROUTE_PATHS) expect(hrefs).toContain(path)
  })
})
