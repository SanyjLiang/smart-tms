# PageTabs 页面标签栏

展示已打开的业务页面，支持切换与关闭。标签数据统一由标签页状态仓库维护。

## 特性
- **首页常驻**：首页始终作为第一个标签展示，不参与关闭。
- **切换即路由**：点击标签同步激活状态并跳转路由。
- **关闭联动**：关闭当前激活标签后，激活态自动落到左邻标签，没有左邻时回到首页。
- **批量关闭**：支持关闭全部、关闭左边、关闭右边。
- **状态持久化**：标签数据保存在本地存储，刷新页面后自动恢复。

## 数据来源
| 能力 | 来源 |
| --- | --- |
| 标签列表 | `useTabStore()` 的 `tabs` |
| 当前激活 | `useTabStore()` 的 `activeIndex` |
| 首页路径 | `useTabStore()` 的 `indexPath` |

## 页面缓存
路由 `meta.keepAlive` 为 `true` 的页面，其路由名称会被登记到标签页状态仓库的 `keepAliveNames`，
配合布局中的 `KeepAlive` 使用，切回标签页时页面状态（搜索条件、分页、滚动位置）不会丢失。

## 使用示例
```vue
<template>
  <PageTabs />
</template>

<script setup lang="ts">
import PageTabs from '@/components/layout/PageTabs.vue'
</script>
```
