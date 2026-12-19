import { noticeTypes } from './definitions'
import { useUserStore } from '@/stores/user'
import type { EnterpriseRow } from '@/apis/enterprise'
import { sameId } from '@/apis/enterprise'
import { enterpriseModules, type ModuleKey } from './definitions'

const stamp = '2026-12-07 09:00:00'
export const mockDepartments = [
  { departmentId: '11', name: '运输部', parentId: '0', sort: 1, children: [
    { departmentId: '12', name: '调度组', parentId: '11', sort: 1 }
  ] },
  { departmentId: '21', name: '财务部', parentId: '0', sort: 2 }
]
export const mockCatalogs = [
  { helpDocCatalogId: '1', name: '业务操作', parentId: '0' },
  { helpDocCatalogId: '2', name: '平台设置', parentId: '0' }
]
export const mockMenus = [
  { menuId: '31', menuName: '企业办公', menuType: 1, platformFlag: 1, parentId: '0', visibleFlag: 1 },
  { menuId: '32', menuName: '组织架构', menuType: 2, platformFlag: 1, parentId: '31', visibleFlag: 1, path: '/employee/department' },
  { menuId: '33', menuName: '新增员工', menuType: 3, platformFlag: 1, parentId: '32', visibleFlag: 1, permsIdentifier: 'employee:add' }
]
export type Collection = ModuleKey | 'departments' | 'catalogs' | 'rolePermissions' | 'roleScopes' | 'enterpriseSettings' | 'dingtalk' | 'flowConfigs'

const initial: Partial<Record<Collection, EnterpriseRow[]>> = {
  salesTargets: [{ targetId: '1', employeeId: '101', employeeName: '李晨', deptName: '调度组',
    year: 2026, month: 12, target: '280000.00', createTime: stamp, updateTime: stamp }],
  flowConfigs: [
    { flowId: '1', flowName: '运单调度审核', flowType: 1, taskList: [] },
    { flowId: '2', flowName: '油卡充值审核', flowType: 2, taskList: [
      { taskId: '24', taskType: 1, taskName: '开始节点', parentId: '0' },
      { taskId: '25', taskType: 2, taskName: '财务审核', parentId: '24',
        taskConfig: { handlerType: 2, configIdList: ['2'] } }
    ] },
    { flowId: '3', flowName: '付款审核', flowType: 3, taskList: [] },
    { flowId: '4', flowName: '收款审核', flowType: 4, taskList: [] }
  ],
  departments: mockDepartments.flatMap(({ children, ...root }) => [root, ...(children ?? [])]),
  catalogs: mockCatalogs,
  organization: [
    { employeeId: '101', actualName: '李晨', loginName: 'lichen', departmentId: '12', departmentName: '调度组', phone: '13800000001', gender: 0, roleIdList: ['1'], roleNameList: ['调度员'], disabledFlag: false },
    { employeeId: '102', actualName: '王佳', loginName: 'wangjia', departmentId: '21', departmentName: '财务部', phone: '13800000002', gender: 1, roleIdList: ['2'], roleNameList: ['财务员'], disabledFlag: false }
  ],
  roles: [
    { roleId: '1', roleName: '调度员', roleCode: 'dispatch', systemFlag: 0 },
    { roleId: '2', roleName: '财务员', roleCode: 'finance', systemFlag: 0 }
  ],
  menus: mockMenus,
  approvals: [
    { id: '1', currentTaskId: '101', businessCode: 'YD202612070001', flowTypeName: '运单调度审核', flowType: 1, queryType: 1, auditStatus: '待审核', initiator: '李晨', currentHandlerName: '管理员', createTime: stamp, auditRecordList: [] },
    { id: '2', currentTaskId: '102', businessCode: 'YD202612070002', flowTypeName: '运单调度审核', flowType: 1, queryType: 1, auditStatus: '审核中', initiator: '王佳', currentHandlerName: '管理员', createTime: stamp, auditRecordList: [] }
  ],
  messages: [{ msgId: '1', title: '运单待审核', content: '运单 YD202612070001 已提交审核。', readFlag: false, createTime: stamp }],
  notices: [{ noticeId: '1', title: '年末车辆安全检查', noticeTypeId: '1', noticeTypeName: '公告', author: '运输部', source: '安全检查小组', publishTime: stamp, contentText: '请各车队在月底前完成车辆检查并上报。', allVisibleFlag: true, noticePushType: 1, publishFlag: true, scheduledPublishFlag: false }],
  banners: [{ picId: '1', title: '运输安全提示', type: 1, imgKey: '', enableFlag: true, seq: 0, startTime: stamp }],
  enterprises: [{ enterpriseId: '1', enterpriseName: '零壹物流有限公司', enterpriseShortName: '零壹物流', type: 1, platformFlag: 1, disabledFlag: 0, unifiedSocialCreditCode: '913100000000000001', contact: '张明', contactPhone: '13800000003', address: '上海市浦东新区' }],
  enterpriseBanks: [{ bankId: '1', enterpriseId: '1', bankName: '示例银行', accountName: '零壹物流有限公司', accountNumber: '000000000001', businessFlag: true, disabledFlag: false }],
  enterpriseInvoices: [{ invoiceId: '1', enterpriseId: '1', invoiceHeads: '零壹物流有限公司', taxpayerIdentificationNumber: '913100000000000001', bankName: '示例银行', accountNumber: '000000000001', disabledFlag: false }],
  expenses: [
    { applyId: '1', applyNo: 'FY202612070001', deptName: '运输部', applyUserName: '李晨', applyDate: '2026-12-07', totalAmount: 160, status: 1, itemList: [{ applyItemName: '交通费', applyAmount: 160, remark: '客户拜访' }], logList: [] },
    { applyId: '2', applyNo: 'FY202612070002', deptName: '财务部', applyUserName: '王佳', applyDate: '2026-12-07', totalAmount: 80, status: 1, itemList: [{ applyItemName: '办公用品', applyAmount: 80 }], logList: [] }
  ],
  settings: [{ systemConfigId: '1', configName: '报表默认分页大小', configKey: 'report.pageSize', configValue: '20', createTime: stamp }],
  dictionaries: [{ dictKeyId: '1', keyName: '公告类型', keyCode: 'notice_type', itemCount: 1 }],
  dictionaryValues: [{ dictValueId: '1', dictKeyId: '1', valueName: '公告', valueCode: 'announcement', sort: 0 }],
  mobileApps: [{ id: '1', platformType: 1, versionNo: '1.0.0', newestFlag: true, forceUpdateFlag: false, updateDesc: '支持移动端运单查询。', createTime: stamp }],
  feedback: [{ feedbackId: '1', feedbackContent: '希望公告列表支持按发文类型筛选。', createUserName: '李晨', departmentName: '运输部', createTime: stamp }],
  operationLogs: [{ operateLogId: '1', operateUserName: '管理员', module: '企业办公', url: '/notice/add', successFlag: 1, method: 'POST', content: '发布公告', createTime: stamp }],
  changeLogs: [{ changeLogId: '1', version: '1.0.0', type: 2, publishAuthor: '平台运营', publicDate: '2026-12-07', content: '新增企业办公功能。' }],
  loginLogs: [{ loginLogId: '1', userName: '管理员', loginIp: '127.0.0.1', loginIpRegion: '本地', loginResult: 0, createTime: stamp }],
  help: [{ helpDocId: '1', title: '如何查看企业公告', helpDocCatalogId: '1', helpDocCatalogName: '业务操作', author: '平台运营', sort: 0, contentText: '打开消息通知下的通知/公告菜单，点击查看对应公告。', createTime: stamp }]
}

function storageKey(collection: Collection) {
  const user = useUserStore().getUser
  return 'tms:enterprise:v1:' + (user?.enterpriseId ?? 'mock') + ':' + (user?.id ?? 'mock') + ':' + collection
}

export function mockList(collection: Collection): EnterpriseRow[] {
  const cached = localStorage.getItem(storageKey(collection))
  const rows: EnterpriseRow[] = cached ? JSON.parse(cached) : structuredClone(initial[collection] ?? [])
  if (collection !== 'notices') return rows
  return rows.map((row) => {
    const type = noticeTypes.find((item) => item.noticeTypeName === row.noticeTypeName)
    return type ? { ...row, noticeTypeId: type.noticeTypeId } : row
  })
}

export function setMockList(collection: Collection, rows: EnterpriseRow[]) {
  localStorage.setItem(storageKey(collection), JSON.stringify(rows))
}

export function mockSave(collection: Collection, idKey: string, row: EnterpriseRow, editing = false) {
  const rows = mockList(collection)
  if (editing) {
    const index = rows.findIndex((item) => sameId(item[idKey], row[idKey]))
    if (index < 0) throw new Error('记录已不存在，请刷新列表')
    rows[index] = { ...rows[index], ...row }
  } else {
    rows.unshift({ createTime: new Date().toLocaleString('sv-SE'), ...row, [idKey]: row[idKey] ?? String(Date.now()) })
  }
  setMockList(collection, rows)
}

export function mockRemove(collection: Collection, idKey: string, id: unknown) {
  setMockList(collection, mockList(collection).filter((row) => !sameId(row[idKey], id)))
}

export function mockVisibleNotices() {
  const user = useUserStore().getUser
  const employee = mockList('organization').find((row) => sameId(row.employeeId, user?.id))
  return mockList('notices').filter((row) =>
    (row.publishFlag || (row.scheduledPublishFlag && row.publishTime && new Date(row.publishTime) <= new Date())) &&
    (row.allVisibleFlag || row.visibleRangeList?.some((range: EnterpriseRow) => range.dataType === 1
      ? sameId(range.dataId, user?.id)
      : sameId(range.dataId, employee?.departmentId)))
  )
}

const searchFields: Record<string, string[]> = {
  keyword: ['title', 'actualName', 'loginName', 'phone', 'module', 'url', 'content', 'keyName', 'keyCode'],
  keywords: ['title', 'author', 'source', 'documentNumber', 'applyNo', 'applyUserName', 'accountName', 'accountNumber', 'bankName', 'invoiceHeads', 'taxpayerIdentificationNumber'],
  searchWord: ['title', 'content', 'createUserName', 'feedbackContent'],
  keyWords: ['businessCode', 'initiator', 'remark', 'userName', 'loginIp']
}

const dateFilters: Record<string, [string, boolean]> = {
  startDate: ['createTime', true], endDate: ['createTime', false],
  beginTime: ['createTime', true], endTime: ['createTime', false],
  publishTimeStart: ['publishTime', true], publishTimeBegin: ['publishTime', true], publishTimeEnd: ['publishTime', false],
  applyDateStart: ['applyDate', true], applyDateEnd: ['applyDate', false]
}

export function mockFilter(rows: EnterpriseRow[], key: ModuleKey, filters: EnterpriseRow) {
  return rows.filter((row) => Object.entries(filters).every(([name, value]) => {
    if (value == null || value === '') return true
    if (name === 'auditStatus') return value === 0 || ({
      1: '待审核', 2: '审核中', 3: '通过', 4: '驳回', 5: '抄送', 9: '撤销'
    } as Record<string, string>)[String(value)] === row.auditStatus
    if (name === 'notViewFlag') return !row.viewFlag
    if (key === 'messages' && name === 'readFlag') return Number(row.readFlag) === value
    const search = key === 'salesTargets' && name === 'keyword' ? ['employeeName'] : searchFields[name]
    if (search) return search.some((field) => String(row[field] ?? '').toLowerCase().includes(String(value).toLowerCase()))
    const bound = dateFilters[name] ?? (name === 'startTime' ? ['createTime', true] as const : undefined)
    if (bound) {
      const actual = String(row[key === 'changeLogs' ? 'publicDate' : bound[0]] ?? '').replace('T', ' ')
      const expected = String(value).replace('T', ' ')
      return bound[1] ? actual.slice(0, expected.length) >= expected : actual.slice(0, expected.length) <= expected
    }
    if (typeof value === 'number' || typeof value === 'boolean' || /Id$/.test(name)) return sameId(row[name], value)
    return String(row[key === 'expenses' && name === 'departmentName' ? 'deptName' : name] ?? '').toLowerCase().includes(String(value).toLowerCase())
  }))
}

export function mockDetails(key: ModuleKey, row: EnterpriseRow) {
  const module = enterpriseModules[key]
  const current = (key === 'employeeNotices' ? mockVisibleNotices() : mockList(key))
    .find((item) => sameId(item[module.id], row[module.id]))
  if (!current) throw new Error('记录已不存在，请刷新列表')
  if (key === 'employeeNotices' && !current.viewFlag)
    mockSave('notices', 'noticeId', { noticeId: current.noticeId, viewFlag: true, pageViewCount: (current.pageViewCount ?? 0) + 1 }, true)
  return current
}
