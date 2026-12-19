/**
 * 无路由地址菜单项的索引前缀
 * 以此前缀开头的索引代表该菜单没有配置跳转地址，选中时不做任何处理
 */
export const NO_ROUTE_PREFIX = '__no_route__'

/**
 * 面包屑条目数据模型
 */
export interface BreadcrumbItem {
  /** 显示名称 */
  label: string
  /** 路由地址，为空表示当前层级不可点击 */
  path?: string
}

/**
 * 管理端布局配置数据模型
 */
export interface AdminLayoutConfig {
  /** 侧边菜单是否折叠 */
  collapsed: boolean
  /** 侧边菜单宽度（像素） */
  menuWidth: number
  /** 顶部栏高度（像素） */
  headerHeight: number
  /** 是否显示面包屑 */
  showBreadcrumb: boolean
  /** 是否显示底部版权 */
  showFooter: boolean
}
