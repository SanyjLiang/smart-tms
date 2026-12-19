<!-- src/layouts/tabbar.vue -->
<script lang="ts" setup>
const route = useRoute()
const router = useRouter()
const { activeTabbar, getTabbarItemValue, setTabbarItemActive, tabbarList } = useTabbar()

async function handleTabbarChange({ value }: { value: string | number }) {
  const name = String(value)
  if (name !== activeTabbar.value.name) {
    try {
      await router.pushTab({ name })
    }
    catch {
      syncActiveTab()
    }
  }
}

onMounted(() => {
  // 批注：APP 端原生 tabBar 与自定义 tabBar 会重叠，进入布局时先隐藏原生的。
  // #ifdef APP
  uni.hideTabBar()
  // #endif
  syncActiveTab()
})

// 批注：同一页签页被多次复用（keep-alive / 返回）时，路由名可能变化而组件不重建，
// 用 watch 兜底，确保高亮项始终等于当前路由。
watch(() => route.name, () => syncActiveTab())

function syncActiveTab() {
  const name = String(route.name ?? '')
  if (!name)
    return
  if (name !== activeTabbar.value.name)
    setTabbarItemActive(name)
}
</script>

<template>
  <slot />
  <!-- 批注：占位高度与 wd-tabbar 一致（50px），保证页面最后一张卡片不被固定底栏遮住；safe-area-bottom 由 wd-gap 处理 -->
  <wd-gap safe-area-bottom height="var(--wot-tabbar-height, 50px)" />
  <wd-tabbar
    :model-value="activeTabbar.name"
    bordered
    safe-area-inset-bottom
    fixed
    @change="handleTabbarChange"
  >
    <wd-tabbar-item
      v-for="item in tabbarList"
      :key="item.name"
      :name="item.name"
      :value="getTabbarItemValue(item.name)"
      :title="item.title"
      :icon="item.icon"
    />
  </wd-tabbar>
</template>
