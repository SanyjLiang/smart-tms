# 基础资料模块（business）

这一目录承载「字段不同、交互一样」的基础资料页面：车队、费用项目、货物、柜型、保险、油卡……

## 结构

```
views/business/
├── EntityListPage.vue        # 通用列表页：搜索 + 状态页签 + 表格 + 新增/编辑弹窗 + 详情抽屉 + 删除
├── TrackQueryPage.vue        # 轨迹查询（独立页面，演示数据）
├── entity-configs.ts         # ENTITY_CONFIGS 汇总入口；司机/车辆/挂车三个历史的配置也在这里
└── configs/
    ├── shared.ts             # EntityConfig 类型 + defineCrud() 工厂 + 公共枚举/工具
    ├── base-data.ts          # 货物、业务类型、船公司、报关行、柜型、堆场、合同类型、费用项目
    ├── vehicle-ops.ts        # 维修管理、维修地点、保险、审车、保养、油卡、ETC
    ├── consumables.ts        # 耗材清单、入库、领用、盘点
    └── options.ts            # 把基础资料转成表单下拉选项（给调度/费用/订单表单用）
```

页面与实体的对应关系在 `src/router/main/business/index.ts` 的 `ENTITY_ROUTES` 里：
`菜单路径 → 实体 key`，路由生成时自动挂 `EntityListPage.vue`，所以**新增一个模块不用写页面**。

## 新增一个基础资料模块（3 步）

1. 在 `configs/*.ts` 里用 `defineCrud` 声明字段，例如：

```ts
export const myThing: EntityConfig = defineCrud({
  key: 'myThing',
  title: '我的资料',
  storageKey: 'tms:my-thing:v1',
  rowKey: 'thingId',
  keywordPlaceholder: '名称 / 编号',
  keywordKeys: ['name', 'code'],
  statusKey: 'status',                 // 用「启用/停用」就把这三行写上；默认是审核状态
  statusOptions: ENABLE_OPTIONS,
  tabs: ENABLE_TABS,
  columns: [{ prop: 'name', label: '名称', 'min-width': 160 }],
  formItems: [{ type: 'input', prop: 'name', label: '名称', required: true }],
  emptyDraft: () => ({ name: '' }),
  seed: () => [{ thingId: 'T1', name: '示例', status: 1, createTime: '2026-11-01 10:00:00' }]
})
```

2. 加进该文件的 `*_CONFIGS` 导出（`entity-configs.ts` 已经 spread 了三个汇总对象）。
3. 在 `router/main/business/index.ts` 的 `ENTITY_ROUTES` 加 `菜单路径: 'myThing'`，并把 `config/menu.ts` 里该菜单的 `status` 改成 `'ready'`。

## 字段能力说明

- `columns` 直接透传 `mytable` 的列配置（`width` / `min-width` / `fixed` / `filter`）。
- **列头筛选**：给列加 `filter` 即可在表头渲染筛选器，四种形态：

  ```ts
  { prop: 'bracketNo', label: '挂车车牌号', filter: { type: 'text' } }                       // 文本包含，回车生效
  { prop: 'auditStatus', label: '审核状态', filter: { type: 'select', options: AUDIT_OPTIONS } } // 枚举等值
  { prop: 'weight', label: '重量（kg）', filter: { type: 'range' } }                          // 数值区间
  { prop: 'createTime', label: '创建时间', filter: { type: 'daterange' } }                    // 日期区间
  ```

  筛选值随 `ListQuery.headers` 传进 `config.list`，用 `matchHeaders(row, query.headers)` 统一匹配
  （区间看 `{min,max}`、日期看 `[起, 止]`、其余先精确相等再退化为包含）。
- **页签**：`tabs` + `statusKey` 决定「页签选中的值按哪个字段过滤」。
  司机/车辆/挂车按原型用经营方式做页签（`statusKey: 'businessMode'` + `BUSINESS_MODE_TABS`），
  审核状态改到列头筛选。
- **工具栏按钮**：`actions` 声明顺序，`EntityListPage` 按声明渲染，不声明就不渲染：

  ```ts
  actions: ['create', 'batchAudit', 'assignManager', 'changeBusinessMode', 'batchEnable', 'batchDisable', 'export']
  ```

  批量审核 / 分配负责人 / 修改经营方式 / 启用禁用都走 `patch(ids, patch)`；
  `defineCrud` 已经内置了本地表版本的 `patch`，手写配置（司机/车辆/挂车）用 `localPatch()`。
- **导出**：`export` 按钮把**当前筛选结果**（不是当前页）导出 CSV，枚举列自动转中文。
- **快速新建**：配 `quickItems` + `quickSave` 就出现按钮，弹窗只露最少字段。
- `formItems` 支持 `input / textarea / number / select / date / switch / radio-group / checkbox-group`；
  `date` 用 `fprops.type = 'date' | 'datetime'` + `valueFormat`。
- 枚举列渲染：`cellOptions: { type: costTypeCell }` 把「值 → 文案+颜色」交给 `StatusTag`；
  状态列（`statusKey`）自动按 `statusOptions` 渲染，不用配 `cellOptions`。
- 校验：`rules` 走 `FormRules`；`emptyDraft()` 里给默认值，避免新增弹窗出现 `undefined`。
- 数据层：`createLocalTable(storageKey, seed)`，**仅 DEV 环境**写入示例数据，接口就绪后把
  `defineCrud` 生成的 `list/save/remove` 换成 `@/apis/xxx` 即可，页面不用动。

## 数据源：本地示例 / 真实接口

`.env.development` 里一个开关控制：

```bash
VITE_USE_MOCK_API=false   # 两个 mock 开关都为 false：调后端；否则本地示例数据（localStorage）
```

| 模块 | 服务 | 联调地址 | 前端前缀 |
| --- | --- | --- | --- |
| 维修 / 维修地点 / 保险 / 审车 / 保养 | J7-MAINTAIN | http://8.153.91.84:10001/maintain/doc.html | `/maintain` |
| 油卡 / ETC | J7-OILCARD | http://114.215.187.14:10003/oilcard/doc.html | `/oilcard` |
| 通知公告 / 站内消息 | J7-NOTIFY | http://114.215.187.14:10002/notify/doc.html | `/notify` |
| 司机 / 车辆 / 车队 / 挂车 | J6-AFFAIRS | http://114.215.193.13:10089/affairs/doc.html | `/affairs` |

前缀在 `vite.config.ts` 里代理到对应服务（路径前缀就是服务的 context-path，不做 rewrite），
API 封装在 `src/apis/{maintain,oilcard,notify,affairs}`。

真实接口模式下，维修/审车/保养/保险的「车辆」下拉来自 J6 车辆接口，
拉不到时表单允许直接手填车辆 ID（后端 DTO 只认 `moduleId` / `vehicleId`）。

## 给业务表单提供选项

`configs/options.ts`：

```ts
import { getCostItemOptions, getFleetOptions } from '@/views/business/configs/options'

{ type: 'select', prop: 'costItemId', label: '费用项目', fprops: { options: getCostItemOptions() } }
{ type: 'select', prop: 'fleetId', label: '车队', fprops: { options: getFleetOptions() } }
```

同步函数，和费用项目页共用同一个 localStorage 键，页面里新增后重新取一次就是最新数据。

## 待办 / 已知限制

- **UI 对齐原型的进度**：列表页通用能力（查询行内联、列头筛选、批量按钮、导出、15 条/页、带边框表格）
  已统一到组件层，司机/车辆/挂车三页的列、页签、按钮已按原型逐条对齐；
  其余基础资料页（维修、保险、油卡、货物……）仍是「关键字 + 审核页签」的旧版列配置，
  需要按原型逐个补 `filter` 和 `actions`，数据层不受影响。
- 批量审核 / 分配负责人 / 修改经营方式目前只改本地表；车务后端还没有批量端点，
  真实模式（两个 mock 开关都为 false）下点这些按钮会提示「接口未提供」，不会假成功。
- `MANAGER_OPTIONS`（负责人下拉）改为进页面时从组织结构服务拉真实员工（`loadManagerOptions()`），
  值是员工雪花 ID 字符串，直接当 `managerId` 传给后端；接口挂了就保持空列表，负责人是选填项，不挡保存。
- 费用项目的 `type`（应收/应付）与 `category`（运输/装卸/仓储/其他）枚举取值是**按经验自定义**的，
  参考工程里未找到 `COST_ITEM_TYPE_ENUM` 定义，接后端前需按接口文档核对（代码里标了 `FIXME`）。
  其余模块的枚举已与后端 VO 对齐（保险类型 1商业险 2交强险 3超赔险 4雇主责任险 5车船税 6驾乘险）。
- 维修内容是明细列表（`contents: [{repairContent, repairAmount}]`），当前表单只支持录一条，
  多明细需扩展成子表编辑。
- 维修/保险的附件字段后端是图片 URL，前端暂未接上传（`MyFormRender` 的 `file` 是占位插槽）。
- 轨迹查询是演示数据，需接 GPS/高德轨迹服务后才能上线。
- 联调环境踩到的问题（已反馈后端）：
  1. `POST /maintain/repair-plant/add` 报 `Field 'repair_plant_id' doesn't have a default value`，新增维修地点写不进去；
  2. `POST /affairs/vehicle/page/query` 传空 `enterpriseIdList` 或空 `vehicleType` 直接 NPE；
     `POST /affairs/driver/page/query` 报「无法获取当前企业信息」，说明业务接口需要带企业上下文的 token。