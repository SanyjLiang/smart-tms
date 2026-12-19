# ExportAction

## 组件说明
统一导出按钮，负责重复点击保护、加载状态、Blob 下载和错误反馈。导出请求及筛选条件由业务页面提供。

## Props
| 参数 | 类型 | 默认值 | 说明 |
|---|---|---|---|
| exportFn | `ExportFunction` | 必填 | 导出方法 |
| params | `Record<string, any>` | - | 当前查询条件 |
| filename | `string` | `导出数据.xlsx` | 默认文件名 |
| type | Element Plus 按钮类型 | `default` | 按钮类型 |
| plain | `boolean` | `false` | 朴素按钮 |
| disabled | `boolean` | `false` | 是否禁用 |

## 使用示例
```vue
<ExportAction :params="queryParams" filename="订单列表.xlsx" :export-fn="exportOrders">
  导出订单
</ExportAction>
```

```ts
async function exportOrders(params?: Record<string, any>): Promise<Blob> {
  const response = await request.get('/order/export', { params, responseType: 'blob' })
  return response.data
}
```

## 类型
本目录 `type.ts` 定义 `ExportResponse` 和 `ExportFunction`。

## 事件
`success` 返回文件名；`error` 返回异常对象。

## 注意事项
当前筛选条件由页面通过 `params` 传入。若文件名从 `Content-Disposition` 获取，请在 API 层解析后返回 `{ blob, filename }`。
