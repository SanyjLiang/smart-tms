# 工程简介

J1 角色业务模块，提供角色相关的业务接口（Nacos 注册与配置、MyBatis-Plus + Druid 数据访问、OpenFeign + Sentinel 声明式服务调用、统一响应包装）。

# 模块信息

| 项目 | 值 |
| --- | --- |
| artifactId | `tms-j1-role` |
| 包名 | `com.zeroone.star.j1.role` |
| 主启动类 | `com.zeroone.star.j1.role.J1RoleApplication` |
| 上下文路径 | `/enterprise-office/role` |
| 端口占位 | `${sp.j1-role}`（默认映射 10205） |
| 服务名占位 | `${sn.j1-role}` |

# 延伸阅读

## `sentinel`配置参考

https://sentinelguard.io/zh-cn/docs/basic-api-resource-rule.html
