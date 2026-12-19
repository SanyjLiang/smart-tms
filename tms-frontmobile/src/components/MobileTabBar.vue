<!-- src/components/MobileTabBar.vue -->
<script lang="ts">
// 批注：组件级 options 让小程序端可以接收外部类名、覆盖 wot 内部样式（与 TitleBlock 写法一致）。
export default {
  options: {
    addGlobalClass: true,
    virtualHost: true,
    styleIsolation: 'shared',
  },
}
</script>

<script lang="ts" setup>
// 批注：底部导航只在 src/layouts/tabbar.vue 渲染一次。
// 页面里不要再写 <mobile-tab-bar />，否则会出现两条固定底栏叠在一起。
const router = useRouter()
const { tabbarList, activeTabbar, getTabbarItemValue, setTabbarItemActive } = useTabbar()

function handleChange({ value }: { value: string }) {
  // 批注：先切选中态再跳转，弱网下点击能立即看到反馈。
  setTabbarItemActive(value)
  router.pushTab({ name: value }).catch((err: unknown) => {
    const message = err instanceof Error ? err.message : String(err)
    // 批注：重复点击当前页签时 @wot-ui/router 会抛 NavigationCancelled，属正常现象，吞掉即可。
    if (message.includes('NavigationCancelled'))
      return
    console.error('[MobileTabBar] 切换页签失败：', err)
  })
}
</script>

<template>
  <!-- 批注：fixed 与 safe-area-inset-bottom 由 wd-tabbar 自身处理，外面不要再包一层 fixed view -->
  <wd-tabbar
    :model-value="activeTabbar.name"
    bordered
    safe-area-inset-bottom
    fixed
    @change="handleChange"
  >
    <wd-tabbar-item
      v-for="item in tabbarList"
      :key="item.name"
      :name="item.name"
      :title="item.title"
      :icon="item.icon"
      :value="getTabbarItemValue(item.name)"
    />
  </wd-tabbar>
</template>
