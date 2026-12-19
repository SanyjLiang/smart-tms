import {
  businessPage, currentEnterpriseId, enterpriseMock, enterpriseRequest, escapedHtml,
  menus, organization, roles, sameId
} from '@/apis/enterprise'
import type { EnterpriseId, EnterpriseRow } from '@/apis/enterprise'
import { enterpriseModules, noticeTypes, type Endpoint, type Module, type ModuleKey } from './definitions'
import { mockDetails, mockList, mockFilter, mockRemove, mockSave, mockVisibleNotices } from './mock'

export function request<T = unknown>(endpoint: Endpoint) {
  return enterpriseRequest<T>(endpoint.method, endpoint.url, endpoint.payload, endpoint.params)
}

export function makeTree(rows: EnterpriseRow[], id: string, parent = 'parentId') {
  const nodes = rows.map((row) => ({ ...row, children: [] as EnterpriseRow[] }))
  const index = new Map(nodes.map((row) => [String((row as EnterpriseRow)[id]), row]))
  const roots: EnterpriseRow[] = []
  for (const node of nodes as EnterpriseRow[]) {
    const owner = index.get(String(node[parent]))
    if (owner && owner !== node) owner.children.push(node)
    else roots.push(node)
  }
  return roots
}

export function flatTree(rows: EnterpriseRow[]): EnterpriseRow[] {
  return rows.flatMap((row) => [row, ...flatTree(row.children ?? [])])
}

export async function auxiliary(kind: 'departments' | 'roles' | 'employees' | 'menus' | 'catalogs' | 'noticeTypes') {
  if (kind === 'noticeTypes') return noticeTypes
  if (enterpriseMock) {
    switch (kind) {
      case 'departments': return makeTree(mockList('departments'), 'departmentId')
      case 'menus': return makeTree(mockList('menus'), 'menuId')
      case 'catalogs': return makeTree(mockList('catalogs'), 'helpDocCatalogId')
      case 'roles': return mockList('roles')
      case 'employees': return mockList('organization')
    }
  }
  if (kind === 'employees') {
    const pageSize = 100
    const rows: EnterpriseRow[] = []
    for (let pageIndex = 1; ; pageIndex++) {
      const page = businessPage(await enterpriseRequest('get', organization + '/employees/query', undefined, { pageIndex, pageSize }))
      if (page.rows.length === 0) return rows
      rows.push(...page.rows)
      if (rows.length >= page.total) return rows
    }
  }
  const url = {
    departments: organization + '/departments/tree', menus: menus + '/tree', roles: roles + '/management/names',
    catalogs: '/support/helpDoc/helpDocCatalog/getAll'
  }[kind]
  const rows = businessPage(await enterpriseRequest('get', url)).rows
  return kind === 'catalogs' && rows.every((row) => !row.children?.length)
    ? makeTree(rows, 'helpDocCatalogId', 'parentId') : rows
}

export async function resolveRolePermissions(data: EnterpriseRow) {
  if (!Array.isArray(data?.selectedMenuId)) throw new Error('未获取到角色已选权限，请重试')
  const selected: EnterpriseId[] = data.selectedMenuId
  // 部分角色接口只返回已选 ID，目录由菜单服务补齐。
  const menus: EnterpriseRow[] = Array.isArray(data.menuTreeList) && data.menuTreeList.length
    ? data.menuTreeList
    : await auxiliary('menus')
  if (!menus.length) throw new Error('权限菜单为空，请重试')
  const ids = new Set<string>()
  function collect(nodes: EnterpriseRow[]) {
    for (const node of nodes) {
      if (node.menuId == null || !node.menuName) throw new Error('权限菜单数据不完整，请重试')
      ids.add(String(node.menuId))
      if (node.children?.length) collect(node.children)
    }
  }
  collect(menus)
  if (selected.some(key => !ids.has(String(key)))) {
    throw new Error('部分已选权限未在菜单中找到，已暂停保存，请重试')
  }
  return { menus, selected }
}

export async function listModule(key: ModuleKey, filters: EnterpriseRow, page: number, size: number) {
  const module: Module = enterpriseModules[key]
  const query = Object.fromEntries(Object.entries(filters).filter(([, value]) => value !== '' && value != null))
  if (enterpriseMock || module.unpaged) {
    const source = enterpriseMock
      ? key === 'employeeNotices' ? mockVisibleNotices() : mockList(key)
      : businessPage(await enterpriseRequest('get', module.url)).rows
    const rows = mockFilter(source, key, query)
    return { rows: rows.slice((page - 1) * size, page * size), total: rows.length }
  }
  const pagination = module.legacyPage ? { pageNum: page, pageSize: size } : { pageIndex: page, pageSize: size }
  if (key === 'employeeNotices') {
    for (const field of ['publishTimeStart', 'publishTimeEnd']) {
      if (typeof query[field] === 'string') query[field] = query[field].replace(' ', 'T')
    }
  }
  if (key === 'notices') query.isDeleted = 0
  const params = { ...query, ...pagination }
  return businessPage(module.legacyPage || module.listMethod === 'post'
    ? await enterpriseRequest('post', module.url, params)
    : await enterpriseRequest('get', module.url, undefined, params))
}

export async function getModuleDetail(key: ModuleKey, row: EnterpriseRow) {
  if (enterpriseMock) return mockDetails(key, row)
  const module: Module = enterpriseModules[key]
  if (!module.detail) return row
  const detail = await request<EnterpriseRow>(module.detail(row))
  if (!detail || typeof detail !== 'object') throw new Error('未取得记录详情')
  return { ...row, ...detail }
}

export async function saveModule(key: ModuleKey, form: EnterpriseRow, existing?: EnterpriseRow, context: EnterpriseRow = {}) {
  const module: Module = enterpriseModules[key]
  const editing = !!existing
  const url = editing ? module.edit : module.create
  if (!url) throw new Error('此操作不可用')
  const payload: EnterpriseRow = { ...context }
  for (const field of module.fields ?? []) {
    if (editing && field.createOnly) continue
    const value = form[field.key]
    if (value !== undefined) payload[field.key] = typeof value === 'string' ? value.trim() : value
  }
  if (editing) payload[module.id] = existing[module.id]
  if (key === 'menus' && !payload.parentId) payload.parentId = 0
  if (key === 'roles' && !editing) payload.enterpriseId = await currentEnterpriseId()
  if (key === 'notices' || key === 'help') payload.attachment ??= []
  if (key === 'notices' || key === 'help') payload.contentHtml =
    existing?.contentText === payload.contentText && existing?.contentHtml
      ? existing.contentHtml : escapedHtml(payload.contentText ?? '')
  if (key === 'notices') {
    payload.visibleRangeList = payload.allVisibleFlag ? [] : payload.visibleRangeList
    if (!payload.scheduledPublishFlag) {
      const previousTime = existing?.scheduledPublishFlag === false ? existing.publishTime : undefined
      payload.publishTime = previousTime || new Date().toLocaleString('sv-SE')
    }
    if (typeof payload.publishTime === 'string') {
      payload.publishTime = payload.publishTime.replace('T', ' ').slice(0, 19)
    }
  }
  if (key === 'expenses' && payload.applyDate?.length === 10) payload.applyDate += ' 00:00:00'
  if (key === 'enterprises' && editing) {
    if (existing.version != null) payload.version = existing.version
    delete payload.enterpriseId
    delete payload.platformFlag
  }

  if (!enterpriseMock) {
    const endpoint = key === 'enterprises' && editing ? url + '/' + encodeURIComponent(String(existing.enterpriseId)) : url
    await enterpriseRequest(editing ? module.editMethod ?? 'put' : 'post', endpoint, payload)
    return
  }
  if (key === 'organization') {
    payload.departmentName = mockList('departments').find((row) => sameId(row.departmentId, payload.departmentId))?.name
    payload.roleNameList = mockList('roles').filter((row) => payload.roleIdList?.some((id: string) => sameId(id, row.roleId))).map((row) => row.roleName)
  }
  if (key === 'salesTargets') {
    if (mockList(key).some((row) => !sameId(row.targetId, existing?.targetId)
      && sameId(row.employeeId, payload.employeeId) && row.year === payload.year && row.month === payload.month)) {
      throw new Error('该员工当月已设置销售目标')
    }
    const employee = mockList('organization').find((row) => sameId(row.employeeId, payload.employeeId))
    payload.employeeName = employee?.actualName
    payload.deptName = employee?.departmentName
    payload.updateTime = new Date().toLocaleString('sv-SE')
  }
  if (key === 'notices') {
    payload.noticeTypeName = noticeTypes.find((row) => sameId(row.noticeTypeId, payload.noticeTypeId))?.noticeTypeName
    payload.publishFlag = !payload.scheduledPublishFlag
  }
  if (key === 'banners' && !editing) payload.enableFlag = true
  if (key === 'expenses') {
    payload.applyNo = 'FY' + Date.now()
    payload.status = 1
    payload.totalAmount = payload.itemList.reduce((sum: number, item: EnterpriseRow) => sum + Number(item.applyAmount), 0)
  }
  if (key === 'enterprises' && editing) payload.enterpriseId = existing.enterpriseId
  if (key === 'help') payload.helpDocCatalogName = mockList('catalogs').find((row) => sameId(row.helpDocCatalogId, payload.helpDocCatalogId))?.name
  mockSave(key, module.id, payload, editing)
}

export async function removeModule(key: ModuleKey, row: EnterpriseRow) {
  const module: Module = enterpriseModules[key]
  if (!module.remove) throw new Error('此记录不支持删除')
  if (!enterpriseMock) {
    await request(module.remove(row))
    return
  }
  if (key === 'menus' && mockList('menus').some((item) => sameId(item.parentId, row.menuId)))
    throw new Error('请先移除该菜单的子菜单')
  if (key === 'dictionaries') {
    for (const item of mockList('dictionaryValues').filter((item) => sameId(item.dictKeyId, row.dictKeyId)))
      mockRemove('dictionaryValues', 'dictValueId', item.dictValueId)
  }
  mockRemove(key, module.id, row[module.id])
}
