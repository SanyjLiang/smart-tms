# 费用上报 / 费用申请页面

功能清单与原型（`doc/documents/02、项目需求/业务流程文档/新增修改原型/移动端/pages/driver/report/*.html`）对应关系：

| 功能清单 | 页面 | 路由 name | 原型 | 说明 |
| --- | --- | --- | --- | --- |
| 上报类型选择 | `index.vue` | `expense-hub` | `expense-report.html` | 费用上报 2×2 宫格（现金/加油/ETC/尿素）+ 费用申请 1×2（出车款/油卡充值） |
| 选择运单 | `subPages/waybill/select.vue` | `waybill-select` | `report-select.html` | 运单卡（运单号 + 装/卸）+「费用上报」，底部「暂无运单,直接上报」 |
| 现金费用 | `cash.vue` | `expense-cash` | `transit-cash.html` | 费用项 / 车辆 / 当前余额 / 费用金额 / 凭证必填 / 备注 |
| 加油费用 | `oil.vue` | `expense-oil` | `transit-fuel.html` | 费用项 / 支出油卡 / 油卡余额 / 加油类型 / 金额 / 升数 |
| ETC 费用 | `etc.vue` | `expense-etc` | `transit-etc.html` | 费用项 / 车辆 / 金额 / 凭证，无油卡联动 |
| 尿素费用 | `urea.vue` | `expense-urea` | `transit-urea.html` | 费用项 / 支出油卡 / 金额 / 凭证 |
| 出车款申请 | `advance.vue` | `expense-advance` | `transit-apply.html` | 车辆 / 申请金额 / 凭证选填 / 备注 |
| 油卡充值申请 | `oil-recharge.vue` | `expense-oil-recharge` | `transit-recharge.html` | 车辆 / 充值油卡 / 申请金额 / 凭证选填 |
| 在途费用 | 见 `subPages/waybill/transit.vue` | `waybill-transit` | `waybill-transit.html` | 6 个分区 + 记录卡 + 编辑 |

## 页面结构（与原型一一对应）

```
form-card（白卡 圆角 10）
├── 费用项        *  抽屉选择（费用项主数据，选中即确定 payMode）
├── 车辆          * 运单带出只读；无运单时点行选车（数据选择接口）
├── after-vehicle 插槽：当前余额 / 支出油卡 / 油卡余额 / 加油类型 / 充值油卡
├── 费用金额      *  数字输入（申请页标题为「申请金额」）
├── after-amount  插槽：升数（加油页）
├── 费用时间        时间选择（用户明确要求保留可编辑）
├── 凭证            84×84 单图瓦块（现金/加油/ETC/尿素必填，申请页选填）
└── 备注            74px 文本域 + 0/140 计数
提交按钮：<FormActionBar variant="solid">（整宽 50px，圆角 8，#1e7bff）
提交完成页：上报成功 +（返回费用上报 | 继续上报）
```

## 内部组件（`components/`）

| 组件 | 作用 |
| --- | --- |
| `expense-form-shell.vue` | 表单卡 + 公共字段 + 提交（FormActionBar solid）+ 完成页；差异字段通过 `after-vehicle` / `after-amount` 插槽注入 |
| `form-row.vue` | 原型 `.form-row`：标签 86px、必填星号、56px 行高、值右箭头、值后灰色说明 |
| `option-sheet.vue` | 原型 `css/drawer.css` 底部选项抽屉（标题 52px + 选项 16px + 最高 62vh） |
| `oil-card-row.vue` | 油卡选择行（`GET /oil/query-card-names`，抽屉里带品牌与余额） |
| `types.ts` | 内部类型（`<script setup>` 不允许 export 类型） |

> `components/` 已被 `vite.config.ts` 的 uni-pages `exclude: ['**/components/**/*.*']` 排除，不会注册成页面。

## 接口对接

| 场景 | 后端接口 | 前端行为 |
| --- | --- | --- |
| 费用项 | `GET /cost/query-categories?costType=&payMode=` | ✅ 已接（`fetchCarCostCategories`） |
| 油卡 | `GET /oil/query-card-names?oilCardNo=&driverId=&fuelType=&type=` | ✅ 已接；**没有 vehicleId 条件**，所以按司机/燃料类型筛，不再按车绑卡 |
| 车辆 | `GET /data-selection/vehicle-name-list?keyword=&pageIndex=&pageSize=` | ✅ 已接（只给 id + 名称） |
| 出车款、油卡充值申请 | `POST /driver/expense/advance`、`POST /oil-card-recharge/apply` | 充值申请需要运单、车辆、油卡和凭证 |
| 现金、加油、ETC、尿素上报 | `POST /driver-cost/add-{cash,oil,etc,urea}-pay` | 按 C4 对应 DTO 提交，凭证使用上传返回的 fileKey |
| 我的费用记录 | `GET /driver-cost/page` | 1 待审核、2 已通过、3 已驳回。当前 C4 分支返回示例数据 |
| 附件上传 | `POST /common/file/upload` | multipart，目录为费用凭证 |

现金余额仍待司机余额接口提供。
