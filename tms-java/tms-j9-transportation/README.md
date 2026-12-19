# 003 运单管理15至17数据层与业务层

负责人陈逍遥。沿用 `j9-waybill-service-chenxiaoyao` 任务分支，开发前已同步远程任务分支及小组 `j9`（c3bc14e）。本次实现上传回单、修改路线、完成运输的Mapper及Service，并接通已有Controller；路线信息查询用于修改后的回显。

## 遵循小组校验规范

- `WaybillApis`、`WaybillRouteApis`只放方法签名，不在接口参数添加校验注解。
- Controller保留implements，不添加 `@Validated`；JSON请求和 `@ParameterObject` 查询参数使用 `@Valid`。
- 必填、长度、范围和嵌套校验放DTO/Query字段。运单ID和距离使用小组既有严格整数反序列化器，拒绝小数截断。
- 本次没有新增原始类型PathVariable或RequestParam；已有此类接口继续按小组约定在Controller手动判断并返回 `ResultStatus.PARAMS_INVALID`。
- 继续使用公共 `GlobalExceptionHandler`。新增公共 `BusinessException`以携带ResultStatus，在原处理器中补充业务异常和数据库/事务异常分支，不创建额外RestControllerAdvice。

## 业务入口与规则

上下文为 `/j9-transport`；请求字段和方法沿用小组已审核的API契约。

| 功能 | 方法及路径 | 业务行为 |
| --- | --- | --- |
| 上传回单 | POST /waybill/upload-receipt | 关联公共文件服务返回的receiptAttachment地址；10待接单、20运输中、30已完成可更新，作废或未知状态拒绝；相同地址可重复提交 |
| 修改路线 | PUT /waybill/modify-route | 10待接单、20运输中可修改；主运单路线名称/距离及地点列表在同一事务中替换 |
| 完成运输 | PUT /waybill/finish-transport | 20运输中转为30运输完成，完成时间取数据库当前时间；已完成请求返回首次完成结果 |
| 路线回显 | GET /waybill/path/info | 按运单ID读取距离及持久化后的地点，遵循相同企业访问限制 |

每个请求的企业身份来自现有UserHolder，不接受请求体指定企业。未登录返回401；运单不存在或不属于当前企业，统一返回9999，不透露其他企业的数据。

回单文件仍由公共文件服务上传，本模块只保存地址，不代替文件服务、不删除共享旧文件。完成运输没有增加回单、费用结算或车辆释放前置条件；状态30但缺少完成时间的异常历史记录返回核查提示。

地点type只允许1提箱、2装货、3卸货、4还箱。列表1至100项，距离为非负整数公里；经纬度分别限制为[-180,180]和[-90,90]，最多6位小数。

成功响应为 `JsonVO<T>`，code=10000。参数不合法为9995；业务规则不满足为9999；数据库或事务异常为9998。异常响应沿用全局包装格式，data为可读原因，数据库详细信息只记录到服务日志。

## 分层、SQL与事务

复用小组已有 `waybill/entity/WaybillDO` 和 `WaybillPathDO`，不复制或新建重复DO。完成运输位于 `service/impl/WaybillServiceImpl`，回单及路线位于 `service/impl/WaybillRouteServiceImpl`。Service接口与实现均不放参数校验注解，参数校验在Controller边界完成。

`mapper/WaybillMapper`按运单主键与企业共同锁定主运单，并更新指定业务字段。`mapper/WaybillRouteMapper`访问该运单的地点。XML采用显式列名、绑定参数、主键条件和单次批量插入，无SELECT *或字符串拼接业务参数。

每个写操作使用事务和 `SELECT ... FOR UPDATE` 主运单锁。同一运单的回单、路线、完成请求串行处理。路线主表更新、旧地点删除、新地点批量插入、结果读取共用事务，任何一步失败整笔回滚。

本次不修改任何数据库表结构，不依赖sort_order。新路线按提交顺序调用项目IdWorker生成递增Snowflake主键，读取按 `waybill_path_id` 排序，利用原表索引 `(waybill_id)` 与主键；历史数据仍按主键顺序读取。`t_waybill_path.waybill_id`沿用varchar类型，按字符串绑定，避免隐式类型转换影响索引。

## 配置与启动

沿用小组application.yaml及Nacos的datasource配置，数据库为本机Docker MySQL中的 `zo_tms`，表结构取最新j9的 `documents/02、项目需求/数据库/zo_tms.sql`。本次不提交个人Compose、数据库准备脚本或本地开发配置文件。

使用JDK17，在tms-java目录构建：

```powershell
mvn -gs settings.xml -s settings.xml -pl tms-j9-transportation -am "-Dmaven.test.skip=true" "-Dmaven.javadoc.skip=true" package
```

服务端口与上下文沿用小组配置（默认20011、/j9-transport）。Knife4j地址为 `/j9-transport/doc.html`，OpenAPI地址取现有配置的分组。联调通过项目网关/JWT链路传递企业身份。

## 自测

MySQL集成测试显式开启，Controller、Service、事务和Mapper实际执行，测试仅Mock UserHolder以控制企业身份。独立测试库为 `tms_waybill_service_test`，不得指向开发库zo_tms。测试在写入任何数据前校验实际库名，随后用最新原始DDL建立两张相关表，不添加排序列。

需先在本机MySQL建独立测试库并授权测试账号。测试配置全部位于测试类，默认连接本机13309，可通过 `WAYBILL_TEST_DB_URL`、`WAYBILL_TEST_DB_USER`、`WAYBILL_TEST_DB_PASSWORD`覆盖。测试企业88001和88002的数据会重置。故障注入测试会在专用测试库临时创建触发器，并在finally中删除，要求测试账号具备相应权限。

```powershell
$env:WAYBILL_MYSQL_TESTS='true'
mvn -gs settings.xml -s settings.xml -pl tms-j9-transportation -am "-Dtest=WaybillBusinessIntegrationTest" "-Dsurefire.failIfNoSpecifiedTests=false" "-DskipTests=false" "-Dmaven.javadoc.skip=true" clean package
```

集成检查包括三项操作的状态组合、真实落库、企业隔离、未登录、不存在、重复完成、边界长度、Long最大值、100/101地点、嵌套空值/枚举/坐标、错误JSON与整数格式、批量插入失败后的整笔回滚、并发完成/路线替换、路线顺序回显、无排序列的原始表结构，以及保留implements的合法接口调用。订单OpenAPI测试另行执行，用于回归公共异常处理行为；该纯文档测试显式排除数据库自动配置。

报告位于target/surefire-reports。日志中的forced test failure来自故障注入，应以测试报告失败数为准。只读Python文档检查位于src/test/python/test_waybill_contract.py，不修改运单。

2026-11-30验证：42项运单MySQL集成测试全部通过，构建打包成功；5项只读文档检查和实际HTTP调用（身份校验、回单落库、路线保存/回显、重复完成、错误参数及完成后拒绝修改）均通过。另行运行订单OrderOpenApiTest，共13项、7项通过、6项失败；在未修改的最新j9提交c3bc14e上复跑，失败项完全相同，属于原有接口路径、分页字段及错误码断言与现状不同步。本次未修改订单业务代码或放宽其断言，PR中明确记录这些基线失败。完整订单测试可将上面命令的-Dtest改为OrderOpenApiTest运行。
