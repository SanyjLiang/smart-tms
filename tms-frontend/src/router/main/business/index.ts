import type { RouteRecordRaw } from 'vue-router'
import { enterprisePaths, enterpriseDetailPath, helpReaderPath } from '@/views/enterprise/routes'
import { SIDEBAR_MENU_TREE, isGroup, type MenuGroupConfig, type MenuLeafConfig } from '@/config/menu'
import { BUSINESS_PATHS } from '@/config/business'
import { assetModules } from '@/views/fixed-asset/modules'

/**
 * 业务菜单路由（按参考项目 SmartTMS 的菜单树自动生成）
 *
 * - 已由独立模块注册的路径（货主/订单/运单）跳过，避免重复注册；
 * - 司机/车辆/挂车走通用列表页 `EntityListPage`（配置见 `views/business/entity-configs.ts`）；
 * - 运输业务页面使用各自的组件，其他待开发菜单使用 `ScaffoldPage`。
 */

/** 已由 `router/main/{shipper,order,waybill}` 注册，避免重复 */
const REGISTERED_ELSEWHERE = new Set([
  '/shipper/list',
  '/shipper/add',
  '/order/list',
  '/order/add',
  '/waybill/waybill-list'
])

/** ready 且走通用实体列表页的路径 → 实体 key（对应 entity-configs.ts） */
const ENTITY_ROUTES: Record<string, string> = {
  '/driver/list': 'driver',
  '/vehicle/vehicle-list': 'vehicle',
  '/bracket/list': 'bracket',
  // 维保
  '/vehicle-repair/index': 'vehicleRepair',
  '/business/business-material/repair-place': 'repairPlace',
  '/insurance/insurance-list': 'insurance',
  '/vehicle-review/index': 'vehicleReview',
  '/vehicle-maintenance/index': 'vehicleMaintenance',
  // 油卡 / ETC
  '/card/etc': 'etcCard',
  '/card/oil': 'oilCard',
  // 业务资料
  '/business-material/goods': 'goods',
  '/business/business-material/business-type': 'businessType',
  '/business/business-material/business-company': 'businessCompany',
  '/business/business-material/customs-broker': 'customsBroker',
  '/business/business-material/cabinet': 'cabinet',
  '/business/business-material/yard': 'yard',
  '/business/business-material/cost-item/cost-item-list': 'costItem',
  '/business/business-material/contract-template/contract-template-list': 'contractTemplate',
  '/business/business-material/contract-type/contract-type-list': 'contractType',
  // 耗材
  '/fixed-asset/stock': 'consumable',
  '/fixed-asset/consumables-purchase': 'consumablePurchase',
  '/fixed-asset/consumables-requisition': 'consumableRequisition',
  '/fixed-asset/consumables-check': 'consumableCheck'
}

/** 有独立页面（非配置驱动）的路径 → 组件 */
const CUSTOM_PAGES: Record<string, () => Promise<unknown>> = {
  '/fleet/list': () => import('@/views/fleet/FleetListPage.vue'),
  '/business/business-material/track-query': () => import('@/views/business/TrackQueryPage.vue'),
  '/business/oa/notice': () => import('@/views/notice/NoticeListPage.vue')
}

const TRANSPORT_ROUTES: Record<string, RouteRecordRaw['component']> = {
  [BUSINESS_PATHS.transportRoutes]: () => import('@/views/business/TransportRoutes.vue'),
  [BUSINESS_PATHS.contractList]: () => import('@/views/business/Contracts.vue'),
  [BUSINESS_PATHS.expiredCertificates]: () => import('@/views/business/ExpiredCertificates.vue'),
  [BUSINESS_PATHS.networkFreightOrders]: () => import('@/views/business/NetworkFreight.vue'),
  [BUSINESS_PATHS.networkFreightWaybills]: () => import('@/views/business/NetworkFreight.vue')
}
const FIXED_ASSETS = new Map(assetModules.map((module) => [module.path, module]))

/** 本批已实现的费用 / 财务页面（路径 → 组件） */
const PAGE_ROUTES: Record<string, () => Promise<unknown>> = {
  '/car-cost/subject': () => import('@/views/finance/cost-subject/Index.vue'),
  '/car-cost/cost-review/cost-review-list': () => import('@/views/finance/cost-review/Index.vue'),
  '/car-cost/salary/salary-list': () => import('@/views/finance/salary/Index.vue'),
  '/car-cost/report/day-stastics': () => import('@/views/finance/reports/CostDaily.vue'),
  '/car-cost/report/month-statistic': () => import('@/views/finance/reports/CostMonthly.vue'),
  '/menu/car-cost/day-or-month-statistic': () => import('@/views/finance/reports/VehicleReport.vue'),
  '/pay/pay-order-list': () => import('@/views/finance/pay-cash/Index.vue'),
  '/pay/oil-card-recharge-list': () => import('@/views/finance/pay-oil/Index.vue'),
  '/waybill/waybill-pay-list': () => import('@/views/finance/settle/Index.vue'),
  '/finance/receive-order-check': () => import('@/views/finance/receive-check/Index.vue'),
  '/invoice/apply-invoice': () => import('@/views/finance/invoice/Index.vue'),
  '/receive-order/list': () => import('@/views/finance/receive-verify/Index.vue'),
  /* 统计报表（j10 统计服务 /statistics） */
  '/report/shipper/new': () => import('@/views/report/CustomerNew.vue'),
  '/report/shipper/order': () => import('@/views/report/CustomerOrders.vue'),
  '/report/employee-sales': () => import('@/views/report/SaleTargetMatrix.vue'),
  '/report/shipper-profit': () => import('@/views/report/CustomerProfit.vue'),
  '/report/receive/order': () => import('@/views/report/CustomerReceive.vue'),
  '/report/custom-daily-report': () => import('@/views/report/CustomerDaily.vue'),
  '/report/customer-service-receive': () => import('@/views/report/CustomerServiceCost.vue'),
  '/report/customer-service-daily-report': () => import('@/views/report/CustomerServiceDaily.vue'),
  '/report/customer-waybill-count': () => import('@/views/report/CustomerServiceProgress.vue'),
  '/report/sale-receive': () => import('@/views/report/SaleCost.vue'),
  '/report/sales-daily-report': () => import('@/views/report/SaleDaily.vue'),
  '/report/waybill-receive-amount': () => import('@/views/report/SaleReceive.vue'),
  '/report/operate-daily-report': () => import('@/views/report/OperateDaily.vue'),
  '/report/waybill/report': () => import('@/views/report/WaybillProfit.vue'),
  '/report/waybill-vehicle-count': () => import('@/views/report/VehicleWaybill.vue'),
  '/capital-flow': () => import('@/views/report/CapitalFlow.vue'),
  '/report/oil-card-rate': () => import('@/views/report/OilCardRate.vue'),
  /* 系统设置 / 系统日志 / 业务资料 / 应付（本批补齐的独立入口） */
  '/system-settings/region': () => import('@/views/system-settings/region/Index.vue'),
  '/system-settings/file': () => import('@/views/system-settings/file/Index.vue'),
  '/system-log/document': () => import('@/views/system-log/document/Index.vue'),
  '/in-transit/weekly': () => import('@/views/finance/reports/CostWeekly.vue')
}

/** 指向已实现页面的菜单项：重定向（目前没有，保留结构方便后续加） */
const REDIRECTS: Record<string, string> = {}

/** 收集菜单叶子节点 */
function collectLeaves(): MenuLeafConfig[] {
  const leaves: MenuLeafConfig[] = []
  const walk = (nodes: Array<MenuLeafConfig | MenuGroupConfig>) => {
    for (const node of nodes) {
      if (isGroup(node)) walk(node.children)
      else leaves.push(node)
    }
  }
  walk(SIDEBAR_MENU_TREE)
  return leaves
}

/** 由路径生成稳定的路由 name（\W 替换为 _） */
function routeName(path: string) {
  return 'Biz' + path.replace(/[^a-zA-Z0-9]/g, '_')
}

const routes: RouteRecordRaw[] = [{
  path: '/payable/payment',
  name: routeName('/payable/payment'),
  meta: { label: '付款记录' },
  component: () => import('@/views/payable/payment/Index.vue')
}, {
  path: helpReaderPath,
  name: routeName(helpReaderPath),
  meta: { label: '阅读帮助' },
  component: () => import('@/views/enterprise/HelpReader.vue')
}]

// 兼容后端菜单和历史书签中的旧地址
routes.push({
  path: '/base-data/contract-template',
  name: routeName('/base-data/contract-template'),
  meta: { label: '合同模板', entity: 'contractTemplate', keepAlive: true },
  component: () => import('@/views/business/EntityListPage.vue')
})

for (const leaf of collectLeaves()) {
  if (REGISTERED_ELSEWHERE.has(leaf.path)) continue

  const enterprise = enterprisePaths[leaf.path]
  if (enterprise || leaf.path === enterpriseDetailPath) {
    routes.push({
      path: leaf.path,
      name: routeName(leaf.path),
      meta: { label: leaf.text },
      props: enterprise ? { kind: enterprise } : undefined,
      component: enterprise
        ? () => import('@/views/enterprise/EnterprisePage.vue')
        : () => import('@/views/enterprise/EnterpriseDetail.vue')
    })
    continue
  }

  const redirect = REDIRECTS[leaf.path]
  if (redirect) {
    routes.push({
      path: leaf.path,
      name: routeName(leaf.path),
      redirect,
      meta: { label: leaf.text }
    })
    continue
  }

  const transport = TRANSPORT_ROUTES[leaf.path]
  if (transport) {
    routes.push({
      path: leaf.path,
      name: routeName(leaf.path),
      meta: { label: leaf.text },
      component: transport
    })
    continue
  }

  const asset = FIXED_ASSETS.get(leaf.path)
  if (asset) {
    routes.push({
      path: leaf.path,
      name: routeName(leaf.path),
      meta: { label: leaf.text },
      props: { module: asset },
      component: () => import('@/views/fixed-asset/FixedAssetPage.vue')
    })
    continue
  }

  const entity = ENTITY_ROUTES[leaf.path]
  if (entity) {
    routes.push({
      path: leaf.path,
      name: routeName(leaf.path),
      meta: { label: leaf.text, entity, keepAlive: true },
      component: () => import('@/views/business/EntityListPage.vue')
    })
    continue
  }

  const page = PAGE_ROUTES[leaf.path]
  if (page) {
    routes.push({
      path: leaf.path,
      name: routeName(leaf.path),
      meta: { label: leaf.text },
      component: page
    })
    continue
  }

  const custom = CUSTOM_PAGES[leaf.path]
  if (custom) {
    routes.push({
      path: leaf.path,
      name: routeName(leaf.path),
      meta: { label: leaf.text, keepAlive: true },
      component: custom as never
    })
    continue
  }

  routes.push({
    path: leaf.path,
    name: routeName(leaf.path),
    meta: { label: leaf.text },
    props: { title: leaf.text, path: leaf.path, note: leaf.note ?? '' },
    component: () => import('@/views/business/ScaffoldPage.vue')
  })
}

export default routes
