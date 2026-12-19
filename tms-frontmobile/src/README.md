# 🗂️ 资源目录

✨ 本目录为源码资源目录，项目源码均在此处编写。下文将分别说明各个目录及配置文件的作用

## 📁 目录

### 🧩 components

🧱 组件目录，用于存放界面中的可复用部分，例如按钮、菜单等

⚡ 借助 [`@uni-helper/vite-plugin-uni-components`](https://github.com/uni-helper/vite-plugin-uni-components)，组件会自动注册为全局组件，无需显式导入。项目默认会扫描 `src/components` 目录下的组件，并可直接在页面中使用

👇 示例代码如下，对应文件路径为 `src/components/AppAlert.vue`

```vue
<template>
  <span>
    <slot/>
  </span>
</template>
```

✅ 页面中可直接使用该组件，对应示例文件为 `src/pages/home/index.vue`

```vue
<template>
  <div>
    <h1>欢迎使用项目模板</h1>
    <AppAlert>
      这个组件会自动导入
    </AppAlert>
  </div>
</template>
```

### 🪝 `composables`

🪄 组合式函数目录，用于基于 `Vue` 的组合式 `API (Composition API)` **封装和复用有状态逻辑**

✨ 特点如下

- 🔁 **复用有状态逻辑：** 与纯函数（无状态）不同，`Composables` 管理着随时间变化的响应式状态（如：鼠标位置跟踪、触摸手势、数据库连接状态等）
- 🏷️ **命名规范：** 为了清晰，通常以 `use` 开头命名，例如 `useMouse`、`useFetch` 等
- 🧱 **组件化逻辑：** 它让逻辑能够像积木一样被组合和复用，解决代码重复问题

### 📄 pages

📱 页面目录，用于组织最终展示给用户的页面

🛣️ 借助 [`@uni-helper/vite-plugin-uni-pages`](https://github.com/uni-helper/vite-plugin-uni-pages)，可以轻松实现约定式路由（文件路由）。`src/pages` 目录下的每个文件都对应一个路由；如需创建新页面，只需在该目录下新增 `.vue` 文件

🧭 为保持命名风格一致，通常会为每个页面创建一个独立目录（目录名称小写），再在目录下创建 `index.vue` 编写页面

👇 目录结构示例如下

`pages`

​    `home/index.vue`

​    `index/index.vue`

​    `mine/index.vue`

💡 页面示例代码如下

```vue
<!--index/index.vue-->
<template>
  <div>
    <h1>登录页</h1>
    <AppAlert>
      这个组件会自动导入
    </AppAlert>
  </div>
</template>
```

```vue
<!--home/index.vue-->
<template>
  <section>
    <p>通过 `/pages/home/index` 来访问这个页面</p>
  </section>
</template>
```

🔧 `vite-plugin-uni-pages` 还支持排除指定目录下的页面（例如组件目录）。相对于 `dir` 和 `subPackages`，项目已在 `vite.config.ts` 中配置排除 `components` 目录，关键配置示例如下

```ts
export default defineConfig({
    plugins: [
        // https://github.com/uni-helper/vite-plugin-uni-pages
        UniHelperPages({
            dts: 'src/uni-pages.d.ts',
            subPackages: ['src/subPages'],
            /**
             * 排除的页面，相对于dir和subPackages
             * @default []
             */
            exclude: ['**/components/**/*.*'],
        }),
    ],
})
```

### 🗃️ subPages

🗂️ 子页面目录，用于按业务分类编写各个子页面

### 🧠 resolver

⚙️ 自定义解析器目录，专门用于实现**组件自动按需引入（Auto Import）**

### 🏗️ layouts

🏛️ 布局目录，用于创建通用界面的包装器，例如页眉和页脚。不同页面可按需使用不同布局，布局能力基于 `Vue` 的插槽实现

🔁 借助 [`@uni-helper/vite-plugin-uni-layouts`](https://github.com/uni-helper/vite-plugin-uni-layouts)，可以轻松切换不同布局

🏠 `src/layouts/default.vue` 文件将作为默认布局

👇 布局示例代码如下

```vue
<!-- src/layouts/default.vue -->
<template>
  <div>
    <AppHeader />
    <!-- src/pages/index/index.vue 和 src/pages/about/index.vue 内容展示 -->
    <slot />
    <AppFooter />
  </div>
</template>
```

🧾 页面内可通过 `route` 代码块指定自定义布局，配置示例如下

```vue
<route lang="json">
{
  "layout": "custom"
}
</route>
```

### 🧭 router

🧭 路由配置目录。[`uni-app`](https://uniapp.dcloud.net.cn/tutorial/page.html#路由) 的页面路由由框架统一管理，开发者需要在 [`pages.json`](#pages.json) 中配置每个页面的路径及样式。其用法与 `Vue Router` 不同，但可通过引入相关插件获得接近 `Vue Router` 的开发体验，例如 `@wot-ui/router`

🚦 [`@wot-ui/router`](https://my-uni.wot-ui.cn/guide/router/introduction.html) 是专为 `uni-app` 设计的轻量级路由库，提供了类似 `Vue Router` 的 `API` 和能力，可用于实现路由跳转、传参、拦截等常见操作

### 🗄️ store

🧠 状态管理目录。借助组合式方法（`Composition API`），状态管理会更加简洁。项目已集成 [`Pinia`](https://starter.wot-ui.cn/guide/state-management.html#pinia)，并提供了简易接入方案，可直接使用

📝 项目内置了一个简易插件用于实现 `Pinia` 持久化，默认持久化所有 Store 数据；如需排除某些数据，可在 [persist](./store/persist.ts) 中添加排除名单

```tsx
// src/store/persist.ts
...
export function persistPlugin(context: PiniaPluginContext) {
  // 传入排除列表(store 名单)
  persist(context, ['temp'])
}
...
```

### 🖼️ static

🖼️ 静态资源目录，适合存放图片等不参与编译逻辑的资源

### 🔤 fonts

🔡 字体资源目录，用于统一管理项目中的字体文件

### 🛠️ utils

🛠️ 工具库目录，用于沉淀通用工具方法

### 🌐 `api`

🌐 网络请求相关目录，项目内置的请求库为 [`alova`](https://starter.wot-ui.cn/guide/request.html#alova)

🚀 项目通过 [`@alova/wormhole`](https://alova.js.org/zh-CN/tutorial/getting-started/extension-integration) 完成了编辑器扩展集成，接入 `alova` 编辑器扩展后可获得更完善的开发体验

- 🤖 自动生成请求代码和响应数据类型
- 📚 将 `api` 文档嵌入代码中，带你体验边查边用 `API` 的效果
- ⏰ 定时更新 `api` 并主动通知前端开发，不再依赖服务端开发人员通知

⚙️ 该目录下的文件通过运行 `pnpm alova-gen` 生成

📤 生成前可调整 `alova.config.ts` 中 `generator[0].input` 的配置，使其指向 OpenAPI 文档地址（URL 或本地文件）；生成结果将输出到 `src/api`

## ⚙️ 配置

### 📦 manifest.json

📋 应用配置文件，用于指定应用名称、图标、权限等信息

📚 每个配置项的作用可参考 [`uni-app` 应用配置](https://uniapp.dcloud.net.cn/collocation/manifest.html)

✍️ 借助 [`@uni-helper/vite-plugin-uni-manifest`](https://github.com/uni-helper/vite-plugin-uni-manifest)，可使用 `TypeScript` 编写 `uni-app` 的 `manifest.json`

```ts
// vite.config.ts
import Uni from '@uni-helper/plugin-uni'
import UniHelperManifest from '@uni-helper/vite-plugin-uni-manifest'
import { defineConfig } from 'vite'

export default defineConfig({
  plugins: [UniHelperManifest(), Uni()],
})
```

🧾 创建 `manifest.config.(ts|mts|cts|js|cjs|mjs|json)` 后，即可通过 `TypeScript` 编写 `manifest.json`

```tsx
// manifest.config.ts
import { defineManifestConfig } from '@uni-helper/vite-plugin-uni-manifest'

export default defineManifestConfig({
  // code here...
})
```

🔍 可在 [这里](https://github.com/uni-helper/vite-plugin-uni-manifest/blob/main/playground/manifest.config.ts) 查看 `uni-app` 默认 Vite-TS 模版中的 `manifest.json` 是如何使用 `TypeScript` 编写的

***💡 提示：`manifest.json` 文件通常无需手动修改，程序会根据 `manifest.config.ts` 自动更新***

### 🛣️ pages.json

🚦 在 `pages.json` 中为页面路由指定 `name` 字段后，即可通过 `name` 进行跳转

> ⚠️ 注意：此处定义的 `name` 字段必须全局唯一。

🤖 本项目的 `pages.json` 由 `vite-plugin-uni-pages` 根据页面文件与 `definePage` 配置自动生成并更新，通常无需手动维护

👇 在页面组件内使用 `definePage` 设置路由元信息后，保存时会自动同步到 `pages.json`，配置示例如下

```vue
<script setup lang="ts">
definePage({
  name: 'home',
  layout: 'tabbar',
  style: {
    navigationBarTitleText: '主页',
    titleNView: false,
  },
})
</script>
```

### 🎨 theme.json

🌈 该文件用于配置主题颜色

```json
{
  "light": {
    "bgColor": "#F8F8F8",
    "bgColorBottom": "#F8F8F8",
    "bgColorTop": "#F8F8F8",
    "bgTxtStyle": "dark",
    "navBgColor": "#FFF",
    "navTxtStyle": "black",
    "tabBgColor": "#ffffff",
    "tabBorderStyle": "black",
    "tabColor": "#bfbfbf",
    "tabSelectedColor": "#0165FF"
  },
  "dark": {
    "bgColor": "#000",
    "bgColorBottom": "#000",
    "bgColorTop": "#000",
    "bgTxtStyle": "light",
    "navBgColor": "#000000",
    "navTxtStyle": "white",
    "tabBgColor": "#1a1a1a",
    "tabBorderStyle": "white",
    "tabColor": "#bfbfbf",
    "tabSelectedColor": "#0165FF"
  }
}
```

### 🧾 *.d.ts

📘 这些文件通常是 TypeScript 类型定义文件，可根据需求新增或修改

### 💅 uni.scss

🎨 此处为 `uni-app` 内置的常用样式变量，`uni-app` 官方扩展插件及插件市场（https://ext.dcloud.net.cn）中的许多三方插件也会使用这些变量

🧩 如果你是插件开发者，建议使用 SCSS 预处理，并在插件代码中直接使用这些变量（无需 import 该文件），便于用户以搭积木的方式开发整体风格一致的 `App`

## 🚪 入口文件

### 🏠 `App.vue`

🏁 应用入口组件，是项目的启动入口之一

### 🪄 `App.ku.vue`

🧩 虚拟根组件。在传统 `UniApp` 开发中，由于框架限制，无法像标准 `Vue` 应用那样使用全局根组件管理公共状态和组件，这会带来诸多不便

💡 为解决这一问题，项目引入了 [`@uni-ku/root`](https://github.com/uni-ku/root) 插件。该插件通过 Vite 模拟虚拟根组件，使 `UniApp` 项目也能获得类似标准 `Vue` 应用的开发体验，同时解决 `@uni-helper/vite-plugin-uni-layouts` 插件无法使用微信小程序 `page-meta` 的问题

### 🚀 `main.ts`

🚀 应用核心入口文件，负责初始化应用实例、挂载 DOM 节点、注册全局组件或插件以及配置全局属性，是项目启动的起点
