<template>
  <section class="layout-sample">
    <h2>管理端布局与工作台</h2>
    <p>展开「操作演示 → 列表组件」，依次打开待办和公告，查看面包屑、选中态和标签页恢复。</p>
    <div ref="previewRoot" class="layout-sample__preview" />
  </section>
</template>

<script setup lang="ts">
import { createApp, h, onBeforeUnmount, onMounted, ref } from 'vue'
import { createPinia, disposePinia, getActivePinia, setActivePinia } from 'pinia'
import { createMemoryHistory, createRouter, RouterView } from 'vue-router'
import { ElConfigProvider } from 'element-plus'
import zhCn from 'element-plus/es/locale/lang/zh-cn'
import { useTabStore } from '@/stores/tab'
import LayoutPreview from './LayoutPreview.vue'
import LayoutContent from './LayoutContent.vue'

const previewRoot = ref<HTMLElement>()
const mainPinia = getActivePinia()
const pinia = createPinia()
const router = createRouter({
  history: createMemoryHistory(),
  routes: [
    { path: '/', redirect: '/overview' },
    { path: '/overview', component: LayoutContent, meta: { label: '示例工作台' } },
    { path: '/todos', component: LayoutContent, meta: { label: '待办示例' } },
    { path: '/announcements', component: LayoutContent, meta: { label: '公告示例' } }
  ]
})
const app = createApp({
  render: () => h(ElConfigProvider, { locale: zhCn }, () => h(LayoutPreview, () => h(RouterView)))
})
let mounted = false

onMounted(async () => {
  // 使用独立路由、Pinia 和存储键，避免示例标签页写进管理端工作台。
  const tabStore = useTabStore(pinia)
  tabStore.indexPath = '/overview'
  tabStore.activeIndex = tabStore.indexPath
  tabStore.storageKey = 'sample-layout-tabs'
  tabStore.restoreTabs()
  router.afterEach((to, _from, failure) => {
    if (!failure) tabStore.syncFromRoute(to)
  })
  const initial = router.resolve(tabStore.activeIndex)
  try {
    await router.push(initial.matched.length ? initial.path : tabStore.indexPath)
    if (previewRoot.value) {
      app.use(pinia).use(router).mount(previewRoot.value)
      mounted = true
    }
  } finally {
    setActivePinia(mainPinia)
  }
})

onBeforeUnmount(() => {
  if (mounted) app.unmount()
  disposePinia(pinia)
  setActivePinia(mainPinia)
})
</script>

<style scoped>
.layout-sample h2 {
  margin: 0 0 8px;
}
.layout-sample p {
  margin: 0 0 16px;
  color: var(--el-text-color-secondary);
}
.layout-sample__preview {
  overflow: hidden;
  border: 1px solid var(--el-border-color);
  border-radius: 8px;
}
.layout-sample__preview :deep(.admin-layout) {
  height: clamp(480px, 71vh, 720px);
}
</style>
