# StatCard 统计卡片组件

用于展示 Dashboard 顶部的核心指标数据，支持数字滚动动画和趋势显示。

## 特性
- **数字动画**：支持从 0 开始的增长动画。
- **趋势显示**：支持上升/下降趋势标签。
- **自定义图标**：支持 Element Plus 图标及其背景色自定义。
- **入场动画**：支持交错淡入效果。
- **两种外观**：`variant` 为 `default` 时是白底卡片，为 `gradient` 时是实色渐变大卡片
  （白色图标 + 大号白色数字 + 隐藏趋势条），对应原型图 01 的「数字概览」样式。

## 类型
- `trendType` 使用的模型为 [TrendType](./type.ts)
- `variant` 使用的模型为 [StatCardVariant](./type.ts)

## Props
| 参数 | 说明 | 类型 | 默认值 |
| --- | --- | --- | --- |
| label | 指标名称 | string | - |
| value | 目标数值 | number | - |
| displayValue | 当前显示数值（用于动画） | number | - |
| unit | 数值单位 | string | '' |
| trendValue | 趋势百分比 | string | - |
| trendType | 趋势类型 | TrendType | - |
| icon | 图标组件 | any | - |
| color | 图标颜色；渐变样式下作为渐变主色 | string | - |
| bgColor | 图标背景色 | string | - |
| delay | 入场动画延迟 (ms) | number | 0 |
| variant | 卡片外观样式 | StatCardVariant | 'default' |
| precision | 数值精度；不传时沿用历史规则（系统负载保留 1 位，其余取整） | number | - |

## 使用示例
```vue
<!-- 默认的白底样式 -->
<StatCard
  label="在线用户"
  :value="1284"
  :display-value="displayValue"
  trend-value="12%"
  trend-type="up"
  :icon="User"
  color="#409eff"
  bg-color="#ecf5ff"
  :delay="100"
/>

<!-- 渐变大卡片样式（原型图 01 的数字概览） -->
<StatCard
  label="司机"
  :value="128"
  :display-value="displayValue"
  trend-value="0%"
  trend-type="up"
  :icon="User"
  color="#409eff"
  bg-color="#ecf5ff"
  variant="gradient"
/>
```
