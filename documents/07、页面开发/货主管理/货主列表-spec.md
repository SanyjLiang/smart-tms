# 货主管理 - 货主列表 Spec

> 文档状态：**待确认**  
> 版本：v0.1  
> 日期：2026-11-28  
> 对应任务：第一天「货主列表」、第二天「货主搜索 / 基本信息 / 订单选货主」  
> 目标工程：`tms-frontend`（管理端）  
> 参考原型：本地 SmartTMS 业务参考项目（`reference-project`）

---

## 0. 请先确认的 5 件事

开发前需要确认以下内容，尤其是第 1 条会直接影响订单模块联调：

- [ ] **字段命名**：前端/接口统一使用 `shipperId`、`shipperName`、`shortName`，后端 `consignor` 在 API 层映射为 `shipperName`。
- [ ] **基本信息展示方式**：本期使用「侧边抽屉」展示，不做独立详情页。
- [ ] **订单表单接入范围**：本期提供共用 `ShipperSelect` 组件和接口，订单表单由 Cat 侧接入；或由本任务一起接入。
- [ ] **本期列表列范围**：只做 P0 列，P1 列（标签、等级、业务关系、税点、最近跟进等）后续补。
- [ ] **后端接口状态**：J5 分支已有接口定义，但当前实现是占位；联调前需确认 `queryShipperList`、`queryShipperNames`、`detail/{shipperId}` 可用。

---

## 1. 背景与目标

### 1.1 背景

参考项目 SmartTMS 的货主管理链路为：

```text
货主列表 → 货主详情/基本信息
订单列表 → 新建订单 → 选择货主 → 保存 → 订单列表显示货主名称
```

本项目需要在 `tms-frontend` 中按项目现有 Vue3 + TypeScript + Element Plus + `MySearch` / `MyTable` / `MyFormDialog` 规范，先完成货主列表及订单选货主的共用能力。

### 1.2 本期目标

1. 搭建货主列表页，支持分页展示货主数据。
2. 支持按货主名称/简称关键字搜索。
3. 列表可查看货主基本信息。
4. 提供订单表单可复用的货主下拉选择组件。
5. 统一货主 ID、名称、简称等字段，保证订单保存后列表能显示正确名称。

### 1.3 非目标（本期不做）

- 新建货主、编辑货主、删除货主。
- 批量审核、分配业务负责人、分配客服负责人、导出。
- 货主详情页的合同、联系人、开票、收付款、邮寄地址、操作记录等 Tab。
- 标签、等级、业务关系、税点、最近跟进记录等 P1 列和筛选。
- 订单表单本身的完整开发（除非确认由本任务接入）。
- 权限点、菜单管理后台配置。

---

## 2. 参考页面定位

本地参考项目已启动：`http://localhost:8080/admin/`  
登录账号：`13700000001 / 789321`

| 参考页面 | 本地菜单 | 参考源码 | 说明 |
| --- | --- | --- | --- |
| 货主列表 | 货主管理 → 货主管理 | `views/business/shipper/shipper-list.vue` | 主参考页 |
| 货主详情/基本信息 | 点击货主名称进入 | `views/business/shipper/shipper-detail.vue`、`shipper-detail/basic-info.vue` | 本期用抽屉承载 |
| 货主新增/编辑 | 货主管理 → 新建货主 | `views/business/shipper/shipper-add.vue` | 本期不做 |
| 新建订单 | 运输业务 → 新建订单 | `views/business/order/order-add.vue` | 参考货主下拉位置 |
| 订单列表 | 运输业务 → 订单管理 | `views/business/order/order-list.vue`、`order-columns.js` | 参考货主名称列 |
| 货主下拉组件 | 订单表单/订单查询共用 | `components/shipper-select/index.vue` | 本期抽成共用组件 |

---

## 3. 页面与路由

### 3.1 路由

| 项 | 内容 |
| --- | --- |
| 路由路径 | `/shipper/list` |
| 路由名称 | `ShipperList` |
| 页面标题 | 货主管理 |
| 路由文件 | `src/router/main/shipper/index.ts` |
| 页面文件 | `src/views/shipper/Index.vue` |
| 菜单来源 | 后端菜单表；菜单 href 应为 `/shipper/list` |

> 当前 `doc` 分支下 `tms-frontend` 没有 `src`，开发前先从 `origin/f1` 切出功能分支。

### 3.2 页面结构

```text
货主管理
├── 搜索区（MySearch）
│   └── 关键字：货主名称/简称
├── 列表区（MyTable）
│   ├── 顶部：标题、刷新
│   ├── 表格：P0 列 + 操作列
│   └── 底部分页
└── 基本信息抽屉（ShipperDetailDrawer）
```

---

## 4. 交互与展示

### 4.1 搜索区

| 项 | 内容 |
| --- | --- |
| 组件 | `MySearch` |
| 搜索字段 | `keyword` |
| 标签 | 关键字 |
| placeholder | 请输入货主名称/简称 |
| 查询 | 点击「查询」→ 页码回到 1 → 重新请求 |
| 重置 | 清空关键字；再次点击「查询」恢复全量 |
| 防抖 | 本期不做输入即搜，避免频繁请求 |

> P1 可扩展：货主类型、审核状态、所在地区、业务负责人、客服负责人、创建时间。

### 4.2 列表 P0 列

| 列 | 字段 | 说明 |
| --- | --- | --- |
| 货主简称 | `shortName` | 可点击，打开基本信息抽屉；空值显示 `-` |
| 货主名称 | `shipperName` | 企业全称；过长省略并 tooltip |
| 所在地区 | `area` | 字符串直接展示 |
| 货主类型 | `shipperNature` | 0 企业，1 个人 |
| 业务负责人 | `managerName` | 后端联表返回 |
| 客服负责人 | `customerServiceName` | 后端联表返回 |
| 审核状态 | `auditStatus` | 1 待审核，2 审核通过，3 审核驳回 |
| 创建人 | `createUserName` | 直接展示 |
| 创建时间 | `createTime` | `YYYY-MM-DD HH:mm:ss` |
| 操作 | `operate` | 「查看」按钮，打开基本信息抽屉 |

P1 列（后续）：校验状态、标签、等级、业务关系、税点、最近跟进记录、最近跟进时间。

### 4.3 基本信息抽屉

| 项 | 内容 |
| --- | --- |
| 触发 | 点击货主简称/货主名称；或操作列「查看」 |
| 组件 | `src/views/shipper/components/ShipperDetailDrawer.vue` |
| 实现 | `el-drawer` + `el-descriptions`，只读 |
| 数据 | 打开时调用详情接口；失败时用当前行数据兜底并提示 |
| 宽度 | 520px（窄屏可 90%） |

P0 展示字段：

- 货主名称、货主简称
- 所在地区、货主类型
- 业务负责人、客服负责人
- 审核状态、税点、账期
- 创建人、创建时间、备注

P1 展示字段：标签、等级、业务关系、校验状态、营业执照编号、联系人等。

### 4.4 分页

- 使用 `MyTable` 内置分页。
- 默认 `pageSize = 10`，可选 10/20/50。
- 搜索、重置后 `pageIndex` 回到 1。
- 分页变化时按新页码请求。

### 4.5 空态、加载、异常

| 场景 | 处理 |
| --- | --- |
| 加载中 | `MyTable` 区域 loading，避免白屏 |
| 无数据 | 表格空态文案「暂无货主数据」 |
| 搜索无结果 | 空态文案「未找到匹配货主」 |
| 接口失败 | `ElMessage.error` 提示；保留当前页数据，不清空 |
| 详情失败 | 提示错误；抽屉内用列表行数据兜底展示 P0 字段 |

---

## 5. 共用字段契约（与 Cat 对齐）

### 5.1 字段总表

| 字段 | 类型 | 来源 | 说明 |
| --- | --- | --- | --- |
| `shipperId` | `number` | `t_shipper.shipper_id` | 货主主键，订单保存只存这个 |
| `shipperName` | `string` | `t_shipper.consignor` | 货主企业全称；前端统一叫 `shipperName` |
| `shortName` | `string \| null` | `t_shipper.short_name` | 货主简称，列表/单据优先展示 |
| `area` | `string \| null` | `t_shipper.area` | 所在地区 |
| `shipperNature` | `number` | `t_shipper.shipper_nature` | 0 企业，1 个人 |
| `verifyFlag` | `number` | `t_shipper.verify_flag` | 0 待校验，1 已校验 |
| `auditStatus` | `number` | `t_shipper.audit_status` | 1 待审核，2 审核通过，3 审核驳回 |
| `managerId` | `number \| null` | `t_shipper.manager_id` | 业务负责人 ID |
| `managerName` | `string \| null` | 联表 `t_employee` | 业务负责人姓名 |
| `customerServiceId` | `number \| null` | `t_shipper.customer_service_id` | 客服负责人 ID |
| `customerServiceName` | `string \| null` | 联表 `t_employee` | 客服负责人姓名 |
| `taxPoint` | `number` | `t_shipper.tax_point` | 税点 |
| `accountPeriod` | `number` | `t_shipper.account_period` | 账期（天） |
| `createUserName` | `string` | `t_shipper.create_user_name` | 创建人 |
| `createTime` | `string` | `t_shipper.create_time` | 创建时间 |
| `remark` | `string \| null` | `t_shipper.remark` | 备注 |

### 5.2 命名冲突与决策

当前存在三套命名：

| 位置 | 货主全称字段 |
| --- | --- |
| 参考项目前端 | `consignor` |
| 本项目数据库 | `consignor` |
| 本项目 PUB-14 接口标准 | `shipperName` |
| J5 后端当前 VO | `consignor` |

**推荐决策：**

1. 前端页面、组件、订单模块统一使用 `shipperId` + `shipperName` + `shortName`。
2. API 层做一次适配：后端返回 `consignor` 时映射成 `shipperName`；如果后端后续改成 `shipperName`，适配层兼容两者。
3. 页面和组件里不允许直接出现 `consignor`，避免货主模块和订单模块各写一套。
4. 如果 Cat/后端坚持统一用 `consignor`，则反过来：前端类型用 `consignor`，但必须同时修改 PUB-14 和订单模块引用，不能混用。

> 该条确认后再开始写类型和组件。

### 5.3 订单侧契约

| 项 | 约定 |
| --- | --- |
| 订单保存 | 只提交 `shipperId`，不提交名称 |
| 订单详情回显 | 后端返回 `shipperId + shipperName + shortName`；选择器用 `fallbackOption` 兜底显示 |
| 订单列表展示 | 由订单列表接口返回 `shipperName` / `shortName`，前端不用 `shipperId` 再查一次 |
| 数据一致性 | 货主列表、订单选择器使用同一套接口/映射，保证是同一批货主 |
| 停用货主 | 后端过滤 `disable_flag = 0`，选择器不返回 |

---

## 6. 接口契约

> 以下路径按 J5 后端 `context-path: /shipper` 推导；前端 `baseURL` 为 `/api`，开发环境由 Vite 代理到网关。

### 6.1 货主列表

```http
GET /shipper/queryShipperList
```

请求参数：

| 字段 | 类型 | 必填 | 说明 |
| --- | --- | --- | --- |
| `pageIndex` | `number` | 是 | 页码，从 1 开始 |
| `pageSize` | `number` | 是 | 每页条数，默认 10 |
| `keyword` | `string` | 否 | 模糊匹配货主名称/简称 |
| `shortName` | `string` | 否 | 表头筛选，P1 |
| `consignor` | `string` | 否 | 后端原始字段，P1 |
| `area` | `string` | 否 | P1 |
| `shipperNature` | `number` | 否 | P1 |
| `verifyFlag` | `number` | 否 | P1 |
| `tagType` | `number` | 否 | P1 |
| `grade` | `number` | 否 | P1 |
| `shipperType` | `number` | 否 | P1 |
| `taxPoint` | `number` | 否 | P1 |
| `managerId` | `number` | 否 | P1 |
| `customerServiceId` | `number` | 否 | P1 |
| `auditStatus` | `number` | 否 | P1 |
| `createUserName` | `string` | 否 | P1 |
| `onlyNoManager` | `boolean` | 否 | 参考页 Tab，本期不做 |

响应：

```json
{
  "code": 10000,
  "message": "success",
  "data": {
    "pageIndex": 1,
    "pageSize": 10,
    "total": 7,
    "pages": 1,
    "rows": [
      {
        "shipperId": 1001,
        "consignor": "速运科技有限公司",
        "shortName": "速运科技",
        "area": "华东",
        "shipperNature": 0,
        "verifyFlag": 1,
        "auditStatus": 2,
        "managerName": "张波",
        "customerServiceName": "李敏",
        "taxPoint": 9,
        "createUserName": "1024qkj",
        "createTime": "2026-11-21 10:00:00"
      }
    ]
  }
}
```

前端映射后 `rows` 使用 `shipperName`，不直接使用 `consignor`。

### 6.2 货主名称下拉

```http
GET /shipper/queryShipperNames
```

请求参数：

| 字段 | 类型 | 必填 | 说明 |
| --- | --- | --- | --- |
| `keyword` | `string` | 否 | 模糊匹配名称/简称 |
| `limit` | `number` | 否 | 返回条数，默认 20，最大 100 |

响应：

```json
{
  "code": 10000,
  "message": "success",
  "data": [
    { "shipperId": 1001, "consignor": "速运科技有限公司", "shortName": "速运科技" }
  ]
}
```

> 如果后端最终采用 PUB-14 标准 `GET /data-selection/shipper/options/page`，只替换 URL 和分页映射，`ShipperSelect` 组件契约不变。

### 6.3 货主详情

```http
GET /shipper/detail/{shipperId}
```

响应 `data` 为货主详情对象，P0 使用字段：

- `shipperId`
- `consignor`（前端映射为 `shipperName`）
- `shortName`
- `area`
- `shipperNature`
- `managerName`
- `customerServiceName`
- `auditStatus`
- `taxPoint`
- `accountPeriod`
- `createUserName`
- `createTime`
- `remark`

### 6.4 统一响应与分页

- 后端统一返回 `JsonVO<T>`：`{ code, message, data }`。
- 成功码：`10000`。
- 分页结构：`PageDTO<T>`，字段 `pageIndex`、`pageSize`、`total`、`pages`、`rows`。
- `rows` 可能为空或 `undefined`，前端统一兜底为 `[]`。

### 6.5 字段映射

在 `src/apis/shipper/index.ts` 内完成，不扩散到页面：

```ts
type ShipperRaw = {
  shipperId: number
  consignor?: string
  shipperName?: string
  shortName?: string | null
  // ...
}

function toShipperName(row: ShipperRaw): string {
  return row.shipperName ?? row.consignor ?? ''
}

function normalizeShipper<T extends ShipperRaw>(row: T): T & { shipperName: string } {
  return { ...row, shipperName: toShipperName(row) }
}
```

---

## 7. 前端实现方案

### 7.1 文件清单

| 文件 | 作用 |
| --- | --- |
| `src/apis/shipper/type.ts` | 货主类型、查询参数、VO |
| `src/apis/shipper/index.ts` | 列表、名称下拉、详情 API + 字段映射 |
| `src/constants/shipper.ts` | 货主类型、审核状态等枚举/选项 |
| `src/views/shipper/Index.vue` | 货主列表页 |
| `src/views/shipper/components/ShipperDetailDrawer.vue` | 基本信息抽屉 |
| `src/components/shipper-select/ShipperSelect.vue` | 订单共用货主选择器 |
| `src/router/main/shipper/index.ts` | 路由注册 |
| `tests/shipper/mapper.test.ts`（可选） | 字段映射单测 |

### 7.2 API 层

遵循项目现有回调模式：

```ts
import { useHttp, type RequestCallback } from '@/plugins/http'
import type { PageDTO } from '../type'
import type { ShipperListQuery, ShipperListVO } from './type'

const baseUrl = '/shipper'

export const listShippers = async (
  query: ShipperListQuery,
  success: RequestCallback,
  fail: RequestCallback
) => {
  try {
    const http = useHttp()
    const res = await http.get<PageDTO<ShipperListVO>>(baseUrl + '/queryShipperList', query, {
      showLoading: true
    })
    if (res.data) {
      success({
        ...res.data,
        rows: (res.data.rows ?? []).map(normalizeShipper)
      })
      return
    }
    fail(res)
  } catch (err) {
    fail(err)
  }
}
```

> 名称下拉和详情可以用 `async/await` 直接返回 Promise，参考 `src/apis/sample/index.ts` 的 `getAddress`。

### 7.3 页面层

- 使用 `MySearch` + `MyTable` + `MyTableColumn`。
- 页面只处理：查询条件、分页、请求、抽屉开关。
- 表格名称列使用 `customercell` 插槽渲染 `el-link`。
- 操作列使用 `createMyTableOperationsColumn` + `taboperbtns`。
- 不在页面直接使用 Axios，不直接拼后端 URL。

### 7.4 详情抽屉

- 组件接收 `shipperId`、`modelValue`。
- `watch(visible)` 打开时请求详情。
- 使用 `el-descriptions` 只读展示。
- 枚举值用 `constants/shipper.ts` 转文本，未知值显示 `-`。
- 详情接口失败时使用传入的 `row` 兜底。

### 7.5 共用选择器

`ShipperSelect` 组件契约：

```ts
interface ShipperSelectProps {
  modelValue?: number | null
  placeholder?: string
  disabled?: boolean
  clearable?: boolean
  width?: string
  /** 编辑回显：当前值不在下拉前 20 条时用于显示名称 */
  fallbackOption?: ShipperOptionVO | null
}
```

事件：

```ts
'update:modelValue': (value: number | null) => void
'change': (value: number | null, option: ShipperOptionVO | null) => void
```

行为：

- `el-select`：`filterable`、`remote`、`remote-method`、`clearable`。
- 首次加载 `limit = 20` 的货主名称。
- 输入关键字后远程搜索。
- 选项展示：有简称时 `简称（全称）`，否则只显示全称。
- 值为 `shipperId`。
- 暴露 `refresh()`，供订单页新建货主后刷新。
- 编辑回显：父组件传入 `fallbackOption`，组件合并到选项中。

### 7.6 路由

```ts
// src/router/main/shipper/index.ts
export default [
  {
    path: '/shipper/list',
    name: 'ShipperList',
    meta: {
      label: '货主管理'
    },
    component: () => import('@/views/shipper/Index.vue')
  }
]
```

> 菜单 href 需要后端菜单配置为 `/shipper/list`；没有菜单时可直接访问该路由联调。

---

## 8. 状态与异常

| 状态 | 处理 |
| --- | --- |
| 首次进入 | 自动请求第一页 |
| 搜索 | `pageIndex = 1` 后请求 |
| 重置 | 清空条件；再次点击查询恢复全量 |
| 分页 | 更新 `pageIndex/pageSize` 后请求 |
| 请求中 | 表格 loading；按钮禁用防重复点击 |
| 请求失败 | 错误提示；保留旧数据 |
| 详情加载中 | 抽屉内 loading |
| 详情失败 | 提示错误 + 行数据兜底 |
| 字段为空 | 统一显示 `-` |
| 长文本 | `show-overflow-tooltip` |

---

## 9. 验收标准

### 9.1 货主列表

- [ ] 访问 `/shipper/list` 能正常打开页面。
- [ ] 默认加载第一页，表格显示 P0 列。
- [ ] 分页可用，切换页码/每页条数后数据正确刷新。
- [ ] 输入货主名称关键字，点击查询，列表只显示匹配数据。
- [ ] 关键字为空时查询，恢复全量。
- [ ] 清空关键字后再次查询，列表恢复。
- [ ] 点击货主简称/名称/「查看」，抽屉打开并显示基本信息。
- [ ] 抽屉数据与列表行一致；关闭后列表状态不丢失。
- [ ] 无数据、搜索无结果、接口失败都有明确提示。
- [ ] 长名称不撑破表格，显示省略和 tooltip。

### 9.2 订单选货主

- [ ] 订单表单使用 `ShipperSelect`，下拉数据与货主列表一致。
- [ ] 输入关键字能远程搜索到同一批货主。
- [ ] 选中后表单值为 `shipperId`。
- [ ] 保存订单只提交 `shipperId`。
- [ ] 订单保存后刷新列表，货主名称/简称显示正确，不出现空白或 ID。
- [ ] 编辑订单时，即使该货主不在下拉前 20 条，也能正确回显名称。

### 9.3 工程规范

- [ ] 页面/组件中没有直接出现 `consignor`（只在 API 映射层出现）。
- [ ] 类型定义完整，无新增 `any` 滥用。
- [ ] `pnpm lint` 通过。
- [ ] `pnpm build` 通过。
- [ ] 浏览器控制台无报错。

---

## 10. 测试计划

### 10.1 手工测试

1. 空数据：后端返回 `rows: []`，页面显示空态。
2. 单页数据：`total <= pageSize`，分页隐藏或正常显示。
3. 多页数据：至少 25 条，验证翻页、每页条数。
4. 搜索：中文、英文、简称、无结果、空字符串。
5. 名称：超长名称、`shortName` 为 `null`。
6. 详情：正常、接口 500、接口超时。
7. 订单：选择、清空、编辑回显、保存后列表刷新。

### 10.2 Mock 数据要求

至少准备 25 条货主数据，覆盖：

- 有简称 / 无简称
- 企业 / 个人
- 待审核 / 审核通过 / 审核驳回
- 有业务负责人 / 无业务负责人
- 长名称、特殊字符
- 停用货主（验证选择器不返回）

### 10.3 联调检查

- Network 面板确认请求路径、参数名、分页字段。
- 确认列表接口返回 `total/rows`。
- 确认订单列表接口返回 `shipperName/shortName`，而不是只有 `shipperId`。

---

## 11. 开发步骤

1. 从 `origin/f1` 创建功能分支，确认 `tms-frontend/src` 存在。
2. 新增 `types`、`constants`、`apis/shipper`。
3. 完成列表 API + 字段映射。
4. 完成货主列表页（搜索、表格、分页）。
5. 完成基本信息抽屉。
6. 完成 `ShipperSelect` 共用组件。
7. 注册 `/shipper/list` 路由。
8. 用 Mock 数据自测列表、搜索、详情。
9. 与订单表单联调选择、保存、列表显示。
10. 跑 `pnpm lint`、`pnpm build`，提交前自检。

---

## 12. 风险与待确认

| 风险/待确认 | 影响 | 处理 |
| --- | --- | --- |
| `shipperName` vs `consignor` 未定 | 订单和货主模块字段不一致 | 开发前与 Cat/后端确认，按本文推荐方案执行 |
| J5 后端接口当前返回 `null` | 无法联调真实数据 | 先用 Apifox/Mock，接口可用后切换 |
| 菜单未配置 `/shipper/list` | 左侧菜单看不到入口 | 直接访问路由联调；后端补菜单 |
| 订单列表接口不返回名称 | 保存后列表显示空白/ID | 要求订单接口联表返回 `shipperName/shortName` |
| 分页字段命名不一致 | 分页失效 | 确认后端使用 `pageIndex/pageSize` |
| 货主字典未提供 | 标签/等级/业务关系无法转文本 | P1 再做；P0 只做类型/审核状态 |
| 详情接口字段不全 | 抽屉展示缺项 | P0 字段兜底；P1 后续补 |

---

## 13. 变更记录

| 日期 | 版本 | 内容 |
| --- | --- | --- |
| 2026-11-28 | v0.1 | 初稿，待确认 |

---

## 14. 开发记录

| 项 | 内容 |
| --- | --- |
| 开发分支 | `f1-zzz-shipper-list` |
| 基线分支 | `origin/f1` |
| 开发日期 | 2026-11-28 |
| 已实现 | 货主列表、关键字搜索、分页、基本信息抽屉、货主下拉组件、路由 |
| 未实现 | 新建/编辑/删除、批量操作、P1 列与筛选、订单表单完整页面 |
| 校验结果 | `vue-tsc` 通过、`eslint` 通过、`pnpm build` 通过 |
| 本地预览 | `.env.development.local` 启用 `VITE_USE_MOCK_API=true`，提供 mock 登录/菜单/货主数据 |
| 视觉对齐 | 查询条、工具栏、全部/无业务负责人 Tab、表头筛选、表格密度、分页、顶部导航、侧边栏配色按参考页调整 |
| 备注 | 左侧菜单选中项按你的要求保留圆角；订单表单需 Cat 侧接入 `ShipperSelect`；后端接口可用后再做真实联调 |

