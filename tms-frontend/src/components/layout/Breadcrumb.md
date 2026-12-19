# Breadcrumb 面包屑导航

展示当前页面的层级路径。

## 层级来源
按以下优先级生成面包屑：

1. **显式传入** `items` 时直接使用。
2. **传入 `menus`** 时，按当前路由地址在菜单树中反查所属层级链，各级菜单名称即为面包屑。
3. **回退到路由匹配记录**，取 `route.matched` 中带 `meta.label` 的记录。

## Props
| 参数 | 说明 | 类型 | 默认值 |
| --- | --- | --- | --- |
| items | 显式指定的面包屑条目 | BreadcrumbItem[] | [] |
| menus | 菜单树数据，用于按当前路由反查层级 | Menu[] | [] |

## Slots
无。

## 使用示例
```vue
<template>
  <Breadcrumb :menus="menus" />
</template>

<script setup lang="ts">
import { storeToRefs } from 'pinia'
import Breadcrumb from '@/components/layout/Breadcrumb.vue'
import { useUserStore } from '@/stores/user'

const { menus } = storeToRefs(useUserStore())
</script>
```
