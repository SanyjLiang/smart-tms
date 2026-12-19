# 挂车模块接口文档

## 当前接口（C7）

挂车路径使用 `/trailer`，标识字段仍用 `bracketId`。请求头携带 `Authorization: Bearer <token>`。

| 用途 | 请求 | 参数 |
| --- | --- | --- |
| 新增 | `POST /trailer/add-trailer` | JSON 请求体 `TrailerAddDTO` |
| 列表 | `GET /trailer/query-all` | `type`、`keyWords`、`businessMode`、`auditStatus`、`pageIndex`、`pageSize` |
| 详情 | `GET /trailer/query-by-id` | 查询参数 `bracketId` |
| 修改 | `PUT /trailer/modify-trailer` | JSON 请求体 `TrailerModifyDTO` |
| 审核 | `PUT /trailer/modify-audit` | JSON 请求体 `TrailerAuditDTO` |
| 删除 | `DELETE /trailer/remove-trailer` | JSON 请求体 `{"bracketIdList":[123]}`，列表不能为空 |

完整的请求和响应模型见本服务的 `/api-docs/oas-3.0.0.json`。

<details>
<summary>旧版 C2 接口（已停用，仅供迁移对照）</summary>

## 1. 模块信息

| 项目 | 内容 |
|---|---|
| 业务模块 | 挂车 |
| 服务模块 | `tms-c2-platform` |
| 路由前缀 | `/bracket` |
| 接口数量 | 6 |
| Swagger UI | `http://localhost:8090/swagger/ui` |
| OpenAPI JSON | `http://localhost:8090/api-docs/oas-3.0.0.json` |
| 认证方式 | 请求头 `Authorization: Bearer <token>` |
| 代码分支 | `c2` |

挂车列表和详情通过 Service 与 DAO 查询 MySQL，按 JWT 中的企业 ID 限制数据范围。新增、修改、删除和审核沿用已有的 Service 和 DAO 实现。

新增、修改、删除、审核采用挂车整改后的接口约定。列表和详情沿用平台原有的查询接口。

## 2. 接口清单

| 序号 | 方法 | 路径 | Swagger 标题 | 说明 |
|---|---|---|---|---|
| 1 | POST | `/bracket/add` | 新增挂车 | 提交挂车新增表单 |
| 2 | PUT | `/bracket/modify` | 修改挂车 | 按挂车 ID 修改档案 |
| 3 | DELETE | `/bracket/remove` | 删除挂车 | 按挂车 ID 删除单条 |
| 4 | PUT | `/bracket/audit` | 审核挂车 | 审核通过或驳回 |
| 5 | GET | `/bracket/list` | 获取挂车列表（条件分页） | 分页查询挂车 |
| 6 | GET | `/bracket/query-by-id` | 获取挂车详情 | 按数字挂车 ID 查询 |

Swagger 中增删改审归在 **挂车**，列表和详情归在 **挂车管理**。

## 3. 新增挂车

`POST /bracket/add`

Content-Type：`application/json`

请求体只包含平台端“新建挂车”表单字段，企业 ID、审核状态、删除标记、创建人、更新时间等服务端字段不在客户端入参中。

### 请求字段

| 字段 | 类型 | 必填 | 示例 | 对应数据库字段 |
|---|---|---|---|---|
| shorthandCode | string | 是 | `JA12345` | `shorthand_code` |
| businessMode | integer | 是 | `1` | `business_mode` |
| managerId | string | 否 | `20001` | `manager_id` |
| drivingLicensePic | string | 否 | `/bracket/license/front.jpg` | `driving_license_pic` |
| drivingLicenseEctypePic | string | 否 | `/bracket/license/ectype.jpg` | `driving_license_ectype_pic` |
| bracketNo | string | 是 | `晋A12345挂` | `bracket_no` |
| owner | string | 否 | `王强` | `owner` |
| nature | string | 否 | `货运` | `nature` |
| vin | string | 否 | `LGAX2A13XH0123456` | `vin` |
| type | string | 否 | `仓栅式半挂车` | `type` |
| plateColorCode | integer | 否 | `2` | `plate_color_code` |
| tonnage | number | 否 | `30` | `tonnage` |
| weight | number | 否 | `9.5` | `weight` |
| registerTime | string | 否 | `2020-05-20 00:00:00` | `register_time` |
| issueTime | string | 否 | `2020-05-20 00:00:00` | `issue_time` |

### 请求示例

```json
{
  "shorthandCode": "JA12345",
  "businessMode": 1,
  "managerId": "20001",
  "drivingLicensePic": "/bracket/license/front.jpg",
  "drivingLicenseEctypePic": "/bracket/license/ectype.jpg",
  "bracketNo": "晋A12345挂",
  "owner": "王强",
  "nature": "货运",
  "vin": "LGAX2A13XH0123456",
  "type": "仓栅式半挂车",
  "plateColorCode": 2,
  "tonnage": 30,
  "weight": 9.5,
  "registerTime": "2020-05-20 00:00:00",
  "issueTime": "2020-05-20 00:00:00"
}
```

### 响应示例

```json
{
  "code": 10000,
  "message": "success",
  "data": "1000000000000001"
}
```

## 4. 修改挂车

`PUT /bracket/modify`

请求体为新增表单字段加 `bracketId`，共 16 个字段。更新人、更新时间、创建人等由服务端维护，不接受前端提交。

```json
{
  "bracketId": "1000000000000001",
  "shorthandCode": "JA12345",
  "businessMode": 1,
  "managerId": "20001",
  "drivingLicensePic": "/bracket/license/front.jpg",
  "drivingLicenseEctypePic": "/bracket/license/ectype.jpg",
  "bracketNo": "晋A12345挂",
  "owner": "王强",
  "nature": "货运",
  "vin": "LGAX2A13XH0123456",
  "type": "仓栅式半挂车",
  "plateColorCode": 2,
  "tonnage": 30,
  "weight": 9.5,
  "registerTime": "2020-05-20 00:00:00",
  "issueTime": "2020-05-20 00:00:00"
}
```

响应为修改后的挂车 ID，结构同新增接口。

## 5. 删除挂车

`DELETE /bracket/remove`

删除为单条删除，按原型卡片上的删除按钮对应一个挂车。

| 参数 | 位置 | 类型 | 必填 | 示例 |
|---|---|---|---|---|
| bracketId | query | string | 是 | `1000000000000001` |

请求没有 JSON Body。

响应示例：

```json
{
  "code": 10000,
  "message": "success",
  "data": "1000000000000001"
}
```

业务规则：审核通过的挂车不可删除。该规则在后续 service 层实现。

## 6. 审核挂车

`PUT /bracket/audit`

### 请求字段

| 字段 | 类型 | 必填 | 示例 | 说明 |
|---|---|---|---|---|
| bracketId | string | 是 | `1000000000000001` | 挂车 ID |
| auditStatus | integer | 是 | `2` | 2 通过，3 驳回 |
| auditRemark | string | 驳回时必填 | `资料齐全，审核通过` | 审核备注 |

请求示例：

```json
{
  "bracketId": "1000000000000001",
  "auditStatus": 2,
  "auditRemark": "资料齐全，审核通过"
}
```

响应示例：

```json
{
  "code": 10000,
  "message": "success",
  "data": "1000000000000001"
}
```

## 7. 查询挂车

### GET /bracket/list

`pageIndex` 从 1 开始，默认 1。`pageSize` 默认 10，最大 100。
`keywords` 按车牌号或所属人搜索，`auditStatus` 和 `businessMode` 支持逗号分隔的多个值，例如 `auditStatus=1,2`。
`weightStart`、`weightEnd`、`tonnageStart`、`tonnageEnd` 的单位为 kg。`createStartTime` 和 `createEndTime` 使用 `YYYY-MM-DD`，包含起止日期当天。
返回 `BracketListPageJsonVO`，列表项包含 `owner`，无匹配数据时 `rows` 返回空数组。

### GET /bracket/query-by-id

传入必填的 `Int64 bracketId`，例如 `1001`。返回 `BracketDetailJsonVO`。

## 8. 业务规则

1. `t_bracket.audit_status`：1 待审核、2 审核通过、3 驳回。
2. `t_bracket.deleted_flag`：0 未删除、1 已删除。
3. 新增挂车默认进入待审核状态，默认未删除。
4. 审核通过的挂车不可删除。
5. 修改审核通过的挂车后应重新进入待审核状态。

## 9. 实现与编码说明

- 源码中的中文示例值统一从 `zh-dict.yaml` 读取，不在 C++ 源文件中写中文字面量。原因是本工程未开启 `/utf-8`，MSVC 会将源码中的中文按本地编码写入窄字符串，导致 OpenAPI JSON 出现乱码或控制字符，Swagger UI 解析失败。
- 本模块源码统一保存为 UTF-8 with BOM。
- `remove` 的 Query 参数通过 `QUERIES` 读取，接口文档参数由 `API_DEF_ADD_QUERY_PARAMS` 单独声明，避免同一参数在 OpenAPI 中生成两份。
- 查询接口继续使用 `BracketListQuery` 和原有的列表、详情响应模型。

## 10. 自测记录

- 编译环境：VS2026 MSVC 14.52 + Ninja，文档模式 `-D_RELEASE_DOC_=ON`。
- 运行工作目录：`D:\zero-one-tms2611\tms-cpp\out\build\x64-Release\tms-c2-platform`。
- 启动命令：`tms-c2-platform.exe sp=8090`。
- Swagger UI：HTTP 200。
- OpenAPI JSON：严格 JSON 解析通过，无控制字符。
- Swagger 包含上述 6 个挂车接口。
- `remove`：单条 `bracketId` Query 参数，无请求体。
- Schema 属性数量：`BracketAddDTO` 15、`BracketDTO` 16、`BracketAuditDTO` 3。
- `BracketAddDTO` 已移除企业、审核、删除标记、创建人、更新时间等服务端字段。
- 挂车查询使用 `/bracket/list` 和 `/bracket/query-by-id`。
- Apifox 导入属于小组整合后的统一交付，非个人工单步骤。

</details>
