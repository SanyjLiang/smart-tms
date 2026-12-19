# Dashboard 组件集

本目录用于承载 Dashboard 首页的可复用子组件与共享类型定义。

## 目录结构
- [StatCard](./StatCard.md)：顶部核心指标卡片
- [FeatureGrid](./FeatureGrid.md)：常用功能入口网格（即文档中的 `QuickActionGrid`）
- [NoticeList](./NoticeList.md)：卡片式列表区块（公告 / 通知 / 待办事项）
- [QrCodeCard](./QrCodeCard.md)：二维码卡片（移动端 / 微信号）
- [ProjectInfo](./ProjectInfo.md)：项目信息展示
- [SystemTimeline](./SystemTimeline.md)：系统动态时间轴
- [ResourceMonitor](./ResourceMonitor.md)：资源监控条
- [type.ts](./type.ts)：共享数据模型（StatCardItem/ResourceItem/Activity/FeatureItem/StatCardVariant/FeatureShape/QrCodeItem 等）

## 引用方式
```ts
import StatCard from '@/components/dashboard/StatCard.vue'
import FeatureGrid from '@/components/dashboard/FeatureGrid.vue'
import NoticeList from '@/components/dashboard/NoticeList.vue'
import QrCodeCard from '@/components/dashboard/QrCodeCard.vue'
import ProjectInfo from '@/components/dashboard/ProjectInfo.vue'
import SystemTimeline from '@/components/dashboard/SystemTimeline.vue'
import ResourceMonitor from '@/components/dashboard/ResourceMonitor.vue'
```

## 与首页的配合
首页页面（`src/views/dashboard/Dashboard.vue`）负责取数与组装，组件本身只负责展示：

- `StatCard` 用 `variant="gradient"` 呈现原型图 01 的实色大卡片
- `FeatureGrid` 用 `shape="circle"` + `columns="8"` 呈现原型图 01 的「我的应用」
- `NoticeList` 通过 `title` / `action-text` 复用为「公告」「通知」「待办事项」三个区块
