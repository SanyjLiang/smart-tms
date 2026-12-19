# GIIX-78 数据选择：接口与领域模型定义

> 历史记录：当前接口URL、请求参数、响应类型和日志接入以 [zone-closeout.md](zone-closeout.md) 为准。

> 阶段归档：下文记录 GIIX-78 的文档定义阶段。当前分支已实现真实业务查询，运行方式、必填分页参数及验收以 [GIIX-137-153-业务实现.md](GIIX-137-153-业务实现.md) 为准；旧的固定样例启动方式不用于本次业务验收。

负责人：zone；模块：tms-c1-common；修正分支：c1-common-zone-fix-v2，基于 2026-11-23 获取的最新 c1（f9a306e）。沿用 c1 的 dataSelection 目录与现有路由注册，仅迁移本任务修正；原始接口已由团队合入 c1。

## 本次交付范围

依据 2026-11-17 会议画面约 7:32、10:32、15:02：定义 Query、DTO、VO，定义 Controller 并在 Router.cpp 注册，完善 Swagger 请求参数默认/示例值、响应示例，通过编译和文档自测。本阶段不要求 Service、DAO 和完整数据操作。

补充核对《CPP领域模型接口任务执行参考.mp4》（约72分19秒）的关键操作画面：约8～32分钟定义DTO与分页/结果包装；34～38分钟定义PageQuery查询；40～56分钟定义Controller和路由注册；约1:02～1:12维护中文词典、重新编译并展示Swagger。视频以司机功能、Visual Studio和tms-sample为示例；本任务使用VS Code、tms-c1-common和三个查询接口，沿用相同框架机制。该核对基于抽帧及关键画面，不代表逐句核实了音频说明。

本地构建使用框架已有 `_RELEASE_DOC_` 模式，跳过数据库连接池初始化。三个演示响应的 message 均为 `DOC DEMO - sample data only`。它们是固定文档样例，改变参数不会改变数据，不能用来验证筛选、分页或租户隔离。普通构建保留空实现，进入业务实现阶段再替换。

## 通用约定

- 以下路径为 C++ 服务直连路径；本地地址 `http://localhost:8095`。网关前缀尚未接入，不能直接将本服务配置为完整参考系统后端。
- GET 查询参数使用 camelCase；ID、地区编码以字符串返回，避免 JavaScript 大整数精度损失。
- 沿用框架 Bearer JWT 鉴权。Swagger 右上角 Authorize 粘贴本地测试 token，通常不自行加 `Bearer `，Swagger 自动添加。
- 正常响应结构 `code/message/data`；框架成功业务码为 `10000`。鉴权失败按现有框架处理，不能只看 HTTP 200 判断成功。
- 本机测试 JWT 只用于本地文档演示，不表示已取得正式平台登录或企业权限。

## 1. 字典名称列表

`GET /data-selection/dictionary/query-all?dictKeyId=1`

`dictKeyId` 为必填字符串，对应 `t_dict_key.dict_key_id`。接口依据该分类 ID 查询 `t_dict_value`，返回该分类下的字典项名称列表。这里的“字典名称列表”是字典项 `value_name`，不是字典分类 `key_name`。

返回模型：DictionaryValueJsonVO → DictionaryValueDTO 数组。每项包含字符串 `dictValueId`、`valueCode` 和 `valueName`。

```json
{"code":10000,"message":"DOC DEMO - sample data only","data":[{"dictValueId":"101","valueCode":"sample_value","valueName":"示例字典项"}]}
```

业务实现阶段按 `dict_key_id` 关联过滤 `t_dict_value`，排除已删除字典项，并按 `sort`、`dict_value_id` 稳定排序；无数据返回 `data:[]`。当前 `_RELEASE_DOC_` 演示仍返回固定示例，不执行数据库查询或按 `dictKeyId` 筛选。

## 2. 指定地区直属子级名称列表

`GET /data-selection/area/query-children?parentCode=0`

| 参数 | 类型 | 必填 | 文档预填值 | 含义 |
|---|---|---|---|---|
| parentCode | string | 是 | 0 | 根级为0，其他值为所选地区编码，如110000 |

Query：AreaChildrenQuery；返回：AreaNameJsonVO → AreaNameDTO 数组。

```json
{"code":10000,"message":"success","data":[{"areaCode":"110000","areaName":"北京市"}]}
```

预填0方便演示，不意味着业务接口省略参数也合法。业务阶段必须校验显式传参、编码格式和父级存在性（根0例外），查询 t_area.parent_code 相等的直属子级，按 area_code 排序；区县叶节点返回空列表。演示版仅返回上方根级示例。

## 3. 货主名称列表（条件＋分页）

`GET /data-selection/shipper/query-all?keyword=&pageIndex=1&pageSize=20`

| 参数 | 类型 | 必填 | 默认/文档示例 | 含义 |
|---|---|---|---|---|
| keyword | string | 否 | 空字符串 | 前期方案约定全称或简称包含匹配 |
| pageIndex | uint64 | 否 | 1 | 页码，从1开始 |
| pageSize | uint64 | 否 | 20 | 每页条数，业务阶段校验1～100 |

Query：ShipperNameQuery 继承 PageQuery；返回：ShipperNamePageJsonVO → ShipperNamePageDTO 继承 PageDTO；每行 ShipperNameDTO。

```json
{"code":10000,"message":"success","data":{"pageIndex":1,"pageSize":20,"total":1,"pages":1,"rows":[{"shipperId":"1001","consignor":"演示物流有限公司","shortName":"演示物流"}]}}
```

字段对应 t_shipper.shipper_id、consignor、short_name。企业ID不开放为查询参数，未来必须从经验证的登录身份取得企业范围，并服务端强制限制。前期方案约定未删除、启用、审核通过，关键字去空格，全称或简称包含匹配，按 shipper_id 排序。审核通过的数值需复用明确枚举，不能猜测。

业务阶段须验证非法页码、每页上限、真实总数、越界空页、SQL参数绑定和企业隔离。当前演示没有实现这些业务能力。

## 模型与代码位置

- `controller/dataSelection/DataSelectionController_Zone.h/.cpp`：接口元数据和当前阶段空实现；带负责人后缀，避免合并覆盖；文档模式返回固定样例。
- `controller/Router.cpp`：ROUTER_SIMPLE_BIND 注册。
- `domain/query/dataSelection/`：字典分类ID、地区父级和货主条件分页查询。
- `domain/dto/dataSelection/`：字典项、地区、货主及货主分页 DTO。
- `domain/vo/dataSelection/DataSelectionVO.h`：统一结果包装及文档响应样例。
- `zh-dict.yaml`：中文接口说明及字段说明。

本次不创建无实际用途的 DO、Service、DAO。后续业务工单再实现对应调用链。

## 验收与后续

先验收本地编译、Swagger三条GET接口、参数/响应样例和模型、有效JWT访问与无JWT拒绝。原始 OpenAPI 可从 `/api-docs/oas-3.0.0.json` 获取。业务查询、参考系统完整部署、网关联调、远端代码推送与工单提交不属于已经完成的本地接口演示。

## 复现文档demo

在已有框架依赖的Windows x64 MSVC开发环境中，从仓库的`tms-cpp`目录执行：

```powershell
cmake -S . -B out/build/interface-doc -G Ninja -DCMAKE_BUILD_TYPE=Debug -D_RELEASE_DOC_=ON -DUSE_XLNT=OFF -DUSE_DFS=OFF -DUSE_REDIS=OFF -DUSE_ROCKETMQ=OFF -DUSE_MONGO=OFF -DUSE_PDF=OFF
cmake --build out/build/interface-doc --target tms-c1-common --parallel 2
cd out/build/interface-doc/tms-c1-common
.\tms-c1-common.exe sp=8095
```

需先启用MSVC x64编译环境，并让CMake、Ninja可用。`oatpp.lib`等第三方库按框架安装说明放到对应lib目录；该库在现有仓库忽略规则中，不在本次业务源码提交内。运行目录必须为exe所在目录，以便读取`public.pem`、`zh-dict.yaml`、`conf`和Swagger资源。

本机VS Code工作区已配置等效的Build任务和启动任务，无需手动重输上述命令。`_RELEASE_DOC_`是框架现有文档模式，仅在此模式下本次接口返回固定演示数据，普通构建尚无业务实现。Swagger文档可直接打开；实际Execute需使用与模块公钥匹配的有效JWT。
