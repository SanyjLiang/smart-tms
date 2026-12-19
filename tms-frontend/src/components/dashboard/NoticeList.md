# NoticeList 卡片式列表区块

以卡片内列表的形式展示一组条目，用于首页的公告、通知、待办事项等区块。

## 特性
- **通用区块**：标题、数据、操作按钮文案都可以配置，公告 / 通知 / 待办事项共用同一个组件。
- **操作入口**：标题右侧提供文字按钮（公告、通知为「更多」，待办事项为「换一批」）。
- **未读标识**：未读条目标题使用主题色。
- **空状态**：没有数据时展示空状态插画与文案。
- **加载状态**：数据加载中展示加载提示。

## 类型
- `items` 使用的模型为 [NoticeItem](../../types/Notice.ts)

## Props
| 参数 | 说明 | 类型 | 默认值 |
| --- | --- | --- | --- |
| title | 区块标题 | string | '公告' |
| items | 列表数据 | NoticeItem[] | [] |
| actionText | 标题右侧操作按钮文案 | string | '更多' |
| showAction | 是否显示标题右侧的操作按钮 | boolean | true |
| loading | 是否正在加载 | boolean | false |
| emptyText | 空状态文案 | string | '暂无数据' |
| titleIcon | 标题前的方形图标 | any | - |

## Events
| 事件 | 说明 | 参数 |
| --- | --- | --- |
| more | 点击标题右侧的操作按钮 | - |
| item-click | 点击列表项 | NoticeItem |

## 使用示例
```vue
<template>
  <!-- 公告 -->
  <NoticeList title="公告" :items="announcements" :title-icon="Bell" @more="handleMore" />
  <!-- 待办事项 -->
  <NoticeList title="待办事项" :items="todos" action-text="换一批" @more="handleRefresh" />
</template>

<script setup lang="ts">
import { Bell } from '@element-plus/icons-vue'
import NoticeList from '@/components/dashboard/NoticeList.vue'
</script>
```
