import type { OidcPluginOptions } from '@/composables/auth/useOidcClient'
import { createSSRApp } from 'vue'
import { oidcPlugin } from '@/composables/auth/useOidcClient'
import App from './App.vue'
import router from './router'
import 'uno.css'

// 初始化Pinia状态管理
const pinia = createPinia()
pinia.use(persistPlugin)

// 创建应用实例
export function createApp() {
  const app = createSSRApp(App)
  // 使用Pinia状态管理
  app.use(pinia)
  // 使用路由
  app.use(router)
  // 使用OIDC插件
  const base = typeof location === 'undefined' ? '' : location.origin + import.meta.env.BASE_URL
  app.use(oidcPlugin, {
    // 认证服务器地址
    authority: import.meta.env.VITE_AUTH_SERVER_URL,
    // 客户端ID
    client_id: import.meta.env.VITE_CLIENT_ID,
    // 登录回调地址
    redirect_uri: import.meta.env.VITE_OIDC_REDIRECT_URI || `${base}pages/auth/logincallbak`,
    // 登出回调地址
    post_logout_redirect_uri: import.meta.env.VITE_OIDC_LOGOUT_URI || base,
    // 授权码模式
    response_type: 'code',
    // 请求的权限范围
    scope: 'openid profile',
  } as OidcPluginOptions)
  return {
    app,
  }
}
