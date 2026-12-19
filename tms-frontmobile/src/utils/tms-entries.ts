/**
 * 首页「常用功能」入口。
 *
 * 原来的入口来自 `userStore.funs`，而 user store 是全量持久化的，
 * 老缓存里的示例数据（功能1~8、router 为空串）会覆盖默认值，导致按钮点不动。
 * 静态入口对应各页面的 `definePage` 路由名称。
 */
interface TmsEntry {
  id: number
  /** 入口名称 */
  name: string
  /** unocss 图标类名 */
  icon: string
  /** 目标路由 name */
  router: string
  staffOnly?: boolean
}

export const TMS_ENTRIES: TmsEntry[] = [
  { id: 1, name: '运单', icon: 'i-carbon:list-boxes', router: 'waybill' },
  { id: 2, name: '费用上报', icon: 'i-carbon:report', router: 'expense-hub' },
  { id: 3, name: '待我审批', icon: 'i-carbon:task', router: 'approval-list', staffOnly: true },
  { id: 5, name: '关于', icon: 'i-carbon:user', router: 'about' },
  { id: 6, name: '车辆管理', icon: 'i-carbon:delivery-truck', router: 'vehicle' },
  { id: 7, name: '挂车管理', icon: 'i-carbon:container-software', router: 'trailer' },
  { id: 8, name: '订单管理', icon: 'i-carbon:delivery', router: 'order-list', staffOnly: true },
  { id: 9, name: '司机档案', icon: 'i-carbon:user-multiple', router: 'driver', staffOnly: true },
  { id: 10, name: '通知公告', icon: 'i-carbon:notification', router: 'notice-list' },
]
