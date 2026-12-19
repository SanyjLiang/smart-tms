import { useHttp, type RequestCallback } from '@/plugins/http'
import type { CaptchaVO, LoginDTO, LoginEnterpriseVO, Oauth2TokenDTO } from './type'
import { useUserStore } from '@/stores/user'
import { MOCK_ENABLED } from '@/mocks'
import { MOCK_ENTERPRISE, mockCaptcha, mockLogin } from '@/mocks/login'

// 定义一个功能模块基础url，方便替换
const currBaseUrl = '/login'

/**
 * 账号登录
 * 后端以 application/json 接收，需携带 enterpriseId 与图形验证码（captchaUuid + captchaCode）
 * Mock 模式下不走网络，直接本地校验并签发假令牌
 * @param data 登录数据
 * @param success 登录成功回调
 * @param fail 登录失败回调
 */
export const login = async (data: LoginDTO, success: RequestCallback, fail: RequestCallback) => {
  const us = useUserStore()

  // 本地 Mock 模式：后端未联调时用于查看前端效果
  if (MOCK_ENABLED) {
    const result = mockLogin(data)
    if (result.ok && result.token) {
      us.setToken(result.token)
      success({ code: 10000, message: '登录成功（本地 Mock）', data: result.token })
      return
    }
    fail({ code: 9999, message: result.message || '登录失败' })
    return
  }

  const http = useHttp()
  try {
    // 发送登录请求（JSON 提交）
    const res = await http.post<Oauth2TokenDTO>(currBaseUrl + '/auth-login', data, {
      showLoading: true
    })
    // 记录Token到本地
    if (res.data) {
      us.setToken(res.data)
      // 执行成功回调
      success(res)
      return
    }
    // 执行失败回调
    fail(res)
  } catch (err) {
    // 执行失败回调
    fail(err)
  }
}

/**
 * 获取企业信息（登录页用于取 enterpriseId）
 * @returns 企业信息，接口异常时返回 undefined
 */
export async function getEnterprise(): Promise<LoginEnterpriseVO | undefined> {
  if (MOCK_ENABLED) return MOCK_ENTERPRISE
  // 企业名称可通过 VITE_ENTERPRISE_NAME 配置，默认零壹物流
  const enterpriseName = import.meta.env.VITE_ENTERPRISE_NAME || '零壹物流'
  try {
    const http = useHttp()
    const res = await http.get<LoginEnterpriseVO>(currBaseUrl + '/enterprise', { enterpriseName })
    return res.data
  } catch (error) {
    console.warn('[login] 获取企业信息失败', error)
    return undefined
  }
}

/**
 * 获取图形验证码
 * @returns 验证码（uuid + 图片），接口异常时返回 undefined
 */
export async function getCaptcha(): Promise<CaptchaVO | undefined> {
  if (MOCK_ENABLED) return mockCaptcha()
  try {
    const http = useHttp()
    const res = await http.get<CaptchaVO>(currBaseUrl + '/captcha')
    return res.data
  } catch (error) {
    console.warn('[login] 获取验证码失败', error)
    return undefined
  }
}

/**
 * 退出登录（通知后端失效令牌；失败不阻塞本地清理）
 */
export async function logout(): Promise<void> {
  if (MOCK_ENABLED) return
  try {
    const http = useHttp()
    await http.post(currBaseUrl + '/logout')
  } catch (error) {
    console.warn('[login] 调用登出接口失败，忽略并清理本地登录态', error)
  }
}
