# 使用说明

## 概述

是对 `oidc-client-ts` 的组合式二次封装，以插件形式安装并提供可注入的认证管理器，适合在项目里集中管理：

- `OIDC`配置与 `UserManager` 单例
- 登录态（`user`）与 token（`accessToken`）
- 登录/登出跳转与回调处理（`H5` 重定向）
- 静默续期、刷新与清理本地 user

## 运行环境说明

- 依赖浏览器重定向能力（`H5` 可用）。
- 在部分小程序/`APP`等非浏览器环境中，直接调用这些方法会抛出“当前运行环境不支持`OIDC Redirect ...`”的错误；需要改用系统浏览器打开授权页并回跳，或接入原生/小程序侧的 `OIDC` 登录方案。

## `API` 一览

本模块导出：

- `oidcPlugin`：`Vue`插件（安装并注入 `AuthManager`）
- `useOidcClient()`：获取认证管理器（组件内 inject；组件外回退全局实例）
- `AuthManager`：认证管理器类（一般不需要手动 new）
- `createUniStorageStateStore(prefix)`：将uni存储适配为 `StateStore`

### `AuthManager`属性

- `accessToken`：`Ref<string>`（未登录时为空字符串）
- `user`：`Ref<User|undefined>`（未登录时为 `undefined`）
- `error`：`Ref<unknown>`（最近一次错误）

### `AuthManager`方法

- `loadUser()`：从存储加载用户信息
- `login()`：登录跳转（`H5`）
- `checkLogin()`：检查登录态（是否存在且未过期）
- `logout()`：登出跳转（`H5`）
- `refresh(force?)`：刷新token（非强制时优先复用未过期 user）
- `loginCallback()`：登录回调处理

## 存储适配

该封装提供 `createUniStorageStateStore(prefix)` 将存储适配为 `oidc-client-ts` 的 `StateStore`：

- 优先使用 `uni.getStorageSync/setStorageSync/removeStorageSync`
- 非 `uni` 环境回退到 `localStorage`
- 再回退到内存存储

建议为不同用途使用不同前缀，避免 key 冲突：

- `userStore: createUniStorageStateStore('oidc:user')`
- `stateStore: createUniStorageStateStore('oidc:state')`

## 快速接入

### 1）安装插件

应用启动时安装，建议在 `main.ts` 的 `createApp()` 中安装：

```ts
import type { OidcPluginOptions } from '@/composables/auth/useOidcClient'
import { oidcPlugin } from '@/composables/auth/useOidcClient'

app.use(oidcPlugin, {
    // 认证服务器地址
    authority: import.meta.env.VITE_AUTH_SERVER_URL,
    // 客户端ID
    client_id: import.meta.env.VITE_CLIENT_ID,
    // 登录回调地址
    redirect_uri: `${location.origin}/#/pages/auth/SigninCallback`,
    // 登出回调地址
    post_logout_redirect_uri: `${location.origin}/`,
    // 授权码模式
    response_type: 'code',
    // 请求的权限范围
    scope: 'openid profile',
    // 存储前缀
    storePrefix: 'oidc',
} as OidcPluginOptions)
```

### 2）业务页面里使用

```ts
import { useOidcClient } from '@/composables/auth/useOidcClient'

const auth = useOidcClient()

if (!(await auth.checkLogin())) {
  await auth.login()
}

console.log(auth.accessToken.value)
```

## 回调页处理

### 登录回调页

在 `redirect_uri` 对应页面中：

```ts
import { useOidcClient } from '@/composables/auth/useOidcClient'

const auth = useOidcClient()
await auth.loginCallback()
```

### 登出回调页

在 `post_logout_redirect_uri` 对应页面中：

```ts
import { useOidcClient } from '@/composables/auth/useOidcClient'

const auth = useOidcClient()
await auth.logoutCallback()
```

## 给接口请求带上Token

可在 `instance.ts` 的 `beforeRequest` 中注入 `Authorization`：

```ts
import { useOidcClient } from '@/composables/auth/useOidcClient'

beforeRequest: (method) => {
  const auth = useOidcClient()
  const token = auth.accessToken.value
  if (token) {
    method.config.headers.Authorization = `Bearer ${token}`
  }
}
```

## 常见问题

### Q1：为什么小程序/APP 里调用 `login()` 会报“当前运行环境不支持 OIDC Redirect 登录”？

A：该封装的登录/登出是基于浏览器重定向（H5）。非浏览器环境需要改用系统浏览器跳转回调，或使用平台侧原生/小程序 OIDC 方案。

### Q2：`silentRenew()` 为什么不一定可用？

A：silent renew 需要 OIDC 服务端与客户端配置支持（例如 `silent_redirect_uri`、iframe/第三方 cookie 策略等），且与运行环境强相关。此封装仅提供能力入口，是否成功取决于服务端与环境。

### Q3：登录态丢失/跨端不一致怎么排查？

A：优先检查 `createUniStorageStateStore(prefix)` 使用的存储是否在对应平台可用，以及 `prefix` 是否与其它缓存 key 冲突；再检查是否在应用启动时重复 `configure()` 导致清空了已存储的 user。
