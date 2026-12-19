# zone 数据选择接口收尾交接

本文件是当前接口契约；`GIIX-78-数据选择接口.md`、`GIIX-137-153-业务实现.md` 保留为历史记录。范围仅为 zone 负责的字典名称、地区子级、货主名称三个查询接口。

## 分支和依据

- 从当时最新 `origin/c1` 的 `3e6dedd` 新建 `c1-common-zone-closeout`，随后同步最新 `c1f5edf`，无合并冲突；合并目标为 `c1`。
- 对照 `origin/c8-new` 的 `59b1965` 和 c8 公共服务在线 OpenAPI，统一 URL、请求参数、响应参数。
- 在线契约：`http://47.114.75.153:8090/api-docs/oas-3.0.0.json`。
- Java 日志契约：`http://106.15.76.149:9004/syslog/v3/api-docs/default`。

## 当前接口

三个接口均为 GET，需要有效的 Bearer Authorization。响应外层为 `code/message/data`，成功业务码为10000。

| URL | 请求参数 | data |
|---|---|---|
| `/app/common/data-selection/query-dict-name` | `dictKeyCode`必填；`keyword`可选 | 数组，字段`dictValueId`数值、`valueCode`字符串、`valueName`字符串、`sort`整数 |
| `/app/common/data-selection/query-area` | `parentCode`可选默认`"0"`；`areaName`可选 | 数组，字段`areaCode`字符串、`areaName`字符串、`subCount`整数 |
| `/app/common/data-selection/query-shipper` | `pageIndex`默认1；`pageSize`默认10，范围1～100；`consignor`可选 | 分页对象`pageIndex/pageSize/total/pages/rows`；行仅包含数值`shipperId`和字符串`consignor` |

原来的三个 `/data-selection/...` 路由已被替换，不保留重复入口。字典不再接收`dictKeyId`；货主名称条件由`keyword`改为`consignor`，不再以简称匹配，也不返回`shortName`。

数值ID按c8契约输出UInt64；数据库bigint映射仍为`int64_t`。JavaScript调用方应使用支持大整数的JSON解析方案，普通`JSON.parse`处理大于2^53的数值可能丢失精度；不能擅自把接口字段改回字符串。

保留真实数据库逻辑：字典关联key_code、排除双方删除标记、按sort及ID排序；地区查询直属子级并统计每项的直属子级数量；货主使用可信JWT企业范围，过滤删除、禁用和未审核通过记录。关键词按字面包含匹配，绑定SQL参数，`%/_/!`不作为通配符解释。缺失参数、重复的已知参数、非法URL转义、数字越界、分页偏移溢出均返回9995；数据库异常返回9994，不伪装成成功空结果。

`TMS_SHIPPER_APPROVED_AUDIT_STATUS`必须由部署环境配置为团队确认的审核通过值；未配置或配置非法返回9994。本地夹具中的2不代表正式枚举已确认。

## 操作日志

使用oatpp声明式服务客户端`ZoneLogApiClient`，在`ApiDeclarativeServicesHelper.h`集中引入，在`OtherComponent.hpp`注册`zone-syslog`执行器。每次进入三个业务处理函数的已鉴权请求，在生成业务结果后调用一次：

`POST /syslog/operate-log/add`

- 将原请求Authorization转发到请求头；用户ID、企业ID来自已验证JWT，保留int64精度，不从查询参数取身份。
- 请求体包含`operateUserId/operateUserName/enterpriseId/module/successFlag/url/content/method/param`，失败时补`failReason`。
- 仅记录允许的查询字段；不会把Authorization、密码或SQL异常细节写入日志请求体。
- 同时检查HTTP状态与JSON业务码10000；网络异常、超时、非200、业务拒绝、非法响应体只产生本地告警，保留原业务响应。不自动重试POST，避免重复写入。
- 连接等待上限1秒，socket读写等待1秒，并另设连接建立起2秒的响应截止时间；截止检查可有一次socket阻塞时间的余量。仅同步声明式调用使用此执行器。
- 默认连接Java服务`106.15.76.149:9004`；可通过`TMS_ZONE_SYSLOG_HOST`（数字IPv4）和`TMS_ZONE_SYSLOG_PORT`覆盖，测试时指向本地接收服务。
- 框架鉴权失败会在进入Controller前返回，不声称已记录这类请求。身份不满足Java日志必填条件时告警，不伪造操作人。

这些接口都是公共数据选择查询，不是订单、运单等单据操作，因此不调用`/data/tracer/log/add`，不硬编码单据类型/操作类型，也不新增RocketMQ消息。

## 跨模块核查

已在当前仓库的C++头文件、实现及文档中检索原三个URL和相关DTO引用。运行代码中的引用均属于本人Controller/Service/DAO；旧URL文档已标注历史。当前三个查询直接访问本模块数据库，无新增跨组业务依赖；唯一新增远程依赖是Java j2操作日志服务。

仓库未包含Java或前端业务源码，不能据此断言外部没有调用方。交接时须向接口使用方说明URL和字段变更；外部调用方同步修改、网关路由、真实JWT及Java日志落库需在团队环境联调确认。

## 本地验证与部署边界

本地构建使用Ubuntu 24.04 WSL2、GCC13、C++17、Release，生成真正Linux ELF并安装运行目录；Swagger开启，未定义`_RELEASE_DOC_`。数据来自独立MySQL测试库，日志写入本地Java契约接收器，不向共享环境写测试日志。

最初基线中`controller/my/mycontroller.cpp`使用Windows专用目录调用。同步最新`c1f5edf`后，该文件已由团队更新解决，最终构建直接使用分支源码，不再依赖额外Linux兼容补丁。

验收包括：与c8 OpenAPI的三个请求和响应结构逐项比较、真实SQL筛选/排序、分页、空值、重复参数、字面关键词、企业隔离、数值bigint、数据库异常，以及日志头转发、64位身份、成功/失败标志、HTTP/业务拒绝、响应头/正文停滞、服务断开和恢复。

产物与报告位于本机`D:\project01plan\cpp-development\deployment\zone-closeout-1213`。本地口令、测试JWT、公私钥只放`cpp-development\.local`；运行目录中的测试公钥不会进入干净发布包。Ubuntu包不可直接当成龙蜥/Anolis正式发布包，必须在团队目标环境重新构建或验证。

## 正式收尾仍需确认

1. `t_shipper.audit_status`审核通过的正式数值或枚举来源。
2. 使用团队真实登录凭证，验证Java j2操作日志落库；本地接收成功不等同于正式落库。
3. 通知实际接口调用方迁移c8契约，确认网关/部署环境；由合并负责人评审并合入`c1`。

建议询问组长的一句话：**zone三个数据选择接口已按c8对齐并接入操作日志，请确认货主审核通过的audit_status数值，并安排一次真实JWT下的j2日志落库联调；同时请接口调用方改用新的三个URL和字段。**
