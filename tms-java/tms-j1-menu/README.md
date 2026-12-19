# 菜单管理服务

`tms-j1-menu` 提供菜单名称树、分页列表、详情、新增、修改和删除的接口文档。当前业务方法为占位实现。

| 项目 | 默认配置 |
| --- | --- |
| Java 版本 | 17 |
| 启动类 | `com.zeroone.star.j1.menu.J1MenuApplication` |
| 服务名 | `J1-MENU`（`sn.j1-menu`） |
| 端口 | `10203`（`sp.j1-menu`） |
| 上下文路径 | `/system-settings` |

## 本地运行

配置开发环境的 Nacos 后，运行 `J1MenuApplication`，打开 [Knife4j 接口文档](http://localhost:10203/system-settings/doc.html)。