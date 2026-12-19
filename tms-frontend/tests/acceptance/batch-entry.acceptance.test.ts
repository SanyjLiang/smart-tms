import { beforeEach, describe, expect, it } from 'vitest'
import { createMemoryHistory, createRouter, type Router } from 'vue-router'
import { createPinia, setActivePinia } from 'pinia'
import { flushPromises, mount } from '@vue/test-utils'
import FeatureGrid from '@/components/dashboard/FeatureGrid.vue'
import SidebarMenu from '@/components/layout/SidebarMenu.vue'
import {
  BUSINESS_ENTRIES,
  BUSINESS_PATHS,
  BUSINESS_ROUTE_PATHS,
  mergeBusinessMenu
} from '@/config/business'
import { collectSidebarPaths } from '@/config/menu'
import businessRoutes from '@/router/main/business/index'
import orderRoutes from '@/router/main/order/index'
import shipperRoutes from '@/router/main/shipper/index'
import waybillRoutes from '@/router/main/waybill/index'
import { useTabStore } from '@/stores/tab'
import { goBusinessTarget, isRoutable } from '@/utils/navigation'

/**
 * 本批验收用例（工作台入口 / 侧栏菜单 / 页面路由）
 *
 * 对应验收四条：
 * ① 对照参考首页梳理工作台快捷入口、侧栏菜单和页面路由 → 入口/菜单/路由三方一致
 * ② 从工作台和侧栏都能进入货主、订单、运单列表 → 点击 → 事件 → 跳转（与页面同一套代码路径）
 * ③ 菜单选中、返回、直接访问路由 → 交互验证
 * ④ 本批入口点击无 404 → 全量地址解析验证
 */

const Blank = { template: '<div />' }

/** 构造与真实应用一致的测试路由 */
function buildRouter(): Router {
  return createRouter({
    history: createMemoryHistory(),
    routes: [
      { path: '/', redirect: '/dashboard' },
      { path: '/dashboard', name: 'Dashboard', component: Blank, meta: { label: '首页' } },
      ...shipperRoutes,
      ...orderRoutes,
      ...waybillRoutes,
      ...businessRoutes,
      { path: '/:pathMatch(.*)*', name: 'NotFound', component: Blank }
    ]
  })
}

describe('① 入口 / 菜单 / 路由 梳理结果一致', () => {
  it('工作台 8 个入口都在侧栏菜单里，且都有对应路由', () => {
    const router = buildRouter()
    const menuPaths = new Set(collectSidebarPaths())
    expect(BUSINESS_ENTRIES).toHaveLength(8)
    for (const entry of BUSINESS_ENTRIES) {
      expect(menuPaths.has(entry.path), `工作台入口「${entry.name}」未出现在侧栏菜单`).toBe(true)
      expect(isRoutable(router, entry.path), `入口「${entry.name}」没有对应路由`).toBe(true)
    }
  })

  it('货主 / 订单 / 运单三个列表路由命名符合约定', () => {
    const router = buildRouter()
    expect(router.resolve(BUSINESS_PATHS.shipperList).name).toBe('ShipperList')
    expect(router.resolve(BUSINESS_PATHS.orderList).name).toBe('OrderList')
    expect(router.resolve(BUSINESS_PATHS.waybillList).name).toBe('WaybillList')
  })
})

describe('② 从工作台和侧栏都能进入三个列表', () => {
  beforeEach(() => {
    setActivePinia(createPinia())
    localStorage.removeItem('tabs')
  })

  it('工作台快捷入口：点击 → 事件 → 进入列表', async () => {
    const router = buildRouter()
    await router.push('/dashboard')
    await router.isReady()

    const wrapper = mount(FeatureGrid, {
      props: { items: BUSINESS_ENTRIES, title: '我的应用', shape: 'circle' },
      global: { plugins: [router] }
    })
    await flushPromises()

    const expected: Array<[string, string]> = [
      ['货主', BUSINESS_PATHS.shipperList],
      ['订单', BUSINESS_PATHS.orderList],
      ['运单', BUSINESS_PATHS.waybillList]
    ]
    for (const [name, path] of expected) {
      const item = wrapper.findAll('.feature-item').find((el) => el.text().includes(name))
      expect(item, `工作台缺少入口：${name}`).toBeTruthy()
      await item!.trigger('click')
      const emitted = wrapper.emitted('select')?.slice(-1)[0]?.[0] as { path: string } | undefined
      expect(emitted?.path, `工作台入口「${name}」未抛出目标地址`).toBe(path)

      // 与 Dashboard.handleQuickAction 相同的跳转逻辑
      const navigated = await goBusinessTarget(router, emitted!.path)
      expect(navigated, `工作台入口「${name}」无法跳转`).toBe(true)
      expect(router.currentRoute.value.path).toBe(path)
      await router.push('/dashboard')
    }
  })

  it('侧栏菜单：点击 → 事件 → 进入列表', async () => {
    const router = buildRouter()
    await router.push('/dashboard')
    await router.isReady()

    const wrapper = mount(SidebarMenu, {
      props: { menus: mergeBusinessMenu([]), activePath: '/dashboard' },
      global: { plugins: [router] }
    })
    await flushPromises()

    const cases: Array<[string, string]> = [
      ['货主管理', BUSINESS_PATHS.shipperList],
      ['订单管理', BUSINESS_PATHS.orderList],
      ['运单管理', BUSINESS_PATHS.waybillList]
    ]
    for (const [text, path] of cases) {
      const item = wrapper.findAll('.el-menu-item').find((el) => el.text().includes(text))
      expect(item, `侧栏缺少菜单：${text}`).toBeTruthy()
      await item!.trigger('click')
      const emitted = wrapper.emitted('select')?.slice(-1)[0]?.[0] as string | undefined
      expect(emitted, `侧栏菜单「${text}」未抛出地址`).toBe(path)

      // 与 AdminLayout.handleSelect 相同的跳转逻辑
      const navigated = await goBusinessTarget(router, emitted!)
      expect(navigated, `侧栏菜单「${text}」无法跳转`).toBe(true)
      expect(router.currentRoute.value.path).toBe(path)
      await router.push('/dashboard')
    }
  })
})

describe('③ 菜单选中 / 返回 / 直接访问', () => {
  beforeEach(() => {
    setActivePinia(createPinia())
    localStorage.removeItem('tabs')
  })

  it('直接粘贴地址访问三个列表都不 404', async () => {
    for (const path of [
      BUSINESS_PATHS.shipperList,
      BUSINESS_PATHS.orderList,
      BUSINESS_PATHS.waybillList
    ]) {
      const router = buildRouter()
      await router.push(path)
      await router.isReady()
      expect(router.currentRoute.value.name, `直接访问 ${path} 落到 404`).not.toBe('NotFound')
      expect(router.currentRoute.value.path).toBe(path)
    }
  })

  it('菜单选中态跟随路由（进入列表后对应菜单高亮）', async () => {
    const router = buildRouter()
    await router.push(BUSINESS_PATHS.orderList)
    await router.isReady()

    const wrapper = mount(SidebarMenu, {
      props: { menus: mergeBusinessMenu([]), activePath: router.currentRoute.value.path },
      global: { plugins: [router] }
    })
    const active = wrapper.find('.el-menu-item.is-active')
    expect(active.exists()).toBe(true)
    expect(active.text()).toContain('订单管理')
  })

  it('从新增页返回列表（浏览器后退）', async () => {
    const router = buildRouter()
    await router.push(BUSINESS_PATHS.orderList)
    await router.push(BUSINESS_PATHS.orderCreate)
    await flushPromises()
    expect(router.currentRoute.value.path).toBe(BUSINESS_PATHS.orderCreate)

    router.back()
    await new Promise((resolve) => setTimeout(resolve, 0))
    await flushPromises()
    expect(router.currentRoute.value.path).toBe(BUSINESS_PATHS.orderList)
  })

  it('页签随路由打开，返回后重新激活列表页签', async () => {
    const router = buildRouter()
    const tabs = useTabStore()

    await router.push(BUSINESS_PATHS.shipperList)
    tabs.syncFromRoute(router.currentRoute.value)
    expect(tabs.activeIndex).toBe(BUSINESS_PATHS.shipperList)

    await router.push({ name: 'OrderList' })
    tabs.syncFromRoute(router.currentRoute.value)
    expect(tabs.activeIndex).toBe(BUSINESS_PATHS.orderList)

    // 页面「返回」= 回到上一个页签
    await router.push(BUSINESS_PATHS.shipperList)
    tabs.syncFromRoute(router.currentRoute.value)
    expect(tabs.activeIndex).toBe(BUSINESS_PATHS.shipperList)
    expect(tabs.tabs.map((tab) => tab.label)).toEqual(
      expect.arrayContaining(['货主管理', '订单列表'])
    )
  })
})

describe('④ 本批入口点击无 404', () => {
  it('三个列表 + 8 个快捷入口 + 全部侧栏菜单地址都可解析', () => {
    const router = buildRouter()
    const targets = new Set<string>([
      ...BUSINESS_ROUTE_PATHS,
      ...BUSINESS_ENTRIES.map((entry) => entry.path),
      ...collectSidebarPaths()
    ])
    expect(targets.size).toBeGreaterThan(90)
    for (const path of targets) {
      const resolved = router.resolve(path)
      expect(resolved.name, `地址 ${path} 未匹配到路由（会 404）`).not.toBe('NotFound')
      expect(resolved.matched.length, `地址 ${path} 没有匹配记录`).toBeGreaterThan(0)
    }
  })
})
