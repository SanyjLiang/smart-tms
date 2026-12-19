import type { StateStore, User, UserManagerSettings } from 'oidc-client-ts'
import type { Plugin } from 'vue'
import { UserManager } from 'oidc-client-ts'
import { getCurrentInstance, inject, ref } from 'vue'

/** 插件标识符 */
const PROVIDE_KEY = Symbol('oidc-provider')

/**
 * OIDC组合式封装
 *
 * 设计要点：
 * - 以插件形式安装：app.use(oidcPlugin, settings)
 * - 组件上下文优先inject获取实例；非组件上下文回退到全局单例
 * - 默认适配uni-app存储为oidc-client-ts StateStore（可覆盖）
 *
 * 注意：
 * - signinRedirect/signoutRedirect/回调处理依赖浏览器重定向能力（H5可用）
 * - 非浏览器环境（如部分小程序/原生运行时）需要改用系统浏览器或自定义登录方案
 */
interface StorageAdapter {
  /**
   * 读取指定 key 的字符串值
   * @param key 存储 key
   * @returns 对应的字符串值，不存在返回 null
   */
  getItem: (key: string) => string | null
  /**
   * 写入指定 key 的字符串值
   * @param key 存储 key
   * @param value 存储值（字符串）
   */
  setItem: (key: string, value: string) => void
  /**
   * 删除指定 key
   * @param key 存储 key
   */
  removeItem: (key: string) => void
  /**
   * 按索引获取第 n 个 key
   * @param index 索引
   * @returns 对应的 key，不存在返回 null
   */
  key: (index: number) => string | null
  /**
   * 当前存储的条目数量
   */
  length: number
}

/**
 * 创建一个内存版Storage适配器。
 *
 * 用途：
 * - 在非uni环境且没有localStorage的情况下兜底（例如 SSR、部分运行时）
 * - 仅用于当前进程内，刷新/重启会丢失
 */
function createInMemoryStorage(): StorageAdapter {
  const map = new Map<string, string>()
  return {
    get length() {
      return map.size
    },
    getItem(key) {
      return map.has(key) ? map.get(key)! : null
    },
    setItem(key, value) {
      map.set(key, value)
    },
    removeItem(key) {
      map.delete(key)
    },
    key(index) {
      if (index < 0 || index >= map.size)
        return null
      return Array.from(map.keys())[index] ?? null
    },
  }
}

/**
 * 获取最合适的存储实现（按优先级选择）。
 *
 * 优先级：
 * 1) uni-app：使用uni.getStorageSync/setStorageSync/removeStorageSync，并通过getStorageInfoSync 提供 key/length
 * 2) H5：window.localStorage
 * 3) 兜底：内存存储（createInMemoryStorage）
 *
 * 返回值满足 StorageAdapter 约定，供 createUniStorageStateStore 进一步适配为 StateStore。
 */
function getBestStorage(): StorageAdapter {
  const uniAny = globalThis as any
  if (uniAny?.uni?.getStorageSync && uniAny?.uni?.setStorageSync && uniAny?.uni?.removeStorageSync) {
    return {
      get length() {
        const info = uniAny.uni.getStorageInfoSync?.()
        return Array.isArray(info?.keys) ? info.keys.length : 0
      },
      getItem(key) {
        const value = uniAny.uni.getStorageSync(key)
        return typeof value === 'string' ? value : value == null ? null : JSON.stringify(value)
      },
      setItem(key, value) {
        uniAny.uni.setStorageSync(key, value)
      },
      removeItem(key) {
        uniAny.uni.removeStorageSync(key)
      },
      key(index) {
        const info = uniAny.uni.getStorageInfoSync?.()
        const keys = Array.isArray(info?.keys) ? info.keys : []
        return keys[index] ?? null
      },
    }
  }

  if (typeof window !== 'undefined' && window.localStorage) {
    return window.localStorage
  }

  return createInMemoryStorage()
}

/**
 * 将 uni-app 的同步缓存 API 适配为 oidc-client-ts 的 StateStore。
 *
 * - key 会自动加上 prefix 前缀，避免与业务缓存 key 冲突
 * - remove 会返回移除前的值（符合 oidc-client-ts StateStore 约定）
 */
export function createUniStorageStateStore(prefix: string): StateStore {
  const storage = getBestStorage()
  const normalizedPrefix = prefix.endsWith(':') ? prefix : `${prefix}:`

  return {
    async get(key: string) {
      return storage.getItem(`${normalizedPrefix}${key}`)
    },
    async set(key: string, value: string) {
      storage.setItem(`${normalizedPrefix}${key}`, value)
    },
    async remove(key: string) {
      const fullKey = `${normalizedPrefix}${key}`
      const previousValue = storage.getItem(fullKey)
      storage.removeItem(fullKey)
      return previousValue
    },
    async getAllKeys() {
      const keys: string[] = []
      for (let i = 0; i < storage.length; i++) {
        const fullKey = storage.key(i)
        if (!fullKey)
          continue
        if (!fullKey.startsWith(normalizedPrefix))
          continue
        keys.push(fullKey.slice(normalizedPrefix.length))
      }
      return keys
    },
  }
}

/**
 * 判断当前运行环境是否具备浏览器重定向能力。
 *
 * oidc-client-ts 的 redirect 登录/登出流程依赖 window.location（H5）。
 * 在小程序/部分原生运行时中可能不存在 window，因此需要提前判定并给出明确错误。
 */
function isBrowserRedirectCapable() {
  return typeof window !== 'undefined' && typeof window.location !== 'undefined'
}

/**
 * 插件参数（在 UserManagerSettings 上做了小幅增强，方便默认注入 uni 存储）。
 */
export interface OidcPluginOptions extends UserManagerSettings {
  /**
   * userStore/stateStore 的 key 前缀（默认：oidc）
   */
  storePrefix?: string
}

/**
 * 规范化插件配置，补齐默认的 userStore/stateStore。
 *
 * - 当未显式传入 userStore/stateStore 时，默认使用 uni 存储适配（createUniStorageStateStore）
 * - 使用 storePrefix 拼接出独立的存储命名空间，避免与其它业务 key 冲突
 * - 最终返回符合 oidc-client-ts 的 UserManagerSettings（不会包含 storePrefix 字段）
 *
 * @param options 插件安装参数
 * @returns 传入 UserManager 的最终配置
 */
function normalizeSettings(options: OidcPluginOptions): UserManagerSettings {
  const prefix = options.storePrefix ?? 'oidc'
  const userStore = options.userStore ?? createUniStorageStateStore(`${prefix}:user`)
  const stateStore = options.stateStore ?? createUniStorageStateStore(`${prefix}:state`)

  const { storePrefix: _storePrefix, ...rest } = options
  return {
    ...rest,
    userStore,
    stateStore,
  }
}

/**
 * 认证管理器（可注入/可全局回退）。
 */
export class AuthManager {
  /**
   * token（access_token）
   */
  accessToken = ref('')

  /**
   * 当前用户信息
   */
  user = ref<User>()

  /**
   * 最近一次错误
   */
  error = ref<unknown>()

  /**
   * oidc 客户端
   */
  private oidc: UserManager

  /**
   * 构造函数
   * @param settings oidc 客户端配置
   */
  constructor(settings: UserManagerSettings) {
    this.oidc = new UserManager(settings)
    // 当用户登录时，更新token
    this.oidc.events.addUserLoaded((loadedUser) => {
      this.accessToken.value = loadedUser.access_token
      this.user.value = loadedUser
      // 开启静默刷新，清除过期状态
      this.oidc.startSilentRenew()
      this.oidc.clearStaleState()
    })
    // 当更新token失败时，退出登录
    this.oidc.events.addSilentRenewError((err) => {
      this.error.value = err
      this.logout()
    })
    // 当token过期时，退出登录
    this.oidc.events.addAccessTokenExpired(() => {
      this.logout()
    })
    // 初始化时加载用户信息
    this.loadUser()
  }

  /**
   * 加载用户信息
   */
  async loadUser() {
    const currentUser = await this.oidc.getUser()
    // 如果能加载出来则将信息放到Ref里
    if (currentUser) {
      this.accessToken.value = currentUser.access_token
      this.user.value = currentUser
      // 开启静默刷新，清除过期状态
      this.oidc.startSilentRenew()
      this.oidc.clearStaleState()
    }
  }

  /**
   * 登录（H5）
   */
  login() {
    if (!isBrowserRedirectCapable())
      throw new Error('当前运行环境不支持 OIDC Redirect 登录')
    return this.oidc.signinRedirect()
  }

  /**
   * 检查是否已登录
   */
  async checkLogin(): Promise<boolean> {
    const currentUser = await this.oidc.getUser()
    return currentUser != null && !currentUser.expired
  }

  async clearLocalSession() {
    this.oidc.stopSilentRenew()
    this.accessToken.value = ''
    this.user.value = undefined
    await this.oidc.removeUser()
  }

  /**
   * 退出登录（H5）
   */
  logout() {
    if (!isBrowserRedirectCapable())
      throw new Error('当前运行环境不支持 OIDC Redirect 登出')
    this.oidc.stopSilentRenew()
    this.accessToken.value = ''
    this.user.value = undefined
    return this.oidc.signoutRedirect()
  }

  /**
   * 刷新 token
   * @param force 是否强制刷新
   */
  async refresh(force?: boolean) {
    // 如果不是强制刷新，则先检查用户可用，如果用户可用则不刷新
    if (!force) {
      const currentUser = await this.oidc.getUser()
      if (currentUser != null && !currentUser.expired) {
        this.accessToken.value = currentUser.access_token
        this.user.value = currentUser
        return currentUser
      }
    }
    // 强制刷新token
    const renewedUser = await this.oidc.signinSilent()
    if (renewedUser) {
      this.accessToken.value = renewedUser.access_token
      this.user.value = renewedUser
    }
    return renewedUser
  }

  /**
   * 登录回调（H5）
   */
  loginCallback() {
    if (!isBrowserRedirectCapable())
      throw new Error('当前运行环境不支持 OIDC Redirect 回调处理')
    return this.oidc.signinCallback()
  }

  /**
   * 退出登录回调（H5）
   */
  logoutCallback() {
    if (!isBrowserRedirectCapable())
      throw new Error('当前运行环境不支持 OIDC Redirect 回调处理')
    return this.oidc.signoutCallback()
  }
}

/** 全局实例（非组件上下文回退使用） */
let globalAuth: AuthManager | null = null

/**
 * OIDC插件
 */
export const oidcPlugin: Plugin<OidcPluginOptions> = {
  install: (app, options) => {
    const settings = normalizeSettings(options)
    const auth = new AuthManager(settings)
    app.provide(PROVIDE_KEY, auth)
    globalAuth = auth
    console.log('Auth plugin installed.')
  },
}

/**
 * 使用认证管理器
 */
export function useOidcClient() {
  // 尝试获取当前组件实例
  const instance = getCurrentInstance()
  if (instance) {
    // 在组件上下文中，使用注入
    const plugin = inject<AuthManager>(PROVIDE_KEY)
    if (plugin)
      return plugin
  }
  // 不在组件上下文中，使用全局实例
  if (globalAuth)
    return globalAuth
  // 没有获取到插件实例，抛出异常
  throw new Error('OIDC 插件未安装，请先执行 app.use(oidcPlugin, options)')
}
