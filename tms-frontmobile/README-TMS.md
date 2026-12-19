# 自述



| 项 | 内容 |
| --- | --- |
| 项目 | 零壹 TMS 移动端（`tms-mobile` v2.0.0） |
| 路径 | `D:\Project branches\zero-one-tms2611\tms-frontmobile` |
| 技术栈 | uni-app 3 + Vue 3.4 + TypeScript 5.5 + Wot UI 2.0 + Alova 3 + Pinia 2 + UnoCSS 66 |
| 运行端 | H5（主）、微信小程序、App |
| 本批范围 | 员工端 / 司机端：首页、运单、车辆、挂车、我的 |
| 本批新增 | 17 个文件 |
| 本批修改 | 6 个文件 |
| 参考 | 智运 TMS 移动端操作手册（43 页）、《零壹TMS前端公共组件实现手册》 |

---

## 1. 开始

| 命令 | 说明 |
| --- | --- |
| `pnpm install` | 安装依赖（Node ≥ 20.19，pnpm 9.9） |
| `pnpm dev` | H5 开发，默认 `http://localhost:5173` |
| `pnpm dev:mp-weixin` | 微信小程序 |
| `pnpm dev:app` | App |
| `pnpm type-check` | `vue-tsc --noEmit` |
| `pnpm lint` | `eslint .` |
| `pnpm build` | H5 生产构建，产物 `dist/build/h5` |

环境变量：`.env` / `.env.development` / `.env.staging` / `.env.production`，接口基地址 `VITE_API_BASE_URL`。

后端未启动时：列表接口失败 → 页面显示「加载失败 + 重新加载」，属预期表现。

---

## 2. 结构

标注：`★ 新增`、`▲ 修改`、`○ 原有未动`。

```text
tms-frontmobile/
├── pages.config.ts                         ▲ tabBar.list 增加运单页签（home → waybill → mine）
└── src/
    ├── api/
    │   ├── core/                           ○ alova 实例、拦截器、错误处理
    │   └── mobile/
    │       └── index.ts                    ★ 运单/车辆/挂车分页与删除、首页汇总
    ├── components/
    │   ├── MobileTabBar.vue                ★ 底部导航（首页 / 运单 / 我的）
    │   ├── QuickActionGrid.vue             ★ 快捷入口宫格
    │   ├── StatusFilterTabs.vue            ★ 状态筛选页签（含计数）
    │   ├── MobileSearchBar.vue             ★ 搜索框 + 筛选入口
    │   ├── MobileEmpty.vue                 ★ 空态 / 错误态
    │   ├── RecordCard.vue                  ★ 通用记录卡片
    │   ├── MobileListPage.vue              ★ 列表页骨架（骨架屏 / 空态 / 加载更多 / FAB）
    │   ├── TitleBlock.vue                  ○ 分区标题
    │   └── GlobalToast.vue / GlobalDialog.vue / GlobalLoading.vue  ○ 全局反馈
    ├── composables/
    │   ├── useMobileListPage.ts            ★ 分页、刷新、加载更多、重试、删除回退
    │   ├── useTabbar.ts                    ▲ 由 2 页签改为 3 页签，角标支持 number / string
    │   ├── useRole.ts                      ★ 角色与权限判断
    │   └── useGlobalToast.ts / useGlobalDialog.ts / useGlobalLoading.ts  ○
    ├── constants/
    │   └── mobile.ts                       ★ 状态字典、首页功能卡与快捷入口配置
    ├── layouts/
    │   └── tabbar.vue                      ▲ 插槽 + 安全区占位 + <mobile-tab-bar />
    ├── pages/
    │   ├── index/index.vue                 ○ 登录页
    │   ├── home/index.vue                  ▲ 改为员工/司机双首页（配置驱动）
    │   ├── waybill/index.vue               ★ 运单列表
    │   ├── vehicle/index.vue               ★ 车辆列表
    │   ├── trailer/index.vue               ★ 挂车列表
    │   └── mine/index.vue                  ▲ 身份卡、菜单、退出登录、DEV 角色切换
    ├── store/
    │   └── userStore.ts                    ▲ 新增 role、permissions、setIdentity()
    ├── types/
    │   └── mobile.ts                       ★ 行数据、分页、卡片字段、操作、状态类型
    └── utils/
        └── format.ts                       ★ 脱敏、金额千分位、日期格式化
```

---

## 3. 组件变更

### 3.1 新增组件

| 组件 | 作用 | 使用位置 |
| --- | --- | --- |
| `MobileTabBar` | 底部导航，固定定位 + 底部安全区 | `src/layouts/tabbar.vue`（全局唯一） |
| `QuickActionGrid` | 首页四宫格快捷入口 | `pages/home/index.vue` |
| `StatusFilterTabs` | 横向状态页签，支持计数、禁用 | `pages/waybill/index.vue` |
| `MobileSearchBar` | 搜索输入（300ms 防抖）+ 可选筛选按钮 | `pages/waybill`、`vehicle`、`trailer` |
| `MobileEmpty` | 空态、错误态、无图空态 | `MobileListPage` 内部 |
| `RecordCard` | 标题 + 状态标签 + 字段区 + 操作区 | 运单、车辆、挂车列表 |
| `MobileListPage` | 骨架屏 / 空态 / 列表插槽 / 加载更多 / FAB | 运单、车辆、挂车列表 |

### 3.2 修改组件与基础设施

| 文件 | 改动 |
| --- | --- |
| `src/composables/useTabbar.ts` | 页签数组由 home/mine 变为 home/waybill/mine；`value` 类型放宽为 `number \| string`；0 与空串不渲染角标 |
| `src/layouts/tabbar.vue` | 保留 `<slot/>`，底部改为 `wd-gap` 50px 占位 + `<mobile-tab-bar />`；onMounted 按当前 route 校正选中态 |
| `src/pages/home/index.vue` | 重写为配置驱动：轮播、两张功能卡、四宫格、费用列表 / 待我审批（仅员工）/ 通知公告；未落地入口 toast |
| `src/pages/mine/index.vue` | 身份卡按角色展示；菜单按角色装配；退出登录二次确认 + OIDC 登出；DEV 角色切换 |
| `src/store/userStore.ts` | 新增 `role: RoleCode \| ''`、`permissions: string[]`、`setIdentity(role, permissions)`；`clearAuth()` 一并清空 |
| `pages.config.ts` | `tabBar.list` 插入 `{ pagePath: 'pages/waybill/index' }`，顺序与页签一致 |

---

## 4. 公共组件 API

### 4.1 MobileListPage

| props | 类型 | 默认值 | 说明 |
| --- | --- | --- | --- |
| `count` | number | 必填 | 当前列表条数，用于判断骨架/空态 |
| `loading` | boolean | false | 首屏或刷新中 |
| `state` | `'loading' \| 'error' \| 'finished'` | — | 传给 `wd-loadmore` |
| `error` | string | `''` | 有值且无数据时显示错误态 |
| `emptyTip` | string | 暂无数据 | 空态标题 |
| `emptyDesc` | string | `''` | 空态副文案 |
| `emptyIcon` | string | `empty` | 空态图标名 |
| `emptyImage` | string | `''` | 自定义空态图（优先于 icon） |
| `emptyActionText` | string | `''` | 空态按钮文案，有值才显示 |
| `fab` | boolean | false | 右下角悬浮按钮 |
| `fabBottom` | string | `calc(env(safe-area-inset-bottom) + 24px)` | 页签页传 `66px` 避开底栏 |
| `skeletonCount` | number | 3 | 骨架卡片数量 |

事件：`retry`、`empty-action`、`fab`。插槽：`header`（固定区，加载中也显示）、`default`（列表内容）、`empty`（覆盖默认空态）、`footer`。

### 4.2 RecordCard

| props | 类型 | 说明 |
| --- | --- | --- |
| `title` | string | 卡片标题（运单号 / 脱敏车牌） |
| `status` | `{ label, color? }` | 右上角状态标签 |
| `fields` | `{ label, value, highlight?, ellipsis? }[]` | 双列字段区，空值显示 `--` |
| `actions` | `{ key, label, type?, disabled?, visible? }[]` | 操作区，`visible: false` 不渲染 |
| `clickable` | boolean | 整卡可点，触发 `click` |

事件：`click`、`action(key)`。操作区已阻止冒泡，点操作不会触发整卡点击。

### 4.3 StatusFilterTabs

| 项 | 说明 |
| --- | --- |
| props | `modelValue: string`、`options: { value, label, count?, disabled? }[]`、`showCount = true` |
| 事件 | `update:modelValue`、`change(value)`（先更新再抛 change） |
| 行为 | 横向滚动、`scroll-into-view` 自动定位选中项、选中态渐变胶囊、禁用项置灰 |

### 4.4 MobileSearchBar

| 项 | 说明 |
| --- | --- |
| props | `modelValue`、`placeholder`、`debounce = 300`、`showFilter = false`、`filterText = '筛选'` |
| 事件 | `update:modelValue`、`search(value)`（防抖与回车都触发）、`filter` |
| 行为 | 清空时同步清 `modelValue` 并抛 `search('')`；`wd-search` 的 `search` 载荷是 `{ value }`，组件内部已消化 |

### 4.5 MobileEmpty

`icon`（默认 `empty`）、`image`、`tip`（默认「暂无数据」）、`description`、`actionText`、`iconSize`（默认 `96px`）；事件 `action`。

### 4.6 QuickActionGrid

`items: { key, label, icon?, route?, badge?, disabled? }[]`、`columns = 4`、`iconSize = 30`；事件 `select(item)`。Wot 栅格固定 24 列，列数换算为 `span = floor(24 / columns)`；无图标时降级为「首字圆点」。

### 4.7 MobileTabBar

无 props。读取 `useTabbar()` 的 `tabbarList` / `activeTabbar`；`wd-tabbar` 自身处理 `fixed` 与 `safe-area-inset-bottom`；切换前先 `setTabbarItemActive`，再 `router.pushTab`，忽略 `NavigationCancelled`。

---

## 5. 页面实现细则

### 5.1 首页 `pages/home/index.vue`

| 区块 | 员工端 | 司机端 |
| --- | --- | --- |
| 顶部轮播 | 3 张渐变占位卡（可点，未落地页 toast） | 同左 |
| 两张功能卡 | 订单「极速接单 高效流转」、运单「全程可视 货物无忧」 | 运单「全程可视 货物无忧」、上报「即时上报 处理无忧」 |
| 四宫格 | 司机、车辆、挂车、车队 | 司机、银行卡、车辆、挂车 |
| 费用列表 | ✅ 最新 3 条，点击进费用列表 | ✅ |
| 待我审批 | ✅ 仅员工显示 | ❌ |
| 通知公告 | ✅ 标题 + 日期 | ✅ |

数据：`GET /mobile/home/summary` → `{ fees, notices, approvalCount, unreadCount }`；`unreadCount` 写入「我的」页签角标（>99 显示 `99+`）。

跳转：`READY_ROUTES = home / waybill / vehicle / trailer / mine` 走路由；`ROUTE_ALIAS` 把 `my-vehicle`、`my-trailer` 映射到正式页面；其余入口 toast「该功能将在后续批次开放」。

### 5.2 运单列表 `pages/waybill/index.vue`

`definePage({ name: 'waybill', layout: 'tabbar', style: { navigationBarTitleText: '运单', enablePullDownRefresh: true } })`

| 项 | 内容 |
| --- | --- |
| 状态页签 | 全部 / 待接单 / 运输中 / 运输完成 / 未申请 / 已支付 / 作废 |
| 搜索 | 运单号、车牌号 |
| 卡片标题 | 运单号 |
| 卡片状态 | 右上角，颜色见 §6 |
| 卡片字段 | 车牌号（高亮）、司机（员工端，姓名+电话脱敏）、装货地址、卸货地址 |
| 分页 | `pageSize = 10`；按 `waybillId` 去重；下拉刷新 + 触底加载 |
| 空态 | 「暂无运单 / 换个状态或稍后再试」 |

操作矩阵：

| 运单状态 | 员工端 | 司机端 |
| --- | --- | --- |
| 待接单 | 费用 | 在途费用 |
| 运输中 | 装卸货、费用 | 装卸货、在途费用 |
| 运输完成 / 未申请 / 已支付 / 作废 | 费用 | 在途费用 |

点击卡片查看运单详情。「装卸货」和费用入口会携带运单 ID 打开对应页面。完成和作废操作留待后续接入。

### 5.3 车辆列表 `pages/vehicle/index.vue`

卡片标题：脱敏车牌；状态：审核状态；字段：挂车车牌、类型、所属人、司机（脱敏）；操作：编辑、删除（二次确认 + 接口 + 局部移除）；右下 FAB 新建；空态「暂无车辆 / 点击右下角按钮添加第一辆车」；搜索按关键词。

### 5.4 挂车列表 `pages/trailer/index.vue`

卡片标题：脱敏车牌（含「挂」）；状态：审核状态；字段：类型、所属人；操作：编辑、删除；FAB 新建；空态「暂无挂车 / 点击右下角按钮添加第一辆挂车」。

### 5.5 我的 `pages/mine/index.vue`

| 项 | 员工端 | 司机端 |
| --- | --- | --- |
| 头像文案 | `TMS` | 脱敏姓名 |
| 主标题 | 零壹 TMS 移动端 | 脱敏姓名 |
| 副信息 | 当前账号（手机号） | 审核状态标签 + 手机号 |
| 菜单 | 消息通知（未读条数）、意见反馈「欢迎吐槽」、隐私条款、用户协议、联系客服 | 无消息通知，其余一致 |
| 退出 | 二次确认 → OIDC 登出（如适用）→ 清空登录态 → 回登录页 | 同左 |
| 调试 | 仅 DEV：切换角色（员工 / 司机） | 同左 |

「联系客服」直接拨号 `0375-7777777`；消息通知、意见反馈、协议页为后续批次，暂时 toast。

---

## 6. 状态字典与展示规则

运单（`WAYBILL_STATUS_TABS` / `getWaybillStatus`）：

| value | 文案 | 颜色 type |
| --- | --- | --- |
| `pending` | 待接单 | warning |
| `transporting` | 运输中 | primary |
| `finished` | 运输完成 | success |
| `unapplied` | 未申请 | default |
| `paid` | 已支付 | success |
| `invalid` | 作废 | danger |
| 其他 | `--` | default（兜底） |

订单（`ORDER_STATUS_TABS` / `getOrderStatus`）：全部 / 运输中 / 已完成 / 已取消（页面属第二批，字典已备）。
审核（`getAuditStatus`）：`pending` 待审核 warning、`approved` 审核通过 success、`rejected` 审核拒绝 danger、其他「未提交」 default。

脱敏（`src/utils/format.ts`，仅展示层）：

| 函数 | 示例 | 规则 |
| --- | --- | --- |
| `maskName` | `欧**` | 保留首字 |
| `maskPhone` | `175****0001` | 11 位手机号保留前 3 后 4 |
| `maskPlate` | `豫C****3S` | 7 位及以上保留前 2 后 2 |

格式化（`src/utils/format.ts`）：`formatAmount(1280)` → `¥1,280.00`；`formatDate(v)` → `YYYY-MM-DD`，`formatDate(v, true)` → `YYYY-MM-DD HH:mm`。

运单列表按业务状态判断「运输中」，仅该状态显示「装卸货」。其他状态仍可查看费用。

---

## 7. 数据契约

```ts
interface ApiEnvelope<T> { code: number, msg?: string, data: T }   // 成功码 10000
interface PageQuery { pageIndex: number, pageSize: number }
interface PageResult<T> { rows: T[], total: number }
```

| 方法 | 路径 | 入参 | 出参 |
| --- | --- | --- | --- |
| GET | `/mobile/waybill/page` | `pageIndex`、`pageSize`、`status?`、`keyword?` | `{ rows: WaybillRow[], total }` |
| GET | `/mobile/vehicle/page` | `pageIndex`、`pageSize`、`keyword?` | `{ rows: VehicleRow[], total }` |
| DELETE | `/mobile/vehicle/{id}` | 路径参数 | `null` |
| GET | `/mobile/trailer/page` | `pageIndex`、`pageSize`、`keyword?` | `{ rows: TrailerRow[], total }` |
| DELETE | `/mobile/trailer/{id}` | 路径参数 | `null` |
| GET | `/mobile/home/summary` | — | `{ fees, notices, approvalCount, unreadCount }` |

行数据字段（`src/types/mobile.ts`）：

- `WaybillRow`：`id`、`waybillNo`、`status`、`plateNo`、`driverName`、`driverPhone`、`loadAddress`、`unloadAddress`、`vehicleId?`、`amount?`
- `VehicleRow`：`id`、`plateNo`、`trailerPlateNo?`、`vehicleType?`、`ownerName?`、`driverName?`、`auditStatus?`
- `TrailerRow`：`id`、`plateNo`、`trailerType?`、`ownerName?`、`auditStatus?`
- `FeeRow`：`id`、`feeType`、`amount`、`waybillNo?`、`createdAt?`
- `NoticeRow`：`id`、`title`、`publishDate?`

错误处理：`handleAlovaError` 统一 toast；401/403 提示「登录已过期」并回登录页。列表页把错误收敛为错误态，可点「重新加载」重试。

`useMobileListPage` 关键行为：

| 行为 | 实现 |
| --- | --- |
| 竞态 | `seq` 令牌，过期响应直接丢弃 |
| 分页结束 | 不满一页 / 已达 total / 本页 0 条 |
| 加载更多 | 触底自动触发（`onReachBottom`），失败后 `retry` 续查下一页 |
| 下拉刷新 | 页面 `enablePullDownRefresh` + 选项 `pullDownRefresh: true`，`finally` 调 `stopPullDownRefresh` |
| 删除回退 | 当前页删空则回退一页重查；未满页则自动补一条 |
| 去重 | `keyOf` 按 id 去重，防止后端重复返回 |

---

## 8. 角色与权限

- 角色来源：`userStore.role`，`staff` / `driver`；未下发时 `useRole()` 兜底为员工端。
- 权限码：`userStore.permissions: string[]`，支持 `*:*:*` 全放行与 `waybill:*` 前缀通配。
- 判定入口：`useRole()` 暴露 `role`、`roleLabel`、`isStaff`、`isDriver`、`hasPermission(code)`、`guard(code)`（无权限 toast「暂无操作权限」）。
- 规则：组件只渲染传入的 `actions`，**权限由页面计算**；页面差异走 `isStaff` / `isDriver` 或配置函数。

| 能力 | 员工端 | 司机端 |
| --- | --- | --- |
| 首页「待我审批」 | ✅ | ❌ |
| 运单卡片司机信息 | ✅ | ❌ |
| 运单操作 | 作废 / 装卸货 / 完成 / 费用 | 装卸货 / 在途费用 |
| 车辆 / 挂车数据 | 全部 | 本人（依赖后端过滤） |
| 我的「消息通知」 | ✅ | ❌ |

新增权限控制的写法：在页面 `buildActions` 里 `visible: hasPermission('waybill:invalid')`，无需改组件。

---

## 9. 配置入口

| 要改什么 | 改哪里 |
| --- | --- |
| 页签数量 / 顺序 / 图标 | `pages.config.ts` 的 `tabBar.list` + `useTabbar.ts` 初始数组 |
| 首页功能卡 / 快捷入口 | `src/constants/mobile.ts` 的 `getHomeFeatureCards` / `getHomeQuickActions` |
| 状态字典与颜色 | `src/constants/mobile.ts` |
| 列表字段 | 各页面 `buildFields(row)` |
| 卡片操作 | 各页面 `buildActions(row)` + `handleAction` |
| 空态文案 | 页面传给 `MobileListPage` 的 `empty-tip` / `empty-desc` |
| 脱敏 / 格式化 | `src/utils/format.ts` |
| 主题与暗色 | `src/theme.json`、`themeStore`；页面内 `.dark` 覆盖 |
| 接口地址 | `src/api/mobile/index.ts`（业务路径）、`.env.*`（基地址） |

---

## 10. 验证与自测

| 命令 | 结果 |
| --- | --- |
| `pnpm type-check` | 项目内 0 错误 |
| `pnpm lint` | 0 error / 0 warning |
| `pnpm build` | 构建成功（H5） |

非阻断问题：`node_modules/@wot-ui/ui/components/wd-button/wd-button.vue` 1 处类型报错（`ButtonOpenType` 不含 `getRealtimePhoneNumber`），依赖自身问题，与本次改动无关。

自测步骤（6 个场景）：

| # | 场景 | 步骤 | 预期 |
| --- | --- | --- | --- |
| 1 | 底部导航 | 依次点首页 / 运单 / 我的 | 选中态正确、页面切换无白屏、底部安全区留白 |
| 2 | 员工首页 | 员工身份进入首页 | 两张卡为订单/运单，四宫格为司机/车辆/挂车/车队，含待我审批 |
| 3 | 司机首页 | 我的 → 切换角色 → 回首页 | 两张卡为运单/上报，四宫格为司机/银行卡/车辆/挂车，无待我审批 |
| 4 | 运单列表 | 切 7 个页签；搜索「豫」；下拉刷新；连续上拉 | 页签切换数据不串、加载更多不重复、到底显示「没有更多」 |
| 5 | 车辆 / 挂车 | 列表下拉、点编辑/删除、点 FAB | 删除有二次确认、删除末条自动回退、FAB 不被底栏遮挡 |
| 6 | 我的 | 查看身份卡、点菜单、退出登录 | 员工/司机信息不同、退出有确认、退出后回登录页 |

---

## 11. 已知限制与第二批

| 限制 | 说明 | 落点 |
| --- | --- | --- |
| 部分入口待接入 | 车辆和挂车的新增、编辑及车辆高级筛选 | 当前显示提示 |
| 司机端车辆归属 | 复用同一列表页，依赖后端按角色过滤 | 后端不区分时加 `params.owner` |
| 未读数 | 我的页未读条数暂为 0 | 等消息接口或首页汇总 |
| 轮播素材 | 渐变占位卡 | 换成 `<image>` 或 `wd-swiper` |
| 权限码 | 登录接口尚未下发 | `hasPermission` 已就绪 |
