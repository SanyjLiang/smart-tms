import type { ModuleKey } from './definitions'

export const enterprisePaths: Readonly<Partial<Record<string, ModuleKey>>> = {
  '/employee/department': 'organization',
  '/employee/role': 'roles',
  '/menu/list': 'menus',
  '/business/oa/flow': 'approvals',
  '/business/oa/message': 'messages',
  '/notice/notice-employee-list': 'employeeNotices',
  '/business/oa/notice': 'notices',
  '/pic-list': 'banners',
  '/business/oa/enterprise': 'enterprises',
  '/oa/cost': 'expenses',
  '/report/employee-sales-target': 'salesTargets',
  '/setting/config': 'settings',
  '/setting/dict': 'dictionaries',
  '/support/mobile-app/mobile-app-list': 'mobileApps',
  '/setting/feedback': 'feedback',
  '/setting/operate-log': 'operationLogs',
  '/system/change-log': 'changeLogs',
  '/login/log': 'loginLogs',
  '/help-doc/help-doc-manage-list': 'help'
}
export const enterpriseDetailPath = '/business/oa/enterprise/enterprise-detail'
export const helpReaderPath = '/help-doc/user-view'
