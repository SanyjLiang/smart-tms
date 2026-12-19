# 运单业务区块

对应原型 `doc/documents/02、项目需求/业务流程文档/新增修改原型/移动端/pages/driver/waybill/*.html`。

数据来源（逐条对齐后端 `c5.openapi.json`，映射在 `src/api/business/adapters.ts`）：

| 数据 | 后端接口 | 视图模型 |
| --- | --- | --- |
| 运单详情 | `GET /waybill/getDetail/{waybillId}`（WaybillDTO） | `WaybillDetail` |
| 运单列表 | `GET /waybill/query?keyword=&waybillStatus=&expenseStatus=&pageIndex=&pageSize=`（WaybillListDTO） | `Waybill` |
| 装卸货记录（列表） | `GET /waybill/voucher/list?waybillId=&type=`（GoodsHandleRecordDTO） | `WaybillVoucher` |
| 装卸货记录（图片） | `GET /waybill/voucher/detail?waybillVoucherId=`（GoodsHandleRecordDetailDTO） | `WaybillVoucher` |

| 组件 | 文件 | 数据 | 展示内容 |
| --- | --- | --- | --- |
| `<WaybillBaseInfo>` | `waybill/base-info.vue` | `WaybillDetail` | 运单号 + 状态徽章 / 铅封号（运输中可点改）/ 订单号（后端 `order_No`）/ 车队 / 司机 / 车辆 / 应付金额（后端 string）/ 备注 |
| `<WaybillCargoTable>` | `waybill/cargo-table.vue` | `WaybillGoods[]` | 4 列表格：货物类型 / 名称 / 单位 / 货物量（单位取 GoodUnitTypeEnum：车/箱/件/吨） |
| `<WaybillRouteInfo>` | `waybill/route-info.vue` | `OrderPath[]` | 蓝「装」/ 橙「卸」圆标 + 完整地址 + 「联系人：姓名 电话」（可拨号）；后端 `PathInfoDTO` 的 loadAddress / unloadAddress 会拆成两条 |
| `<WaybillLoadRecord>` | `waybill/load-record.vue` | `WaybillVoucher[]` | 装卸货记录：装货/卸货标签 + 时间 + 「磅重 · 凭证 N 张 · 人车合影 N 张 · 磅单 N 张」摘要 + 箭头；点击弹底部只读弹层（三组 64×64 图，**打开时才拉记录详情**）；右上「上传」仅运输中可见 |
| `<WaybillListCard>` | `waybill/list-card.vue` | `Waybill` | 运单列表卡：运单号 + 状态角标 / 车辆 / 司机 / 装·卸路线 / 右对齐操作按钮组 |

## 组合方式（页面里）

```vue
<!-- 运单详情 -->
<waybill-base-info :data="detail" :editable="editable" @edit-seal="openSealSheet" />
<waybill-cargo-table :items="detail.goodsList" />
<waybill-route-info :paths="detail.pathList" />
<waybill-load-record
  :vouchers="detail.voucherVOList"
  :waybill-id="waybillId"
  :editable="editable"
  @upload="goLoadUnload"
  @edit="goVoucher"
/>

<!-- 运单列表 -->
<waybill-list-card
  v-for="row in displayRows"
  :key="row.waybillId"
  :waybill="row"
  :driver-text="driverText(row)"
  :actions="buildActions(row)"
  @click="openDetail(row)"
  @action="handleAction(row, $event)"
/>
```

## Props / Events

### WaybillBaseInfo
| 参数 | 类型 | 默认值 | 说明 |
| --- | --- | --- | --- |
| data | WaybillDetail | - | 运单详情（视图模型） |
| editable | boolean | false | 仅「运输中」可点铅封号修改 |
| title | string | '基本信息' | 区块标题 |

事件：`edit-seal()` —— 点击铅封号，页面弹修改层（`PUT /waybill/modify-lead-seal`）。

### WaybillCargoTable
| 参数 | 类型 | 说明 |
| --- | --- | --- |
| items | WaybillGoods[] | 货物明细 |
| title | string | 默认「货物信息」 |

### WaybillRouteInfo
| 参数 | 类型 | 说明 |
| --- | --- | --- |
| paths | OrderPath[] | 路线（按后端 type 决定标记色与文字） |
| title | string | 默认「线路信息」 |

事件：`call(phone)` —— 点击电话图标拨号后触发。

### WaybillLoadRecord
| 参数 | 类型 | 默认值 | 说明 |
| --- | --- | --- | --- |
| vouchers | WaybillVoucher[] | [] | 记录数组，按 装货/卸货/装箱/卸箱 排序 |
| waybillId | string | '' | 打开弹层时按 `waybillVoucherId` 拉 `voucher/detail` 用 |
| editable | boolean | false | 是否展示右上「上传」、弹层内「编辑」是否可用 |
| title | string | '装卸货记录' | 区块标题 |

事件：`upload()` 点击右上「上传」（透传插槽未使用时的默认入口）；`edit(voucher)` 只读弹层内点「编辑xx凭证」，
把整条记录抛给页面（页面据 `waybillVoucherId / waybillPathId` 定位）。

插槽：`actions` —— 替换右上角入口。运单详情页用它渲染「装货 / 卸货」两个按钮：
点哪个带哪个类型进凭证页，凭证页再按「运单 + 类型」加载已有记录（有则编辑、无则新增）。

## 说明

- 区块只做展示，不发请求；页面用 `useWaybillDetail()` 取一次数。
- **同一运单同一类型只有一条装卸货记录**（业务确认）：详情页「装货 / 卸货」入口进入凭证页后，
  按类型加载已有记录回填编辑，再次提交即覆盖该类型记录。
- **列表接口只给数量、不给图片**（评审 P0-4）：摘要用 `voucherNumber / sceneNumber / poundListNumber`，
  图片按条懒加载；记录缺少 `waybillVoucherId` 时（评审 P0-3）弹层内「编辑」仍可进页面，
  由凭证页提示「图片无法回显、保存将覆盖」，不再拦死。
- 附件三组分开维护：`attachment`（凭证）/ `sceneAttachment`（人车合影）/ `poundListAttachment`（磅单）；
  c5 提交要「英文逗号分隔的 fileKey 字符串」、下发也是字符串，转换都在 `adapters.joinFileKeys / toFileList`。
- 凭证页只展示「凭证 + 人车合影」两组（凭证必填），磅单组默认隐藏；编辑旧记录时磅单字段只读回传，避免整条覆盖清空。
- 列表卡的角标只表达运输状态（待接单 / 运输中 / 运输完成 / 作废）；
  「未申请 / 已支付」是运输完成的应付结算子状态，只用于页签筛选，不单独上角标。
  注意后端列表 DTO 目前没有 `payStatus` 与装卸地点（评审 P2），页签与卡片会在字段补齐后才完整。
