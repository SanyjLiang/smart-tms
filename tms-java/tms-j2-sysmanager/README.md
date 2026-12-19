aaaa# tms-j2-sysmanager 模块

## 模块描述

系统管理服务模块（business 类型），提供完整的 CRUD 服务，集成 Nacos、MyBatis-Plus、Druid、MySQL。

## 模块信息

- **artifactId**：`tms-j2-sysmanager`
- **主启动类**：`com.zeroone.star.sysmanager.SysmanagerApplication`
- **上下文路径**：`/sysmanager`
- **端口变量**：`sp.sysmanager`
- **服务名变量**：`sn.sysmanager`
- **Docker 端口**：`10301`

## 菜单写接口

新增、修改、删除由 xuegong 实现。菜单树、分页列表、详情三个查询接口由搭档负责，本次未实现查询逻辑。

| 方法 | 路径（含服务上下文） | 参数 | 成功 data |
| --- | --- | --- | --- |
| POST | `/sysmanager/add-menu` | JSON `MenuAddDTO` | 新菜单 ID |
| PATCH | `/sysmanager/modify-menu` | JSON `MenuModifyDTO` | 修改的菜单 ID |
| DELETE | `/sysmanager/remove-menu/{menuId}` | 路径菜单 ID | 删除的菜单 ID |

修改接口已由 PUT 改为 PATCH，联调方需要同步请求方式。成功响应沿用 `JsonVO<Long>`，`code=10000`；参数错误为 `9995`，业务拒绝或数据操作失败为 `9999`，缺少有效当前用户为 `401`。这些值是响应体的业务码，沿用项目现有 HTTP 状态约定。

### 参数与业务约定

- 新增必传且不能为 null：`menuName`、`menuType`、`platformFlag`、`parentId`、`sort`、`frameFlag`、`cacheFlag`、`visibleFlag`、`disabledFlag`。`sort` 不额外限制为非负数；类型为 1～4，所有标记为 0/1。菜单可重名。
- 名称去除首尾空白后必须为 1～50 字符，依据原型限制。`path`、`component` 最长 255，`icon` 最长 100；两个权限 TEXT 字段按 UTF-8 最多 65535 字节校验。
- `parentId=0` 是顶级；其他父菜单必须存在且未删除，类型只能是目录或菜单，父子平台必须一致。禁止自身、后代作为父菜单。有未删除子菜单的节点不能变成按钮/外链，不能改成与子菜单不同的平台。
- 菜单 ID 由服务端生成；创建人、修改人从当前用户取得，时间和删除标记由服务端维护。接口依赖项目现有登录上下文，未新增菜单权限授权体系。
- `contextMenuId` 暂按可空字段存取；其跨菜单业务含义未确认，没有额外推断引用校验或删除联动。
- ID 契约沿用 int64。请求兼容十进制整数字符串，前端需保证大整数 ID 不被 JavaScript Number 舍入。

### PATCH 语义

`menuId` 必传且大于 0，至少提供一个可编辑字段。字段省略时保持原值；显式传值（包括 0）才修改；显式 null 仅能清空 `path`、`component`、`perms`、`permsIdentifier`、`icon`、`contextMenuId`。必填状态字段不能清空，合并后的菜单仍需通过完整业务校验。未知字段和创建人、删除标记等受保护字段不允许参与修改。

```json
{
  "menuId": "100",
  "menuName": "新的菜单名称",
  "component": null,
  "cacheFlag": 0
}
```

该请求只改名称、清空组件路径、关闭缓存；其余字段保持原值。可空文本传空字符串会保存为空字符串，和 null 区分。

### 删除与并发

目标不存在或已删除时拒绝操作。有未删除子菜单时拒绝删除；否则同一事务内只删除目标菜单的 `t_role_menu`、`t_employee_menu` 授权关系，再设置 `t_menu.deleted_flag=1` 并记录修改人、时间。任一步失败全部回滚，不删除角色、员工或其他菜单。

三个写方法在同一事务内按主键顺序 `SELECT ... FOR UPDATE` 读取有效菜单的四个结构字段，再校验和写入，防止并发移动成环及新增子菜单/删除父菜单产生孤儿节点。这是针对低频写入、规模有限的菜单配置表的保守方案：会锁定整棵有效菜单树，扫描成本随菜单数量增长。该保证要求其他修改菜单结构的代码遵守相同锁定约定。

### 自测

在 `tms-java` 目录执行（JDK 17）：

```shell
mvn -pl tms-j2-sysmanager -am test -DskipTests=false -Dtest=MenuWriteIntegrationTest -Dsurefire.failIfNoSpecifiedTests=false
```

测试使用真实 Controller、Service、MyBatis-Plus Mapper、事务管理器及 H2 MySQL 模式，只有登录上下文替换为测试用户。不需要启动 Nacos、Redis、FastDFS。覆盖字段校验、PATCH、逻辑删除、授权清理、故障回滚、并发冲突及 PATCH 文档模型；不代表完整服务启动、网关认证或前端联调验收。

也可事先建立独立的本机 MySQL 临时库，通过环境变量 `MENU_TEST_JDBC_URL`、`MENU_TEST_DB_USER`、`MENU_TEST_DB_PASSWORD` 运行同一套测试。URL 仅允许 `jdbc:mysql://127.0.0.1:3306/zo_tms_menu_test_<小写字母或数字>`（可附连接参数）。测试会重建该库的三张菜单相关表；禁止使用业务库。运行完成后由调用方删除临时库。`menu-schema.sql` 中用于验证回滚的 CHECK 约束仅用于测试，不部署到业务库。
