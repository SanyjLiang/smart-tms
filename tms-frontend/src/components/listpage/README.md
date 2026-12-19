# 管理端列表与表格（BGPC-10）

开发模式下打开 `/sample/listpage`，或进入「示例效果演示页 → 管理端列表与表格」。四个场景都使用同一个 ListPage 和本地演示数据，不依赖后端登录。启动方式见管理端 README。

| 验证页面 | 操作 | 预期 |
| --- | --- | --- |
| 货主列表 | 翻到第 2 页，输入 HZ1007，查询，然后重置 | 查询与重置都回到第 1 页；查询只有一条，重置恢复 36 条 |
| 车辆列表 | 用车牌号表头筛选；打开列设置，隐藏或上移一列；刷新页面 | 筛选只显示匹配车辆；同一用户再次进入车辆场景保留列设置，可恢复默认 |
| 油卡列表 | 选择「已停用」；跨页勾选两条，再取消一条；点「查看已选」 | 标签数量与结果一致，只有未取消的记录保留；主动刷新或更换筛选条件后清空勾选，重复应用同一表头条件则保留 |
| 无分页报表 | 查看全部月份，按「销售一组」查询 | 没有分页控件或分页请求参数；从 12 行变成 6 行，合计按筛选结果更新 |

## 页面怎么接入

`ListPage` 接收 `tableId`、用于列偏好的 `userId`、稳定且唯一的 `rowKey`、`title`、`columns`、返回初始查询值的 `defaults()` 和异步 `load(query)`。用户标识请传业务用户 ID，不要传令牌；未传时不写浏览器存储。按需传 `fields`（复用 MySearch 配置）、`tabs`、`selectable`；报表传 `:paginated="false"`。切换到另一类列表时使用不同的组件 key，使查询条件和选择状态独立。

`load` 接收已提交的 `filters`、表头条件 `headers`、业务页签值 `status` 和可选的 `pageIndex/pageSize`，返回 `{ rows, total }`。页面将这些值转换成实际接口参数。首次进入、查询、重置、刷新和翻页都由 useTablePage 统一请求；页面无需另外 watch 查询参数或在挂载时再次请求。加载失败保留原条件，可点「重试」；刷新发现当前页已不存在时会再请求最后一个有效页。

- `filters`、`tabs` 插槽可替换默认搜索栏和页签；`actions` 提供勾选记录及刷新方法，业务负责按钮权限。
- `cell` 提供 column、row、index，支持状态标签等自定义展示；`empty` 替换空态；`summary` 提供当前 rows 和全部匹配记录数 total，跨页汇总由业务接口提供。
- 列的 `filter` 支持文本（回车应用、清除取消）、下拉选项和数值区间（可只填一端）。StatusTabs 支持可选数量；StatusTag 使用页面提供的 value、label、color，未知值保留原编码。
- 列设置按用户和表格保留可见性与顺序；业务新增列自动补在末尾，未传用户 ID 时仍保留当前表格的会话设置。隐藏带条件的列会移除该列筛选并重新查询，其余筛选保持不变。分页由原有 MyTable 承载，兼容旧示例的 page-change 事件；MySearch 增加 reset 事件，保留 do-search 和 model-change。

可运行的接入例子见 `src/views/sample/listpage/Index.vue`，场景字段及查询适配见同目录 `scenarios.ts`。运行专项测试：`pnpm test:unit run tests/listpage`。
