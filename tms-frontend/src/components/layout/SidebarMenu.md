# SidebarMenu 侧边导航菜单

展示当前用户获授的菜单树，支持任意层级。

## 特性
- **递归渲染**：子菜单继续使用 `SidebarMenuItem` 渲染，层级不限。
- **图标兜底**：后端图标名统一经 `resolveMenuIcon` 翻译，未收录的图标回退到默认图标，不会出现空白。
- **折叠支持**：配合 Element Plus 菜单的折叠模式，折叠后只显示图标。
- **高亮同步**：选中项由 `activePath` 控制，跟随路由变化。

## Props
| 参数 | 说明 | 类型 | 默认值 |
| --- | --- | --- | --- |
| menus | 菜单树数据 | Menu[] | - |
| activePath | 当前激活的路由地址 | string | '' |
| collapsed | 是否折叠为图标模式 | boolean | false |

## Events
| 事件 | 说明 | 参数 |
| --- | --- | --- |
| select | 选中菜单项 | string（菜单对应的路由地址） |

## 说明
- 菜单项未配置 `href` 时不会触发路由跳转。
- 父节点被点击时只展开/收起，不触发 `select`。

## 使用示例
```vue
<template>
  <SidebarMenu :menus="menus" :active-path="activePath" @select="handleSelect" />
</template>

<script setup lang="ts">
import { useRouter } from 'vue-router'
import SidebarMenu from '@/components/layout/SidebarMenu.vue'
import { useUserStore } from '@/stores/user'

const router = useRouter()
const userStore = useUserStore()
const { menus } = storeToRefs(userStore)

function handleSelect(path: string) {
  router.push({ path })
}
</script>
```
