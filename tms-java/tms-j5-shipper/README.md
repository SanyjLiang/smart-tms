# tms-j5-shipper 货主业务模块

货主档案相关业务服务，当前实现管理端的货主批量审核、批量删除（逻辑删除）与导出。

- 模块 artifactId：`tms-j5-shipper`
- 应用端口：10201（Nacos `system.yaml` 中配置 `sp.shipper`、`sn.shipper`）
- 上下文路径：`/shipper`
- 直连地址：`http://{host}:10201/shipper/...`；经网关：`http://{gateway-host}/shipper/...`
- 所有接口经网关访问时需携带请求头 `Authorization: Bearer <token>`

## 主启动类

`com.zeroone.star.tmsShipper.tmsApplication`

## 对外接口

上下文路径为 `/shipper`，接口按职责拆分为三个，均位于 `tms-apis` 的 `com.zeroone.star.project.j5.shipper.ShipperManageApis.BaseShipperMessageApis` 包下，统一由 `ShipperManageController` 实现。三个接口的 `@Tag` 标注在接口方法上而非接口类型上（Controller 类上不标 `@Tag`），否则 springdoc 会把多个接口级标签合并到该类的全部方法，导致 knife4j 分组交叉。

| 方法 | 路径 | 接口（tms-apis） | 实现类（tms-j5-shipper） | 说明 |
| --- | --- | --- | --- | --- |
| POST | `/shipper/audit` | `ShipperAuditApis` | `ShipperManageController#auditShippers` | 批量审核货主，仅待审核的货主可被审核 |
| POST | `/shipper/delete` | `ShipperDeleteApis` | `ShipperManageController#removeShippers` | 批量逻辑删除货主及其联系人、开票、收件地址、支付方式 |
| POST | `/shipper/export` | `ShipperExportApis` | `ShipperManageController#exportShippers` | 按条件导出货主列表，返回 FastDFS 下载地址 |

## 运行依赖

- Nacos 配置中心：需要在 `system.yaml` 中补充端口与服务名占位变量 `sp.shipper=10201`、`sn.shipper=SHIPPER`
- Nacos 配置中心：`data-source.yaml` 提供数据源，`third-services.yaml` 提供 `fastdfs.nginx-servers`
- 网关需要放行并转发 `/shipper/**` 路由
- 同组多人并行开发货主模块时，各自模块需使用独立的 `sn.*` 服务名与网关路由前缀，避免整体抢占 `/shipper/**`

## 统一响应结构

所有接口返回 `JsonVO<T>`，字段说明：

| 字段 | 类型 | 说明 |
| --- | --- | --- |
| code | Integer | 10000 成功；9999 业务失败；9995 参数校验失败；9994 服务端异常；401 未登录 |
| message | String | 提示信息，成功固定为“操作成功” |
| data | T | 业务数据，值为 null 时按全局 Jackson 配置不下发该字段 |

> 说明：参数校验异常与未捕获异常的提示文本放在 `data` 中，`message` 为状态枚举的固定文案。

## 1. 批量审核货主

`POST /shipper/audit`，`Content-Type: application/json`

请求体（`ShipperBatchAuditDTO`）：

| 字段 | 类型 | 必填 | 说明 |
| --- | --- | --- | --- |
| shipperIdList | Long[] | 是 | 待审核的货主ID集合，不能为空 |
| auditStatus | Integer | 是 | 2 审核通过，3 审核驳回，其余值拒绝 |
| auditRemark | String | 否 | 审核备注，落库到 `t_shipper.audit_remark`，最长 1000 字符，驳回时建议填写驳回原因 |

请求示例：

```json
{
  "shipperIdList": [1001, 1002, 1003],
  "auditStatus": 3,
  "auditRemark": "营业执照信息不完整"
}
```

成功响应，`data` 为本次实际审核的货主数量（非“待审核”或已删除的货主会被跳过，不计数）：

```json
{
  "code": 10000,
  "message": "操作成功",
  "data": 2
}
```

失败响应一，审核状态非法（`@Min/@Max` 校验，HTTP 200 + code 9995）：

```json
{
  "code": 9995,
  "message": "上传参数异常",
  "data": "[auditStatus]审核状态只能传入2审核通过或3审核驳回"
}
```

失败响应二，未选中货主或提交的ID全为空（服务端兜底校验，code 9994）：

```json
{
  "code": 9994,
  "message": "服务器错误",
  "data": "请选择需要审核的货主"
}
```

## 2. 批量删除货主

`POST /shipper/delete`，`Content-Type: application/json`

请求体是一个裸 JSON 数组（货主ID集合），不是对象：

```json
[1001, 1002, 1003]
```

成功响应，`data` 为本次实际删除的货主数量（已删除的货主不重复计数）：

```json
{
  "code": 10000,
  "message": "操作成功",
  "data": 3
}
```

失败响应，未选中货主（code 9994）：

```json
{
  "code": 9994,
  "message": "服务器错误",
  "data": "请选择需要删除的货主"
}
```

> 删除为逻辑删除：主表 `t_shipper.deleted_flag` 置 1，并同步把联系人、开票信息、收件地址、支付方式的 `deleted_flag` 置 1。

## 3. 导出货主

`GET /shipper/export`，不接收任何参数，导出全部未删除的货主，不分页。

成功响应，`data` 为 Excel 在 FastDFS 上的下载地址（文件名为“货主列表.xlsx”，地址带防盗链 token，可直接下载）：

```json
{
  "code": 10000,
  "message": "操作成功",
  "data": "http://192.168.220.128:8888/group1/M00/00/01/xxx.xlsx?token=..."
}
```

失败响应，Excel 生成或上传失败（code 9999，此时不下发 `data`）：

```json
{
  "code": 9999,
  "message": "货主导出失败，请稍后重试"
}
```

导出列共 18 列，顺序固定：

`货主简称`、`货主名称`、`所属公司`、`所在地区`、`货主类型`、`联系人名称`、`联系人电话`、`校验状态`、`标签`、`等级`、`业务关系`、`业务负责人`、`客服负责人`、`最近跟进记录`、`最近跟进时间`、`审核状态`、`创建人`、`创建时间`

> 标签、等级目前没有字典数据，导出的是原始编码；时间统一格式化为 `yyyy-MM-dd HH:mm:ss`，无值时输出空字符串。
