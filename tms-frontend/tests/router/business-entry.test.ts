import { beforeEach, describe, expect, it } from 'vitest'
import { createMemoryHistory, createRouter, type Router } from 'vue-router'
import { createPinia, setActivePinia } from 'pinia'
import { mount } from '@vue/test-utils'
import SidebarMenu from '@/components/layout/SidebarMenu.vue'
import {
  BUSINESS_ENTRIES,
  BUSINESS_PATHS,
  BUSINESS_ROUTE_PATHS,
  buildSidebarMenus,
  collectMenuHrefs,
  mergeBusinessMenu,
  normalizeMenus
} from '@/config/business'
import { SIDEBAR_MENU_TREE, collectSidebarPaths, isGroup } from '@/config/menu'
import businessRoutes from '@/router/main/business/index'
import orderRoutes from '@/router/main/order/index'
import shipperRoutes from '@/router/main/shipper/index'
import waybillRoutes from '@/router/main/waybill/index'
import { useTabStore } from '@/stores/tab'

/**
 * 工作台入口 / 侧栏菜单 / 页面路由 一致性测试
 *
 * 对齐参考项目 SmartTMS 的菜单树（t_menu）后，这里保证：
 * 1. 菜单上每一项都能解析到真实路由（点进去不会 404）；
 * 2. 工作台 8 个快捷入口全部可解析；
 * 3. 已实现模块命中真实页面，未实现模块命中占位页；
 * 4. 菜单选中态、页签联动（返回）正常。
 */

const Blank = { template: '<div />' }

/** 构造与 main 路由相同结构的测试路由 */
function createTestRouter(): Router {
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

describe('侧栏菜单与路由', () => {
  let router: Router

  beforeEach(async () => {
    router = createTestRouter()
    await router.push('/dashboard')
    await router.isReady()
  })

  // 参考项目 t_menu 的对齐结果：15 个一级目录
  it('菜单树包含参考项目的一级目录', () => {
    const groups = SIDEBAR_MENU_TREE.map((group) => group.text)
    const expected = [
      '消息通知',
      '货主管理',
      '车务管理',
      '维保管理',
      '业务资料',
      '油卡管理',
      '运输业务',
      '在途费用',
      '财务应付',
      '财务应收',
      '企业办公',
      '统计报表',
      '固定资产',
      '系统设置',
      '系统日志'
    ]
    for (const name of expected) {
      expect(groups, `缺少一级目录：${name}`).toContain(name)
    }
  })

  // 菜单里每个地址都能解析到真实路由（占位页也算命中）
  it('菜单上每个地址都能解析到路由（无 404）', () => {
    const paths = collectSidebarPaths()
    expect(paths.length).toBeGreaterThan(90)
    for (const path of paths) {
      const resolved = router.resolve(path)
      expect(resolved.name, `菜单地址 ${path} 未匹配到路由`).not.toBe('NotFound')
      expect(resolved.matched.length, `菜单地址 ${path} 没有匹配记录`).toBeGreaterThan(0)
    }
  })

  // 菜单地址唯一，避免重复注册
  it('菜单地址不重复', () => {
    const paths = collectSidebarPaths()
    expect(new Set(paths).size).toBe(paths.length)
  })

  // 已实现的 7 个业务路径命中预期路由
  it('已实现模块命中真实页面路由', () => {
    expect(router.resolve(BUSINESS_PATHS.shipperList).name).toBe('ShipperList')
    expect(router.resolve(BUSINESS_PATHS.orderList).name).toBe('OrderList')
    expect(router.resolve(BUSINESS_PATHS.orderCreate).name).toBe('OrderCreate')
    expect(router.resolve(BUSINESS_PATHS.waybillList).name).toBe('WaybillList')
    expect(router.resolve(BUSINESS_PATHS.driverList).name).toBe('Biz_driver_list')
    expect(router.resolve(BUSINESS_PATHS.vehicleList).name).toBe('Biz_vehicle_vehicle_list')
    expect(router.resolve(BUSINESS_PATHS.bracketList).name).toBe('Biz_bracket_list')
  })

  // 实体列表页通过 meta.entity 选择配置
  it('司机/车辆/挂车走通用实体列表页', () => {
    expect(router.resolve(BUSINESS_PATHS.driverList).meta.entity).toBe('driver')
    expect(router.resolve(BUSINESS_PATHS.vehicleList).meta.entity).toBe('vehicle')
    expect(router.resolve(BUSINESS_PATHS.bracketList).meta.entity).toBe('bracket')
  })

  // 未实现的菜单命中占位页（不会 404）
  it('未实现的菜单命中占位页', () => {
    for (const path of ['/car-cost/subject', '/report/waybill/report', '/fixed-asset/asset']) {
      const resolved = router.resolve(path)
      expect(resolved.name, `路径 ${path}`).not.toBe('NotFound')
      expect(resolved.meta.label).toBeTruthy()
    }
  })

  // 目录重定向 & 别名
  it('目录重定向与别名可用', async () => {
    await router.push('/shipper')
    expect(router.currentRoute.value.path).toBe(BUSINESS_PATHS.shipperList)
    await router.push('/order')
    expect(router.currentRoute.value.path).toBe(BUSINESS_PATHS.orderList)
    await router.push('/waybill')
    expect(router.currentRoute.value.path).toBe(BUSINESS_PATHS.waybillList)

    expect(router.resolve('/waybill/list').name).toBe('WaybillList')
    expect(router.resolve('/order/operate').name).toBe('OrderCreate')
  })

  // 「新建货主」使用独立表单页面
  it('新建货主进入独立表单页', async () => {
    await router.push('/shipper/add')
    expect(router.currentRoute.value.path).toBe('/shipper/add')
    expect(router.currentRoute.value.name).toBe('ShipperAdd')
    expect(router.currentRoute.value.meta.label).toBe('新建货主')
  })
})

describe('工作台快捷入口', () => {
  // 8 个入口全部有路由
  it('8 个入口全部可解析到路由', () => {
    const router = createTestRouter()
    expect(BUSINESS_ENTRIES).toHaveLength(8)
    for (const entry of BUSINESS_ENTRIES) {
      expect(entry.ready, `入口 ${entry.name} 未标记 ready`).toBe(true)
      expect(router.resolve(entry.path).name, `入口 ${entry.name} 未匹配路由`).not.toBe('NotFound')
    }
  })

  // 入口与菜单使用同一套路径
  it('入口路径都在菜单树里', () => {
    const menuPaths = new Set(collectSidebarPaths())
    for (const entry of BUSINESS_ENTRIES) {
      expect(menuPaths.has(entry.path), `入口 ${entry.name}（${entry.path}）不在菜单树中`).toBe(true)
    }
  })

  // 已实现路径清单与菜单一致（防止配置漂移）
  it('已实现路径清单与菜单一致', () => {
    const menuPaths = new Set(collectSidebarPaths())
    for (const path of BUSINESS_ROUTE_PATHS) {
      expect(menuPaths.has(path), `已实现路径 ${path} 不在菜单树中`).toBe(true)
    }
  })
})

describe('侧栏菜单渲染', () => {
  // 选中态跟随路由
  it('当前路由对应的菜单项高亮', async () => {
    const router = createTestRouter()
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

  // 点击菜单抛地址
  it('点击菜单项抛出对应地址', async () => {
    const router = createTestRouter()
    const wrapper = mount(SidebarMenu, {
      props: { menus: mergeBusinessMenu([]), activePath: BUSINESS_PATHS.waybillList },
      global: { plugins: [router] }
    })
    const item = wrapper.findAll('.el-menu-item').find((el) => el.text().includes('运单管理'))
    expect(item).toBeTruthy()
    await item!.trigger('click')
    expect(wrapper.emitted('select')?.[0]).toEqual([BUSINESS_PATHS.waybillList])
  })

  // 后端已有菜单保持不变，只补齐缺失的本地入口
  it('后端业务菜单保留且补齐入口时不重复', () => {
    const backendMenus = [
      {
        id: 10,
        text: '业务管理',
        icon: 'IconFiles',
        menuType: 1,
        visibleFlag: 1,
        children: [
          { id: 11, pid: 10, text: '货主管理', href: BUSINESS_PATHS.shipperList, menuType: 2 },
          { id: 12, pid: 10, text: '订单管理', href: BUSINESS_PATHS.orderList, menuType: 2 }
        ]
      }
    ]
    const merged = mergeBusinessMenu(backendMenus as never)
    expect(merged[0]).toEqual(backendMenus[0])
    const hrefs = collectMenuHrefs(merged)
    expect(hrefs.filter((href) => href === BUSINESS_PATHS.shipperList)).toHaveLength(1)
    expect(hrefs.filter((href) => href === BUSINESS_PATHS.orderList)).toHaveLength(1)
    expect(hrefs).toContain(BUSINESS_PATHS.waybillList)
  })

  // 后端没下发业务菜单时整棵菜单树兜底
  it('后端未下发业务菜单时追加完整菜单树', () => {
    const merged = mergeBusinessMenu([])
    expect(merged.length).toBe(SIDEBAR_MENU_TREE.length)
    expect(merged[0]?.text).toBe(SIDEBAR_MENU_TREE[0]?.text)
  })

  // 过滤功能点与隐藏菜单
  it('过滤功能点与隐藏菜单', () => {
    const backendMenus = [
      {
        id: 1,
        text: '系统设置',
        menuType: 1,
        visibleFlag: 1,
        children: [
          {
            id: 11,
            text: '菜单管理',
            href: '/menu/list',
            menuType: 2,
            visibleFlag: 1,
            children: [{ id: 111, text: '新增菜单', menuType: 3 }]
          },
          { id: 12, text: '隐藏菜单', href: '/setting/hidden', menuType: 2, visibleFlag: 0 }
        ]
      }
    ]
    const merged = mergeBusinessMenu(backendMenus as never)
    const collect = (nodes: Array<{ text: string; children?: unknown[] }>): string[] =>
      nodes.flatMap((node) => [node.text, ...collect((node.children ?? []) as never)])
    const titles = collect(merged as never)
    expect(titles).toContain('菜单管理')
    expect(titles).not.toContain('新增菜单')
    expect(titles).not.toContain('隐藏菜单')
  })
})

describe('页签联动（选中与返回）', () => {
  beforeEach(() => {
    setActivePinia(createPinia())
    localStorage.removeItem('tabs')
  })

  it('列表与新增页共用页签，返回后重新激活列表页签', async () => {
    const router = createTestRouter()
    const tabs = useTabStore()

    await router.push(BUSINESS_PATHS.orderList)
    tabs.syncFromRoute(router.currentRoute.value)
    expect(tabs.activeIndex).toBe(BUSINESS_PATHS.orderList)

    await router.push(BUSINESS_PATHS.orderCreate)
    tabs.syncFromRoute(router.currentRoute.value)
    expect(tabs.activeIndex).toBe(BUSINESS_PATHS.orderCreate)
    expect(tabs.tabs.map((tab) => tab.label)).toContain('新增订单')

    await router.push({ name: 'OrderList' })
    tabs.syncFromRoute(router.currentRoute.value)
    expect(tabs.activeIndex).toBe(BUSINESS_PATHS.orderList)
    expect(tabs.tabs).toHaveLength(2)
  })

  it('列表路由登记 keepAlive 缓存', async () => {
    const router = createTestRouter()
    const tabs = useTabStore()
    await router.push(BUSINESS_PATHS.waybillList)
    tabs.syncFromRoute(router.currentRoute.value)
    expect(tabs.keepAliveNames).toContain('WaybillList')
  })

  it('兜底菜单的地址可被 collectMenuHrefs 收集', () => {
    const hrefs = collectMenuHrefs(buildSidebarMenus())
    expect(hrefs).toContain(BUSINESS_PATHS.shipperList)
    expect(hrefs).toContain(BUSINESS_PATHS.waybillList)
  })
})

describe('菜单树自检', () => {
  it('财务应付不展示公用接口组，保留现金和油卡菜单及付款记录路由', () => {
    const menus = normalizeMenus([
      { id: 1, pid: 0, text: '财务应付', menuType: 1, children: [
        { id: 2, pid: 1, text: '本模块公用接口', href: '/payable/payment', menuType: 2 },
        { id: 3, pid: 1, text: '应付现金', href: '/pay/pay-order-list', menuType: 2 },
        { id: 4, pid: 1, text: '应付油卡', href: '/pay/oil-card-recharge-list', menuType: 2 }
      ] }
    ])
    expect(collectMenuHrefs(menus)).toEqual(['/pay/pay-order-list', '/pay/oil-card-recharge-list'])
    expect(collectMenuHrefs(buildSidebarMenus())).not.toContain('/payable/payment')
    expect(businessRoutes.some(route => route.path === '/payable/payment')).toBe(true)
  })

  it('目录节点都带 children，叶子节点都带 path', () => {
    const walk = (nodes: Array<{ text: string; path?: string; children?: unknown[] }>) => {
      for (const node of nodes) {
        if (isGroup(node as never)) {
          expect(Array.isArray(node.children)).toBe(true)
          walk((node.children ?? []) as never)
        } else {
          expect(typeof node.path).toBe('string')
          expect(node.path!.startsWith('/')).toBe(true)
        }
      }
    }
    walk(SIDEBAR_MENU_TREE as never)
  })
})
