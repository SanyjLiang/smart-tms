import type { IncomingMessage, ServerResponse } from 'node:http'
import type { Plugin } from 'vite'

/**
 * 本地开发登录 Mock。
 *
 * 背景：`.env.development` 原来指向 `m1.apifoxmock.com`，当前网络把该域名解析到
 * 127.0.0.1 导致登录请求直接失败；本地又没有可用的短信登录后端。
 *
 * 该插件只在 `vite serve`（pnpm dev:h5 / dev:mp-*）时启用，拦截同源的
 * `/login/phone-login`，返回与后端一致的 `{ code, message, data }` 信封。
 * 生产构建不会包含这段代码。
 */

const MOCK_PHONE = '13200000001'
const MOCK_CODE = '123456'

/** 最近一次登录身份，用于 /login/current-user 返回对应角色 */
let lastRole: 'staff' | 'driver' = 'staff'

function ok<T>(data: T, message = 'success') {
  return { code: 10000, message, data }
}

function fail(message: string) {
  return { code: 9999, message, data: null }
}

function sendJson(res: ServerResponse, body: unknown, statusCode = 200) {
  res.statusCode = statusCode
  res.setHeader('Content-Type', 'application/json;charset=utf-8')
  res.end(JSON.stringify(body))
}

function readBody(req: IncomingMessage): Promise<string> {
  return new Promise((resolve, reject) => {
    let body = ''
    req.on('data', (chunk) => {
      body += chunk
    })
    req.on('end', () => resolve(body))
    req.on('error', reject)
  })
}

/** 前端 baseURL 是 `/api`，这里统一去掉前缀后再匹配 */
function normalizeUrl(url?: string) {
  const path = url?.split('?')[0] ?? ''
  return path.startsWith('/api/') ? path.slice(4) : path
}

function isLoginRequest(url?: string) {
  if (!url)
    return false
  return normalizeUrl(url).startsWith('/login/')
}

export function loginMockPlugin(): Plugin {
  return {
    name: 'tms-mobile-login-mock',
    apply: 'serve',
    configureServer(server) {
      server.config.logger.info('[tms-mobile-login-mock] 登录 mock 已启用：员工 admin/123456 + 验证码 1234；司机 13200000001/123456')
      server.middlewares.use(async (req, res, next) => {
        const url = normalizeUrl(req.url)
        if (!isLoginRequest(url)) {
          next()
          return
        }

        try {
          // 登录：校验固定手机号 + 验证码（与登录页 DEV 默认值一致）
          if (req.method === 'POST' && url === '/login/phone-login') {
            const raw = await readBody(req)
            let payload: { phone?: string, code?: string } = {}
            try {
              payload = raw ? JSON.parse(raw) : {}
            }
            catch {
              sendJson(res, fail('请求参数格式错误'))
              return
            }

            if (payload.phone !== MOCK_PHONE || payload.code !== MOCK_CODE) {
              sendJson(res, fail('请检查手机号或验证码是否正确'))
              return
            }

            lastRole = 'staff'
            sendJson(res, ok({
              token: 'mock-mobile-token',
              tokenHead: 'Bearer',
              refreshToken: 'mock-mobile-refresh-token',
              role: 'staff',
              permissions: ['*:*:*'],
            }))
            return
          }

          // 员工账号登录（与真实后端 `/login/auth-login` 同契约）
          // 固定账号 admin / 123456，图形验证码 mock 成 1234
          if (req.method === 'POST' && url === '/login/auth-login') {
            const raw = await readBody(req)
            let payload: { enterpriseId?: number, username?: string, password?: string, captchaCode?: string } = {}
            try {
              payload = raw ? JSON.parse(raw) : {}
            }
            catch {
              sendJson(res, fail('请求参数格式错误'))
              return
            }
            if (!payload.enterpriseId) {
              sendJson(res, fail('企业ID不能为空'))
              return
            }
            if (payload.username !== 'admin' || payload.password !== '123456') {
              sendJson(res, fail('账号或密码不正确'))
              return
            }
            if (payload.captchaCode !== '1234') {
              sendJson(res, fail('图形验证码错误或已过期'))
              return
            }

            lastRole = 'staff'
            sendJson(res, ok({
              token: 'mock-mobile-token',
              tokenHead: 'Bearer',
              refreshToken: 'mock-mobile-refresh-token',
              role: 'staff',
              permissions: ['*:*:*'],
            }))
            return
          }

          // 图形验证码（mock 返回一张 1x1 占位图，验证码固定 1234）
          if (req.method === 'GET' && url === '/login/captcha') {
            sendJson(res, ok({
              uuid: `mock-captcha-${Date.now()}`,
              imageBase64: 'data:image/gif;base64,R0lGODlhAQABAIAAAAAAAP///yH5BAEAAAAALAAAAAABAAEAAAIBRAA7',
            }))
            return
          }

          // 登录页企业信息（司机登录需要 enterpriseId）
          if (req.method === 'GET' && url === '/login/enterprise') {
            sendJson(res, ok({
              enterpriseId: 1,
              enterpriseName: '零壹物流',
              enterpriseShortName: '零运',
            }))
            return
          }

          // 司机登录验证码：mock 不真正发短信，固定使用 123456
          if (req.method === 'POST' && url === '/login/driver-login-code') {
            const raw = await readBody(req)
            let payload: { telephone?: string } = {}
            try {
              payload = raw ? JSON.parse(raw) : {}
            }
            catch {
              sendJson(res, fail('请求参数格式错误'))
              return
            }
            if (!payload.telephone) {
              sendJson(res, fail('请输入手机号'))
              return
            }
            sendJson(res, ok({ resendIntervalSeconds: 60 }))
            return
          }

          // 司机登录：固定手机号 + 验证码 123456
          if (req.method === 'POST' && url === '/login/driver-login') {
            const raw = await readBody(req)
            let payload: { telephone?: string, smsCode?: string } = {}
            try {
              payload = raw ? JSON.parse(raw) : {}
            }
            catch {
              sendJson(res, fail('请求参数格式错误'))
              return
            }
            if (payload.telephone !== MOCK_PHONE || payload.smsCode !== MOCK_CODE) {
              sendJson(res, fail('请检查手机号或验证码是否正确'))
              return
            }

            lastRole = 'driver'
            sendJson(res, ok({
              token: 'mock-mobile-driver-token',
              tokenHead: 'Bearer',
              refreshToken: 'mock-mobile-driver-refresh-token',
              role: 'driver',
              permissions: [],
            }))
            return
          }

          // 其他登录态接口：按 token 判断身份，字段与 loadIdentity 的 SessionUser 对齐
          if (req.method === 'GET' && url === '/login/current-user') {
            const authorization = String(req.headers.authorization || '')
            const driver = authorization.includes('mock-mobile-driver-token')
              || (!authorization && lastRole === 'driver')
            sendJson(res, ok(driver
              ? {
                  id: '2',
                  userType: 'DRIVER',
                  username: 'driver',
                  actualName: '无忌',
                  phone: MOCK_PHONE,
                  gender: 1,
                  perms: [],
                }
              : {
                  id: '1',
                  userType: 'EMPLOYEE',
                  username: 'admin',
                  actualName: '王林',
                  phone: MOCK_PHONE,
                  gender: 1,
                  perms: [{ code: '*:*:*' }],
                }))
            return
          }

          if (req.method === 'GET' && url === '/login/get-menus') {
            sendJson(res, ok([]))
            return
          }

          sendJson(res, fail('接口未实现'), 404)
        }
        catch (error) {
          console.error('[tms-mobile-login-mock]', error)
          sendJson(res, fail('Mock 登录处理失败'), 500)
        }
      })
    },
  }
}
