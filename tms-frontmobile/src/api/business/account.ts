import type { ApiResult } from './http'
import type { AppRole } from './types'
import { exactIntegerResponse, int64Body } from '@/api/core/exact-json'
import api from '@/api/core/instance'
import { useUserStore } from '@/store/userStore'
import { unwrap } from './http'

interface SessionUser {
  id: string
  userType: 'EMPLOYEE' | 'DRIVER'
  username?: string
  actualName?: string
  phone?: string
  gender?: number
  perms?: { code: string }[]
}

export async function loadIdentity(expected?: AppRole) {
  const data = unwrap(await api.Get<ApiResult<SessionUser>>('/login/current-user', exactIntegerResponse))
  const role = data?.userType === 'DRIVER' ? 'driver' : data?.userType === 'EMPLOYEE' ? 'staff' : undefined
  if (!data?.id || !role || (expected && expected !== role))
    throw new Error(`登录身份不匹配（期望 ${expected ?? '任意'}，实际 ${data?.userType ?? '空'}），请重新登录`)
  const user = useUserStore()
  user.userInfo = {
    id: String(data.id),
    nickName: data.actualName || data.username || '',
    phone: data.phone || '',
    sex: ['男', '女'][data.gender ?? -1] || '未知',
    homeLocation: null,
  }
  user.setIdentity(role, data.perms?.map(item => item.code).filter(Boolean) ?? [])
}

async function driverPhone(enterpriseName: string, telephone: string) {
  if (!enterpriseName.trim())
    throw new Error('请输入所属企业全称')
  const company = unwrap(await api.Get<ApiResult<{ enterpriseId: string | number }>>('/login/enterprise', {
    ...exactIntegerResponse,
    params: { enterpriseName: enterpriseName.trim() },
  }))
  if (!company?.enterpriseId)
    throw new Error('未找到所属企业')
  return { enterpriseId: company.enterpriseId, telephone }
}

/**
 * 企业信息：`GET /login/enterprise?enterpriseName=`
 *
 * 员工账号登录和司机登录都要先拿 `enterpriseId`。
 */
export async function fetchLoginEnterprise(enterpriseName: string) {
  const name = enterpriseName.trim()
  if (!name)
    throw new Error('请输入所属企业全称')
  const data = unwrap(await api.Get<ApiResult<{ enterpriseId: string | number, enterpriseName?: string }>>(
    '/login/enterprise',
    { ...exactIntegerResponse, params: { enterpriseName: name } },
  ))
  if (!data?.enterpriseId)
    throw new Error('未找到该企业，请检查企业全称')
  return data
}

/** 图形验证码：`GET /login/captcha` → `{ uuid, imageBase64 }` */
export async function fetchLoginCaptcha() {
  const data = unwrap(await api.Get<ApiResult<{ uuid: string, imageBase64: string }>>('/login/captcha'))
  if (!data?.uuid)
    throw new Error('图形验证码获取失败')
  return data
}

/**
 * 员工账号登录：`POST /login/auth-login`
 *
 * 后端契约（登录服务 `LoginDTO`）：
 * `enterpriseId` + `username` + `password` + `captchaUuid` + `captchaCode`。
 *
 * 注意：员工**没有**手机号验证码登录，`/login/phone-login` 在登录服务上不存在。
 */
export async function loginByAccount(input: {
  enterpriseName: string
  username: string
  password: string
  captchaUuid: string
  captchaCode: string
}) {
  const user = useUserStore()
  user.clearAuth()
  try {
    const enterprise = await fetchLoginEnterprise(input.enterpriseName)
    const result = await api.Post<ApiResult<{ token: string, tokenHead?: string, refreshToken?: string }>>(
      '/login/auth-login',
      int64Body({
        enterpriseId: enterprise.enterpriseId,
        username: input.username,
        password: input.password,
        captchaUuid: input.captchaUuid,
        captchaCode: input.captchaCode,
      }, ['enterpriseId']),
    )
    const auth = unwrap(result)
    if (!auth?.token?.trim())
      throw new Error('登录服务未返回有效凭证')
    user.setSmsAuth(auth)
    await loadIdentity('staff')
  }
  catch (error) {
    user.clearAuth()
    throw error
  }
}

export async function sendLoginCode(role: AppRole, phone: string, company: string) {
  if (role === 'driver') {
    const data = unwrap(await api.Post<ApiResult<{ resendIntervalSeconds?: number }>>('/login/driver-login-code', await driverPhone(company, phone)))
    return data?.resendIntervalSeconds || 60
  }
  // 移动端契约包含员工验证码登录，发码路径由联调网关配置。
  const path = import.meta.env.VITE_EMPLOYEE_SMS_CODE_PATH
  if (!path || !/^\/[\w-]+(?:\/[\w-]+)*$/.test(path))
    throw new Error('员工登录短信服务尚未配置，请使用授权登录')
  unwrap(await api.Post<ApiResult<unknown>>(path, { phone }))
  return 60
}

/**
 * 司机手机号验证码登录：`POST /login/driver-login`（入参 enterpriseId / telephone / smsCode）。
 *
 * 员工不走这条路——登录服务没有 `/login/phone-login`，员工请用 `loginByAccount`。
 */
export async function loginByPhone(role: AppRole, phone: string, code: string, company: string) {
  if (role !== 'driver')
    throw new Error('员工请使用账号密码登录')
  const user = useUserStore()
  user.clearAuth()
  try {
    const body = { ...await driverPhone(company, phone), smsCode: code }
    const result = await api.Post<ApiResult<{ token: string, tokenHead?: string, refreshToken?: string }>>(
      '/login/driver-login',
      body,
    )
    const auth = unwrap(result)
    if (!auth?.token?.trim())
      throw new Error('登录服务未返回有效凭证')
    user.setSmsAuth(auth)
    await loadIdentity(role)
  }
  catch (error) {
    user.clearAuth()
    throw error
  }
}

export function logoutSms() {
  const path = useUserStore().role === 'driver' ? '/login/driver-logout' : '/login/logout'
  return api.Post<ApiResult<unknown>>(path).then(unwrap)
}

interface EmployeeProfile {
  actualName: string
  phone: string
  gender: number
  updateTime?: string
}

function checkEmployee() {
  if (useUserStore().role !== 'staff')
    throw new Error('该账号暂不支持此操作')
}

export async function getProfile() {
  checkEmployee()
  return unwrap(await api.Get<ApiResult<EmployeeProfile>>('/profile/mine'))
}

export async function updateProfile(profile: Pick<EmployeeProfile, 'actualName' | 'gender' | 'updateTime'>, phone?: string, smsCode?: string) {
  checkEmployee()
  unwrap(await api.Put<ApiResult<string>>('/profile/mine', { ...profile, phone, smsCode }))
}

export async function sendBindingCode(phone: string) {
  checkEmployee()
  unwrap(await api.Post<ApiResult<string>>('/profile/mine/phone/code', undefined, { params: { phone } }))
}

export async function bindPhone(phone: string, code: string) {
  const { actualName, gender, updateTime } = await getProfile()
  await updateProfile({ actualName, gender, updateTime }, phone, code)
  useUserStore().userInfo.phone = phone
}

export async function changePassword(oldPassword: string, newPassword: string, confirmNewPassword: string) {
  checkEmployee()
  unwrap(await api.Put<ApiResult<string>>('/profile/mine/password', { oldPassword, newPassword, confirmNewPassword }))
}
