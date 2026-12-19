import type { Menu } from '@/apis/login/type'

/**
 * PC 管理端侧栏菜单树（对齐参考项目 SmartTMS 的 t_menu：目录 → 菜单 → 子菜单）
 *
 * 数据来源：参考项目 `1024_tms_init.sql` 的 t_menu（668 行），
 * 这里按截图/菜单结构裁剪出平台端实际使用的分组，路径沿用参考项目约定
 * （与我们已实现的 `/shipper/list`、`/order/list`、`/waybill/waybill-list` 完全一致）。
 *
 * 页面状态：
 * - `ready`：已实现真实页面（列表页 + CRUD）
 * - `scaffold`：路由已注册、菜单可点（落到统一的「模块建设中」页），等对应负责人补页面
 */

/** 菜单项定义 */
export interface MenuLeafConfig {
  /** 菜单名称 */
  text: string
  /** 路由地址（全局唯一） */
  path: string
  /** 图标名（resolveMenuIcon 解析，未收录时回退默认图标） */
  icon?: string
  /** 页面状态 */
  status: 'ready' | 'scaffold'
  /** 备注：该菜单对应的参考实现/负责人说明 */
  note?: string
}

/** 一级目录定义 */
export interface MenuGroupConfig {
  /** 目录名称 */
  text: string
  /** 目录图标 */
  icon?: string
  /** 子菜单（可再嵌套目录） */
  children: Array<MenuLeafConfig | MenuGroupConfig>
}

/** 判断节点是否为目录（有 children） */
export function isGroup(node: MenuLeafConfig | MenuGroupConfig): node is MenuGroupConfig {
  return Array.isArray((node as MenuGroupConfig).children)
}

/** 侧栏菜单树 */
export const SIDEBAR_MENU_TREE: MenuGroupConfig[] = [
  {
    text: '消息通知',
    icon: 'IconChatDotRound',
    children: [
      { text: '消息通知', path: '/business/oa/message', status: 'ready' },
      { text: '通知/公告', path: '/notice/notice-employee-list', status: 'ready' }
    ]
  },
  {
    text: '货主管理',
    icon: 'IconGoods',
    children: [
      { text: '新建货主', path: '/shipper/add', status: 'ready', note: '合并到货主列表的「新建货主」弹窗' },
      { text: '货主管理', path: '/shipper/list', status: 'ready' }
    ]
  },
  {
    text: '车务管理',
    icon: 'IconVan',
    children: [
      { text: '挂车管理', path: '/bracket/list', status: 'ready' },
      { text: '车辆管理', path: '/vehicle/vehicle-list', status: 'ready' },
      { text: '司机管理', path: '/driver/list', status: 'ready' },
      { text: '车队管理', path: '/fleet/list', status: 'ready', note: '车队 CRUD + 司机/车辆/银行卡绑定' },
      { text: '轨迹查询', path: '/business/business-material/track-query', status: 'ready', note: '演示数据，待接 GPS 轨迹服务' }
    ]
  },
  {
    text: '维保管理',
    icon: 'IconSetting',
    children: [
      { text: '维修管理', path: '/vehicle-repair/index', status: 'ready' },
      { text: '维修地点', path: '/business/business-material/repair-place', status: 'ready' },
      { text: '保险管理', path: '/insurance/insurance-list', status: 'ready', note: '对应 t_insurance' },
      { text: '审车登记', path: '/vehicle-review/index', status: 'ready' },
      { text: '车辆保养', path: '/vehicle-maintenance/index', status: 'ready' }
    ]
  },
  {
    text: '业务资料',
    icon: 'IconFiles',
    children: [
      { text: '货物管理', path: '/business-material/goods', status: 'ready', note: '对应 t_material_goods' },
      { text: '企业信息', path: '/business/oa/enterprise', status: 'ready' },
      { text: '业务类型', path: '/business/business-material/business-type', status: 'ready' },
      { text: '船公司', path: '/business/business-material/business-company', status: 'ready' },
      { text: '报关行', path: '/business/business-material/customs-broker', status: 'ready' },
      { text: '柜型', path: '/business/business-material/cabinet', status: 'ready' },
      { text: '堆场', path: '/business/business-material/yard', status: 'ready' },
      { text: '费用项目', path: '/business/business-material/cost-item/cost-item-list', status: 'ready', note: '对应 t_cost_item，调度/费用表单选项来源' },
      { text: '合同模板', path: '/business/business-material/contract-template/contract-template-list', status: 'ready', note: '对应 t_contract_template，合同类型要引用' },
      { text: '合同类型', path: '/business/business-material/contract-type/contract-type-list', status: 'ready', note: '对应 t_contract_type' }
    ]
  },
  {
    text: '油卡管理',
    icon: 'IconMoney',
    children: [
      { text: 'ETC管理', path: '/card/etc', status: 'ready', note: '对应 t_etc' },
      { text: '油卡管理', path: '/card/oil', status: 'ready', note: '对应 t_oil_card' }
    ]
  },
  {
    text: '运输业务',
    icon: 'IconTickets',
    children: [
      { text: '新建订单', path: '/order/add', status: 'ready' },
      { text: '订单管理', path: '/order/list', status: 'ready' },
      { text: '运单管理', path: '/waybill/waybill-list', status: 'ready' },
      { text: '合同管理', path: '/contract/list', status: 'ready' },
      { text: '到期证件', path: '/expire/certificate', status: 'ready' },
      { text: '网货订单管理', path: '/nft/order/list', status: 'ready' },
      { text: '网货运单管理', path: '/nft/waybill/waybill-list', status: 'ready' },
      { text: '运输路线', path: '/business/business-material/transport-route', status: 'ready' }
    ]
  },
  {
    text: '在途费用',
    icon: 'IconList',
    children: [
      { text: '费用科目', path: '/car-cost/subject', status: 'ready', note: '对应 t_car_cost_category' },
      { text: '车辆日/月报表', path: '/menu/car-cost/day-or-month-statistic', status: 'ready' },
      { text: '工资填报', path: '/car-cost/salary/salary-list', status: 'ready' },
      { text: '费用审核', path: '/car-cost/cost-review/cost-review-list', status: 'ready' },
      { text: '费用日报', path: '/car-cost/report/day-stastics', status: 'ready' },
      { text: '费用月报', path: '/car-cost/report/month-statistic', status: 'ready' },
      { text: '费用周报', path: '/in-transit/weekly', status: 'ready', note: '按自然周汇总车辆费用' }
    ]
  },
  {
    text: '财务应付',
    icon: 'IconMoney',
    children: [
      { text: '应付现金', path: '/pay/pay-order-list', status: 'ready', note: '对应 t_pay_order' },
      { text: '应付油卡', path: '/pay/oil-card-recharge-list', status: 'ready', note: '对应 t_waybill_oil_card_recharge_apply' }
    ]
  },
  {
    text: '财务应收',
    icon: 'IconMoney',
    children: [
      { text: '提交核算', path: '/waybill/waybill-pay-list', status: 'ready' },
      { text: '应收核算', path: '/finance/receive-order-check', status: 'ready' },
      { text: '申请开票', path: '/invoice/apply-invoice', status: 'ready', note: '对应 t_oa_invoice' },
      { text: '应收核销', path: '/receive-order/list', status: 'ready', note: '对应 t_receive_order' }
    ]
  },
  {
    text: '企业办公',
    icon: 'IconUser',
    children: [
      { text: '组织架构', path: '/employee/department', status: 'ready' },
      { text: '角色管理', path: '/employee/role', status: 'ready' },
      { text: 'APP轮播', path: '/pic-list', status: 'ready' },
      { text: '企业详情', path: '/business/oa/enterprise/enterprise-detail', status: 'ready' },
      { text: '审批列表', path: '/business/oa/flow', status: 'ready' },
      { text: '通知/公告', path: '/business/oa/notice', status: 'ready' },
      { text: '费用管理', path: '/oa/cost', status: 'ready' }
    ]
  },
  {
    text: '统计报表',
    icon: 'IconTrendCharts',
    children: [
      { text: '客户新增', path: '/report/shipper/new', status: 'ready' },
      { text: '客户下单', path: '/report/shipper/order', status: 'ready' },
      { text: '销售目标完成表', path: '/report/employee-sales', status: 'ready' },
      { text: '客户毛利', path: '/report/shipper-profit', status: 'ready' },
      { text: '客户应收', path: '/report/receive/order', status: 'ready' },
      { text: '客户日报', path: '/report/custom-daily-report', status: 'ready' },
      { text: '客服成本', path: '/report/customer-service-receive', status: 'ready' },
      { text: '客服日报', path: '/report/customer-service-daily-report', status: 'ready' },
      { text: '客服日推进', path: '/report/customer-waybill-count', status: 'ready' },
      { text: '销售成本', path: '/report/sale-receive', status: 'ready' },
      { text: '销售日报', path: '/report/sales-daily-report', status: 'ready' },
      { text: '销售目标', path: '/report/employee-sales-target', status: 'ready' },
      { text: '销售应收', path: '/report/waybill-receive-amount', status: 'ready' },
      { text: '运营日报', path: '/report/operate-daily-report', status: 'ready' },
      { text: '运单利润', path: '/report/waybill/report', status: 'ready' },
      { text: '车辆运单', path: '/report/waybill-vehicle-count', status: 'ready' },
      { text: '资金流水', path: '/capital-flow', status: 'ready', note: '对应资金流水表' },
      { text: '外调车油卡比例', path: '/report/oil-card-rate', status: 'ready' }
    ]
  },
  {
    text: '固定资产',
    icon: 'IconBox',
    children: [
      {
        text: '基础数据',
        children: [
          { text: '存放位置', path: '/fixed-asset/location', status: 'ready' },
          { text: '分类管理', path: '/fixed-asset/category', status: 'ready' }
        ]
      },
      {
        text: '资产管理',
        children: [
          { text: '资产清单', path: '/fixed-asset/asset', status: 'ready' },
          { text: '资产采购', path: '/fixed-asset/purchase', status: 'ready' },
          { text: '资产领用', path: '/fixed-asset/requisition', status: 'ready' },
          { text: '资产退还', path: '/fixed-asset/revert', status: 'ready' },
          { text: '资产借用', path: '/fixed-asset/borrow', status: 'ready' },
          { text: '资产归还', path: '/fixed-asset/back', status: 'ready' },
          { text: '资产调拨', path: '/fixed-asset/allocation', status: 'ready' },
          { text: '资产转移', path: '/fixed-asset/transfer', status: 'ready' },
          { text: '维修登记', path: '/fixed-asset/repair/repair-list', status: 'ready' },
          { text: '资产报废', path: '/fixed-asset/scrap', status: 'ready' },
          { text: '盘点', path: '/fixed-asset/check', status: 'ready' },
          { text: '折旧明细表', path: '/fixed-asset/statement/depreciation', status: 'ready' },
          { text: '资产折旧', path: '/fixed-asset/depreciation', status: 'ready' }
        ]
      },
      {
        text: '低值易耗品',
        children: [
          { text: '耗材清单', path: '/fixed-asset/stock', status: 'ready' },
          { text: '耗材入库', path: '/fixed-asset/consumables-purchase', status: 'ready' },
          { text: '耗材领用', path: '/fixed-asset/consumables-requisition', status: 'ready' },
          { text: '耗材盘点', path: '/fixed-asset/consumables-check', status: 'ready' }
        ]
      }
    ]
  },
  {
    text: '系统设置',
    icon: 'IconSetting',
    children: [
      { text: '菜单管理', path: '/menu/list', status: 'ready' },
      { text: '系统参数', path: '/setting/config', status: 'ready' },
      { text: '数据字典', path: '/setting/dict', status: 'ready' },
      { text: '移动APP', path: '/support/mobile-app/mobile-app-list', status: 'ready' },
      { text: '地区管理', path: '/system-settings/region', status: 'ready', note: '省、市、区县、街道乡镇四级地区' },
      { text: '文件管理', path: '/system-settings/file', status: 'ready', note: '对应 t_file' }
    ]
  },
  {
    text: '系统日志',
    icon: 'IconDocument',
    children: [
      { text: '意见反馈', path: '/setting/feedback', status: 'ready' },
      { text: '操作日志', path: '/setting/operate-log', status: 'ready' },
      { text: '单据日志', path: '/system-log/document', status: 'ready', note: '对应 t_data_tracer，按单据追溯' },
      { text: '更新日志', path: '/system/change-log', status: 'ready' },
      { text: '登录日志', path: '/login/log', status: 'ready' },
      { text: '帮助文档', path: '/help-doc/help-doc-manage-list', status: 'ready' }
    ]
  }
]

/** 递归收集菜单里配置的跳转地址（仅叶子菜单） */
export function collectSidebarPaths(): string[] {
  const paths: string[] = []
  const walk = (nodes: Array<MenuLeafConfig | MenuGroupConfig>) => {
    for (const node of nodes) {
      if (isGroup(node)) walk(node.children)
      else paths.push(node.path)
    }
  }
  walk(SIDEBAR_MENU_TREE)
  return paths
}

/**
 * 本地菜单「名称 → 路由」索引（仅叶子菜单）
 *
 * 真实后端下发的菜单 href 是参考项目那套（`/cargo-owner/list`、`/vehicle/truck`），
 * 与我们已实现的路由（`/shipper/list`、`/vehicle/vehicle-list`）对不上，直接点会 404。
 * 这里按中文名称做一层映射，把后端 href 改写成本地路由。
 */
export function buildLocalPathIndex(): Map<string, string> {
  const index = new Map<string, string>()
  const walk = (nodes: Array<MenuLeafConfig | MenuGroupConfig>) => {
    for (const node of nodes) {
      if (isGroup(node)) walk(node.children)
      else index.set(node.text, node.path)
    }
  }
  walk(SIDEBAR_MENU_TREE)
  return index
}

/** 查找某个路径对应的菜单配置（用于占位页展示标题/说明） */
export function findMenuByPath(path: string): MenuLeafConfig | undefined {
  let found: MenuLeafConfig | undefined
  const walk = (nodes: Array<MenuLeafConfig | MenuGroupConfig>) => {
    for (const node of nodes) {
      if (isGroup(node)) {
        walk(node.children)
        continue
      }
      if (node.path === path) found = node
    }
  }
  walk(SIDEBAR_MENU_TREE)
  return found
}

/**
 * 把侧栏菜单树转成后端 Menu 结构（MenuTreeVO 形状），作为后端菜单未下发时的兜底
 * 目录取 menuType=1，菜单取 menuType=2，功能点不参与
 */
export function buildSidebarMenus(): Menu[] {
  let seq = 1000
  const toMenu = (node: MenuLeafConfig | MenuGroupConfig, pid: number): Menu => {
    seq += 1
    const id = seq
    if (isGroup(node)) {
      return {
        id,
        pid,
        text: node.text,
        icon: node.icon,
        menuType: 1,
        visibleFlag: 1,
        sort: id,
        children: node.children.map((child) => toMenu(child, id))
      }
    }
    return {
      id,
      pid,
      text: node.text,
      icon: node.icon ?? 'IconDocument',
      href: node.path,
      menuType: 2,
      visibleFlag: 1,
      sort: id
    }
  }
  return SIDEBAR_MENU_TREE.map((group) => toMenu(group, 0))
}
