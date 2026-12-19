# PrintView

## 组件说明
提供独立打印容器。点击打印后仅保留当前 `PrintView` 内部内容，适合合同、订单详情、报表等打印场景。

## Props
| 参数 | 类型 | 默认值 | 说明 |
|---|---|---|---|
| disabled | `boolean` | `false` | 禁用打印按钮 |

## 使用示例
```vue
<PrintView>
  <h2>运输订单</h2>
  <div>订单编号：{{ order.orderNo }}</div>
  <div>承运司机：{{ order.driverName }}</div>
</PrintView>
```

## 插槽
- 默认插槽：打印内容。
- `action` 插槽：自定义打印按钮文字或内容。

## 样式说明
`.no-print` 区域不会被打印。项目可在业务页面增加 `@media print` 样式，分别定义合同、订单和报表版式。
