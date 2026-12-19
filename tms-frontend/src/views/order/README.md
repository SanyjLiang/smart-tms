# 订单模块（管理端）交接总览

> 分支：`f1-dev`　｜　后端联调：<http://114.215.193.13:10089/affairs/doc.html>
> 本文按**合并后的真实结构**写，接手前先看第 1 节的文件职责，别按旧文档找 `list/Index.vue`。

## 1. 文件在哪、谁负责

```
src/apis/order/
  type.ts            # DTO / VO，字段与《java.md》J9 对齐
  constants.ts       # 运输类型、地点类型、货物单位、货物类型
  index.ts           # 真实请求 + ORDER_API_MOCK 开关（新增/修改/详情/分配/各类下拉）
  mock.ts            # mock 数据：货主、员工、柜型、业务类型、路线、地区、司机、车辆
  order-store.ts     # ★本机订单库：localStorage 按 userId 隔离，列表/详情/编辑/取消/调度都读它
  dispatch.ts        # 调度（司机 + 车辆 + 数量）本机数据
  dispatch-records.ts# 调度记录，详情页「关联运单」用
src/views/order/
  OrderList.vue      # 订单列表（本机数据 + 查询表单 + 状态页签 + 分页）
  OrderFormPage.vue  # ★新增/编辑薄壳：按 orderId 取单，把 initial/editId 传给表单
  OrderDetail.vue    # 订单详情，?assign=1 时自动打开调度弹窗
  OrderActions.vue   # 列表与详情共用：编辑订单 / 分配司机 / 取消订单
  components/DispatchDialog.vue  # 调度弹窗（选司机、车辆、数量）
  create/            # ★新增与编辑共用的表单页（四区块 + 草稿 + 离开保护）
  list-query.ts      # 列表查询条件 ↔ URL query
  order-data.ts      # 列表列定义、状态选项、mock 行数据
  orders.ts          # 列表统计与工具函数
  list/              # ⚠️ 已废弃：路由不再指向这里，等确认后由负责人删除
src/views/sample/order-create/    # DEV 预览页（不需要登录，只接事件不跳转）
```

**分工边界**：表单逻辑全在 `create/`；列表、详情、调度是另一条线，改列表不要动 `create/`，反之亦然。

## 2. 路由一览

| 地址 | name | 组件 | 说明 |
| --- | --- | --- | --- |
| `/order` | — | — | 重定向 `/order/list` |
| `/order/list` | `OrderList` | `OrderList.vue` | 列表 |
| `/order/add`（别名 `/order/create`、`/order/operate`） | `OrderCreate` | `OrderFormPage.vue` | 新增 |
| `/order/edit/:orderId` | `OrderEdit` | `OrderFormPage.vue` | 编辑（仅 `status === 50` 可进） |
| `/order/detail` | `OrderDetail` | `OrderDetail.vue` | 详情，`?orderId=` 传参，`&assign=1` 自动开调度弹窗 |

跳转一律用 `name`，不要硬编码 `/order/create` 这种字面路径（它是别名）。约定细节见 `src/router/main/order/README.md`。

## 3. 数据怎么流

```
新增：OrderList「新增订单」→ OrderCreate → OrderFormPage(无 orderId)
        → Index.vue 填四区块 → 保存 → POST /order/add-order（当前走 order-store）
                                        → 回 /order/list

编辑：OrderList 选中一行 → OrderActions「编辑订单」→ OrderEdit(params.orderId)
        → OrderFormPage 从 order-store 取单 → Index.vue 用 initial 回填
        → 保存 → updateOrder(order-store) → 回 /order/detail?orderId=

分配：列表/详情「分配司机」→ DispatchDialog → dispatch-records
      表单「保存并分配司机」→ 先保存 → 跳 /order/detail?orderId=&assign=1 → 自动开弹窗
```

表单内部仍是一份 `OrderFormModel`，四区块共享，保存时 `buildPayload()` 一处收敛成 `OrderAddDTO`。

## 4. 表单页（`create/`）已实现的能力

| 能力 | 说明 |
| --- | --- |
| 四区块 | 基础信息（MyForm）、路线信息（自定义表）、货物信息、运价信息 |
| 运输类型联动 | 普货隐藏提箱/还箱并**删除**对应行，避免隐藏旧值被提交；切回集装箱自动补行 |
| 编辑回填 | 由 `OrderFormPage` 传 `initial`（payload）+ `editId`，直接铺进表单模型 |
| 三个保存 | 保存 / 保存并继续创建（仅新增）/ 保存并分配司机（先保存再跳详情开弹窗） |
| 草稿 | 改动后防抖 800ms 写 localStorage，进入时询问恢复；保存/取消/清空时清除 |
| 离开保护 | 侧边菜单跳转、浏览器后退弹确认；关闭标签页走 `beforeunload`；保存后主动跳转不弹 |
| 清空 | 仅新增态提供，清表单 + 清草稿 + 清校验 |

草稿 key：新增 `tms:draft:order-create`，编辑 `tms:draft:order-edit-{orderId}`，互不覆盖。

## 5. mock 开关与联调现状

| 开关 | 位置 | 现状 |
| --- | --- | --- |
| `ORDER_API_MOCK` | `src/apis/order/index.ts` | `true`，订单增改查与各类下拉全部走本地 mock |
| `MOCK_BUSINESS_ENABLED` | `src/mocks/index.ts` | 控制调度弹窗走本机数据 |
| `/api` 代理 | `vite.config.ts` | 当前指向 Apifox 云 mock，联调时改成 `http://114.215.193.13:10089/affairs` |

**联调环境实探（2026-12-07）**：该环境目前只发布了 J6（司机 / 车队 / 车辆 / 挂车）共 45 个接口，
**没有任何 `/order/*` 与货主接口**。所以：

- 订单新增/修改/详情/分页仍必须 mock，等后端把 J9 发上去再关开关；
- 司机、车辆下拉可以先接真实接口：`POST /driver/page/query`、`POST /vehicle/page/query`。

## 6. 已知缺口

| 项 | 现状 | 下一步 |
| --- | --- | --- |
| 订单列表查询 | 读 `order-store` 本机数据 | 接 `POST /order/page/query`（`rows` 分页），保留查询条件与状态页签 |
| 货主查询 / 详情 | `queryShippers`、`getShipperDetail` 走 mock | 货主模块接口就绪后替换 |
| 司机 / 车辆 | `queryDrivers`、`queryVehicles` 走 mock | 可先接第 5 节两个真实接口 |
| 订单状态语义 | `order-store` 中 50 标「运输中」，但新单默认 50 且仅 50 可编辑 | 与后端确认状态码，改 `orderStatus` 常量与 `OrderFormPage`/`OrderActions` 的门槛 |
| `views/order/list/` | 旧占位页，已无路由引用 | 确认无人在用后删除（含其 README） |
| `create/components/AssignDriverDialog.vue` | 已被 `DispatchDialog` 取代，无引用 | 同上，确认后删除 |

## 7. 本地怎么跑

```powershell
cd tms-frontend
.\node_modules\.bin\vite.cmd --port 3001 --strictPort
```

- 看表单：`http://localhost:3001/sample/order-create`（不需要登录）
- 走正式流程：登录后进 `/order/list`，点「新增订单」；选中一行点「编辑订单」进 `/order/edit/{id}`
- 提交前自检：

```powershell
.\node_modules\.bin\vue-tsc.cmd --build --force
.\node_modules\.bin\eslint.cmd src\views\order src\apis\order src\router\main\order
```