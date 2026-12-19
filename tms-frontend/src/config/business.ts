import type { Component } from 'vue'
import { BACKEND_MENU_PATHS, IMPLEMENTED_BACKEND_PAGES } from '@/config/backend-menu'
import { enterprisePaths, enterpriseDetailPath } from '@/views/enterprise/routes'
import type { Menu } from '@/apis/login/type'
import { Box, CreditCard, Document, Goods, Stamp, Tickets, User, Van } from '@element-plus/icons-vue'
import { SIDEBAR_MENU_TREE, buildLocalPathIndex, buildSidebarMenus, collectSidebarPaths } from '@/config/menu'
import { assetModules } from '@/views/fixed-asset/modules'

/**
 * 业务入口 / 菜单 / 路由的统一配置
 *
 * 路径来源：参考项目 SmartTMS 的 t_menu（`D:\daxiangmu\reference-project\package\tms-backend\database\1024_tms_init.sql`），
 * 与我们已完成模块的路径完全一致（货主 / 订单 / 运单 / 司机 / 车辆 / 挂车）。
 */

/**
 * 已实现的业务路径（真实页面，非占位）
 * 路径必须与各模块负责人分支保持一致（见 documents/05、前端设计/PC管理端_路由与菜单约定.md）
 */
export const BUSINESS_PATHS = {
  /** 货主列表：负责人分支 f1-zzz-shipper-list */
  shipperList: '/shipper/list',
  /** 订单列表：负责人分支 f1-dev-order-list */
  orderList: '/order/list',
  /** 新增订单：负责人分支 f1-dev-order-list（别名 /order/operate） */
  orderCreate: '/order/add',
  /** 运单列表：负责人分支 f1-dev-waybill-list（别名 /waybill/list） */
  waybillList: '/waybill/waybill-list',
  /** 司机列表（参考 t_menu /driver/list） */
  driverList: '/driver/list',
  /** 车辆列表（参考 t_menu /vehicle/vehicle-list） */
  vehicleList: '/vehicle/vehicle-list',
  /** 挂车列表（参考 t_menu /bracket/list） */
  bracketList: '/bracket/list',
  transportRoutes: '/business/business-material/transport-route',
  contractList: '/contract/list',
  expiredCertificates: '/expire/certificate',
  networkFreightOrders: '/nft/order/list',
  networkFreightWaybills: '/nft/waybill/waybill-list',
  /** 应付油卡（参考 t_menu /pay/oil-card-recharge-list） */
  oilCardPayList: '/pay/oil-card-recharge-list',
  /** 审批列表（参考 t_menu /business/oa/flow） */
  approvalList: '/business/oa/flow'
} as const

/** 工作台「我的应用」快捷入口 */
export interface BusinessEntry {
  /** 入口名称 */
  name: string
  /** 入口说明 */
  desc: string
  /** 入口图标 */
  icon: Component
  /** 图标底色 */
  bgColor: string
  /** 目标路由地址 */
  path: string
  /** 是否已注册路由（false 时工作台提示「建设中」且不跳转） */
  ready: boolean
}

/**
 * 工作台快捷入口
 * 与参考首页保持一致：货主 / 司机 / 车辆 / 挂车 / 订单 / 运单 / 油卡 / 审批，
 * 现在 8 个入口全部有对应路由（真实页面或占位页），点击不会再 404。
 */
export const BUSINESS_ENTRIES: BusinessEntry[] = [
  {
    name: '货主',
    desc: '货主信息管理',
    icon: Goods,
    bgColor: '#409eff',
    path: BUSINESS_PATHS.shipperList,
    ready: true
  },
  {
    name: '司机',
    desc: '司机档案管理',
    icon: User,
    bgColor: '#fa8c16',
    path: BUSINESS_PATHS.driverList,
    ready: true
  },
  {
    name: '车辆',
    desc: '车辆档案管理',
    icon: Van,
    bgColor: '#13c2c2',
    path: BUSINESS_PATHS.vehicleList,
    ready: true
  },
  {
    name: '挂车',
    desc: '挂车档案管理',
    icon: Box,
    bgColor: '#f5222d',
    path: BUSINESS_PATHS.bracketList,
    ready: true
  },
  {
    name: '订单',
    desc: '运输订单管理',
    icon: Tickets,
    bgColor: '#722ed1',
    path: BUSINESS_PATHS.orderList,
    ready: true
  },
  {
    name: '运单',
    desc: '运单跟踪管理',
    icon: Document,
    bgColor: '#52c41a',
    path: BUSINESS_PATHS.waybillList,
    ready: true
  },
  {
    name: '油卡',
    desc: '油卡与充值管理',
    icon: CreditCard,
    bgColor: '#faad14',
    path: BUSINESS_PATHS.oilCardPayList,
    ready: true
  },
  {
    name: '审批',
    desc: '业务审批中心',
    icon: Stamp,
    bgColor: '#c41d7f',
    path: BUSINESS_PATHS.approvalList,
    ready: true
  }
]

/** 本批已实现真实页面的业务路径（菜单、入口、路由三方对齐的校验基准） */
export const BUSINESS_ROUTE_PATHS: string[] = [
  BUSINESS_PATHS.shipperList,
  BUSINESS_PATHS.orderList,
  BUSINESS_PATHS.orderCreate,
  BUSINESS_PATHS.waybillList,
  BUSINESS_PATHS.driverList,
  BUSINESS_PATHS.vehicleList,
  BUSINESS_PATHS.bracketList,
  ...Object.keys(enterprisePaths),
  enterpriseDetailPath,
  BUSINESS_PATHS.transportRoutes,
  BUSINESS_PATHS.contractList,
  BUSINESS_PATHS.expiredCertificates,
  BUSINESS_PATHS.networkFreightOrders,
  BUSINESS_PATHS.networkFreightWaybills,
  ...assetModules.map(({ path }) => path)
]

/**
 * 规范化后端菜单树，只保留可渲染的节点
 * - 目录（menuType=1）与菜单（menuType=2）参与渲染，功能点（menuType=3）剔除
 * - visibleFlag=0 的隐藏菜单剔除
 * - 菜单类型/显示状态未下发时（本地兜底或旧版接口）按「可渲染」处理
 * @param menus 后端返回的菜单树
 * @returns 过滤并递归处理后的菜单树
 */
export function normalizeMenus(menus: Menu[]): Menu[] {
  const result: Menu[] = []
  const seenIds = new Set<string>()
  for (const menu of menus) {
    const renderable = menu.menuType === undefined || menu.menuType === 1 || menu.menuType === 2
    const id = String(menu.id)
    if (!renderable || menu.visibleFlag === 0 || seenIds.has(id)) continue
    const children = menu.children?.length ? normalizeMenus(menu.children) : undefined
    const rawHref = menu.href?.trim()
    const routeHref = rawHref?.replace(/^(?:\/(?:index\.html)?)?#(?=\/)/, '')
    const href = routeHref && !routeHref.startsWith('/') && /^[\w-]/.test(routeHref)
      ? '/' + routeHref
      : routeHref
    // 付款公用接口组不作为独立菜单，保留付款记录路由供业务页面跳转。
    if (href === '/payable/payment') continue
    if (!href && !children?.length) continue
    seenIds.add(id)
    result.push({ ...menu, href, children })
  }
  return result
}

/**
 * 递归收集菜单树里配置的跳转地址
 * @param menus 菜单树
 * @returns 菜单上的全部 href
 */
export function collectMenuHrefs(menus: Menu[]): string[] {
  const hrefs: string[] = []
  const walk = (nodes: Menu[]) => {
    for (const node of nodes) {
      if (node.href) hrefs.push(node.href)
      if (node.children?.length) walk(node.children)
    }
  }
  walk(menus)
  return hrefs
}

/**
 * 递归收集菜单树里出现的全部名称（目录 + 菜单 + 功能点）
 * 真实后端的 href 与本地约定不一致（后端 `/cargo-owner/list`、本地 `/shipper/list`），
 * 所以判断「后端是否已经下发某个模块」不能只看 href，还要看中文名称。
 * @param menus 菜单树
 * @returns 名称集合
 */
export function collectMenuTexts(menus: Menu[]): Set<string> {
  const texts = new Set<string>()
  const walk = (nodes: Menu[]) => {
    for (const node of nodes) {
      if (node.text) texts.add(node.text)
      if (node.children?.length) walk(node.children)
    }
  }
  walk(menus)
  return texts
}

/**
 * 把后端菜单的 href 改写成本地已实现的路由
 *
 * 真实后端下发的是参考项目的路径（`/cargo-owner/list`、`/vehicle/truck`），
 * 前端路由是 `/shipper/list`、`/vehicle/vehicle-list`，不映射会直接 404。
 * 按菜单中文名匹配本地菜单树，匹配不到的保留原 href（说明该页面前端还没做）。
 * @param menus 后端返回的菜单树
 * @returns href 已映射的菜单树
 */
export function remapMenuHrefs(menus: Menu[]): Menu[] {
  const index = buildLocalPathIndex()
  const localPaths = new Set([
    ...collectSidebarPaths(),
    ...Object.keys(enterprisePaths),
    enterpriseDetailPath,
    ...IMPLEMENTED_BACKEND_PAGES.map((page) => page.path)
  ])
  const walk = (nodes: Menu[]): Menu[] =>
    nodes.map((node) => {
      if (node.children?.length) return { ...node, children: walk(node.children) }
      const match = node.href?.match(/^([^?#]*)(.*)$/)
      const path = match?.[1]
      const suffix = match?.[2] ?? ''
      if (path && localPaths.has(path)) return node
      const local = (path && BACKEND_MENU_PATHS[path]) || index.get(node.text.trim())
      return local ? { ...node, href: local + suffix } : node
    })
  return walk(menus)
}

/**
 * 合并后端菜单与本地菜单兜底
 * 逐节点比对：名称或 href 任一命中后端菜单，就认为该节点后端已下发，从本地兜底里剔除；
 * 目录被整体剔除时其子节点一并丢弃，剔除后为空的目录不再追加。
 * @param menus 后端返回的菜单树
 * @returns 合并后的菜单树
 */
export function mergeBusinessMenu(menus: Menu[]): Menu[] {
  // 先把后端 href 映射成本地路由，映射后 href 与名称都能参与去重
  const visible = remapMenuHrefs(normalizeMenus(menus))
  // 后端一条菜单都没给（接口异常/旧版本接口）：整棵本地菜单兜底
  if (!visible.length) return buildSidebarMenus()

  const hrefs = new Set(collectMenuHrefs(visible))
  const texts = collectMenuTexts(visible)

  const prune = (nodes: Menu[]): Menu[] => {
    const kept: Menu[] = []
    for (const node of nodes) {
      if (texts.has(node.text) || (node.href && hrefs.has(node.href))) continue
      if (node.children?.length) {
        const children = prune(node.children)
        if (!children.length) continue
        kept.push({ ...node, children })
        continue
      }
      kept.push(node)
    }
    return kept
  }

  return [...visible, ...prune(buildSidebarMenus())]
}

export { buildSidebarMenus, SIDEBAR_MENU_TREE }
