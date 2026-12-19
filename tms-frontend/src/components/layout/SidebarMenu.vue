<template>
  <el-menu
    class="sidebar-menu"
    :default-active="activePath"
    :collapse="collapsed"
    :collapse-transition="false"
    unique-opened
    background-color="transparent"
    text-color="var(--layout-sidebar-text, rgba(255, 255, 255, 0.75))"
    active-text-color="#ffffff"
    @select="handleSelect"
  >
    <SidebarMenuItem v-for="menu in menus" :key="menu.id" :menu="menu" />
  </el-menu>
</template>

<script setup lang="ts">
import type { Menu } from '@/apis/login/type'
import SidebarMenuItem from '@/components/layout/SidebarMenuItem.vue'
import { NO_ROUTE_PREFIX } from '@/components/layout/type'

/**
 * 侧边导航菜单
 * 支持任意层级，菜单数据来自后端按当前用户授权返回的菜单树
 */
interface Props {
  /** 菜单树数据 */
  menus: Menu[]
  /** 当前激活的路由地址 */
  activePath?: string
  /** 是否折叠为图标模式 */
  collapsed?: boolean
}

withDefaults(defineProps<Props>(), {
  activePath: '',
  collapsed: false
})

/**
 * 组件事件
 */
const emit = defineEmits<{
  /** 选中菜单项，参数为菜单对应的路由地址 */
  (event: 'select', path: string): void
}>()

/**
 * 菜单选中事件
 * @param index 菜单项索引，叶子节点为菜单的 href，父节点为菜单 id
 */
function handleSelect(index: string) {
  // 父节点或未配置跳转地址的菜单项不做处理
  if (!index || index.startsWith(NO_ROUTE_PREFIX)) return
  emit('select', index)
}
</script>

<style scoped>
.sidebar-menu {
  border: 0;
  height: 100%;
  overflow-y: auto;
  overflow-x: hidden;
  background-color: transparent;
}

.sidebar-menu:not(.el-menu--collapse) {
  width: 100%;
}

/* 滚动条样式 */
.sidebar-menu::-webkit-scrollbar {
  width: 6px;
}

.sidebar-menu::-webkit-scrollbar-thumb {
  background-color: rgba(255, 255, 255, 0.18);
  border-radius: 3px;
}

.sidebar-menu::-webkit-scrollbar-track {
  background-color: transparent;
}
</style>
