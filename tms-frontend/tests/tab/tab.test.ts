import { expect, describe, it, beforeEach } from 'vitest'
import { createPinia, setActivePinia } from 'pinia'
import { useTabStore } from '@/stores/tab'
import { getStorage, removeStorage, setStorage } from '@/utils/storage'

/**
 * 页面标签状态测试
 * 测试指令 pnpm test:unit tab
 */
describe('tab store', () => {
  beforeEach(() => {
    // 每个用例使用全新的状态仓库
    setActivePinia(createPinia())
    removeStorage('tabs')
  })

  // 首页不作为标签页添加
  it('不把首页添加为标签页', () => {
    const store = useTabStore()
    store.addTab({ label: '首页', path: store.indexPath })
    expect(store.tabs.length).toBe(0)
  })

  // 同一个地址不重复添加
  it('不重复添加相同地址的标签页', () => {
    const store = useTabStore()
    store.addTab({ label: '订单管理', path: '/order/list' })
    store.addTab({ label: '订单管理', path: '/order/list' })
    expect(store.tabs.length).toBe(1)
  })

  // 删除指定标签页
  it('删除指定标签页', () => {
    const store = useTabStore()
    store.addTab({ label: '订单管理', path: '/order/list' })
    store.addTab({ label: '运单管理', path: '/waybill/list' })
    store.remTab('/order/list')
    expect(store.getTabIndex('/order/list')).toBe(-1)
    expect(store.tabs.length).toBe(1)
  })

  // 删除指定标签页前面的标签页
  it('删除指定标签页前面的标签页', () => {
    const store = useTabStore()
    store.addTab({ label: '订单管理', path: '/order/list' })
    store.addTab({ label: '运单管理', path: '/waybill/list' })
    store.remBeforeTab('/waybill/list')
    expect(store.tabs.length).toBe(1)
    expect(store.tabs[0]?.path).toBe('/waybill/list')
  })

  // 删除指定标签页后面的标签页
  it('删除指定标签页后面的标签页', () => {
    const store = useTabStore()
    store.addTab({ label: '订单管理', path: '/order/list' })
    store.addTab({ label: '运单管理', path: '/waybill/list' })
    store.remAfterTab('/order/list')
    expect(store.tabs.length).toBe(1)
    expect(store.tabs[0]?.path).toBe('/order/list')
  })

  // 重置清空全部标签页
  it('重置清空全部标签页', () => {
    const store = useTabStore()
    store.addTab({ label: '订单管理', path: '/order/list' })
    store.reset()
    expect(store.tabs.length).toBe(0)
    expect(store.activeIndex).toBe(store.indexPath)
  })

  // 根据路由同步标签页
  it('根据路由同步打开并激活标签页', () => {
    const store = useTabStore()
    store.syncFromRoute({
      path: '/order/list',
      name: 'OrderList',
      meta: { label: '订单管理' }
    } as any)
    expect(store.tabs.length).toBe(1)
    expect(store.activeIndex).toBe('/order/list')
  })

  // 首页只激活不新增标签页
  it('访问首页时只激活不新增标签页', () => {
    const store = useTabStore()
    store.syncFromRoute({ path: store.indexPath, name: 'Dashboard', meta: {} } as any)
    expect(store.tabs.length).toBe(0)
    expect(store.activeIndex).toBe(store.indexPath)
  })

  // 登记需要缓存的路由组件
  it('登记需要缓存的路由组件', () => {
    const store = useTabStore()
    store.syncFromRoute({
      path: '/order/list',
      name: 'OrderList',
      meta: { label: '订单管理', keepAlive: true }
    } as any)
    expect(store.keepAliveNames).toContain('OrderList')
    // 重复同步不会重复登记
    store.syncFromRoute({
      path: '/order/list',
      name: 'OrderList',
      meta: { label: '订单管理', keepAlive: true }
    } as any)
    expect(store.keepAliveNames.length).toBe(1)
  })

  // 标签页数据持久化
  it('标签页数据保存到本地存储并可恢复', () => {
    const store = useTabStore()
    store.addTab({ label: '订单管理', path: '/order/list' })
    store.setActiveIndex('/order/list')
    const saved = getStorage<any>('tabs', null)
    expect(saved).not.toBeNull()
    expect(saved.tabs.length).toBe(1)

    // 模拟刷新页面：新建仓库后从本地存储恢复
    setActivePinia(createPinia())
    const restored = useTabStore()
    restored.restoreTabs()
    expect(restored.tabs.length).toBe(1)
    expect(restored.tabs[0]?.path).toBe('/order/list')
    expect(restored.activeIndex).toBe('/order/list')
  })

  // 恢复时激活的标签页已失效则回到首页
  it('恢复时激活的标签页失效则回到首页', () => {
    const store = useTabStore()
    store.addTab({ label: '订单管理', path: '/order/list' })
    // 直接写入本地存储，把激活地址改成一个不存在的路由
    setStorage('tabs', {
      tabs: [{ label: '订单管理', path: '/order/list' }],
      activeIndex: '/not-exist'
    })

    setActivePinia(createPinia())
    const restored = useTabStore()
    restored.restoreTabs()
    expect(restored.activeIndex).toBe(restored.indexPath)
  })
})
