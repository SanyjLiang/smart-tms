import AdapterUniapp from '@alova/adapter-uniapp'
import { createAlova } from 'alova'
import vueHook from 'alova/vue'
import { useOidcClient } from '@/composables/auth/useOidcClient'
import { useUserStore } from '@/store/userStore'
// import mockAdapter from '../mock/mockAdapter'
import { handleAlovaError, handleAlovaResponse } from './handlers'
import { withServicePrefix } from './service-prefix'

export const alovaInstance = createAlova({
  baseURL: import.meta.env.VITE_API_BASE_URL || '',
  ...AdapterUniapp({
    // mockRequest: mockAdapter,
  }),
  statesHook: vueHook,
  beforeRequest: (method) => {
    const user = useUserStore()
    const rawToken = String(user.loginMode === 'oidc' ? useOidcClient().accessToken.value : user.token ?? '').trim()
    if (user.loginMode && rawToken) {
      // 网关的 JWT 过滤器对格式很敏感：`Bearer  <token>`（双空格）会直接判成
      // "Bearer token is malformed"。这里统一 trim，并且如果 token 自身已经带了
      // 前缀就不再叠加，避免出现 "Bearer Bearer eyJ..."。
      const prefix = user.loginMode === 'sms'
        ? (String(user.tokenHead ?? '').trim() || 'Bearer')
        : 'Bearer'
      const token = rawToken.replace(/^(bearer|basic)\s+/i, '')
      method.config.headers.Authorization = `${prefix} ${token}`
    }

    // 统一网关的服务前缀：/app/common/*、/app/platform/*、/vehicle 等按服务映射
    method.url = withServicePrefix(method.url)

    // Add content type for POST/PUT/PATCH requests
    if (['POST', 'PUT', 'PATCH'].includes(method.type)) {
      method.config.headers['Content-Type'] = 'application/json'
    }

    // ⚠️ 曾经在这里给所有 GET 加 `_t=<时间戳>` 防缓存。
    // 实测 c8 / c3 / c2 的服务（Oat++ 实现）遇到未知查询参数 `_t` 会直接抛 HTTP 500，
    // 表现为「所有列表接口都报服务异常」。alova 已设 `cacheFor: null`，本来就不走缓存，
    // 所以这个参数去掉。真要防缓存请用请求头，不要加业务不认识的 query 参数。
  },

  // Response handlers
  responded: {
    // Success handler
    onSuccess: handleAlovaResponse,

    // Error handler
    onError: handleAlovaError,

    // Complete handler - runs after success or error
    onComplete: async () => {
      // Any cleanup or logging can be done here
    },
  },

  // We'll use the middleware in the hooks
  // middleware is not directly supported in createAlova options

  // Default request timeout (10 seconds)
  timeout: 60000,
  // 设置为null即可全局关闭全部请求缓存
  cacheFor: null,
})

export default alovaInstance
