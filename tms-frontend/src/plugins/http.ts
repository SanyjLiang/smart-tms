import { type App, getCurrentInstance, inject } from 'vue'
import type { AxiosError, AxiosResponse } from 'axios'
import { stringify } from 'qs'
import HttpClient, {
  closeLoading,
  DataUpType,
  showLoading,
  type CustomAxiosRequestConfig
} from '@/apis/http'
import type { Router } from 'vue-router'
import { useUserStore } from '@/stores/user'
import { USE_REAL_API } from '@/config/env'
import { ElMessage } from 'element-plus'

/** 插件标识符 */
const PLUGIN_SYMBOL = Symbol('http')

/**
 * 开发态真实 token
 *
 * 登录页仍走本地 mock（拿到的是 mock-token），真实业务服务不认；
 * 所以联调阶段从 `.env.development.local` 的 VITE_DEV_TOKEN 注入真实 token。
 * 生产环境 import.meta.env.DEV 为 false，这段不会生效。
 */
const devToken = import.meta.env.DEV ? import.meta.env.VITE_DEV_TOKEN || '' : ''

/** 是否为本地 mock 登录下发的假令牌（`mock-token-admin`） */
const isMockToken = (token?: string | null): boolean => !!token && token.startsWith('mock-token')

/** 假令牌的告警只打印一次，避免每个请求刷屏 */
let warnedMockToken = false

/**
 * 开发态「mock 登录 + 真实接口」的令牌兜底
 *
 * mock 登录会把 `mock-token-admin` 同时写进 pinia state 和 localStorage，
 * 而 `store.getToken` 优先读 state，所以手改 localStorage 里的 token 不会生效，
 * 业务接口会带着假令牌打真实后端，表现就是「列表全部加载失败」。
 * 这里在真实接口模式下做一次纠正：拿到假令牌时，若 localStorage 里是真 token 就改用它。
 * @param token store 里取到的令牌
 * @returns 实际用于请求的令牌
 */
function pickDevToken(token: string): string {
  if (!import.meta.env.DEV || !USE_REAL_API) return token
  const cached = localStorage.getItem('token') || ''
  if (isMockToken(token) && cached && !isMockToken(cached)) {
    return cached
  }
  if (isMockToken(token) && !warnedMockToken) {
    warnedMockToken = true
    console.warn(
      '[auth] 业务接口已走真实后端，但当前令牌是 mock 登录下发的假令牌，接口会返回 401/9994。' +
        '请在 .env.development.local 配置 VITE_DEV_TOKEN，或把真实 token 写进 localStorage.token 后刷新页面。'
    )
  }
  return token
}

/** 全局HTTP实例 */
let globalHttp: HttpClient | null = null

/** 数据状态码 */
const dataCode = {
  /** 暂未登录或TOKEN已经过期 */
  UNAUTHORIZED: 401,
  /** 没有相关权限 */
  FORBIDDEN: 403,
  /** 访问页面未找到 */
  NOT_FOUND: 404,
  /** 服务器错误 */
  SERVER_ERROR: 9994,
  /** 上传参数异常 */
  PARAMS_INVALID: 9995,
  /** ContentType错误 */
  CONTENT_TYPE_ERR: 9996,
  /** 功能尚未实现 */
  API_UN_IMPL: 9997,
  /** 服务器繁忙 */
  SERVER_BUSY: 9998,
  /** 操作失败 */
  FAIL: 9999,
  /** 操作成功 */
  SUCCESS: 10000
}

/** 正在执行的令牌刷新任务（单飞）：并发 401 只触发一次刷新请求 */
let refreshingToken: Promise<boolean> | null = null

/**
 * 单飞刷新令牌：多个请求同时收到 401 时，只发一次 /login/refresh-token
 * @param store 用户仓库
 * @returns 刷新是否成功
 */
function refreshTokenOnce(store: ReturnType<typeof useUserStore>): Promise<boolean> {
  if (!refreshingToken) {
    refreshingToken = (async () => {
      try {
        await store.reloadToken()
        return true
      } catch (error) {
        console.error('[http] 刷新令牌失败：', error)
        return false
      } finally {
        refreshingToken = null
      }
    })()
  }
  return refreshingToken
}

/**
 * 令牌刷新成功后，用新令牌重试原请求一次。
 * 请求拦截器会重新附加最新令牌；跳过序列化与二次跳转逻辑。
 * @param response 触发 401 的原始响应
 * @returns 重试得到的响应；无法重试时返回 undefined
 */
async function retryRequest(response: AxiosResponse): Promise<AxiosResponse | undefined> {
  try {
    const instance = globalHttp?.getInstance()
    if (!instance) return undefined
    const retryConfig = {
      ...response.config,
      showLoading: false,
      __isRetry: true,
      __skipTransform: true
    } as CustomAxiosRequestConfig
    return await instance.request(retryConfig)
  } catch (error) {
    console.error('[http] 401 重试请求失败：', error)
    return undefined
  }
}

/** 插件配置项 */
interface HttpPluginOptions {
  /** 路由对象 */
  router: Router
}

/**
 * 组合式函数
 * @returns 插件实例
 */
export function useHttp(): HttpClient {
  // 尝试获取当前组件实例
  const instance = getCurrentInstance()
  if (instance) {
    // 在组件上下文中，使用注入
    const plugin = inject(PLUGIN_SYMBOL) as HttpClient
    if (plugin) return plugin
  }

  // 不在组件上下文中，使用全局实例
  if (globalHttp) {
    return globalHttp
  }

  // 没有获取到插件实例，抛出异常
  throw new Error('Http plugin is not installed. Please use app.use(http) first.')
}

/** 默认导出对象 */
export default {
  /**
   * 插件安装函数
   * @param app 应用实例
   * @param options 参数选项
   */
  install: (app: App, options: HttpPluginOptions) => {
    const store = useUserStore()
    const router = options.router
    // 防止并发 401 同时跳登录页，只在第一个失败时跳一次
    let loginRedirected = false
    const safeRedirectToLogin = () => {
      if (loginRedirected) return
      loginRedirected = true
      // 清理登录态（token / 用户 / 菜单）
      store.resetSaveData()
      // 已在登录页则不用重复跳转
      if (router.currentRoute.value.path !== '/') {
        router.replace('/')
      }
      window.setTimeout(() => {
        loginRedirected = false
      }, 0)
    }
    // 创建插件实例
    const http = new HttpClient(
      {},
      {
        requestInterceptor: (config) => {
          // 提交的时候携带登录凭证（开发态优先用本地配置的真实 token）
          const token = pickDevToken(devToken || store.getToken)
          if (token) {
            config.headers['Authorization'] = 'Bearer ' + token
          }
          // 401 重试请求：data 与 Content-Type 已就绪，跳过二次序列化
          if (config.__skipTransform) {
            return config
          }
          // 处理提交方式参数序列化操作
          const ut = config.upType
          if (ut === DataUpType.json) {
            config.headers['Content-Type'] = 'application/json;charset=UTF-8'
          } else if (ut === DataUpType.file) {
            config.headers['Content-Type'] = 'multipart/form-data'
          } else if (ut === DataUpType.stream) {
            config.headers['Content-Type'] = 'application/octet-stream'
          } else {
            config.headers['Content-Type'] = 'application/x-www-form-urlencoded;charset=UTF-8'
            if (config.data) {
              config.data = stringify(config.data, { arrayFormat: 'repeat' })
            }
          }
          //显示网络加载提示
          if (config.showLoading) {
            showLoading()
          }
          return config
        },
        requestErrorInterceptor: (error) => {
          return Promise.reject(error)
        },
        responseInterceptor: async (response) => {
          // 关闭网络加载提示
          closeLoading()
          const { config, status } = response
          const data: unknown = response.data
          const isFile = config.responseType === 'blob' || config.responseType === 'arraybuffer'
          const noContent = status === 204 || config.method?.toLowerCase() === 'head'
          if (
            !isFile &&
            !noContent &&
            (data == null || (typeof data === 'string' && !data.trim()))
          ) {
            throw new Error('服务返回空响应，请稍后重试或联系管理员')
          }
          // 根据状态码处理数据
          if (
            response.data !== null &&
            typeof response.data === 'object' &&
            'code' in response.data
          ) {
            const data = response.data
            const config = response.config as CustomAxiosRequestConfig
            if (config.additionalSuccessCodes?.includes(data.code)) return response
            switch (data.code) {
              case dataCode.SUCCESS:
                return Promise.resolve(response)
              case dataCode.FORBIDDEN:
                ElMessage.error('权限不够，请联系管理员')
                return Promise.resolve(response)
              case dataCode.UNAUTHORIZED: {
                // 没有令牌：登录等公开接口的失败，不属于主会话失效，不清理登录态也不跳转
                if (!store.getToken) {
                  break
                }
                // 令牌过期：后端在 data 字段携带 "Jwt expired at" 标记
                const jwtExpired =
                  typeof data.data === 'string' && data.data.indexOf('Jwt expired at') >= 0
                if (jwtExpired) {
                  // 并发 401 共用一次刷新请求
                  const refreshed = await refreshTokenOnce(store)
                  // 刷新失败：主会话已失效，回登录页（仅一次）
                  if (!refreshed) {
                    safeRedirectToLogin()
                    return Promise.resolve(response)
                  }
                  // 刷新成功：保留当前页面并用新令牌重试原请求
                  if (!(response.config as CustomAxiosRequestConfig).__isRetry) {
                    const retried = await retryRequest(response)
                    if (retried) return Promise.resolve(retried)
                  }
                  return Promise.resolve(response)
                }
                // 其他业务 401：可能是某个子服务/接口的独立鉴权失败，
                // 不视为主会话失效，交给调用方按普通接口错误处理
                break
              }
              case dataCode.NOT_FOUND:
                ElMessage.warning(data.message || '404访问页面不存在')
                return Promise.resolve(response)
              case dataCode.CONTENT_TYPE_ERR:
              case dataCode.PARAMS_INVALID:
                ElMessage.warning(data.message || '请求参数或请求头错误')
                return Promise.resolve(response)
              default:
                /*
                 * 业务失败（9994 服务器错误、9995 参数异常、9999 操作失败…）
                 *
                 * 这里必须抛 Error 而不是裸的 response：response 上没有 message 字段，
                 * 上层 catch 到之后拿不到提示，最终会冒到 App.vue 的 ErrorBoundary，
                 * 页面被替换成「页面出错了 / 未知组件错误」。
                 * 把业务报文挂在 error.data 上，兼容旧的 `err.data.message` 写法。
                 */
                return Promise.reject(
                  Object.assign(new Error(data.message || '请求失败'), {
                    code: data.code,
                    data
                  })
                )
            }
          }
          // 没有code存在的情况有可能是文件响应数据
          return Promise.resolve(response)
        },
        responseErrorInterceptor(error) {
          // 关闭网络加载提示
          closeLoading()
          console.error(error)
          // 网络错误处理
          if (!(error as AxiosError).response) {
            if (
              (error as any).code === 'ECONNABORTED' ||
              (error as AxiosError).message?.includes('timeout')
            ) {
              return Promise.reject(new Error('请求超时，请稍后重试'))
            }
            return Promise.reject(new Error('网络错误，请检查网络连接'))
          }

          // HTTP状态码错误处理
          const status = (error as AxiosError).response?.status
          const commonErrors: Record<number, string> = {
            400: '请求参数错误',
            401: '未授权，请重新登录',
            403: '权限不足',
            404: '请求的资源不存在',
            408: '请求超时',
            500: '服务器内部错误',
            502: '网关错误',
            503: '服务暂不可用',
            504: '网关超时'
          }
          const message = commonErrors[status as number] || `请求失败（状态码：${status}）`
          return Promise.reject(new Error(message))
        }
      }
    )
    // 将插件实例提供给应用
    app.provide(PLUGIN_SYMBOL, http)
    // 保存到全局变量
    globalHttp = http
    console.log('Http plugin installed.')
  }
}

/**
 * 导出api/http封装的方法和属性方便统一使用
 */
export { HttpClient, closeLoading, DataUpType, showLoading }
export type { RequestCallback } from '@/apis/http'
