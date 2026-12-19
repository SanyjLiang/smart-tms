# tms-j8-transitcost

在途费用服务 · 端口 10202 · 路径前缀 `/transitcost` · 服务名 `TRANSIT_COST`

---

# 一、怎么跑起来（4 步）

## ① Nacos 加配置

浏览器打开 Nacos 控制台 → 配置管理 → 命名空间 `tms-dev` → 编辑 `system.yaml`

在 `sp:` 下面加一行，`sn:` 下面加一行：

```yaml
sp:
  transitcost: 10202

sn:
  transitcost: TRANSIT_COST
```

发布。

## ② 编译

在 `tms-java` 目录下执行：

```bash
mvn clean install -pl tms-j8-transitcost -am -DskipTests
```

看到 `BUILD SUCCESS` 再进行下一步。

## ③ 启动

IDEA 里运行 `TransitcostApplication`。

**启动成功的日志长这样：**

```
Tomcat started on port 10202 (http) with context path '/transitcost'
Started TransitcostApplication in 8.123 seconds
```

## ④ 验证

浏览器打开：

```
http://localhost:10202/transitcost/doc.html
```

**能打开 Knife4j 页面 = 跑起来了。**

---

# 二、报错对照表

| 报错 | 原因 | 解决 |
|---|---|---|
| `Could not resolve placeholder 'sp.transitcost'` | 第①步没做 | 去 Nacos 的 `system.yaml` 加 `sp.transitcost` |
| `Could not resolve placeholder 'sn.transitcost'` | 同上 | 加 `sn.transitcost` |
| `Connection refused` + `8848` | Nacos 没启动 | 先启动 Nacos（`startup.cmd -m standalone`） |
| `No MyBatis mapper was found in '...mapper' package` | 正常现象 | **忽略**，现在还没有 mapper 包 |
| `ClassNotFoundException: com.zeroone.star...` | 第②步没做或失败 | 重新执行 ② |
| `Failed to configure a DataSource: 'url' attribute is not specified` | Nacos 的 `data-source.yaml` 没读到（namespace 不对 / 配置没发布） | 检查 Nacos `tms-dev` 命名空间里的 `data-source.yaml` |
| `No spring.config.import property has been defined` | `tms-common` 没构建，或 nacos-config 依赖没生效 | 先跑 `mvn -pl tms-common -am install` |
| `Port 10202 was already in use` | 端口被占 | 换端口或杀掉占用进程 |

---

# 三、这个模块要写什么

见各包的 `README.md`：

| 包 | 位置 | 类数 |
|---|---|---|
| DTO | `tms-domain/.../dto/j8/transitcost/README.md` | 7 |
| Query | `tms-domain/.../query/j8/transitcost/README.md` | 5 |
| VO | `tms-domain/.../vo/j8/transitcost/README.md` | 7 |
| Apis | `tms-apis/.../j8/transitcost/README.md` | 5 |
| Controller | 本模块 `src/.../controller/README.md` | 5 |

---

# 四、模块信息

| 项 | 值 |
|---|---|
| artifactId | `tms-j8-transitcost` |
| 启动类 | `com.zeroone.star.j8.transitcost.TransitcostApplication` |
| 包名 | `com.zeroone.star.j8.transitcost` |
| 端口 | `${sp.transitcost}` = 10202 |
| 服务名 | `${sn.transitcost}` = `TRANSIT_COST` |
| 上下文路径 | `/transitcost` |
| 接口数 | 23（费用科目 5、工资填报 5、费用审核 7、费用日报 4、费用周报 2） |
