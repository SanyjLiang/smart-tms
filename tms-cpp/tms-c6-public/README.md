# 公用接口模块

## 简介
这个是存放共用接口模块的文件

## 目录结构说明
> `tms-c6-public`
>
> > `conf` -- Windows平台需要的配置文件
> >
> > `controller` -- `MVC`中Controller实现，用于接收用户请求
> >
> > `service` -- 业务逻辑服务层
> >
> > `dao` -- 数据库访问层
> >
> > `domain`  -- 领域模型实体
> >
> > `CMakeLists.txt` -- `Cmake`跨平台编译配置文件
> >
> > `Macros.h` -- 通用宏定义
> >
> > `ServerInfo.h` -- 服务器信息缓存单例
> >
> > `stdafx.h` -- 预编译标头文件
> >
> > `main.cpp` -- 程序入口
> >
> > `public.pem` -- `RSA`公钥
> >
> > `zh-dict.yaml` -- 中文词典配置
> >
> > `docker-compose.yml` -- Docker服务编排配置
> >
> > `Dockerfile` -- Docker镜像构建配置

## 各层命名规范

- `Controller/Service/DAO` 层方法命名规约
  - 获取单个对象的方法用 `query/get/select` 做前缀。
  - 获取多个对象的方法用 `query/list/select` 做前缀。
  - 获取统计值的方法用 `count/count/count` 做前缀。
  - 插入的方法用 `add/save/insert` 做前缀。
  - 删除的方法用 `remove/remove/delete` 做前缀。
  - 修改的方法用 `modify/update/update` 做前缀。
  - `Controller`执行逻辑处理方法使用`exec`作前缀。
    - 如接口端点方法名称为`queryByName`，对应的执行方法名则为`execQueryByName`。
  - `API`请求路径命名，前缀（如：功能模块名称）+ 功能名称（多个单词使用-连接），比如下面的示例：
    - `/sys/query-by-name`、`/user/add-user`、`/user/modify-password`。
- 领域模型命名规约
  - DO：`xxxDO`，`xxx` 即为数据表名。
  - DTO：`xxxDTO`，`xxx` 为业务领域相关的名称。
  - Query：`xxxQuery`，`xxx`为业务领域相关的名称。
  - VO：`xxxVO`，`xxx` 一般为网页名称。
  - `POJO` 是 `DO/DTO/BO/VO/Query` 的统称，禁止命名成 `xxxPOJO`。

## 前后端交互接口（任务 03）

启动 `tms-c6-public` 后访问 `http://localhost:8090/swagger/ui`（使用 `sp` 参数时替换端口）。Swagger 提供请求参数、响应模型和可直接试调的示例。三个接口沿用项目的 Bearer 鉴权，响应使用 `code`、`message`、`data` 结构。

| 功能 | 请求 | 参数默认值或示例 |
| --- | --- | --- |
| 获取装/卸货 | `GET /waybill/voucher/detail` | `waybillVoucherId` 必填，为记录 ID，不是运单 ID；自测示例 `9001`，缺省不查询任何记录 |
| 获取司机名称列表 | `GET /common/driver/names` | `keyword=""`、`pageIndex=1`、`pageSize=10`；按司机姓名或手机号搜索 |
| 获取车队名称列表 | `GET /common/fleet/names` | `keyword=""`、`pageIndex=1`、`pageSize=10`；按车队名称或车队长姓名搜索 |

- **运单 → 装/卸货记录**：用记录 ID 请求明细，回显装/卸货类型、附件、位置、经纬度、磅重和上传时间。凭证字段对齐 `t_waybill_voucher`；原型需要的 `pound_list_quantity`（磅重）目前没有对应数据库字段，数据来源待确认。参考图中的“状态”在原型和凭证表中均无对应字段，本次不定义状态或枚举。
- **业务表单 → 司机/车队选择**：响应 `data` 包含 `pageIndex`、`pageSize`、`total`、`pages` 和 `rows`。司机行回填 `driver_id`、`driver_name`（来自 `t_driver`）；车队行回填 `fleet_id`、`fleet_name`（来自 `t_fleet`）。选择接口不修改运单。
- **阶段边界**：此分支返回固定 Swagger 示例，不执行真实记录查询、筛选、分页或数据权限过滤。业务阶段再实现可见范围、无记录处理及空列表返回。

自测可使用 CMake 选项 `-D_RELEASE_DOC_=ON` 跳过数据库连接初始化；在 Visual Studio 调试启动参数中传入 `sp=8090` 和 `du`、`dp`、`dn`、`dh`、`dP`，不要修改仓库 `conf`。Swagger 的 `Authorize` 使用当前服务公钥可验证的 JWT。