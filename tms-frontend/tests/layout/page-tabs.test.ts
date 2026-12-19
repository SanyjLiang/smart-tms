import { expect, describe, it, beforeEach } from 'vitest'
import { mount, flushPromises } from '@vue/test-utils'
import { createPinia, setActivePinia } from 'pinia'
import { createRouter, createMemoryHistory } from 'vue-router'
import PageTabs from '@/components/layout/PageTabs.vue'
import { useTabStore } from '@/stores/tab'

/**
 * 页面标签栏组件测试
 * 测试指令 pnpm test:unit page-tabs
 */
const routes = [
  { path: '/dashboard', name: 'Dashboard', component: { template: '<div />' } },
  { path: '/order/list', name: 'OrderList', component: { template: '<div />' } },
  { path: '/waybill/list', name: 'WaybillList', component: { template: '<div />' } }
]

describe('PageTabs 页面标签栏', () => {
  let router: any

  beforeEach(async () => {
    setActivePinia(createPinia())
    router = createRouter({ history: createMemoryHistory(), routes })
    await router.push('/dashboard')
    await router.isReady()
  })

  // 渲染首页标签与已打开的业务页面标签
  it('渲染首页标签与已打开的业务页面标签', () => {
    const store = useTabStore()
    store.addTab({ label: '订单管理', path: '/order/list' })
    const wrapper = mount(PageTabs, { global: { plugins: [router] } })
    const items = wrapper.findAll('.tab-item')
    expect(items.length).toBe(2)
    expect(items[0]?.text()).toContain('首页')
    expect(items[1]?.text()).toContain('订单管理')
  })

  // 点击标签切换路由并激活对应标签
  it('点击标签切换路由并激活对应标签', async () => {
    const store = useTabStore()
    store.addTab({ label: '订单管理', path: '/order/list' })
    const wrapper = mount(PageTabs, { global: { plugins: [router] } })
    await wrapper.findAll('.tab-item')[1]?.trigger('click')
    // 路由跳转是异步的，等待导航完成后再断言
    await flushPromises()
    expect(store.activeIndex).toBe('/order/list')
    expect(router.currentRoute.value.path).toBe('/order/list')
  })

  // 关闭当前标签后激活态落到左邻标签
  it('关闭当前标签后激活态落到左邻标签', async () => {
    const store = useTabStore()
    store.addTab({ label: '订单管理', path: '/order/list' })
    store.addTab({ label: '运单管理', path: '/waybill/list' })
    store.setActiveIndex('/waybill/list')
    const wrapper = mount(PageTabs, { global: { plugins: [router] } })
    await wrapper.findAll('.tab-item')[2]?.find('.tab-close').trigger('click')
    expect(store.getTabIndex('/waybill/list')).toBe(-1)
    expect(store.activeIndex).toBe('/order/list')
  })

  // 关闭唯一的业务标签后激活态回到首页
  it('关闭唯一的业务标签后激活态回到首页', async () => {
    const store = useTabStore()
    store.addTab({ label: '订单管理', path: '/order/list' })
    store.setActiveIndex('/order/list')
    const wrapper = mount(PageTabs, { global: { plugins: [router] } })
    await wrapper.findAll('.tab-item')[1]?.find('.tab-close').trigger('click')
    expect(store.tabs.length).toBe(0)
    expect(store.activeIndex).toBe(store.indexPath)
  })
})
