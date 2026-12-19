// src/composables/useTabbar.ts

export interface TabbarItem {
  name: string
  title: string
  icon: string
  active: boolean
  value?: number | string
}

/**
 * 批注：模块级 ref，跨页面共享。
 * 这样「我的」页拿到未读数后调用 setTabbarItem('mine', 3)，切回首页时角标仍然存在。
 */
const tabbarItems = ref<TabbarItem[]>([
  { name: 'home', title: '首页', icon: 'home', active: true },
  { name: 'waybill', title: '运单', icon: 'list', active: false },
  { name: 'mine', title: '我的', icon: 'user', active: false },
])

export function useTabbar() {
  const tabbarList = computed(() => tabbarItems.value)
  const activeTabbar = computed(() => tabbarItems.value.find(item => item.active) ?? tabbarItems.value[0])

  /** 角标值：0 / 空 时不渲染，避免出现小红点「0」 */
  function getTabbarItemValue(name: string): number | string | undefined {
    const item = tabbarItems.value.find(tab => tab.name === name)
    if (item?.value === 0 || item?.value === '' || item?.value === undefined)
      return undefined
    return item.value
  }

  function setTabbarItem(name: string, value: number | string | undefined) {
    const item = tabbarItems.value.find(tab => tab.name === name)
    if (item)
      item.value = value
  }

  function setTabbarItemActive(name: string) {
    tabbarItems.value.forEach((item) => {
      item.active = item.name === name
    })
  }

  return {
    tabbarList,
    activeTabbar,
    getTabbarItemValue,
    setTabbarItem,
    setTabbarItemActive,
  }
}
