# 【平台·费用】前后端交互接口文档

| 项目 | 内容 |
|---|---|
| 模块 | 平台 - 费用（费用列表 / 费用详情 / 审核费用） |
| 服务 | tms-cpp / tms-c3-platform |
| 分组 | cost |
| 本地地址 | http://127.0.0.1:8090 |
| Swagger | http://127.0.0.1:8090/swagger/ui/ |
| 文档版本 | v2.1（2026-11-18，按课程视频规范重写并逐条复核） |
| 编写人 | Andy |

> 本版本按 `arch-cpp-sample` 示例规范实现：
> `API_ACCESS_DECLARE` + `API_DEF_ENDPOINT_INFO_*_AUTH` + `API_HANDLER_ENDPOINT_*_AUTH`，
> 字段说明统一放在 `zh-dict.yaml`，通过 `ZH_WORDS_GETTER` 读取，Swagger 显示中文摘要与鉴权锁。
> 三条接口均需 `Authorization` Bearer Token（JWT，RS256），无 token 返回 401。

---

## 一、业务流程梳理

平台端费用审核的完整链路分三段，对应三个接口：

```
进入费用页
   │
   ├─① 列表（分页 + 条件筛选）
   │     GET /car/cost/tabulation/page
   │     tab 切模块类型(moduleType) + 审核状态(auditStatus) + 关键词(运单号/车牌号)
   │     ↓ 点击某一行
   ├─② 详情
   │     GET /car/cost/tabulation/detail
   │     查询参数带 moduleId + moduleType，
   │     主表 t_car_cost_tabulation 只存 module_type + module_id，
   │     真正的业务明细要按 module_type 路由到 6 张明细表之一
   │     ↓ 点击"审核"
   └─③ 审核
         POST /car/cost/tabulation/audit
         写回 audit_status / audit_remark，并通过后才联动油卡余额、运单金额
```

### 1.1 module_type 与明细表的路由关系

`t_car_cost_tabulation` 不保存费用明细，只保存 `module_type` + `module_id`。`module_id` 是**明细表主键**，`module_type` 决定去哪张表：

| module_type | 含义 | 明细表 | 说明 |
|---|---|---|---|
| 1 | 现金申请 | `t_oa_cost_apply` | OA 费用申请，**待确认**：SQL 注释未写明该映射 |
| 2 | 油卡充值 | `t_car_cost_oil_card_receive` | 油卡收入 |
| 3 | 现金支出 | `t_car_cost_cash_pay` | 现金支出 |
| 4 | 油费支出 | `t_car_cost_oil_pay` | 含 `fuel_type`、`oil_consumption` |
| 5 | ETC 支出 | `t_car_cost_etc_pay` | 含 `etc_id` |
| 6 | 尿素支出 | `t_car_cost_urea_pay` | — |

### 1.2 状态枚举

| 枚举 | 值 | 含义 |
|---|---|---|
| `audit_status` | 1 | 待审核 |
| | 2 | 审核通过 |
| | 3 | 审核驳回 |
| `cost_type`（费用类型） | 10 | 现金 |
| | 20 | 油费 |
| | 30 | ETC |
| | 40 | 尿素 |
| `pay_mode`（支付方式） | 1 | 现金 |
| | 2 | 油卡 |
| | 3 | ETC 卡 |
| `fuel_type`（燃料类型） | 1 | 专卡（柴油） |
| | 2 | 普卡（汽油） |

> 以上枚举取自参考系统的 `AUDIT_STATUS_ENUM`、`CAR_COST_MODULE_TYPE_ENUM`、`CAR_COST_CATEGORY_COST_TYPE_ENUM`、`CAR_COST_CATEGORY_PAY_MODE_ENUM`、`OIL_CARD_FUEL_TYPE_ENUM`。

---

## 二、通用约定

### 2.1 统一响应结构

所有接口都返回同一层信封（`JsonVO` / `NoDataJsonVO`）：

```json
{
  "code": 10000,
  "message": "操作成功",
  "data": {}
}
```

| 字段 | 类型 | 说明 |
|---|---|---|
| code | int32 | 10000 成功，其它见错误码表 |
| message | string | 提示信息 |
| data | object / array | 业务数据，无返回数据的接口不出现该字段 |

### 2.2 鉴权

请求头需要带 `Authorization`，值为 Bearer Token：

```http
Authorization: Bearer <token>
```

三层校验：

1. `SystemInterceptor` 前置拦截，只判空；缺失时返回 HTTP 200 + `{"code":401,"message":"empty token"}`。
2. controller 的 `API_DEF_ENDPOINT_INFO_*_AUTH` 在 Swagger 中声明 `bearer_auth` 锁。
3. `API_HANDLER_ENDPOINT_*_AUTH` 注入 `AUTHORIZATION` 参数，由 `CustomerAuthorizeHandler` 读取 `public.pem` 做 RS256 验签；伪造/过期 token 返回 `{"code":401,"message":"check fail"}`（HTTP 200）。

> 本机自测可临时替换 `public.pem` 自行签发 token；正式联调使用 Java 后端签发的真实 token。替换公钥必须在服务启动前完成，因为控制器构造时读取一次。

### 2.3 错误码

| code | 含义 | 触发场景 |
|---|---|---|
| 10000 | 操作成功 | — |
| 401 | empty token | 请求头缺少 Authorization |
| 9995 | 上传参数异常 | 参数缺失或取值非法（如审核状态传 1） |
| 9999 | 操作失败 | 业务处理失败 |
| 9997 | 接口尚未实现 | 预留 |

> 鉴权失败通过统一信封返回，HTTP 状态码仍为 200，前端按 body 里的 `code` 判断。

### 2.4 字段命名约定

数据库表字段使用 `snake_case`（如 `tabulation_id`），C++ DTO/Query/VO 沿用项目约定的 `camelCase`（如 `tabulationId`），二者**一一对应**；每个响应字段的 DB 来源见 3.3 / 4.3 表格的「来源」列。这样既保持领域模型之间转换无歧义，也不破坏前端 JSON 契约。

---

## 三、接口①：费用列表（条件 + 分页）

### 3.1 基本信息

| 项 | 内容 |
|---|---|
| 方法 | `GET` |
| 路径 | `/car/cost/tabulation/page` |
| 参数位置 | Query（URL 查询串） |
| 响应类型 | `CarCostTabulationPageJsonVO` |

### 3.2 请求参数（Query，URL 查询串）

| 字段 | 类型 | 必填 | 默认值 | 说明 |
|---|---|---|---|---|
| pageIndex | uint64 | 是 | 1 | 当前页码，从 1 开始 |
| pageSize | uint64 | 是 | 10 | 每页条数 |
| moduleType | int32 | 是 | 1 | 模块类型：1 现金申请，2 油卡充值，3 现金支出，4 油费支出，5 ETC 支出，6 尿素支出 |
| auditStatus | int32 | 是 | 1 | 审核状态：1 待审核，2 审核通过，3 审核驳回 |
| keywords | string | 否 | `""`（空串） | 关键字，匹配运单号或车牌号；不传表示不过滤 |
| driverId | int64 | 否 | 0 | 司机 ID；0 表示不按司机过滤，移动端从登录态取 |

> 6 个字段在 `CarCostTabulationQuery` 无参构造里都有默认值（pageIndex=1、pageSize=10、keywords=""、moduleType=1、auditStatus=1、driverId=0），Swagger schema 会显示 `default`。

**请求示例**

```
GET /car/cost/tabulation/page?pageIndex=1&pageSize=10&moduleType=3&auditStatus=1&keywords=YD2026
Authorization: Bearer <token>
```

### 3.3 响应参数（data）

| 字段 | 类型 | 说明 |
|---|---|---|
| pageIndex | int64 | 当前页码 |
| pageSize | int64 | 每页条数 |
| total | int64 | 总记录数 |
| pages | int64 | 总页数 |
| rows | array\<CarCostTabulationDTO\> | 当前页数据 |

**rows 元素字段**

| 字段 | 类型 | 说明 | 来源 |
|---|---|---|---|
| tabulationId | int64 | 费用列表 ID | t_car_cost_tabulation.tabulation_id |
| waybillId | int64 | 运单 ID | t_car_cost_tabulation.waybill_id |
| waybillNumber | string | 运单号 | t_waybill.waybill_number |
| moduleId | int64 | 模块 ID（明细表主键） | t_car_cost_tabulation.module_id |
| moduleType | int32 | 模块类型 1~6 | t_car_cost_tabulation.module_type |
| amount | double | 金额 | t_car_cost_tabulation.amount |
| auditStatus | int32 | 审核状态 1/2/3 | t_car_cost_tabulation.audit_status |
| auditRemark | string | 审核备注 | t_car_cost_tabulation.audit_remark |
| driverId | int64 | 司机 ID | t_car_cost_tabulation.driver_id |
| driverName | string | 司机姓名 | t_driver.driver_name |
| vehicleId | int64 | 车辆 ID | t_car_cost_tabulation.vehicle_id |
| vehicleNumber | string | 车牌号 | t_vehicle.vehicle_number |
| categoryId | int64 | 费用分类 ID | t_car_cost_tabulation.category_id |
| categoryName | string | 分类名称 | t_car_cost_category.category_name |
| costType | int32 | 费用类型 10/20/30/40 | t_car_cost_category.cost_type |
| oilCardId | int64 | 油卡 ID | t_car_cost_tabulation.oil_card_id |
| oilCardNo | string | 油卡号 | t_oil_card.oil_card_no |
| oilConsumption | double | 升数 | 明细表.oil_consumption |
| containerNumber | string | 集装箱号 | t_waybill.container_number |
| remark | string | 备注 | 明细表.remark |
| attachment | string | 附件地址 | 明细表.attachment |
| createTime | string | 创建时间 yyyy-MM-dd HH:mm:ss | t_car_cost_tabulation.create_time |

### 3.4 响应示例

```json
{
  "code": 10000,
  "message": "操作成功",
  "data": {
    "pageIndex": 1,
    "pageSize": 10,
    "total": 1,
    "pages": 1,
    "rows": [
      {
        "tabulationId": 10001,
        "waybillId": 20001,
        "waybillNumber": "YD202611180001",
        "moduleId": 30001,
        "moduleType": 3,
        "amount": 1280.5,
        "auditStatus": 1,
        "auditRemark": "",
        "driverId": 40001,
        "driverName": "Zhang San",
        "vehicleId": 50001,
        "vehicleNumber": "Su A12345",
        "categoryId": 14,
        "categoryName": "Repair fee",
        "costType": 10,
        "oilCardId": 0,
        "oilCardNo": "",
        "oilConsumption": 0,
        "containerNumber": "",
        "remark": "highway toll and parking",
        "attachment": "",
        "createTime": "2026-11-18 10:30:00"
      }
    ]
  }
}
```

---

## 四、接口②：费用详情

### 4.1 基本信息

| 项 | 内容 |
|---|---|
| 方法 | `GET` |
| 路径 | `/car/cost/tabulation/detail` |
| 参数位置 | Query（URL 查询串） |
| 响应类型 | `CarCostTabulationDetailJsonVO` |

### 4.2 请求参数（Query，URL 查询串）

| 字段 | 类型 | 必填 | 默认值 | 说明 |
|---|---|---|---|---|
| moduleId | int64 | 是 | 30001 | 模块 ID，即明细表主键 |
| moduleType | int32 | 是 | 3 | 模块类型 1~6，决定路由到哪张明细表 |

> 两个字段在 `CarCostTabulationDetailQuery` 无参构造里给定默认值，Swagger schema 会显示 `default`；传其它值则按实际值处理。

**请求示例**

```
GET /car/cost/tabulation/detail?moduleId=30001&moduleType=3
Authorization: Bearer <token>
```

### 4.3 响应参数（data）

详情是列表字段的**超集**：列表的全部字段 + 下面 7 个详情页专属字段。

| 字段 | 类型 | 说明 | 来源 |
|---|---|---|---|
| businessDate | string | 业务日期 | 明细表业务时间 |
| orderNo | string | 订单编号 | t_waybill.order_id → 订单表 |
| routeName | string | 线路名称 | t_waybill 线路 |
| loadTime | string | 装/卸货时间 | t_waybill |
| shortName | string | 车辆简称 | t_vehicle.shorthand |
| payMode | int32 | 支付方式 1 现金 2 油卡 3 ETC 卡 | 明细表.pay_mode |
| fuelType | int32 | 燃料类型 1 专卡 2 普卡 0 不适用 | 明细表.fuel_type |

其余字段与 3.3 的 `rows` 元素完全一致。

### 4.4 响应示例

```json
{
  "code": 10000,
  "message": "操作成功",
  "data": {
    "tabulationId": 10001,
    "moduleId": 30001,
    "moduleType": 3,
    "waybillId": 20001,
    "waybillNumber": "YD202611180001",
    "orderNo": "DD202611170001",
    "routeName": "Shanghai - Nanjing",
    "containerNumber": "",
    "loadTime": "2026-11-17 09:15:00",
    "businessDate": "2026-11-17 08:00:00",
    "driverId": 40001,
    "driverName": "Zhang San",
    "vehicleId": 50001,
    "vehicleNumber": "Su A12345",
    "shortName": "Su A12345",
    "categoryId": 14,
    "categoryName": "Repair fee",
    "costType": 10,
    "payMode": 1,
    "oilCardId": 0,
    "oilCardNo": "",
    "oilConsumption": 0,
    "fuelType": 0,
    "amount": 1280.5,
    "auditStatus": 1,
    "auditRemark": "",
    "remark": "highway toll and parking",
    "attachment": "",
    "createTime": "2026-11-18 10:30:00"
  }
}
```

> 说明：`moduleId` / `moduleType` 会把查询参数原样回显，前端可用它校验是否取到了正确的明细。

---

## 五、接口③：费用审核

### 5.1 基本信息

| 项 | 内容 |
|---|---|
| 方法 | `POST` |
| 路径 | `/car/cost/tabulation/audit` |
| Content-Type | `application/json` |
| 响应类型 | `NoDataJsonVO`（无 data 字段） |

### 5.2 请求参数（Body，JSON）

| 字段 | 类型 | 必填 | 默认值 | 说明 |
|---|---|---|---|---|
| tabulationId | int64 | 是 | 10001 | 费用列表 ID |
| auditStatus | int32 | 是 | 2 | 审核结果：2 通过，3 驳回；传 1 或其它值返回 9995 |
| auditRemark | string | 否 | Receipts are complete, approved | 审核备注，最长 200 字符；驳回时建议必填 |

**请求示例**

```json
{
  "tabulationId": 10001,
  "auditStatus": 2,
  "auditRemark": "receipts ok"
}
```

### 5.3 响应示例

```json
{
  "code": 10000,
  "message": "操作成功"
}
```

参数非法时：

```json
{
  "code": 9995,
  "message": "上传参数异常"
}
```

### 5.4 业务规则（后续 service 层实现）

1. **状态机**：只有 `audit_status = 1（待审核）` 的记录可以被审核，已通过/已驳回再次提交返回失败，防止重复审核。
2. **事务**：主表 `t_car_cost_tabulation` 与明细表的状态必须在同一事务内更新，失败回滚。
3. **通过才联动**：审核通过后才写副作用（油卡余额 `t_car_cost_oil_card_receive`、运单金额 `t_waybill.paid_amount` 等），驳回不写。
4. **留痕**：写 `t_data_tracer` 记录操作人、时间、前后状态（参考系统的 admin 端 audit 接口带 `DataTracerRequestForm`）。
5. **驳回备注**：`audit_status = 3` 时 `audit_remark` 不应为空（前端已做校验，后端兜底）。

---

## 六、代码位置

| 分层 | 文件 | 说明 |
|---|---|---|
| dict | `tms-c3-platform/zh-dict.yaml` | `cost.*` 中文摘要与字段说明 |
| query | `tms-c3-platform/domain/query/CarCostTabulationQuery.h` | 列表查询，6 字段（含分页） |
| query | `tms-c3-platform/domain/query/CarCostTabulationDetailQuery.h` | 详情定位，moduleId + moduleType |
| dto | `tms-c3-platform/domain/dto/CarCostTabulationDTO.h` | 列表行，22 字段 |
| dto | `tms-c3-platform/domain/dto/CarCostTabulationDetailDTO.h` | 详情，29 字段 |
| dto | `tms-c3-platform/domain/dto/CarCostTabulationAuditDTO.h` | 审核入参，3 字段 |
| vo | `tms-c3-platform/domain/vo/CarCostTabulationPageJsonVO.h` | `JsonVO<PageDTO<...>>` |
| vo | `tms-c3-platform/domain/vo/CarCostTabulationDetailJsonVO.h` | `JsonVO<Object<...>>` |
| controller | `tms-c3-platform/controller/expense/CarCostTabulationController.h` | 三个 `*_AUTH` 端点 + Swagger 元信息 |
| controller | `tms-c3-platform/controller/expense/CarCostTabulationController.cpp` | 暂无 service，直接返回样例数据 |
| router | `tms-c3-platform/controller/Router.cpp` | `ROUTER_SIMPLE_BIND(CarCostTabulationController)` |

所有 DTO 字段用 `API_DTO_FIELD_DEFAULT` 声明（描述取自 `zh-dict.yaml`），测试值通过无参构造给定；
controller 严格套用 `arch-cpp-sample` 的 AUTH 宏三件套，Swagger 中三条接口均带 `bearer_auth` 锁。

---

## 七、自测记录

环境：Windows 11 + MySQL 127.0.0.1:3306/smart_tms，服务端口 8090。
三条接口均启用 JWT 鉴权，`Authorization` 必须是服务端公钥验得过的 RS256 Token；
无 token → `401 empty token`，伪造 token → `401 check fail`。

```bash
# ① 列表
curl "http://127.0.0.1:8090/car/cost/tabulation/page?pageIndex=2&pageSize=5&keywords=Su&moduleType=3&auditStatus=1&driverId=0" \
  -H "Authorization: Bearer <valid-token>"
# → {"code":10000,...,"data":{"pageIndex":2,"pageSize":5,"total":1,"pages":1,"rows":[...]}}

# ② 详情
curl "http://127.0.0.1:8090/car/cost/tabulation/detail?moduleId=50000&moduleType=6" \
  -H "Authorization: Bearer <valid-token>"
# → {"code":10000,...,"data":{"tabulationId":10001,"moduleId":50000,"moduleType":6,...}}

# ③ 审核（通过）
curl -X POST http://127.0.0.1:8090/car/cost/tabulation/audit \
  -H "Authorization: Bearer <valid-token>" -H "Content-Type: application/json" \
  -d '{"tabulationId":10001,"auditStatus":2,"auditRemark":"receipts ok"}'
# → {"code":10000,"message":"操作成功"}

# ③ 审核（非法状态 1）
curl -X POST http://127.0.0.1:8090/car/cost/tabulation/audit \
  -H "Authorization: Bearer <valid-token>" -H "Content-Type: application/json" \
  -d '{"tabulationId":10001,"auditStatus":1}'
# → {"code":9995,"message":"上传参数异常"}

# 无 token
curl "http://127.0.0.1:8090/car/cost/tabulation/page?pageIndex=1&pageSize=10"
# → {"code":401,"message":"empty token"}
```

自测结果（2026-11-18，合法 token）：列表全字段 `10000`、缺省查询参数走默认值 `10000`、
详情回显 moduleId/moduleType `10000`、审核 2/3 `10000`、审核 1 `9995`、无 token `401`、伪造 token `401`。

Swagger 文档地址：`http://127.0.0.1:8090/swagger/ui/`（OpenAPI JSON：`/api-docs/oas-3.0.0.json`）。
三条接口摘要为中文、均带鉴权锁，字段说明取自 `zh-dict.yaml`。

---
