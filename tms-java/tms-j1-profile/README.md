# 工程简介

J1 个人中心业务模块，提供个人中心相关的业务接口：权限刷新、个人信息查询/修改、换绑手机号验证码、修改密码（Nacos 注册与配置、MyBatis-Plus + Druid 数据访问、统一响应包装）。

# 模块信息

| 项目 | 值 |
| --- | --- |
| artifactId | `tms-j1-profile` |
| 包名 | `com.zeroone.star.j1.profile` |
| 主启动类 | `com.zeroone.star.j1.profile.J1ProfileApplication` |
| 上下文路径 | `/profile` |
| 端口占位 | `${sp.j1-profile}`（规划 10201，需在 Nacos `system.yaml` 配置） |
| 服务名占位 | `${sn.j1-profile}` |

# 接口清单

| 接口 | 方法 | 路径 |
| --- | --- | --- |
| 刷新当前用户权限 | PUT | `/profile/refresh-perms` |
| 查看个人信息 | GET | `/profile/mine` |
| 修改个人信息（换手机号需验证码） | PUT | `/profile/mine` |
| 获取更换手机号验证码 | PUT | `/profile/mine/phone/code` |
| 修改密码 | PUT | `/profile/mine/password` |

# 延伸阅读

## `MyBatis-Plus`配置参考

https://baomidou.com/

## `Nacos`配置参考

https://github.com/alibaba/spring-cloud-alibaba/blob/2025.0.x/spring-cloud-alibaba-examples/nacos-example/readme-zh.md
