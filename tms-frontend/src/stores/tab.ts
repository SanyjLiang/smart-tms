import { defineStore } from 'pinia'
import type { RouteLocationNormalized } from 'vue-router'
import type { TabRoute } from '@/types/Route'
import { getStorage, setStorage } from '@/utils/storage'

//FIXME 如果主界面首页路径不是/dashboard则需要修改此变量的值
const INDEX_PATH = '/dashboard'

/** 标签页本地存储键 */
const STORAGE_KEY = 'tabs'

export const useTabStore = defineStore('tab', {
  state: () => ({
    /**  已经打开的标签页 */
    tabs: [] as Array<TabRoute>,
    /** 当前激活的标签页 */
    activeIndex: INDEX_PATH,
    /** 首页的标签路径 */
    indexPath: INDEX_PATH,
    storageKey: STORAGE_KEY,
    /** 需要缓存的路由组件名称（配合布局的 KeepAlive 使用） */
    keepAliveNames: [] as Array<string>,
    /** 标签页是否已经从本地存储恢复过 */
    restored: false
  }),
  getters: {
    /** 获取已经打开的标签页 */
    getTabs: (state) => state.tabs,
    /** 获取当前激活的标签页 */
    getActiveIndex: (state) => state.activeIndex,
    /** 获取指定标签页索引值 */
    getTabIndex: (state) => (path: string) => {
      return state.tabs.findIndex((item) => item.path === path)
    },
    /** 获取需要缓存的路由组件名称 */
    getKeepAliveNames: (state) => state.keepAliveNames
  },
  actions: {
    /** 添加标签页 */
    addTab(data: TabRoute) {
      // 首页不添加
      if (data.path === this.indexPath) return
      // 重复的标签页不再添加
      if (this.getTabIndex(data.path) !== -1) return
      this.tabs.push(data)
      this.saveTabs()
    },
    /** 删除标签页 */
    remTab(path: string) {
      const index = this.getTabIndex(path)
      if (index == -1) return
      this.tabs.splice(index, 1)
      this.saveTabs()
    },
    /** 删除指定标签页前面的标签页 */
    remBeforeTab(path: string) {
      if (path === this.indexPath) return
      const index = this.getTabIndex(path)
      if (index == -1) return
      this.tabs.splice(0, index)
      this.saveTabs()
    },
    /** 删除指定标签页后面的标签页 */
    remAfterTab(path: string) {
      if (path === this.indexPath) {
        this.reset()
        return
      }
      const index = this.getTabIndex(path)
      if (index == -1) return
      this.tabs.splice(index + 1)
      this.saveTabs()
    },
    /** 设置当前激活的标签页 */
    setActiveIndex(index: string) {
      this.activeIndex = index
      this.saveTabs()
    },
    /** 重置数据 */
    reset() {
      this.tabs = []
      this.activeIndex = this.indexPath
      this.saveTabs()
    },
    /**
     * 根据路由信息同步标签页状态
     * 路由守卫中调用，统一处理标签页的打开、激活与缓存登记
     * @param route 当前路由信息
     */
    syncFromRoute(route: RouteLocationNormalized) {
      // 首页
      if (route.path === this.indexPath) {
        this.setActiveIndex(route.path)
      }
      // 设置了标签名称的业务页面
      else if (route.meta?.label) {
        this.addTab({
          label: route.meta.label,
          path: route.path,
          name: route.name as string
        })
        this.setActiveIndex(route.path)
      }
      // 需要缓存的页面登记到缓存名单
      if (route.meta?.keepAlive && route.name) {
        this.addKeepAlive(route.name as string)
      }
    },
    /**
     * 追加需要缓存的路由组件名称
     * @param name 路由组件名称
     */
    addKeepAlive(name: string) {
      if (this.keepAliveNames.includes(name)) return
      this.keepAliveNames.push(name)
    },
    /**
     * 移除需要缓存的路由组件名称
     * @param name 路由组件名称
     */
    removeKeepAlive(name: string) {
      const index = this.keepAliveNames.indexOf(name)
      if (index === -1) return
      this.keepAliveNames.splice(index, 1)
    },
    /** 把标签页数据保存到本地存储 */
    saveTabs() {
      setStorage(this.storageKey, { tabs: this.tabs, activeIndex: this.activeIndex })
    },
    /** 从本地存储恢复标签页数据（只恢复一次） */
    restoreTabs() {
      if (this.restored) return
      this.restored = true
      const data = getStorage<{ tabs: TabRoute[]; activeIndex: string } | null>(this.storageKey, null)
      if (!data || !Array.isArray(data.tabs)) return
      // 只恢复路径有效的标签页
      this.tabs = data.tabs.filter((item) => !!item?.path)
      // 激活的标签页必须存在，否则回到首页
      if (data.activeIndex === this.indexPath || this.getTabIndex(data.activeIndex) !== -1) {
        this.activeIndex = data.activeIndex
      } else {
        this.activeIndex = this.indexPath
      }
    }
  }
})
