# 订单新增 / 编辑页（管理端）

> 分支：`f1-dev`　｜　范围：新增与编辑复用同一份表单；列表、详情、调度由 `OrderList.vue` / `OrderDetail.vue` / `DispatchDialog.vue` 承担

## 1. 这个页面做了什么

按原型实现「订单新增/编辑」整页，四块内容 + 底部操作栏：

| 区块 | 实现方式 | 校验方式 |
| --- | --- | --- |
| 基础信息 | `MyForm`（`columns=5`，表格式） | 字段级 `rules`，错误提示显示在单元格内 |
| 路线信息 | 自定义表格（行内 4 个字段 + 操作链接） | 区块自身 `validate()`，跨字段规则；按运输类型显隐提箱/还箱 |
| 货物信息 | `el-table` 行内编辑 + 添加/删除 | 区块自身 `validate()`，行级标红 |
| 运价信息 | `MyForm`（两个金额字段） | 字段级 `rules` |
| 底部操作 | 取消 / 清空（仅新增）/ 保存 / 保存并继续创建（仅新增）/ 保存并分配司机 | 保存前统一 `validateAll()` |

**三种运行方式**：

1. 新增：`/order/add`（别名 `/order/create`，name `OrderCreate`），由 `OrderFormPage.vue` 包一层薄壳；
2. 编辑：`/order/edit/:orderId`（name `OrderEdit`），同一个薄壳按 `orderId` 取单后传 `initial`；
3. DEV 预览：`/sample/order-create`，只派发事件、不跳转、不写草稿。

## 2. 路由与外壳的关系

| 地址 | name | 外层组件 | 说明 |
| --- | --- | --- | --- |
| `/order/add`（别名 `/order/create`、`/order/operate`） | `OrderCreate` | `views/order/OrderFormPage.vue` | 无 `orderId`，新增模式 |
| `/order/edit/:orderId` | `OrderEdit` | `views/order/OrderFormPage.vue` | 取单 → 传 `initial/editId/shipperName` |
| `/order/detail` | `OrderDetail` | `views/order/OrderDetail.vue` | 保存后跳这里，`&assign=1` 自动开调度弹窗 |

`OrderFormPage.vue` 做两件事：

1. 用 `findOrder(userId, orderId)` 从 `order-store` 取单，把 `payload` 作为 `initial` 传给表单；
2. `status !== 50` 时直接渲染「订单不存在或当前状态无法编辑」，避免改到已完成/已取消的单。

> 状态语义待确认：`order-store` 里 50 的标签是「运输中」，但新单默认就是 50，且只有 50 可编辑。后端状态码定了以后要同步改这里和 `OrderActions.vue` 的 `canChange`。

## 3. 目录结构

```
src/views/order/create/
  Index.vue                  # 页面壳：props 回填、校验、草稿、离开保护、保存
  type.ts                    # 表单模型、工厂函数、草稿 key、DTO 转换
  components/
    SectionCard.vue          # 区块卡片（标题 + 蓝条 + 右侧扩展位）
    AreaCascader.vue         # 地区三级懒加载
    BaseInfoSection.vue      # 基础信息（MyForm，货主联动联系人与地址）
    RouteInfoSection.vue     # 路线信息（按运输类型显隐地点）
    CargoSection.vue         # 货物信息（可编辑表格）
    FreightSection.vue       # 运价信息（MyForm）
    AssignDriverDialog.vue   # ⚠️ 旧版分配弹窗，已被 components/DispatchDialog.vue 取代，无引用
```

## 4. 数据流：一份模型，四个区块

```
Index.vue（model: OrderFormModel，单一数据源）
  ├─ BaseInfoSection    props.model，MyForm 直接写入 model
  ├─ RouteInfoSection   props.model，直接写 model.pathList
  ├─ CargoSection       props.model，直接写 model.goodsList
  └─ FreightSection     props.model，MyForm 直接写入 model
```

保存时 `buildPayload()` 一次性收敛成 `OrderAddDTO`：

- 空地点行（省市区、地址、联系人都没填）会被过滤；
- 地点行带回 `orderPathId`、货物行带回 `orderGoodsId`，编辑时后端才知道是「改」而不是「新增」；
- 普货不提交 `containerBusinessTypeId` / `cabinetId`；
- 金额转 `Number`，货物数量保留三位小数。

## 5. 五处联动（都是接口文档逼出来的）

1. **运输类型 → 业务类型 / 柜型**：普货时禁用并清空。
2. **运输类型 → 运输路线**：`GET /route/name/list` 的 `routeType` 必填，类型一变就重查并清空已选路线。
3. **运输类型 → 地点行显隐**：集装箱显示提箱/装货/卸货/还箱；普货只显示装货/卸货，切过去时**物理删除**提箱/还箱行，切回来再补空行；校验只遍历可见类型。
4. **运输路线 → 地点 + 里程**：`GET /route/get/{id}` 返回 `pathList` 与 `mileage`，按可见类型重建行并回填里程（等价于用路线模板覆盖手填地点）。
5. **货主 → 联系人 / 地址**：切换货主时清空旧 `shipperContact`，重新拉 `getShipperDetail` 的联系人与可用地址。

## 6. 必填校验清单

| 字段 | 规则 | 来源 |
| --- | --- | --- |
| 货主 `shipperId` | 必填 | 原型红星 + 接口 `true` |
| 本单调度员 `scheduleId` | 必填 | 原型红星 + 接口 `true` |
| 运输类型 `businessTypeCode` | 必填 | 原型红星 + 接口 `true` |
| 业务类型 / 柜型 | 集装箱时必填 | 接口「集装箱运输时填写」 |
| 装货 / 卸货时间 | 必填 | 原型红星 + 接口 `true` |
| 单趟应收 / 应付 | 必填、非负 | 接口 `true`（原型未标红星，以接口为准） |
| 货物 | 至少一行，类型/名称/单位/数量完整 | 接口 `goodsList` 必选 |
| 路线 | 至少一个装货、一个卸货；填了内容的行必须选省市区 + 填详细地址 | 接口「pathList 应包括装货和卸货地点」 |

校验失败：字段错误由 MyForm 显示在单元格内；路线/货物错误由区块标红并给提示；`Index.vue` 弹第一条错误并滚动到第一个失败区块。

## 7. 保存、草稿与离开保护

### 7.1 三个保存按钮

| 按钮 | 新增态 | 编辑态 |
| --- | --- | --- |
| 保存 | `createOrder`（当前写 `order-store`）→ 回 `/order/list` | `updateOrder` → 回 `/order/detail?orderId=` |
| 保存并继续创建 | 成功后保留货主/调度员/运输类型/业务类型/柜型/区域/税点/客户联系人，其余清空 | 隐藏 |
| 保存并分配司机 | 先保存拿 `orderId`，再跳 `/order/detail?orderId=&assign=1`，详情页自动打开 `DispatchDialog` | 同左 |

提交期间 `saving` 置真、按钮 loading，防重复点击；失败时 `model` 不动，已填内容不丢。

### 7.2 草稿

- 深度监听 `model`，改动后防抖 800ms 写 localStorage；
- key：新增 `tms:draft:order-create`，编辑 `tms:draft:order-edit-{orderId}`（`type.ts` 的 `draftStorageKey`）；
- 进入页面时若有草稿，弹「恢复草稿 / 放弃草稿」；放弃即删除；
- 保存成功、取消、清空都会清除草稿；
- 与初始快照一致时不写盘，避免「保存并继续创建」后残留一份无意义草稿；
- 仅在 `route.name` 为 `OrderCreate` / `OrderEdit` 时启用，预览页与嵌入场景不落盘。

### 7.3 离开保护与清空

- `onBeforeRouteLeave`：与快照比对，有改动先落草稿再弹「确定离开 / 继续编辑」；保存成功后主动跳转因快照已同步，不会弹；
- `beforeunload`：关闭/刷新标签页时先落草稿，再让浏览器弹原生确认；
- 清空：仅新增态，二次确认后重置模型、清空四个区块校验、清草稿、刷新快照。

### 7.4 给列表 / 详情负责人

| 约定 | 值 |
| --- | --- |
| 新增入口 | `router.push({ name: 'OrderCreate' })`，**不要写 `/order/create` 字面路径**（它是别名） |
| 编辑入口 | `router.push({ name: 'OrderEdit', params: { orderId } })`，`OrderActions.vue` 已实现 |
| 保存后落点 | 新增回 `OrderList`；编辑回 `OrderDetail`（`orderId` 放 query） |
| 数据源 | `order-store.ts`（按 `userId` 隔离的 localStorage），列表/详情/表单读写同一份 |
| 调度入口 | 详情 `?assign=1` 会被 `OrderDetail.vue` 消费并调用 `OrderActions.openDispatch()` |

## 8. 尚未接入

| 项 | 现状 | 后续动作 |
| --- | --- | --- |
| 订单增改查 | `ORDER_API_MOCK = true`，走 `order-store` | 后端发布 J9 后改开关，见模块 README 第 5 节 |
| 货主查询 / 详情 | mock | 货主模块接口就绪后替换 `queryShippers`、`getShipperDetail` |
| 司机 / 车辆 | mock | 联调环境已有 `POST /driver/page/query`、`POST /vehicle/page/query`，可先接 |
| 货物类型字典 | 常量 `GOODS_TYPE_ITEMS` | 拿到字典 code 后换 `DictSelect` |
| 地图选点 | 已接入高德选址 | 仅回填当前路线行的经纬度和详细地址，再次打开时定位到已选坐标 |
| 所属区域回显 | 依赖详情返回 `areaPath` 编码路径 | 与后端确认 `OrderDetailVO` 是否给省市区分级编码 |

## 9. 怎么验证

1. 起服务：`.\node_modules\.bin\vite.cmd --port 3001 --strictPort`；
2. 打开 `/sample/order-create` 走基本校验：空表单保存 → 红字 + 滚动定位；普货切换 → 业务类型/柜型清空、路线区只剩装货/卸货；选集装箱路线 → 四行地点 + 里程回填；货物空表保存 → 提示至少一条；
3. 正式路由（需登录）：
   - `/order/list` 点「新增订单」，填有效数据保存 → 回列表并能看到新单；
   - 列表选中一行点「编辑订单」→ 表单完整回填，改备注保存 → 跳详情，数据已更新；
   - 编辑态确认没有「保存并继续创建」和「清空」；
   - 「保存并分配司机」→ 保存成功后跳详情并自动弹出调度弹窗；
   - 新增页填一半刷新 → 进入弹「恢复草稿」，恢复后内容还在；选放弃则表单为空；
   - 改表单后点侧边菜单 → 弹离开确认；保存成功后的跳转不弹；
   - 新增态点「清空」→ 二次确认后表单、校验、草稿全部清空；
4. 类型与规范：

```powershell
.\node_modules\.bin\vue-tsc.cmd --build --force
.\node_modules\.bin\eslint.cmd src\views\order src\apis\order src\router\main\order
```
