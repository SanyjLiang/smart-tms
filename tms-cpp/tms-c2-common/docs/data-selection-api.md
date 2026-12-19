# C2 车务数据选择接口文档

## 当前接口（C8）

三个接口均使用 `GET`，请求头携带 `Authorization: Bearer <token>`。服务从登录信息读取企业 ID，缺少 token 时返回 HTTP 200、业务码 401。分页参数为 `pageIndex` 和 `pageSize`。

| 选择对象 | 请求路径 | 筛选参数 | 列表项字段 |
| --- | --- | --- | --- |
| 车辆 | `/app/common/data-selection/query-vehicle` | `vehicleNumber` | `vehicleId`、`vehicleNumber` |
| 挂车 | `/app/common/data-selection/query-trailer` | `bracketNo`、`vehicleId` | `bracketId`、`bracketNo`、`bracketType` |
| 车队 | `/app/common/data-selection/query-fleet` | `fleetName` | `fleetId`、`fleetName`、`captainName` |

车辆只返回当前企业中审核通过、已启用、未删除且车牌号非空的记录。挂车需审核通过且未过期，并排除已由其他启用车辆占用的挂车。车队只返回审核通过且未删除的记录。

完整的请求和响应模型见本服务的 `/api-docs/oas-3.0.0.json`。

<details>
<summary>旧版 C2 接口（已停用，仅供迁移对照）</summary>

模块为 `tms-c2-common`，供业务表单选择车辆、车队和挂车。

> 三个接口从 MySQL 查询登录企业的数据并排除已删除记录。挂车和车辆只返回审核通过的记录，车辆还排除已禁用和车牌号为空的记录。

## 接口总览

| 方法 | 路径 | 用途 | `keyword` 的匹配字段 |
| --- | --- | --- | --- |
| GET | `/data-selection/bracket/query-all` | 获取挂车名称列表 | 挂车车牌号或创建人名称，任一字段匹配 |
| GET | `/data-selection/vehicle/query-all` | 获取车辆名称列表 | 仅车辆车牌号 |
| GET | `/data-selection/fleet/query-all` | 获取车队名称列表 | 车队名称 |

## 参数显示顺序

| 接口 | 筛选项顺序（分页参数统一放在最后） |
| --- | --- |
| 挂车 | 关键字 |
| 车辆 | 关键字 → 所属人性质 |
| 车队 | 关键字 → 注册地址（省、市、区县） → 审核状态 → 创建时间（起始、截止） |

## 请求约定

- 本机 Smart TMS 使用 MySQL schema `smart_tms`。本地运行配置的 JDBC URL 应连接该 schema。
- 本地直连默认地址为 `http://localhost:8090`，启动时可用 `sp=<端口>` 覆盖。OpenAPI 的服务器地址为相对路径 `/`，Swagger 使用当前协议、主机和端口。
- 业务接口使用 `Authorization: Bearer <token>`。可以省略全部查询参数，服务会使用默认的筛选和分页条件。传入的查询参数放在 URL 查询字符串中，GET 请求无需请求体。
- 手动拼接 URL 时，对中文 `keyword` 做 URL 编码。下方车队请求的 `keyword` 解码后是「示例」。

| 参数 | 类型 | 必填 | 默认值 | 说明 |
| --- | --- | --- | --- | --- |
| `keyword` | string | 否 | `""` | 搜索关键字，空值表示不按关键字筛选。 |
| `pageIndex` | integer | 否 | `1` | 页码，从 1 开始。 |
| `pageSize` | integer | 否 | `10` | 每页条数，必须大于 0。 |

在 Postman 或 Apifox 中，选择 **GET**，填入服务地址和接口路径，在 **Params** 添加查询参数。**Authorization** 选择 **Bearer Token**，填入令牌原值，客户端会自动添加 `Bearer ` 前缀。**Body** 留空。中文关键字在 **Params** 中可直接输入，由客户端编码。

例如查询车牌号含 `A123` 的企业车辆，可在 PowerShell 中运行以下命令。将 `<token>` 替换为实际令牌。

```powershell
curl.exe --get "http://localhost:8090/data-selection/vehicle/query-all" `
  --header "Authorization: Bearer <token>" `
  --data-urlencode "keyword=A123" `
  --data-urlencode "ownerType=2"
```

该请求省略了分页参数，使用第 1 页、每页 10 条的默认值。

## 响应约定

成功响应的 HTTP 状态为 `200`，媒体类型为 `application/json`，业务状态码 `code` 为 `10000`。`data` 和 `data.rows` 必返。无匹配或超出末页时，`rows` 是空数组。

| 字段 | 类型 | 说明 |
| --- | --- | --- |
| `code` | integer | 业务状态码。 |
| `message` | string | 状态提示。 |
| `data` | object | 分页结果。 |
| `data.pageIndex` | integer | 当前页码。 |
| `data.pageSize` | integer | 每页条数，必须大于 0。 |
| `data.total` | integer | 符合条件的记录总数。 |
| `data.pages` | integer | 总页数。 |
| `data.rows` | array<object> | 当前页候选项。 |

前端选择框的 `label` 使用车牌号或车队名称，`value` 使用对应 ID。ID 按字符串传输并保存，以保留数据库 `BIGINT` 的精度。

## 获取挂车名称列表

`keyword` 同时用于挂车车牌号和创建人名称，任一字段匹配即可。例如可按车牌号传 `keyword=A1234`，也可在 Params 中填 `keyword=张三`。数据库对应字段为 `bracket_no` 和 `create_user_name`。

前端显示 `bracketNo`，选中后保存 `bracketId`。`type` 提供挂车车型，可以随车牌号展示。这些字段均为字符串，数据库未登记车型时省略 `type`。

```http
GET /data-selection/bracket/query-all?keyword=A1234&pageIndex=1&pageSize=10
Authorization: Bearer <token>
```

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
        "bracketId": "30001",
        "bracketNo": "豫A1234挂",
        "type": "普通半挂车"
      }
    ]
  }
}
```

## 获取车辆名称列表

`keyword` 只匹配车辆车牌号。所属人性质通过独立的可选查询参数 `ownerType` 筛选，类型为整数。`0` 表示全部（默认），`1` 表示个人，`2` 表示企业。两项可以组合，例如 `keyword=A123&ownerType=2` 表示按车牌号查企业车辆。数据库对应字段为 `vehicle_number` 和 `owner_type`。

前端显示 `vehicleNumber`，选中后保存 `vehicleId`。两个字段都是字符串。

```http
GET /data-selection/vehicle/query-all?keyword=A123&ownerType=2&pageIndex=1&pageSize=10
Authorization: Bearer <token>
```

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
        "vehicleId": "10001",
        "vehicleNumber": "豫A12345"
      }
    ]
  }
}
```

## 获取车队名称列表

关键字匹配车队名称。以下车队专用字段与通用分页字段一起填在 **Params**。

| 页面筛选项 | 参数 | 类型 | 默认值 | 说明 |
| --- | --- | --- | --- | --- |
| 注册地址 | `province` | string | `""` | 省级行政区划代码。 |
| 注册地址 | `city` | string | `""` | 市级行政区划代码。 |
| 注册地址 | `district` | string | `""` | 区县级行政区划代码。 |
| 审核状态 | `auditStatus` | integer | `2` | `0` 全部，`1` 待审核，`2` 审核通过，`3` 审核驳回。 |
| 创建时间 | `createStartDate` | string | `""` | 起始日期（含当日），格式 `YYYY-MM-DD`。 |
| 创建时间 | `createEndDate` | string | `""` | 截止日期（含当日），格式 `YYYY-MM-DD`。 |

这些字段均可省略。省略 `auditStatus` 时默认查审核通过的车队。要看全部审核状态，显式传 `auditStatus=0`。注册地址可按已选择的层级传入代码，日期范围可只传一端。

前端显示 `fleetName`，选中后保存 `fleetId`。`captainName` 提供车队队长姓名。这些字段均为字符串，数据库未登记队长姓名时省略 `captainName`。

```http
GET /data-selection/fleet/query-all?keyword=%E7%A4%BA%E4%BE%8B&province=410000&city=410100&auditStatus=2&createStartDate=2026-11-01&createEndDate=2026-11-22&pageIndex=1&pageSize=10
Authorization: Bearer <token>
```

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
        "fleetId": "20001",
        "fleetName": "示例车队",
        "captainName": "示例队长"
      }
    ]
  }
}
```

## 鉴权与联调

三个选择接口的错误响应都以 JSON 返回 `code` 和 `message`。

| HTTP 状态 | 业务码 `code` | 说明 |
| --- | --- | --- |
| 400 | 9995 | 查询参数格式或取值无效。 |
| 401 | 401 | 登录令牌缺失、无效或已过期。响应包含 `WWW-Authenticate: Bearer`。 |
| 403 | 403 | 登录令牌有效，但缺少可用的企业 ID。 |
| 500 | 9994 | 数据库或服务内部异常。 |

启动模块后，可以在 `/swagger/ui` 查看文档，或从 `/api-docs/oas-3.0.0.json` 获取 OpenAPI 文件并导入 Apifox。联调时使用包含有效企业 ID 的登录令牌。结果按主键升序分页。`total` 始终为符合筛选条件的记录总数。

## 选择接口与管理列表

`/data-selection/*/query-all` 为业务表单提供分页选项，返回选中值、展示字段及少量辅助字段。管理列表使用独立接口，返回审核、负责人等管理页面需要的字段。挂车选择沿用仓库中的 `bracket` 路径命名，对应数据库 `t_bracket`。

## 分层领域模型

| 模型 | 模块内的定义 | 职责 |
| --- | --- | --- |
| Query | [DataSelectionQuery.h](../domain/query/data_selection/DataSelectionQuery.h) | 接收关键词、分页和各接口的专用查询参数。 |
| DO | [VehicleDO.h](../domain/do/data_selection/VehicleDO.h)、[BracketDO.h](../domain/do/data_selection/BracketDO.h)、[FleetDO.h](../domain/do/data_selection/FleetDO.h) | 分别映射车辆、挂车和车队表，供 DAO 向 Service 传递查询记录。 |
| BO | [DataSelectionBO.h](../domain/bo/data_selection/DataSelectionBO.h) | 供 Service 组装一页候选结果。候选字段与对应的 DO、DTO 同名，ID 在业务层保留为 64 位整数。 |
| DTO | [DataSelectionDTO.h](../domain/dto/data_selection/DataSelectionDTO.h) | 按接口契约组织候选项和分页结果，将 ID 转为字符串。 |
| VO | [DataSelectionVO.h](../domain/vo/data_selection/DataSelectionVO.h) | 将分页 DTO 包装到响应的 `data` 中，供前端读取。 |

查询条件沿 Controller → Service → DAO 传递。Service 把查询得到的 DO 转成 BO 和分页 DTO，Controller 再用 JsonVO 包装响应。

### 字段对应关系

| 本机 `smart_tms` 的表列 | DO / BO / DTO 的 C++ 字段 | 类型转换 |
| --- | --- | --- |
| `t_vehicle.vehicle_id`、`vehicle_number` | `vehicleId`、`vehicleNumber` | ID 在 DO 和 BO 为 64 位整数，DTO 转为字符串。车牌号为文本，数据库允许为空。 |
| `t_bracket.bracket_id`、`bracket_no`、`type` | `bracketId`、`bracketNo`、`type` | ID 在 DTO 转为字符串，挂车车牌号和可选车型保持文本。 |
| `t_fleet.fleet_id`、`fleet_name`、`captain_name` | `fleetId`、`fleetName`、`captainName` | ID 在 DTO 转为字符串，车队名称和可选队长姓名保持文本。 |

DO 的字段映射登记原始 SQL 列名，例如 `vehicle_id`。C++ 使用统一的驼峰命名，例如 `vehicleId`，便于读取 getter 并做转换。查询条件也对应真实列：车辆 `ownerType` 对应 `owner_type`，挂车 `keyword` 可匹配 `bracket_no` 或 `create_user_name`，车队地址和审核参数对应 `province`、`city`、`district`、`audit_status`，起止日期共同筛选 `create_time`。本机车辆表的三个地区代码列是有符号 `INT`，挂车和车队 DO 的列定义与仓库 DDL 一致。

### 车辆 DO → BO → DTO 示例

下面模拟 Service 已从 DAO 拿到一条完整的候选记录。真实查询在 SQL 中过滤空车牌，下面的示例演示直接处理 DO 时如何检查可空字段。

```cpp
VehicleDO vehicle;
vehicle.setVehicleId(9007199254740993LL);
vehicle.setVehicleNumber("A12345");

if (const auto plate = vehicle.getVehicleNumberPtr(); plate && !plate->empty()) {
    // DAO 已填充非空主键，业务层沿用相同字段名。
    const VehicleSelectionBO candidate{vehicle.getVehicleId(), *plate};
    auto row = VehicleSelectionDTO::createShared();
    row->vehicleId = std::to_string(candidate.vehicleId);
    row->vehicleNumber = candidate.vehicleNumber;
    // 将 row 加到 VehicleSelectionPageDTO 的 rows 中。
}
```

项目的 `ZO_STAR_DOMAIN_DO_TO_DTO` 宏需要传入「目标字段、源 getter 后缀」这样的字段对。例如，在已检查车牌号的前提下，`ZO_STAR_DOMAIN_DO_TO_DTO(row, vehicle, vehicleNumber, VehicleNumber)` 可以直接复制文本字段。宏会直接赋值，64 位 ID 对外转成字符串时应显式使用 `std::to_string`。

</details>
