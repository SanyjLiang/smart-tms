# 订单列表（占位页）交接说明

> 给：负责订单列表 / 管理端主页面的同学
> 位置：`src/views/order/list/Index.vue`　路由：`/order/list`（name `OrderList`）
> 结论：**这个文件可以整页替换，不用改路由、不用改新建页。**

## 1. 现在是什么状态

- 这是占位页，只为证明「新建订单 → 保存 → 回到列表」的闭环能跑通；
- 数据来自 `localStorage['tms:mock:order-create']`，是新建页 mock 落库时写进去的；
- 没有查询条件、分页、状态流转、详情、分配司机——这些都属于订单列表的正式范围。

## 2. 你只需要改 3 个地方

| 步骤 | 文件 | 做什么 |
| --- | --- | --- |
| ① 加接口 | `src/apis/order/index.ts` | 新增 `queryOrderPage(query)`，请求 `POST /order/page/query` |
| ② 换数据源 | `src/views/order/list/Index.vue` | `loadRows()` 改成调 ①，补 `loading / total / pageIndex / pageSize` |
| ③ 换列 | 同上 | 按第 4 节字段映射表替换 `el-table-column`，加查询表单和分页 |

路由 `/order/list`、`name: 'OrderList'`、新建按钮的 `router.push({ name: 'OrderCreate' })` **不要改名**，否则新建/编辑页保存后的跳转会断。

### 2.1 两个必须保留的交互约定

1. **`onActivated(loadRows)` 不能删**：列表页被 KeepAlive 缓存时，从新建/编辑页 `router.push` 回来不会重新触发 `onMounted`，只有 `onActivated` 能保证保存后列表刷新；
2. **行内「编辑」入口**：占位页操作列已加 `router.push({ name: 'OrderEdit', params: { orderId } })`，正式列表替换时保留这个跳转（编辑页复用新建表单）。

## 3. 接口契约（来自《java.md》J9/订单管理，15086 行）

`POST /order/page/query`，body 常用字段（全部可选，按需传）：

```json
{
  "pageIndex": 1,
  "pageSize": 10,
  "keywords": "木材",
  "orderNo": "TDD202611200001",
  "shipperId": 1001,
  "shipperContact": "李四",
  "businessTypeCode": 1002998,
  "status": 50,
  "startTime": "2026-11-20",
  "endTime": "2026-11-20"
}
```

返回 `PageDTO<OrderPageVO>`，同时给 `rows` 和 `list`，**前端统一用 `rows`**：

```json
{
  "code": 10000,
  "data": {
    "pageIndex": 1, "pageSize": 10, "total": 100000, "pages": 100,
    "rows": [{
      "orderId": 190001, "orderNo": "TDD202611200001",
      "shipperId": 1001, "consignor": "易运科技有限公司", "shortName": "易运科技",
      "scheduleName": "张三", "managerName": "李四",
      "businessTypeCode": 1002998, "status": 50,
      "loadTime": "2026-11-20T08:00:00Z", "unloadTime": "2026-11-20T18:00:00Z",
      "createTime": "2026-11-20T09:00:00Z",
      "containerLocation": "郑州物流园", "placingLocation": "郑州物流园",
      "unloadingLocation": "西安仓库", "returnContainerLocation": "西安陆港"
    }]
  }
}
```

接口函数照项目里已有写法（`useHttp` + `code === 10000` 校验），建议放在 `src/apis/order/index.ts`：

```ts
/**
 * 分页查询订单
 * POST /order/page/query
 */
export async function queryOrderPage(query: OrderPageQuery): Promise<PageDTO<OrderPageVO>> {
  const http = useHttp()
  const res = await http.post<PageDTO<OrderPageVO>>('/order/page/query', query, {
    showLoading: true
  })
  if (res.code !== 10000) throw new Error(res.message || '查询订单失败')
  return res.data as PageDTO<OrderPageVO>
}
```

`OrderPageQuery` / `OrderPageVO` 加到 `src/apis/order/type.ts`，字段名直接照接口文档抄，不要自己改写（后端 `t_order` 表字段与 DTO 同名）。

## 4. 占位列 → 正式字段映射表

| 现在的列 | 正式字段 | 说明 |
| --- | --- | --- |
| 订单编号 `orderNo` | `orderNo` | 直接可用 |
| 货主ID `shipperId` | `consignor` / `shortName` / `shipperId` | 列表更常展示货主名称，ID 可保留但不建议当主列 |
| 运输类型 `businessTypeCode` | `businessTypeCode` | 1002998 集装箱 / 1002996 普货，映射见 `@/apis/order/constants` 的 `TRANSPORT_TYPE` |
| 装货时间 `loadTime` | `loadTime` / `unloadTime` | 接口给 ISO 字符串，展示前用 `dayjs(...).format('YYYY-MM-DD HH:mm')` |
| 单趟应收 `singleTripReceiveAmount` | **接口列表无此字段** | 换成 `status`（订单状态）或删掉，别显示 0 误导人 |
| 保存时间 `createTime` | `createTime` | 同上，格式化后展示 |
| 操作「再建一单」 | 保留 + 追加 | 详情/分配/取消按原型补，详情建议预留 `/order/detail/:orderId` |

## 5. 页面改造最小示例

```ts
// 状态
const rows = ref<OrderPageVO[]>([])
const total = ref(0)
const pageIndex = ref(1)
const pageSize = ref(10)
const loading = ref(false)

// 加载：替换原来的 localStorage 读取
async function loadRows() {
  loading.value = true
  try {
    const res = await queryOrderPage({ pageIndex: pageIndex.value, pageSize: pageSize.value })
    rows.value = res.rows
    total.value = res.total
  } catch (err) {
    ElMessage.error((err as Error).message || '查询订单失败')
  } finally {
    loading.value = false
  }
}
```

模板上补 `<el-pagination>`，绑定 `total / pageIndex / pageSize`，`@current-change` 里改 `pageIndex` 再 `loadRows()`。

## 6. 和新建页的约定（不要动）

- 新建页保存成功后 `router.push({ name: 'OrderList' })`，所以 **name 不能改**；
- 新建页的 `saved` 事件带 `{ orderId, payload }`，payload 是完整 `OrderAddDTO`，需要做「保存后自动打开详情」时可直接用；
- `localStorage['tms:mock:order-create']` 只服务占位页，正式接口通了以后连 `loadRows` 里的读取一起删；
- 新建页的 `ORDER_API_MOCK` 开关在 `src/apis/order/index.ts`，切真实接口时后端 `/order/create` 必须已可用（文档标注当前为空实现）。

## 7. 菜单与权限

侧边菜单来自后端 `GET /login/get-menus`，前端不写死。菜单里看不到「订单列表」时，让后端把菜单 href 配成 `/order/list`，前端无需改代码。

## 8. 验收清单

1. 打开 `/order/list` 不再报 404，面包屑与标签页显示「订单列表」；
2. 新建页保存后自动回到本页，新订单出现在第一页（真实接口下看 `total` 是否 +1）；
3. 翻页、改每页条数、查询条件清空后都能重新加载；
4. `vue-tsc` 与 ESLint 通过：
   ```powershell
   .\node_modules\.bin\vue-tsc.cmd --build --force
   .\node_modules\.bin\eslint.cmd src\views\order\list src\apis\order
   ```

## 9. 容易踩的坑

- 返回里 `rows` 和 `list` 都在，只取一个，别两个都用导致重复渲染；
- `status` 是数字枚举，文案要跟后端确认，不要自己猜「50=已完成」；
- 时间字段可能是 ISO 带 `Z`，直接展示会很丑，统一格式化；
- 表格列多时给 `min-width` 而不是固定 `width`，否则窄屏挤成一团；
- 页面会被 `KeepAlive` 缓存（标签页机制），查询条件变更后记得手动 `loadRows()`，别指望重新挂载。
