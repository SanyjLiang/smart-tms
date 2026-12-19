# PC 管理端：工作台快捷入口 / 侧栏菜单 / 页面路由 对照与约定

> 适用范围：`tms-frontend`（PC 管理端）
> 本批目标：对照参考首页梳理入口-菜单-路由三者，并把「货主 / 订单 / 运单」三个列表页打通
> 验收标准：工作台与侧栏都能进入三个列表；菜单选中态跟随路由；返回不丢状态；直接访问路由不 404
> 关联分支：`f1-dev-operating`（本批开发分支），基线 `f1-dev`

---

## 一、参考首页结论

`documents/` 下只有 `05、前端设计/第一阶段_企业办公与审批公共组件设计.md`，**没有首页/工作台的设计稿**。
按约定「没有就用现有 Dashboard.vue」，因此本批以现有工作台为准：

- 工作台 `src/views/dashboard/Dashboard.vue`：左侧「我的应用」（8 个圆形入口）+ 数字概览 + 待办/证件过期分析，右列公告/通知/二维码
- 原 8 个入口的路径已写在页面里，但**除本批 3 个之外都没有对应路由**；原先点击由工作台拦截并提示「模块正在建设中」（不会 404）

---

## 二、三方对照表（权威路径清单）

### 2.1 工作台快捷入口

| # | 入口 | 目标路径 | 本批状态 | 侧栏菜单 | 负责人分支 |
|---|---|---|---|---|---|
| 1 | 货主 | `/shipper/list` | ✅ 已打通 | 业务管理 / 货主管理 | `f1-zzz-shipper-list` |
| 2 | 司机 | `/driver/list` | ⏳ 未落地 | — | 待定 |
| 3 | 车辆 | `/vehicle/vehicle-list` | ⏳ 未落地 | — | `f1-dev-vehicles` |
| 4 | 挂车 | `/bracket/list` | ⏳ 未落地 | — | 待定（`c6-Bracket-wan`） |
| 5 | 订单 | `/order/list` | ✅ 已打通 | 业务管理 / 订单管理 | `f1-dev-order-list` |
| 6 | 运单 | `/waybill/waybill-list` | ✅ 已打通 | 业务管理 / 运单管理 | `f1-dev-waybill-list` |
| 7 | 油卡 | `/pay/oil-card-recharge-list` | ⏳ 未落地 | — | 待定 |
| 8 | 审批 | `/business/oa/flow` | ⏳ 未落地 | — | 待定 |

> 入口配置收敛到 `src/config/business.ts` 的 `BUSINESS_ENTRIES`，`ready` 标记是否已落地路由；
> 未落地入口点击仍提示「模块正在建设中」，**不会跳 404**。

### 2.2 页面路由（本批已注册）

| 路径 | 别名 | name | meta | 组件 | 说明 |
|---|---|---|---|---|---|
| `/shipper` | — | — | — | — | 重定向到 `/shipper/list` |
| `/shipper/list` | — | `ShipperList` | `label: 货主管理`、`keepAlive` | `views/shipper/Index.vue` | 货主列表（CRUD + 详情 + 审核） |
| `/order` | — | — | — | — | 重定向到 `/order/list` |
| `/order/list` | — | `OrderList` | `label: 订单列表`、`keepAlive` | `views/order/OrderList.vue` | 订单列表（CRUD + 详情 + 状态流转） |
| `/order/add` | `/order/operate` | `OrderCreate` | `label: 新增订单` | `views/order/OrderCreate.vue` | 新增订单整页表单 |
| `/waybill` | — | — | — | — | 重定向到 `/waybill/waybill-list` |
| `/waybill/waybill-list` | `/waybill/list` | `WaybillList` | `label: 运单管理`、`keepAlive` | `views/waybill/Index.vue` | 运单列表（登记/编辑/改铅封/完成/作废/删除 + 详情抽屉） |

路由文件：`src/router/main/{shipper,order,waybill}/index.ts`（`src/router/main/index.ts` 通过 `import.meta.glob('./**/index.ts')` 自动挂载，新增模块无需改入口文件）。

### 2.3 路径命名约定（后续模块照此执行）

| 约定 | 规则 | 示例 |
|---|---|---|
| 模块根 | `/{module}` 一律重定向到列表，避免手输目录地址 404 | `/shipper` → `/shipper/list` |
| 列表 | `/{module}/list`；历史已占用路径保留并加别名 | `/waybill/waybill-list`（别名 `/waybill/list`） |
| 新增 | `/{module}/add`（兼容别名按负责人分支约定加） | `/order/add`（别名 `/order/operate`） |
| 编辑 | `/{module}/edit/:id` 或弹窗；弹窗不占路由 | 本批订单/货主用弹窗编辑 |
| 详情 | `/{module}/detail/:id` 或抽屉；抽屉不占路由 | 本批运单详情用抽屉 |
| name | 大驼峰 `{Module}List` / `{Module}Create` / `{Module}Detail` | `ShipperList`、`OrderCreate` |
| meta.label | 必填，页签标题（`useTabStore.syncFromRoute` 依赖它） | `label: '订单列表'` |
| meta.keepAlive | 列表页开启，返回时命中缓存 | `keepAlive: true` |
| 模块前缀 | 移动端用 `/waybill`、`/order` 等一级前缀，PC 端保持一致，不额外加 `/pc` | — |

> **运单路径定版说明**：`f1-dev-waybill-list` 与 `f1-dev-WayBillDetail` 各自注册了 `/waybill/waybill-list`
> （前者 `views/waybill/Index.vue`、后者 `views/waybill/WaybillList.vue`）。经确认**以 `f1-dev-waybill-list` 为准**，
> 后者合入时需要把路由组件指向 `views/waybill/Index.vue`（或改用自己的子路径 `/waybill/waybill-detail-list`），避免同一路径两个组件。

### 2.4 路径确认单（发给各负责人，逐条打勾）

| 模块 | 路径 | 路由 name | 页面现状 | 负责人分支 | 确认 |
|---|---|---|---|---|---|
| 货主（列表） | `/shipper/list` | `ShipperList` | ✅ 真实页面（搜索/审核页签/增删改查/详情） | `f1-zzz-shipper-list` | ☐ |
| 货主（新建） | `/shipper/add` | 重定向 → `/shipper/list` | ✅ 新增已合并为列表页弹窗 | 同上 | ☐ |
| 订单（列表） | `/order/list` | `OrderList` | ✅ 真实页面（状态页签/编辑/完成/取消/详情） | `f1-dev-order-list` | ☐ |
| 订单（新建） | `/order/add`（别名 `/order/operate`） | `OrderCreate` | ✅ 真实页面（整页表单 + 返回） | 同上 | ☐ |
| 运单（列表） | `/waybill/waybill-list`（别名 `/waybill/list`） | `WaybillList` | ✅ 真实页面（登记/改铅封/完成/作废/详情） | `f1-dev-waybill-list` | ☐ |
| 司机 | `/driver/list` | `Biz_driver_list` | ✅ 通用列表页（`EntityListPage` + `entity-configs`） | 待指派 | ☐ |
| 车辆 | `/vehicle/vehicle-list` | `Biz_vehicle_vehicle_list` | ✅ 通用列表页 | `f1-dev-vehicles` | ☐ |
| 挂车 | `/bracket/list` | `Biz_bracket_list` | ✅ 通用列表页 | `c6-Bracket-wan` | ☐ |
| 其余 91 个菜单 | 见 `src/config/menu.ts` | `Biz_*`（自动生成） | ⏳ 占位页（路由/菜单/页签已通，不 404） | 各模块负责人 | ☐ |

> 约定补充：**列表页统一 `/{module}/list`**（运单历史路径 `/waybill/waybill-list` 保留 + 别名），
> **新增页 `/{module}/add`**（弹窗式新增不占路由时，菜单项重定向到列表）；
> 所有路径必须与后端 `t_menu.path` 完全一致，改路径要同步改三处（菜单配置、路由、后端菜单记录）。

---

## 三、侧栏菜单接入

### 3.1 现状

菜单由后端下发：`GET /login/get-menus` → `useUserStore.loadMenus()` → `AdminLayout` → `SidebarMenu` 渲染。
`t_menu` 里目前只有系统管理类菜单，没有货主/订单/运单。

### 3.2 本批做法（不影响后端）

`src/config/business.ts` 提供 `BUSINESS_MENU`（业务管理目录 + 3 个子菜单），`mergeBusinessMenu()` 规则：

1. 后端菜单里**任一**业务路径（`/shipper/list`、`/order/list`、`/waybill/waybill-list`）已存在 → 原样使用后端菜单；
2. 否则在后端菜单末尾追加「业务管理」目录；
3. 菜单接口异常（后端未启动/报错）时不置空，退回本地业务菜单，保证入口可见。

### 3.3 后端菜单数据（请后端按此结构落库）

前端期望的接口响应结构（`Menu`）：

```json
[
  {
    "id": "biz-manage",
    "text": "业务管理",
    "icon": "IconFiles",
    "children": [
      { "id": "biz-shipper", "pid": "biz-manage", "text": "货主管理", "icon": "IconGoods",   "href": "/shipper/list" },
      { "id": "biz-order",   "pid": "biz-manage", "text": "订单管理", "icon": "IconTickets", "href": "/order/list" },
      { "id": "biz-waybill", "pid": "biz-manage", "text": "运单管理", "icon": "IconDocument","href": "/waybill/waybill-list" }
    ]
  }
]
```

对应的 `t_menu` 建议（字段顺序按 `zo_tms_init_rbac.sql` 中 `t_menu` 现有 INSERT 结构，具体列名以库为准）：

| id | name | type | parent_id | sort | path | icon |
|---|---|---|---|---|---|---|
| 业务管理 | 业务管理 | 1（目录） | 0 | 100 | — | IconFiles |
| 货主管理 | 货主管理 | 2（菜单） | 业务管理 | 1 | `/shipper/list` | IconGoods |
| 订单管理 | 订单管理 | 2（菜单） | 业务管理 | 2 | `/order/list` | IconTickets |
| 运单管理 | 运单管理 | 2（菜单） | 业务管理 | 3 | `/waybill/waybill-list` | IconDocument |

> 菜单补齐后前端无需改代码：`mergeBusinessMenu` 检测到业务路径已存在即不再追加本地菜单。
> 本地兜底菜单届时可保留（不影响渲染）或按团队约定删除。

---

## 四、页面与数据层现状

| 模块 | 页面 | 数据层 | 后端接口（待接） |
|---|---|---|---|
| 货主 | `views/shipper/Index.vue`（列表 + 新增/编辑弹窗 + 详情抽屉 + 审核） | `views/shipper/shipper-data.ts`（localStorage，DEV 示例数据） | `GET /shipper/query-all`、`POST /shipper/add`、`PUT /shipper/modify`、`PUT /shipper/audit`、`DELETE /shipper/{id}` |
| 订单 | `views/order/OrderList.vue`（列表 + 编辑弹窗 + 详情抽屉 + 完成/取消/删除）、`views/order/OrderCreate.vue`（新增整页表单） | `views/order/order-data.ts` | `GET /order/query-all`、`POST /order`、`PUT /order`、`DELETE /order/{id}` |
| 运单 | `views/waybill/Index.vue`（列表 + 登记/编辑弹窗 + 改铅封 + 完成/作废/删除）、`views/waybill/WaybillDetailDrawer.vue` | `views/waybill/waybill-data.ts` | `GET /waybill/query-all`、`GET /waybill/query-one`、`PUT /waybill/modify-lead-seal`、`PUT /waybill/finish`、`PUT /waybill/void`、`DELETE /waybill/{id}` |

> 数据层统一走 `src/utils/local-store.ts`（localStorage + 分页切片 + 单号生成），
> **仅开发环境写入示例数据**；后端接口就绪后，把 `*-data.ts` 内部实现换成 `src/apis/{module}` 的 HTTP 调用即可，页面不动。

---

## 四之二、与 j1 后端契约（登录 / 菜单）的对齐

依据：`j1.openapi.json`（登录-管理端、登录-图形验证码、系统设置-菜单管理、个人中心；50 个 operation）。
本批前端已按该契约改造，代码位置与差异如下。

### 4.2.1 登录链路（已对接）

| 步骤 | 接口 | 前端实现 | 说明 |
|---|---|---|---|
| 1 | `GET /login/enterprise` | `apis/login/index.ts#getEnterprise()` | 返回**单个** `LoginEnterpriseVO`，取 `enterpriseId` 供登录使用；登录页显示「当前企业」 |
| 2 | `GET /login/captcha` | `#getCaptcha()` | 返回 `{uuid, imageBase64, expireSeconds}`，登录页展示图片、点击可刷新 |
| 3 | `POST /login/auth-login` | `login()` | **JSON 提交**（原先误用表单），字段 `enterpriseId / username / password / captchaUuid / captchaCode` |
| 4 | `GET /login/current-user` | `stores/user.ts#loadUser()` | 按 `LoginVO` 取 `id/username/actualName/userType/enterpriseName/roles/perms`；顶栏与工作台优先显示 `actualName` |
| 5 | `POST /login/logout` | `stores/user.ts#logout()` | 点退出时先通知后端失效令牌，再清理本地登录态 |

> 说明：原登录页用的是第三方 `TianaiCaptcha`（`/captcha/gen|check`），与 j1 的图形验证码不是一套，
> 已改为 j1 的 `GET /login/captcha` + 登录请求内回传 `captchaUuid/captchaCode`。
> `TianaiCaptcha.vue` 组件保留未删，如后端后续切回 tianai 可直接复用。

### 4.2.2 菜单链路（已对接）

`GET /login/get-menus` 返回 `MenuTreeVO[]`：`id / text / icon / href / component / menuType / pid / perms / platformFlag / sort / visibleFlag / children`。

前端处理：

1. `src/config/business.ts#normalizeMenus()`：只保留 `menuType` 为 **1 目录 / 2 菜单** 的节点，剔除 **3 功能点**；`visibleFlag = 0` 的隐藏菜单一并剔除；递归处理 `children`。
2. `mergeBusinessMenu()`：若后端菜单已包含任一业务路径（`/shipper/list`、`/order/list`、`/waybill/waybill-list`）则直接使用后端菜单，否则追加本地「业务管理」目录 —— 所以**后端菜单还没落库时侧栏也能点**。
3. `stores/user.ts#loadMenus()`：接口异常时不置空菜单，退回本地业务菜单，避免侧栏空白。

### 4.2.3 需要后端录入的业务菜单（`MenuAddDTO` 口径）

现成的录入数据见同目录 **`业务菜单_后端录入数据.json`**，共 4 条（1 目录 + 3 菜单）：

| menuName | menuType | parentId | path | component | icon | cacheFlag |
|---|---|---|---|---|---|---|
| 业务管理 | 1 目录 | 0 | — | — | IconFiles | 0 |
| 货主管理 | 2 菜单 | 业务管理 id | `/shipper/list` | `shipper/Index` | IconGoods | 1 |
| 订单管理 | 2 菜单 | 业务管理 id | `/order/list` | `order/OrderList` | IconTickets | 1 |
| 运单管理 | 2 菜单 | 业务管理 id | `/waybill/waybill-list` | `waybill/Index` | IconDocument | 1 |

> `platformFlag` 建议 1（平台端菜单）；`visibleFlag` 填 1；`component` 仅作记录，PC 端路由是静态注册的，不依赖该字段。
> 录入方式二选一：① 走 `POST /system-settings/menus`（菜单管理页/接口）；② 直接写 `t_menu`。
> 落库后前端无需改代码，本地兜底菜单会自动让位。

### 4.2.4 联调前置（需要改一处配置）

`tms-frontend/vite.config.ts` 的 `/api` 代理当前指向 Apifox Mock：

```ts
'/api': { target: 'https://apifoxmock.com/m1/5579661-5257590-default', rewrite: p => p.replace(/^\/api/, '') }
```

本地联调请把 `target` 改成后端网关地址（例如 `http://localhost:10010`），否则登录/菜单请求仍打到 mock。
`.env.development` 的 `VITE_API_URL=/api` 保持不变。

### 4.2.5 前端 Mock 模式（后端未联调时先看效果）

后端网关还没起时，前端提供一套**本地 Mock 登录链路**，不依赖任何服务即可走通「登录 → 工作台 → 侧栏菜单 → 三个列表页」。

| 项 | 说明 |
|---|---|
| 开关 | 开发环境（`pnpm dev`）**默认关闭，走真实后端**；只有显式写 `VITE_USE_MOCK=true` 才启用；生产构建与单元测试永不启用 |
| 开启方式 | 新建 `tms-frontend/.env.development.local`（已被 `*.local` 忽略）写入 `VITE_USE_MOCK=true`，**重启 dev server** |
| 代码位置 | `src/mocks/index.ts`（开关）、`src/mocks/login.ts`（企业/验证码/用户/菜单假数据） |
| 影响范围 | 仅 `GET /login/enterprise`、`GET /login/captcha`、`POST /login/auth-login`、`GET /login/current-user`、`GET /login/get-menus`；货主/订单/运单列表 data 层本来就是本地演示数据 |
| 演示账号 | `admin` / `123456`（登录页在 Mock 模式下自动预填） |
| 验证码 | 登录页显示 SVG 图形验证码，控制台同时打印 `[mock] 验证码：xxxx`；一次性使用，失败后自动刷新 |
| 显式提示 | 登录页顶部黄色提示条「Mock 模式 · 账号密码已预填…」+ 控制台 `[mock]` 警告，避免误以为接口已通 |

> 默认（不配 `VITE_USE_MOCK`）登录页走真实服务：`GET /api/login/enterprise` → `POST /api/login/auth-login`，vite 代理到 `124.70.99.123:10201`；企业名称由 `VITE_ENTERPRISE_NAME` 配置（默认「零壹物流」）。
>
> 生产环境默认进入「授权登录」；如需开放「账号登录」页签，在 `.env.production` 设置 `VITE_ENABLE_ACCOUNT_LOGIN=true`，切到账号页签时会自动加载企业信息与图形验证码。

### 4.2.6 对齐参考项目 SmartTMS（菜单 / 快捷入口 / 路由全量补齐）

参考工程：`D:\daxiangmu\reference-project`（package 为 nginx 部署包，source-code 为 SmartTMS 源码，
数据库脚本 `package/tms-backend/database/1024_tms_init.sql` 含 `t_menu` 668 行）。

**结论：参考项目的路径与我们此前约定完全一致**（`/shipper/list`、`/order/list`、`/waybill/waybill-list`、
`/driver/list`、`/vehicle/vehicle-list`、`/bracket/list`），因此直接沿用，无需改已有地址。

本批按参考项目补齐了三件事：

1. **侧栏菜单全量对齐**：新增 `src/config/menu.ts`，按参考 `t_menu` 重建 **15 个一级目录 / 98 个二级菜单**
   （消息通知、货主管理、车务管理、维保管理、业务资料、油卡管理、运输业务、在途费用、财务应付、财务应收、
   企业办公、统计报表、固定资产（含二级目录）、系统设置、系统日志）。
2. **路由全量注册**：新增 `src/router/main/business/index.ts`，由菜单配置**自动生成路由**：
   - 已实现模块 → 真实页面（货主 / 订单 + 新建 / 运单）；
   - 司机 / 车辆 / 挂车 → 通用列表页 `views/business/EntityListPage.vue`（配置在 `entity-configs.ts`，含增删改查）；
   - 其余菜单 → `views/business/ScaffoldPage.vue` 占位页（显示模块名/路径/说明 + 已实现模块跳转 + 返回/回工作台）**不会 404**；
   - 「新建货主」重定向到 `/shipper/list`（新增已合并为列表页弹窗）。
3. **工作台 8 个快捷入口全部打通**：货主 / 司机 / 车辆 / 挂车 / 订单 / 运单 / 油卡 / 审批 —— 全部 `ready`，点击不再提示「建设中」。

页面状态一览（`SIDEBAR_MENU_TREE` 里 `status` 字段）：

| 状态 | 数量 | 说明 |
|---|---|---|
| `ready`（真实页面） | 7 条菜单 | 货主（新建/列表）、订单（新建/列表）、运单、司机、车辆、挂车 |
| `scaffold`（占位页） | 91 条菜单 | 路由/菜单/页签/面包屑已通，页面待对应负责人补 |

> 后续补页面时只需：① 在 `views/business/` 或独立模块下实现页面；② 在 `router/main/business/index.ts` 的
> `ENTITY_ROUTES` / 单独路由里指向真实组件；③ 菜单配置不用动。菜单树与后端 `t_menu` 的对应关系（名称、路径）已一一对齐。

---

## 五、验证清单（本批已执行）

自动化用例：
- `tests/acceptance/batch-entry.acceptance.test.ts` —— **本批验收用例**（严格对应下面四条验收标准）
- `tests/router/business-entry.test.ts` —— 菜单/入口/路由/页签一致性
- `tests/login/mock-login.test.ts`、`tests/login/login.test.ts` —— 登录链路（Mock / 真实接口）

### 5.0 验收对照（四条标准 → 用例 → 结果）

| 验收标准 | 对应用例 | 结果 |
|---|---|---|
| ① 对照参考首页梳理工作台入口 / 侧栏菜单 / 页面路由 | `① 入口/菜单/路由梳理结果一致`：8 个入口都在菜单里且都有路由；三个列表路由名符合约定 | ✅ 2/2 |
| ② 从工作台和侧栏都能进入货主 / 订单 / 运单列表 | `② 从工作台和侧栏都能进入三个列表`：挂载 `FeatureGrid`、`SidebarMenu` 点击 → 校验抛出地址 → 用与页面同一个跳转函数 `goBusinessTarget` 跳转 → 校验落地路径 | ✅ 2/2 |
| ③ 验证菜单选中、返回和直接访问路由 | `③ 菜单选中/返回/直接访问`：直接 `push` 三个地址不落到 404；进入订单列表后 `.el-menu-item.is-active` 为「订单管理」；新增页 `router.back()` 回到列表；页签返回后重新激活 | ✅ 4/4 |
| ④ 本批入口点击无 404 | `④ 本批入口点击无 404`：3 个列表 + 8 个快捷入口 + 98 个侧栏菜单地址（去重后 98 个）逐个 `router.resolve`，断言不是 `NotFound` | ✅ 1/1 |

### 5.1 实际执行结果（2026-12-01 更新）

| 项 | 结果 |
|---|---|
| 本批验收用例 `tests/acceptance/batch-entry.acceptance.test.ts` | **9 / 9 通过** |
| 菜单/路由用例 `tests/router/business-entry.test.ts` | **20 / 20 通过**（98 个菜单地址全部可解析、0 重复、8 个入口全部命中、重定向/别名/实体页/占位页/页签返回） |
| Mock 用例 `tests/login/mock-login.test.ts` | **8 / 8 通过** |
| 登录用例 `tests/login/login.test.ts` | **1 / 1 通过** |
| 编译 | `vite build` **成功** |
| 类型检查（`tsc --noEmit`：`src/mocks/*`、`src/config/*`、`src/views/business/*`、`src/router/main/*`、`src/apis/login/*`、`src/stores/*`、`src/utils/*`） | **0 error** |
| 全量用例 `pnpm test:unit` | 仅 `tests/http/http.test.ts` 的 3 条网络用例失败（走 Apifox Mock，与本次改动无关） |
| `package.json` / `pnpm-workspace.yaml` | 已还原，`git status` 无改动 |




> 环境说明：本机 `registry.npmjs.org` 单请求约 18 秒（npm registry 超时导致 `pnpm install` 卡死），
> 验证时改用镜像源 `https://registry.npmmirror.com` 安装最小依赖集后执行用例；
> 正式开发前请执行 `pnpm install --registry https://registry.npmmirror.com` 装全量依赖
> （当前 `node_modules` 只是跑用例用的最小依赖树，不含 tiptap / bpmn / wangeditor 等示例页依赖）。

### 5.2 验收点对照

| 验收点 | 用例 | 预期 |
|---|---|---|
| 三个列表可直接访问 | `三个列表页可直接访问且不落到 404` | 解析到 `ShipperList`/`OrderList`/`WaybillList`，非 `NotFound` |
| 目录地址不 404 | `目录地址重定向到列表地址` | `/shipper`→`/shipper/list` 等 |
| 别名可用 | `别名 /waybill/list 与 /order/operate 指到同一路由` | 命中同一 name |
| 页签标题 | `三个列表路由都声明了页签标题` | `meta.label` 存在 |
| 菜单有业务项 | `后端未下发业务菜单时追加本地业务目录` | 合并出「业务管理」+ 3 个子项 |
| 菜单不重复 | `后端已下发业务菜单时不重复追加` | 只用后端菜单 |
| 菜单不 404 | `菜单上的每个地址都能解析到真实路由` | 全部命中 |
| 菜单选中 | `当前路由对应的菜单项高亮` | `.el-menu-item.is-active` 为「订单管理」 |
| 菜单点击 | `点击菜单项抛出对应的路由地址` | emit `select` = 路径 |
| 工作台入口 | `本批三个入口已就绪且可解析到路由` | 货主/订单/运单 ready |
| 未落地入口 | `未落地入口保持未路由状态` | 走「建设中」提示，不 404 |
| 入口=菜单=路由 | `入口路径与菜单路径一致` | 同一套常量 |
| 返回 | `列表与新增页共用页签，返回后重新激活列表页签` | 页签 2 个，activeIndex 回到列表 |
| 缓存 | `列表路由登记 keepAlive 缓存` | `keepAliveNames` 含 `WaybillList` |

手工验证（`pnpm dev` 后）：

1. 登录 → 工作台「我的应用」点货主/订单/运单 → 进入对应列表；
2. 侧栏「业务管理」→ 三个子菜单分别进入列表，菜单高亮随路由变化；
3. 订单列表「新增订单」→ `/order/add` → 点「返回」回到列表，页签仍为两个；
4. 浏览器地址栏直接打开 `/shipper/list`、`/order/list`、`/waybill/waybill-list`（含别名 `/waybill/list`）→ 正常渲染，不出现 404 页面。

---

## 六、待确认 / 下一步

1. **后端接口契约**：需货主/订单/运单三个模块的 PC 端接口（路径、入参、响应字段），到位后替换 `*-data.ts`；
2. **后端菜单数据**：按 3.3 的 JSON / `t_menu` 记录落库，落库后本批兜底菜单自动让位；
3. **运单分支取舍**：`f1-dev-WayBillDetail` 需按 2.3 的说明调整路径或组件，避免与 `f1-dev-waybill-list` 冲突；
4. **参考首页**：如后续提供首页/工作台设计稿，再对齐「我的应用」8 个入口的排序、图标与文案；
5. 本批之外的入口（司机/车辆/挂车/油卡/审批）在各自负责人分支落地后，把 `BUSINESS_ENTRIES.ready` 置为 `true` 并补菜单项即可。
