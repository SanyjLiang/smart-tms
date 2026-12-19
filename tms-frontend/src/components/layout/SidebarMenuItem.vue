<template>
  <!-- 有子菜单：渲染为可展开的子菜单 -->
  <el-sub-menu v-if="hasChildren" :index="String(menu.id)" teleported>
    <template #title>
      <el-icon>
        <component :is="iconComponent" />
      </el-icon>
      <span>{{ menu.text }}</span>
    </template>
    <SidebarMenuItem v-for="child in menu.children" :key="child.id" :menu="child" />
  </el-sub-menu>
  <!-- 叶子节点：渲染为菜单项 -->
  <el-menu-item v-else :index="menu.href || NO_ROUTE_PREFIX + menu.id">
    <el-icon>
      <component :is="iconComponent" />
    </el-icon>
    <template #title>{{ menu.text }}</template>
  </el-menu-item>
</template>

<script setup lang="ts">
import { computed } from 'vue'
import type { Menu } from '@/apis/login/type'
import { resolveMenuIcon } from '@/components/layout/icons'
import { NO_ROUTE_PREFIX } from '@/components/layout/type'

/**
 * 侧边菜单条目渲染器
 * 递归渲染任意层级的菜单，子菜单继续使用本组件自身渲染
 */
interface Props {
  /** 当前菜单节点 */
  menu: Menu
}

const props = defineProps<Props>()

/** 是否存在子菜单 */
const hasChildren = computed(() => {
  const children = props.menu.children
  return Array.isArray(children) && children.length > 0
})

/** 图标组件（后端图标名无法识别时自动回退到默认图标） */
const iconComponent = computed(() => resolveMenuIcon(props.menu.icon))
</script>
