# FeatureGrid 常用功能组件

展示 Dashboard 中的快捷功能入口网格。

> 命名说明：《零壹 TMS 前端公共组件最终整合版》中首页组件组的 `QuickActionGrid` 即本组件，
> 为避免破坏已有的全局组件名，这里保留 `FeatureGrid` 文件名，通过 `shape="circle"` + `columns`
> 达成原型图 01 的圆形图标效果。

## 特性
- **响应式网格**：自动对齐的功能图标展示，列数可配。
- **浮入动画**：支持交错的向上浮入入场效果。
- **悬停反馈**：鼠标悬停时有向上浮动和投影加深效果。
- **两种形状**：`shape` 为 `square` 时是方形图标，为 `circle` 时是圆形图标。
- **标题可配**：标题文案、标题图标、标题右侧操作按钮都可配置。

## 类型
- `items` 使用的模型为 [FeatureItem](./type.ts)
- `shape` 使用的模型为 [FeatureShape](./type.ts)

## Props
| 参数 | 说明 | 类型 | 默认值 |
| --- | --- | --- | --- |
| items | 功能项列表 | FeatureItem[] | - |
| delayOffset | 初始动画延迟 (ms) | number | 100 |
| delayStep | 各项之间的动画步长 (ms) | number | 30 |
| columns | 网格列数 | number | 4 |
| shape | 图标形状 | FeatureShape | 'square' |
| showDesc | 是否显示功能描述 | boolean | true |
| title | 卡片标题 | string | '常用功能' |
| titleIcon | 标题前的方形图标 | any | - |
| showTitleAction | 是否显示标题右侧的「管理快捷入口」按钮 | boolean | true |

## Events
| 事件 | 说明 | 参数 |
| --- | --- | --- |
| select | 点击某个快捷入口 | FeatureItem |
| manage | 点击「管理快捷入口」 | - |

## 使用示例
```vue
<template>
  <!-- 默认样式 -->
  <FeatureGrid :items="quickLinks" />
  <!-- 原型图 01 的「我的应用」样式 -->
  <FeatureGrid
    :items="quickLinks"
    :columns="8"
    shape="circle"
    :show-desc="false"
    title="我的应用"
    :title-icon="Grid"
    :show-title-action="false"
    @select="handleSelect"
  />
</template>

<script setup lang="ts">
import { Grid, PieChart } from '@element-plus/icons-vue'
import FeatureGrid from '@/components/dashboard/FeatureGrid.vue'
import type { FeatureItem } from '@/components/dashboard/type'

const quickLinks: FeatureItem[] = [
  { name: '报表统计', desc: '系统数据可视化分析', icon: PieChart, path: '/sample/echarts', bgColor: '#409eff' }
]

function handleSelect(item: FeatureItem) {
  router.push(item.path)
}
</script>
```
