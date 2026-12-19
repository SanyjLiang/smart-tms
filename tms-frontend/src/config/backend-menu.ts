/** 后端菜单与本地名称不同或同名有歧义时，按原始路径确定业务含义。 */
export const BACKEND_MENU_PATHS: Readonly<Record<string, string>> = {
  '/system-settings/enterprise': '/business/oa/enterprise',
  '/enterprise-office/organization': '/employee/department',
  '/enterprise-office/performance': '/report/employee-sales-target',
  '/enterprise-office/notice': '/business/oa/notice',
  '/notify/notice': '/notice/notice-employee-list',
  '/report/service-follow': '/report/customer-waybill-count'
}

/**
 * 后端已下发、前端已补齐业务实现的独立入口。
 *
 * 这 6 个路径此前只挂 `ScaffoldPage` 展示建设状态，现在都有真实业务页面；
 * 保留清单用于把后端菜单里的同义路径映射到本地路由（见 `remapMenuHrefs`）。
 */
export const IMPLEMENTED_BACKEND_PAGES = [
  { path: '/system-settings/region', title: '地区管理', note: '省/市/区三级地区维护（t_area），支持树形浏览、增删改、启停与上下级联动。' },
  { path: '/system-settings/file', title: '文件管理', note: '统一文件库（t_file），支持上传、预览、下载、编辑与删除。' },
  { path: '/base-data/contract-template', title: '合同模板', note: '合同模板管理（t_contract_template），含变量占位与实时预览。' },
  { path: '/in-transit/weekly', title: '费用周报', note: '按 ISO 自然周汇总车辆费用，与费用日报/月报同数据源。' },
  { path: '/payable/payment', title: '付款记录', note: '后端 /payable/payment 公用接口组的前端承载页：付款流水查询与付款入口。' },
  { path: '/system-log/document', title: '单据日志', note: '单据操作轨迹（t_data_tracer），与接口访问类的操作日志区分。' }
] as const
