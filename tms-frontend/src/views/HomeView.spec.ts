import { mount, flushPromises } from '@vue/test-utils'
import { createPinia } from 'pinia'
import { defineComponent, h } from 'vue'
import { createMemoryHistory, createRouter, useRoute } from 'vue-router'
import { expect, it, vi } from 'vitest'
import ListPage from '@/components/listpage/ListPage.vue'
import HomeView from './HomeView.vue'

vi.mock('@/components/layout/AdminLayout.vue', () => ({ default: { template: '<slot />' } }))
vi.mock('@/components/ai-chat/AiChatWidget.vue', () => ({ default: { render: () => null } }))
vi.mock('@/stores/notice', () => ({ useNoticeStore: () => ({ loadNotices() {}, reset() {} }) }))
vi.mock('@/stores/ai-chat', () => ({ useAiChatStore: () => ({}) }))

it('reloads the shared entity list once per module change', async () => {
  const calls: string[] = []
  const shared = defineComponent({
    setup() {
      const route = useRoute()
      return () => h(ListPage, {
        title: route.path, tableId: route.path, rowKey: 'id', columns: [], defaults: () => ({}),
        load: async () => {
          calls.push(route.path)
          return { rows: [], total: 0 }
        }
      })
    }
  })
  const paths = ['/bracket/list', '/vehicle/vehicle-list', '/business-material/goods',
    '/business/business-material/cabinet']
  const router = createRouter({
    history: createMemoryHistory(),
    routes: paths.map(path => ({ path, component: shared, meta: { entity: path } }))
  })
  await router.push(paths[0]!)
  const wrapper = mount(HomeView, { global: { plugins: [createPinia(), router] } })
  await flushPromises()
  for (const path of [...paths.slice(1), paths[0]!, paths[0] + '?tab=1']) {
    await router.push(path)
    await flushPromises()
  }
  wrapper.unmount()
  expect(calls).toEqual([...paths, paths[0]])
})
