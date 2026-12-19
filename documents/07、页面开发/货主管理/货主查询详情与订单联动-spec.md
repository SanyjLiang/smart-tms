# 货主查询详情与订单联动 Spec

> 文档状态：开发中
> 版本：v0.1
> 日期：2026-12-05
> 开发分支：`f1-zzz-shipper-detail-order`
> 目标工程：`tms-frontend`（管理端）
> 关联文档：`货主列表-spec.md`（第一天列表/下拉基础能力）

---

## 1. 本期范围

### 1.1 第一天：货主查询与详情

- 货主列表关键字支持 **货主名称 / 货主简称 / 创建人**。
- 表头筛选与分页：货主类型、校验状态、标签、等级、业务关系、业务负责人、客服负责人、审核状态、创建人。
- 表格展示：货主名称、简称、类型、地区、负责人、审核状态、创建人、创建时间。
- 详情抽屉新增三个页签：
  - 基本信息
  - 联系人
  - 可用地址
- 订单表单提供统一的 `ShipperSelect`：远程搜索、选择、清空、按 ID 回显。

### 1.2 第二天：订单联动

- 选择货主后加载当前货主的联系人与可用地址。
- 「客户联系人」改为可搜索、可手工输入的下拉，选项来自货主联系人。
- 「货主地址」下拉选项来自货主可用地址，选择后自动填入装货地址的省市区、详细地址、联系人、电话。
- 切换货主时：
  - 清空客户联系人；
  - 清空由旧货主地址带入的地点行字段；
  - 重新加载新货主的联系人和地址。
- 编辑订单时根据 `shipperId` 恢复货主名称，即使该货主不在下拉前 20 条也能正确显示。
- 无联系人、无地址、货主停用、联系人/地址查询失败均有明确提示。

### 1.3 非目标

- 新建/编辑/删除货主。
- 联系人、地址的新增/编辑/删除。
- 订单完整详情页（本期仅支持整页编辑回显）。

---

## 2. 接口与字段契约

### 2.1 使用到的 J5 接口

| 接口 | 方法 | 用途 | 前端封装 |
| --- | --- | --- | --- |
| `/shipper/queryShipperList` | GET | 货主列表（条件 + 分页） | `listShippers` |
| `/shipper/queryShipperNames` | GET | 货主下拉名称 | `getShipperOptions` |
| `/shipper/detail/{shipperId}` | GET | 货主详情 + 联系人 + 可用地址 | `getShipperDetail` |

> 说明：J5 后端 `tms-j5` 分支中列表接口存在两套路径：
> `/shipper/queryShipperList`（接口定义分支）与 `/shipper/Shipper/Manage/GetShipperList`（实现分支），
> 见第 4 节「J5 缺口」。

### 2.2 字段映射

| 业务字段 | 前端字段 | J5 返回字段 | 来源表 | 说明 |
| --- | --- | --- | --- | --- |
| 货主 ID | `shipperId` | `shipperId` | `t_shipper.shipper_id` | 订单只存该字段 |
| 货主名称 | `shipperName` | `consignor` | `t_shipper.consignor` | API 层统一映射，页面不出现 `consignor` |
| 货主简称 | `shortName` | `shortName` | `t_shipper.short_name` | 下拉优先显示 |
| 货主类型 | `shipperNature` | `shipperNature` | `t_shipper.shipper_nature` | 0 企业 / 1 个人 |
| 所在地区 | `area` | `area` | `t_shipper.area` | 文本 |
| 业务负责人 | `managerId` / `managerName` | 同名字段 | `t_shipper.manager_id` + `t_employee` | 列表展示姓名 |
| 客服负责人 | `customerServiceId` / `customerServiceName` | 同名字段 | `t_shipper.customer_service_id` + `t_employee` | 列表展示姓名 |
| 审核状态 | `auditStatus` | `auditStatus` | `t_shipper.audit_status` | 1 待审核 / 2 通过 / 3 驳回 |
| 联系人姓名 | `contactList[].contactName` | `contactList[].contactName` | `t_shipper_contact.contact_name` | 订单「客户联系人」的值 |
| 联系人电话 | `contactList[].contactPhone` | `contactList[].contactPhone` | `t_shipper_contact.contact_phone` | 下拉选项展示 |
| 联系人岗位 | `contactList[].position` | `contactList[].position` | `t_shipper_contact.position` | 详情展示 |
| 地址 ID | `mailAddressList[].mailAddressId` | `mailAddressList[].mailAddressId` | `t_shipper_mail_address.mail_address_id` | 下拉值 |
| 收件人 | `mailAddressList[].receivePerson` | 同名字段 | `t_shipper_mail_address.receive_person` | 填入装货联系人 |
| 收件人电话 | `mailAddressList[].receivePersonPhone` | 同名字段 | `t_shipper_mail_address.receive_person_phone` | 填入装货联系电话 |
| 地址省市区 | `receiveProvince/City/DistrictCode/Name` | 同名字段 | `t_shipper_mail_address.receive_*` | 填入装货地址 |
| 详细地址 | `receiveAddress` | `receiveAddress` | `t_shipper_mail_address.receive_address` | 填入装货地址 |
| 是否默认地址 | `mailAddressList[].defaultFlag` | `defaultFlag` | `t_shipper_mail_address.default_flag` | 详情与下拉展示 |

### 2.3 订单侧字段

| 表单字段 | 提交字段 | 来源 |
| --- | --- | --- |
| 货主 | `OrderAddDTO.shipperId` | `ShipperSelect` |
| 客户联系人 | `OrderAddDTO.shipperContact` | 联系人姓名（字符串） |
| 装货联系人 | `OrderPathDTO.contactName` | 货主地址收件人 |
| 装货联系电话 | `OrderPathDTO.contactPhone` | 货主地址收件人电话 |
| 装货地址 | `OrderPathDTO.province/city/district/address` | 货主可用地址 |

> `_shipperId`、`_mailAddressId` 仅用于前端切换货主时清理失效地址，`buildPayload` 不会提交。

---

## 3. 交互与状态

### 3.1 详情抽屉

- 打开时请求详情；失败时用列表行兜底并提示。
- 联系人、可用地址为空时分别显示空态。
- `disableFlag = 1` 时显示「该货主已停用」告警。

### 3.2 订单表单

| 场景 | 处理 |
| --- | --- |
| 未选货主 | 联系人/地址下拉提示「请先选择货主」 |
| 加载中 | 下拉 loading，占位「加载中…」 |
| 无联系人 | 占位「该货主暂无联系人，可手动输入」，仍允许手工输入 |
| 无地址 | 地址下拉禁用，提示「该货主暂无可用地址，可手工填写」 |
| 切换货主 | 清空联系人；清空旧货主带入的地址行；重新加载 |
| 货主停用 | 警告提示，但保留名称回显，允许查看/保存已有订单 |
| 查询失败 | 错误提示，联系人和地址置空，允许手工填写 |
| 编辑回显 | 用订单里的货主名称兜底；详情返回后补全简称 |

---

## 4. J5 接口缺口清单

以下为对照 `origin/tms-j5`、`origin/Branch_tms-j5-create-shipper-zzh` 后端代码后确认的问题。

| # | 接口 | 缺失/问题 | 受影响操作 | 建议 |
| --- | --- | --- | --- | --- |
| 1 | 货主列表 | 接口存在两套路径：`/shipper/queryShipperList` 与 `/shipper/Shipper/Manage/GetShipperList`；前者在当前实现分支返回 `null` | 货主列表、分页、筛选 | 后端统一保留一个路径并实现；前端保持 `queryShipperList`，如最终采用另一路径只需改 `apis/shipper/index.ts` |
| 2 | 货主名称下拉 | `Branch_tms-j5-create-shipper-zzh` 中 `queryShipperNames` 返回 `null` | 订单货主下拉无数据 | 实现名称查询并补分页/limit 上限 |
| 3 | 货主名称下拉 | `ShipperNameQuery` 没有 `disableFlag` 条件 | 停用货主可能出现在订单下拉 | 后端默认过滤 `disable_flag = 0` |
| 4 | 货主详情 | 联系人 VO 只有 `contactName/contactPhone/position/remark`，未返回 `contactId` 之外的默认标识、省市区、详细地址 | 无法按联系人联动其地址；详情无法展示联系人地址 | 如产品需要「联系人地址」，在 `ShipperContactVO` 补 `defaultFlag/province/city/district/address` |
| 5 | 货主详情 | `contactList` 未返回 `defaultFlag` | 无法标识默认联系人 | 后端补 `defaultFlag` |
| 6 | 货主详情 | 每次选择货主都要拉取完整详情（含开票、银行等）才能拿到联系人和地址 | 订单表单联动请求偏重 | 建议拆分 `GET /shipper/contact/list`、`GET /shipper/address/list`；或详情接口支持 `fields` 裁剪 |
| 7 | 货主详情 | 未返回 `deletedFlag`，无法判断子表是否已删除 | 详情/订单选项可能展示历史数据 | 后端在查询时过滤 `deleted_flag = 0` |
| 8 | 货主详情 | 货主字段仍为 `consignor`，与 PUB-14 的 `shipperName` 不一致 | 订单/货主模块字段不统一 | 保留 API 层映射，后续后端统一为 `shipperName` 时删除映射 |
| 9 | 订单编辑 | J9 目前只有 `create`，未定义订单详情/更新接口 | 整页编辑回显与保存 | 后端补 `GET /order/detail/{orderId}`、`PUT /order/update/{orderId}` |

---

## 5. 验收场景

1. 货主列表按名称/简称/创建人搜索，分页和表头筛选正常。
2. 点击货主名称/简称打开抽屉，基本信息、联系人、可用地址均正确展示。
3. 订单表单选择货主后：
   - 货主名称正确显示；
   - 客户联系人下拉出现该货主联系人；
   - 货主地址下拉出现该货主地址。
4. 选择货主地址后，装货地址行自动填入省市区、详细地址、联系人、电话。
5. 切换货主后，旧联系人与旧地址被清空，新货主选项重新加载。
6. 编辑订单（`/order/edit/:orderId` 或 `/order/create?orderId=...`）时：
   - 货主名称按 `shipperId` 回显；
   - 联系人与地址选项正确加载。
7. 无联系人/无地址/货主停用/接口失败时均有提示，页面不白屏。

---

## 6. 开发记录

| 项 | 内容 |
| --- | --- |
| 开发分支 | `f1-zzz-shipper-detail-order` |
| 基线分支 | `f1-dev` |
| 开发日期 | 2026-12-05 |
| 已实现 | 详情联系人/地址页签、订单货主选择、联系人下拉、地址回填、切换清理、编辑回显、J5 缺口清单 |
| 校验结果 | `vue-tsc --build --force` 通过、`eslint` 通过 |
| 本地预览 | `http://localhost:3001/shipper/list`、`http://localhost:3001/sample/order-create` |
