# 工程简介

综合办公业务服务模块，负责综合办公相关业务接口的实现。

- 模块坐标：`com.zeroone.star:tms-j4-bizoffice`
- 主启动类：`com.zeroone.star.bizoffice.BizofficeApplication`
- 上下文路径：`/j4-bizoffice`
- 端口占位符：`sp.j4-bizoffice`（Nacos `system.yaml` 中配置，当前为 10201）
- 服务名占位符：`sn.j4-bizoffice`（Nacos `system.yaml` 中配置，当前为 `J4-BIZOFFICE`）

# 包结构

`controller`、`service`、`mapper`、`dao`、`entity` 全部按「功能模块路径」分目录，模块路径与
`tms-domain` 中同一功能的 `{dto|vo|query}.j4.bizoffice.<模块路径>` 一致，按功能即可横向对照
接口实现、服务、数据访问和实体。

模块路径取值：`costapply`、`enterprise.bank`、`enterprise.baseinfo`、
`enterprise.businesssetting`、`enterprise.flowconfig`、`enterprise.invoice`、`flow`、`notice`、
`performance`、`pic`。

以费用申请（`costapply`）为例：

| 层 | 位置 |
| --- | --- |
| Controller | `controller.costapply.CostApplyController` |
| Service 接口 | `service.costapply.CostApplyService` |
| Service 实现 | `service.costapply.impl.CostApplyServiceImpl` |
| Mapper | `mapper.costapply.OaCostApplyMapper`、`OaCostApplyItemMapper` |
| DO | `entity.costapply.OaCostApplyDO`、`OaCostApplyItemDO` |

约定说明：

- Service 接口放 `service.<模块路径>`，实现放 `service.<模块路径>.impl`，一个模块的接口与实现紧挨在一起。
- `I{Name}Service` 命名仅保留给 MyBatis-Plus 的 `IService` 子接口；普通业务服务直接用 `{Name}Service`。
- `Ms{Name}Mapper` 是 DTO/DO/VO 转换组件（不是 MyBatis Mapper），跟随所属模块放在 `service.<模块路径>.impl`。
- 跨模块复用的服务放在所属域根目录，如 `service.enterprise.EnterpriseAccessService`（企业访问校验）；
  审批数据访问在 `dao.flow.ApprovalDao`，审批业务服务在 `service.flow`。
- DO 类名统一按根 `README.md` 规约写成 `xxxDO`（`t_oa_cost_apply` → `OaCostApplyDO`），不要用 `Do`；
  包名一律小写（`entity.enterprise.baseinfo`，不要写 `baseInfo`）。
- `MyBatisInit` 的 `@MapperScan("com.zeroone.star.bizoffice.mapper")` 覆盖全部子包，新增 mapper 子包无需改配置；
  Mapper XML 的 `namespace` 要与 Mapper 的全限定名同步修改。

后续新建的 DO 按此约定落位：`entity.enterprise.baseinfo`（OaEnterpriseDO）。

# 延伸阅读

## 接口实现参考

`tms-apis` 中 `com.zeroone.star.project.j4.bizoffice` 下的接口由本模块实现。
