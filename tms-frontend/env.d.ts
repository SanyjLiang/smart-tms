/// <reference types="vite/client" />

// .env 环境变量声明
interface ImportMetaEnv {
  /** 应用标题 */
  readonly VITE_APP_TITLE: string
  /** 后端接口请求超时毫秒数 */
  readonly VITE_API_TIMEOUT: number
  /** 后端接口请求地址 */
  readonly VITE_API_URL: string
  /** 验证码请求地址 */
  readonly VITE_CAPTCHA_URL: string
  /** 验证码请求前缀 */
  readonly VITE_CAPTCHA_PREFIX: string
  /** 客户端id */
  readonly VITE_CLIENT_ID: string
  /** 认证服务器地址 */
  readonly VITE_AUTH_SERVER_URL: string
  /** 高德地图 Key */
  readonly VITE_AMAP_KEY: string
  /** 高德地图安全密钥 */
  readonly VITE_AMAP_JSCODE: string
  /** 联调用的真实 token（写在 .env.development.local，不要提交） */
  readonly VITE_DEV_TOKEN?: string
  /** 货主服务代理前缀（真实接口模式） */
  readonly VITE_SHIPPER_URL?: string
  readonly VITE_ORGANIZATION_URL?: string
  /** 是否关闭本地 mock（登录 / 菜单）；为 false 时业务接口也由 VITE_USE_MOCK_API 决定 */
  readonly VITE_USE_MOCK?: string
  /** 是否启用本地 mock API（业务接口假数据） */
  readonly VITE_USE_MOCK_API?: string
  /** 统计报表服务前缀，默认 /statistics */
  readonly VITE_REPORT_API_BASE?: string
}

declare module '*.vue' {
  import { DefineComponent } from 'vue'
  const component: DefineComponent<{}, {}, any>
  export default component
}

import 'vue-router'
declare module 'vue-router' {
  interface RouteMeta {
    /** 标签页名称 */
    label?: string
    /** 是否可匿名访问 */
    anonymous?: boolean
    /** 是否缓存页面组件（配合 AdminLayout 的 KeepAlive 使用） */
    keepAlive?: boolean
  }
}
