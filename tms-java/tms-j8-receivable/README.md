# tms-j8-receivable

财务应收服务 · 端口 10203 · 路径前缀 `/receivable` · 服务名 `RECEIVABLE`

---

# 一、怎么跑起来（4 步）

## ① Nacos 加配置

浏览器打开 Nacos 控制台 → 配置管理 → 命名空间 `tms-dev` → 编辑 `system.yaml`

在 `sp:` 下面加一行，`sn:` 下面加一行：

```yaml
sp:
  receivable: 10203

sn:
  receivable: RECEIVABLE
```

发布。

## ② 编译

在 `tms-java` 目录下执行：

```bash
mvn clean install -pl tms-j8-receivable -am -DskipTests
```

看到 `BUILD SUCCESS` 再进行下一步。

## ③ 启动

IDEA 里运行 `ReceivableApplication`。

**启动成功的日志长这样：**

```
Tomcat started on port 10203 (http) with context path '/receivable'
Started ReceivableApplication in 8.123 seconds
```

## ④ 验证

浏览器打开：

```
http://localhost:10203/receivable/doc.html
```

**能打开 Knife4j 页面 = 跑起来了。**

---

# 二、报错对照表

| 报错 | 原因 | 解决 |
|---|---|---|
| `Could not resolve placeholder 'sp.receivable'` | 第①步没做 | 去 Nacos 的 `system.yaml` 加 `sp.receivable` |
| `Could not resolve placeholder 'sn.receivable'` | 同上 | 加 `sn.receivable` |
| `Connection refused` + `8848` | Nacos 没启动 | 先启动 Nacos（`startup.cmd -m standalone`） |
| `No MyBatis mapper was found in '...mapper' package` | Mapper 扫描未生效 | 检查 `MyBatisInit` 和模块构建产物 |
| `ClassNotFoundException: com.zeroone.star...` | 第②步没做或失败 | 重新执行 ② |
| `Failed to configure a DataSource: 'url' attribute is not specified` | Nacos 的 `data-source.yaml` 没读到（namespace 不对 / 配置没发布） | 检查 Nacos `tms-dev` 命名空间里的 `data-source.yaml` |
| `No spring.config.import property has been defined` | `tms-common` 没构建，或 nacos-config 依赖没生效 | 先跑 `mvn -pl tms-common -am install` |
| `Port 10203 was already in use` | 端口被占 | 换端口或杀掉占用进程 |

---

# 三、这个模块要写什么

见各包的 `README.md`：

| 包 | 位置 | 类数 |
|---|---|---|
| DTO | `tms-domain/.../dto/j8/receivable/README.md` | 9 |
| Query | `tms-domain/.../query/j8/receivable/README.md` | 5 |
| VO | `tms-domain/.../vo/j8/receivable/README.md` | 8 |
| Apis | `tms-apis/.../j8/receivable/README.md` | 4 |
| Controller | 本模块 `src/.../controller/README.md` | 4 |

---

# 四、模块信息

| 项 | 值 |
|---|---|
| artifactId | `tms-j8-receivable` |
| 启动类 | `com.zeroone.star.j8.receivable.ReceivableApplication` |
| 包名 | `com.zeroone.star.j8.receivable` |
| 端口 | `${sp.receivable}` = 10203 |
| 服务名 | `${sn.receivable}` = `RECEIVABLE` |
| 上下文路径 | `/receivable` |
| 接口数 | 20（提交核算 3、应收核算 7、申请开票 4、应收核销 6） |

---

# 五、涉及的表

- `t_receive_order`（收款单）
- `t_receive_order_verification`（核销记录）
- `t_receive_order_waybill`（收款单-运单明细）
- `t_receive_order_invoice`（开票信息）
- `t_receive_order_mail_address`（邮寄信息）
- `t_waybill_receive_cost`（运单应收费用）

表结构查 `documents/02、项目需求/数据库/zo_tms.sql`

## 应收核算

已有数据库升级时执行 [收款单作废字段迁移](../../documents/02、项目需求/数据库/zo_tms_patch_receivable_void.sql)。新建数据库时，`zo_tms.sql` 已包含该字段。

- `GET /receivable/receive-order/query-page` 使用 `pageIndex` 和 `pageSize` 分页。可按账单月份 `businessMonth`（`yyyy-MM`）筛选。传 `deletedFlag=1` 可查询作废收款单。
- `GET /receivable/receive-order/detail` 传 `receiveOrderId`，返回收款单及关联运单费用、开票、邮寄和核销记录。
- `PUT /receivable/receive-order/confirm` 确认待核算收款单。核算凭证保存在详情的 `checkAttachment` 字段。
- `DELETE /receivable/receive-order/void` 作废待核算且未开票、未核销的收款单。保留主单及作废原因，并退回可重新提交的运单。

在专用 MySQL 8.4 测试库中加载 `zo_tms.sql` 和 `zo_tms_init_rbac.sql` 后，可在 `tms-java` 目录运行接口集成测试。测试会在该库插入和清理数据，并临时添加一个用于验证事务回滚的约束。

```sh
mvn -s settings.xml -Dmaven.repo.local="$HOME/.m2/repository" \
  -pl tms-j8-receivable -am test -DskipTests=false \
  -Droc.test.jdbc-url="$ROC_TEST_JDBC_URL" \
  -Droc.test.jdbc-user="$ROC_TEST_DB_USER" \
  -Droc.test.jdbc-password="$ROC_TEST_DB_PASSWORD"
```
