# 订单模块路由说明

> 位置：`src/router/main/order/index.ts`
> 生效方式：`src/router/main/index.ts` 用 `import.meta.glob('./**/index.ts')` 自动把子目录路由并入 `/home` 的 `children`，**不用改总路由文件**。

## 1. 现有路由

| 地址 | name | meta.label | 组件 | 说明 |
| --- | --- | --- | --- | --- |
| `/order` | — | — | — | 纯重定向到 `/order/list` |
| `/order/list` | `OrderList` | 订单列表 | `views/order/OrderList.vue` | 真实列表页（本机数据源） |
| `/order/add`（别名 `/order/create`、`/order/operate`） | `OrderCreate` | 新增订单 | `views/order/OrderFormPage.vue` | 新增模式 |
| `/order/edit/:orderId` | `OrderEdit` | 编辑订单 | `views/order/OrderFormPage.vue` | 与新增同一组件，靠 props 回填 |
| `/order/detail` | `OrderDetail` | 订单详情 | `views/order/OrderDetail.vue` | 订单号用 `?orderId=` 传，支持 `&assign=1` 自动开调度弹窗 |

> `OrderFormPage.vue` 是薄壳：从 `order-store` 按 `orderId` 取单，把 `initial`（payload）、`editId`、`shipperName` 传给 `views/order/create/Index.vue`，并拦截 `status !== 50` 的订单。
> `Index.vue` 内部用 `route.name === 'OrderEdit'` 判断编辑态，提交走 `updateOrder`（`order-store`），新增走 `POST /order/add-order`。

**注意**：`/order/create` 现在是 `/order/add` 的别名，跳转时用 `{ name: 'OrderCreate' }`，不要依赖 `/order/create` 这个字面路径。

## 2. 新增一个订单页面（如新的报表页）

1. 在 `src/views/order/<页面>.vue` 建页面（现有页面都是平铺在 `views/order/` 下，不再建子目录）；
2. 在 `src/router/main/order/index.ts` 的数组里追加一条：

```ts
{
  path: '/order/waybill-report',
  name: 'OrderWaybillReport',
  meta: {
    label: '订单报表'
  },
  component: () => import('@/views/order/OrderWaybillReport.vue')
}
```

3. 跑类型检查，确认 `vue-tsc` 通过即可。

## 3. 约定（照抄就不会错）

- **path 写绝对路径**：现有子路由（`sysmanage` 的 `/un-1`）都是绝对写法，不要写相对 `'detail'`；
- **name 唯一且稳定**：页面跳转统一用 `router.push({ name: 'OrderList' })`，不要硬编码字符串 path；
- **meta.label 必填**：`tabStore.syncFromRoute` 靠它生成标签页标题与面包屑；
- **需要缓存的页面加 `meta.keepAlive: true`**，并保证组件 `name` 与路由 name 一致，否则 `KeepAlive` 不生效；
- **不要在路由里写业务请求**：数据加载放页面 `onMounted`，守卫只做登录与菜单加载。

## 4. 登录与菜单

- 全局守卫（`src/router/index.ts`）要求 token，未登录会跳到登录页并提示；DEV 下只有包含 `sample` 的路径放行；
- 侧边菜单来自后端 `GET /login/get-menus`，前端不维护菜单表。联调时让后端把菜单 href 配成 `/order/list`、`/order/create` 即可；
- 本地没有后端账号时，调页面用 `/sample/order-create`（预览页，只接事件不跳转）。
