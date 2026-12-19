# Layout 布局组件集

本目录用于承载管理端的整体布局与导航组件，对应《零壹 TMS 前端公共组件最终整合版》第二节中的
`AdminLayout`、`SidebarMenu`、`TopBar`、`PageTabs`、`HeaderNotice`、`Breadcrumb` 六个组件。

## 目录结构
- [AdminLayout](./AdminLayout.md)：管理端布局容器（侧栏 + 顶栏 + 面包屑 + 内容区 + 页脚）
- [SidebarMenu](./SidebarMenu.md)：侧边导航菜单（支持任意层级）
- [SidebarMenuItem](./SidebarMenuItem.md)：菜单条目递归渲染器（内部组件）
- [TopBar](./TopBar.md)：顶部栏（折叠、首页、标签、全局搜索、通知、设置、用户）
- [PageTabs](./PageTabs.md)：页面标签栏（切换与关闭）
- [HeaderNotice](./HeaderNotice.md)：顶部通知铃铛（未读角标 + 消息面板）
- [Breadcrumb](./Breadcrumb.md)：面包屑导航
- [icons.ts](./icons.ts)：菜单图标翻译表（后端图标名 → Element Plus 图标）
- [type.ts](./type.ts)：共享数据模型与常量

## 引用方式
```ts
import AdminLayout from '@/components/layout/AdminLayout.vue'
import SidebarMenu from '@/components/layout/SidebarMenu.vue'
import TopBar from '@/components/layout/TopBar.vue'
import PageTabs from '@/components/layout/PageTabs.vue'
import Breadcrumb from '@/components/layout/Breadcrumb.vue'
import HeaderNotice from '@/components/layout/HeaderNotice.vue'
import { resolveMenuIcon } from '@/components/layout/icons'
```

## 与页面层的分工
公共组件负责布局与交互，业务页面负责字段、接口参数、权限与业务操作：

- **布局族组件本身不请求接口**。菜单来自用户状态仓库，通知数据来自通知状态仓库，
  由页面层（`src/views/HomeView.vue`）负责加载后再交给组件展示。
- **菜单图标**由 `icons.ts` 翻译。后端 `t_menu.icon` 有**两套命名并存**：
  - `IconXxx`（形如 `IconSetting`、`IconUser`）—— 与 `src/plugins/icon.ts` 里注册的全局组件名一致，
    对应映射表 `GLOBAL_ICON_MAP`
  - `XxxOutlined` / `XxxFilled`（形如 `SettingOutlined`）—— 数据库 RBAC 种子的写法，
    对应映射表 `MENU_ICON_MAP`

  两种写法都能解析出正确的 Element Plus 图标，都识别不了时才回退到默认图标
  （`DEFAULT_MENU_ICON`，刻意不用 Menu 图标 —— 它是四宫格网格，与设计效果不符）。
- **图标名写法**：Element Plus 的 `icon` / `prefix-icon` 属性传字符串时走 `<component :is="...">`，
  Vue 的 `resolveAsset` 会先把名字 camelize + capitalize 再去匹配全局注册名，
  所以 `icon="icon-search"` 与 `icon="IconSearch"` 都能解析到全局注册的 `IconSearch`，
  小写写法完全可用（全局注册名见 `src/plugins/icon.ts`）。
- **⚠️ 类名不要用 `icon-` 前缀**：`@form-create/designer` 会在运行时注入一段全局样式，
  内含 `@font-face{font-family:fc-icon}` 与 **250+ 条** `.icon-xxx:before{content:"\eXXX"}` 规则
  （字体图标库）。任何**类名**恰好等于某个 `icon-xxx` 的元素都会被命中，
  在元素左侧多生成一个伪元素；`fc-icon` 的字体文件用的是相对路径 `fonts/fc-icons.woff`，
  构建后失效、字体永远加载不出来，该字符由系统字体兜底渲染，就成了**空心方块**。
  本目录的按钮统一用 `top-bar-btn` 这类不带 `icon-` 前缀的类名。
- **页面缓存**由标签页状态仓库的 `keepAliveNames` 提供，配合路由 `meta.keepAlive` 使用，
  详见 [PageTabs](./PageTabs.md)。
