<template>
  <el-breadcrumb class="layout-breadcrumb" separator="/">
    <el-breadcrumb-item v-for="(item, index) in breadcrumbItems" :key="index" :to="item.path">
      {{ item.label }}
    </el-breadcrumb-item>
  </el-breadcrumb>
</template>

<script setup lang="ts">
import { computed } from 'vue'
import { useRoute } from 'vue-router'
import type { Menu } from '@/apis/login/type'
import type { BreadcrumbItem } from '@/components/layout/type'

/**
 * 面包屑导航
 * 展示当前页面的层级路径
 */
interface Props {
  /** 显式指定的面包屑条目，非空时优先使用 */
  items?: BreadcrumbItem[]
  /** 菜单树数据，用于按当前路由反查层级 */
  menus?: Menu[]
}

const props = withDefaults(defineProps<Props>(), {
  items: () => [],
  menus: () => []
})

const route = useRoute()

/**
 * 在菜单树中按路由地址查找菜单所在的层级链
 * @param menus 菜单树
 * @param path 路由地址
 * @param chain 已匹配的上级菜单链
 * @returns 匹配到的菜单链，未匹配到时返回 null
 */
function findMenuChain(
  menus: Menu[],
  path: string,
  chain: Menu[] = []
): Menu[] | null {
  for (const menu of menus) {
    const current = [...chain, menu]
    if (menu.href && menu.href === path) return current
    if (Array.isArray(menu.children) && menu.children.length > 0) {
      const found = findMenuChain(menu.children, path, current)
      if (found) return found
    }
  }
  return null
}

/**
 * 面包屑条目
 * 优先使用显式传入的条目，其次按菜单树反查，最后回退到路由匹配记录
 */
const breadcrumbItems = computed<BreadcrumbItem[]>(() => {
  // 显式传入优先
  if (props.items.length > 0) return props.items
  // 按菜单树反查层级
  if (props.menus.length > 0) {
    const chain = findMenuChain(props.menus, route.path)
    if (chain) {
      return chain.map((menu, index) => ({
        label: menu.text,
        // 最后一级不可点击
        path: index === chain.length - 1 ? undefined : menu.href
      }))
    }
  }
  // 回退到路由匹配记录
  return route.matched
    .filter((record) => record.meta?.label)
    .map((record) => ({
      label: record.meta.label as string,
      path: record.path
    }))
})
</script>

<style scoped>
.layout-breadcrumb {
  font-size: 13px;
  line-height: 1;
  padding: 10px 0;
}
</style>
