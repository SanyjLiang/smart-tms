import { menus, organization, recordUrl, roles } from '@/apis/enterprise'
import type { EnterpriseMethod, EnterpriseRow } from '@/apis/enterprise'

export const noticeTypes = [
  { noticeTypeId: '1', noticeTypeName: '公告' },
  { noticeTypeId: '2', noticeTypeName: '通知' }
]

export interface Option { label: string; value: string | number | boolean }
export interface Field {
  key: string
  label: string
  type?: 'text' | 'textarea' | 'number' | 'select' | 'switch' | 'date' | 'datetime' | 'lines' | 'custom'
  required?: boolean
  options?: Option[]
  initial?: unknown
  createOnly?: boolean
}

export interface Endpoint {
  url: string
  method: EnterpriseMethod
  payload?: unknown
  params?: EnterpriseRow
}

export interface Module {
  title: string
  id: string
  url: string
  columns: Field[]
  filters?: Field[]
  fields?: Field[]
  detailFields?: Field[]
  detail?: (row: EnterpriseRow) => Endpoint
  create?: string
  edit?: string
  editMethod?: EnterpriseMethod
  remove?: (row: EnterpriseRow) => Endpoint
  listMethod?: 'get' | 'post'
  legacyPage?: boolean
  unpaged?: boolean
}

export const field = (key: string, label: string, options: Omit<Field, 'key' | 'label'> = {}): Field =>
  ({ key, label, ...options })
export const option = (label: string, value: Option['value']): Option => ({ label, value })
const pick = (key: string, label: string, options: Option[], initial?: unknown) =>
  field(key, label, { type: 'select', options, required: initial !== undefined, initial })
const required = (key: string, label: string, createOnly = false) =>
  field(key, label, { required: true, createOnly })
const text = (key: string, label: string, required = false) => field(key, label, { type: 'textarea', required })
const lines = (key: string, label: string, required = false) => field(key, label, { type: 'lines', required })
const num = (key: string, label: string, initial = 0) => field(key, label, { type: 'number', initial })
const flag = (key: string, label: string, initial = false) => field(key, label, { type: 'switch', initial })
const date = (key: string, label: string, required = false) => field(key, label, { type: 'date', required })
const time = (key: string, label: string) => field(key, label, { type: 'datetime' })
const custom = (key: string, label: string, required = false) => field(key, label, { type: 'custom', required })
const byId = (url: string, key: string, method: EnterpriseMethod = 'get') =>
  (row: EnterpriseRow): Endpoint => ({ method, url: recordUrl(url, row[key]) })
const byParam = (url: string, key: string, method: EnterpriseMethod = 'get') =>
  (row: EnterpriseRow): Endpoint => ({ method, url, params: { [key]: row[key] } })
export const send = (url: string, method: EnterpriseMethod, payload?: unknown): Endpoint =>
  ({ url, method, payload })

const binary = [option('否', 0), option('是', 1)]
const enabled = [option('启用', 0), option('禁用', 1)]
const boolEnabled = [option('启用', true), option('禁用', false)]
const menuTypes = [option('目录', 1), option('菜单', 2), option('功能点', 3)]
const enterpriseTypes = [option('非网络货运平台企业', 1), option('网络货运平台企业', 2)]
const status = [option('全部', 0), option('待审核', 1), option('审核中', 2), option('通过', 3), option('驳回', 4), option('抄送', 5), option('撤销', 9)]
const genders = [option('男', 0), option('女', 1), option('其他', 2)]
const contentText = text('contentText', '正文', true)
const remark = text('remark', '备注')
const createTime = field('createTime', '创建时间')
const noticeColumns = [
  field('title', '标题'), field('noticeTypeName', '公告类型'), field('documentNumber', '文号'),
  field('author', '作者'), field('source', '来源'), field('publishTime', '发布时间')
]
const changeTypes = [option('重大版本更新', 1), option('功能更新', 2), option('问题修复', 3)]
const loginResults = [option('成功', 0), option('失败', 1), option('退出', 2)]
const appPlatforms = [option('Android', 1), option('iOS', 2)]
const months = Array.from({ length: 12 }, (_, i) => option(`${i + 1} 月`, i + 1))
const salesTargetPath = '/performance/sales-target'
export const enterpriseFields = [
  required('enterpriseName', '企业名称'), field('enterpriseShortName', '企业简称'),
  pick('type', '企业类型', enterpriseTypes, 1), required('unifiedSocialCreditCode', '统一社会信用代码'),
  required('contact', '联系人'), required('contactPhone', '联系电话'), field('email', '电子邮箱'),
  custom('enterpriseLogo', '企业 Logo'), custom('businessLicense', '营业执照'),
  field('networkFreightTransportCode', '道路运输经营许可证'), field('province', '省份编码'),
  field('city', '城市编码'), field('district', '区县编码'), field('address', '详细地址'),
  field('websiteName', '站点名称'), field('beiAnNo', '备案号')
]

export const enterpriseModules = {
  salesTargets: {
    title: '员工业绩 · 销售目标', id: 'targetId', url: salesTargetPath + '/query-sales-target-page',
    filters: [field('keyword', '员工姓名'), field('year', '年份', { type: 'number' }), pick('month', '月份', months)],
    columns: [field('employeeName', '员工'), field('deptName', '部门'), field('year', '年份'),
      field('month', '月份'), field('target', '目标金额（元）'), field('updateName', '更新人'), field('updateTime', '更新时间')],
    detailFields: [field('employeeName', '员工'), field('deptName', '部门'), field('year', '年份'),
      field('month', '月份'), field('target', '目标金额（元）'), remark, createTime,
      field('updateName', '更新人'), field('updateTime', '更新时间')],
    fields: [custom('employeeId', '员工', true),
      field('year', '年份', { type: 'number', required: true, initial: new Date().getFullYear() }),
      pick('month', '月份', months, new Date().getMonth() + 1), required('target', '目标金额（元）'), remark],
    create: salesTargetPath + '/add-sales-target',
    edit: salesTargetPath + '/modify-sales-target',
    detail: byParam(salesTargetPath + '/query-sales-target-detail', 'targetId'),
    remove: byId(salesTargetPath + '/remove-sales-target', 'targetId', 'delete')
  },
  organization: {
    title: '组织架构', id: 'employeeId', url: organization + '/employees/query',
    filters: [field('keyword', '姓名、账号或手机号'), pick('disabledFlag', '账号状态', [option('启用', false), option('禁用', true)])],
    columns: [field('actualName', '姓名'), field('loginName', '登录账号'), field('departmentName', '部门'),
      field('phone', '手机号'), field('roleNameList', '角色'), pick('disabledFlag', '账号状态', [option('启用', false), option('禁用', true)])],
    fields: [required('actualName', '姓名'), required('loginName', '登录账号'), required('phone', '手机号'),
      pick('gender', '性别', genders, 0), custom('departmentId', '部门', true), custom('roleIdList', '角色'),
      flag('leaveFlag', '已离职'), flag('disabledFlag', '禁用账号')],
    detail: byId(organization + '/employees', 'employeeId'),
    create: organization + '/employees', edit: organization + '/employees',
    remove: (row) => send(organization + '/employees/batch', 'delete', [row.employeeId])
  },
  roles: {
    title: '角色管理', id: 'roleId', url: roles + '/management', unpaged: true,
    filters: [field('roleName', '角色名称')],
    columns: [field('roleName', '角色名称'), field('roleCode', '角色编码'), pick('systemFlag', '系统角色', binary), remark],
    fields: [required('roleName', '角色名称'), required('roleCode', '角色编码'), remark, pick('systemFlag', '系统角色', binary, 0)],
    create: roles + '/management', edit: roles + '/management',
    remove: byId(roles + '/management', 'roleId', 'delete')
  },
  menus: {
    title: '菜单管理', id: 'menuId', url: menus + '/list',
    filters: [field('menuName', '菜单名称'), pick('menuType', '菜单类型', menuTypes)],
    columns: [field('menuName', '菜单名称'), pick('menuType', '菜单类型', menuTypes), field('path', '路由地址'),
      field('permsIdentifier', '权限标识'), pick('visibleFlag', '可见', binary)],
    fields: [required('menuName', '菜单名称'), pick('menuType', '菜单类型', menuTypes, 2), custom('parentId', '上级菜单'),
      field('path', '路由地址'), field('component', '组件路径'), field('icon', '图标'), num('sort', '排序'),
      field('perms', '接口权限'), field('permsIdentifier', '权限标识'), custom('contextMenuId', '关联菜单'),
      pick('platformFlag', '平台菜单', binary, 1), pick('visibleFlag', '可见', binary, 1),
      pick('disabledFlag', '禁用', binary, 0), pick('frameFlag', '外链', binary, 0), pick('cacheFlag', '缓存', binary, 0)],
    detail: byId(menus, 'menuId'), create: menus, edit: menus, remove: byId(menus, 'menuId', 'delete')
  },
  approvals: {
    title: '审批列表', id: 'id', url: '/flow/query-flow-instances',
    filters: [pick('queryType', '审批范围', [option('待我处理', 1), option('我收到的', 2), option('我发起的', 3)], 1),
      field('keyWords', '单号、申请人或备注'), pick('auditStatus', '审批状态', status, 0),
      pick('flowType', '流程类型', [option('运单调度', 1), option('油卡充值', 2), option('付款', 3), option('收款', 4)]),
      time('startTime', '创建起始时间'), time('endTime', '创建截止时间')],
    columns: [field('businessCode', '业务单号'), field('flowTypeName', '审批类型'), field('initiator', '申请人'),
      pick('auditStatus', '审批状态', status), field('currentHandlerName', '当前处理人'), createTime, remark],
    detail: (row) => ({ method: 'get', url: recordUrl('/flow/instance', row.id) + '/detail' })
  },
  messages: {
    title: '消息通知', id: 'msgId', url: '/notify/msg/page/query', listMethod: 'post',
    filters: [field('keyword', '标题或内容'), pick('readFlag', '已读状态', [option('未读', 0), option('已读', 1)])],
    columns: [field('title', '标题'), field('content', '内容'), pick('readFlag', '已读状态', [option('未读', false), option('已读', true)]), createTime]
  },
  employeeNotices: {
    title: '员工查看公告', id: 'noticeId', url: '/notify/notice/page/query', listMethod: 'post',
    filters: [field('title', '标题'), custom('noticeTypeId', '公告类型'),
      time('publishTimeStart', '发布起始时间'), time('publishTimeEnd', '发布截止时间')],
    columns: noticeColumns,
    detailFields: [...noticeColumns, contentText, lines('attachment', '附件')],
    detail: byId('/notify/notice/detail', 'noticeId')
  },
  notices: {
    title: '公告发布管理', id: 'noticeId', url: '/notice/query',
    filters: [field('keywords', '标题、作者或来源'), custom('noticeTypeId', '公告类型'), field('documentNumber', '文号'),
      time('publishTimeBegin', '发布起始时间'), time('publishTimeEnd', '发布截止时间')],
    columns: [...noticeColumns, pick('publishFlag', '已发布', [option('已发布', true), option('待发布', false)]), field('pageViewCount', '浏览量')],
    fields: [required('title', '标题'), custom('noticeTypeId', '公告类型', true), field('documentNumber', '文号'),
      required('author', '作者'), required('source', '来源'), pick('noticePushType', '推送方式', [option('推送平台', 1), option('推送司机', 2)], 1),
      flag('allVisibleFlag', '全员可见', true), custom('visibleRangeList', '接收范围'),
      flag('scheduledPublishFlag', '定时发布'), time('publishTime', '发布时间'), contentText, custom('attachment', '附件')],
    create: '/notice/add', edit: '/notice/modify-notice', detail: byId('/notice/getUpdateVO', 'noticeId'),
    remove: byId('/notice/delete-notice', 'noticeId', 'delete')
  },
  banners: {
    title: 'APP轮播', id: 'picId', url: '/pic/query-pic-page',
    filters: [field('title', '标题'), pick('type', '投放类型', [option('管理端', 1), option('司机端', 2)])],
    columns: [field('title', '图片标题'), field('imgKey', '轮播图片'), field('type', '投放类型'),
      num('seq', '排序'), pick('enableFlag', '状态', boolEnabled), time('startTime', '开始时间'), time('endTime', '结束时间')],
    fields: [required('title', '图片标题'), custom('imgKey', '轮播图片', true),
      pick('type', '投放类型', [option('管理端', 1), option('司机端', 2)], 1), num('seq', '排序'), time('startTime', '开始时间'), time('endTime', '结束时间'), remark],
    create: '/pic/add-pic', edit: '/pic/modify-pic'
  },
  enterprises: {
    title: '企业信息', id: 'enterpriseId', url: '/enterprise/query-enterprise-page',
    filters: [field('enterpriseName', '企业名称'), field('contact', '联系人'), pick('type', '企业类型', enterpriseTypes), pick('disabledFlag', '状态', enabled)],
    columns: [field('enterpriseName', '企业名称'), field('enterpriseShortName', '企业简称'), pick('type', '企业类型', enterpriseTypes),
      field('contact', '联系人'), field('contactPhone', '联系电话'), pick('disabledFlag', '状态', enabled)],
    fields: [...enterpriseFields, field('domainName', '域名'), text('websiteDesc', '站点描述'),
      pick('platformFlag', '平台企业', binary, 0), field('accessKey', '访问密钥', { createOnly: true })],
    detail: byParam('/enterprise/query-enterprise-detail', 'enterpriseId'),
    create: '/enterprise/add-enterprise', edit: '/enterprise', remove: byId('/enterprise', 'enterpriseId', 'delete')
  },
  enterpriseBanks: {
    title: '银行信息', id: 'bankId', url: '/enterprise/bank/query-bank-list',
    filters: [field('keywords', '开户银行、账户名称或账号')],
    columns: [field('bankName', '开户银行'), field('accountName', '账户名称'), field('accountNumber', '账号'),
      flag('businessFlag', '对公账户'), flag('disabledFlag', '禁用'), remark],
    fields: [required('bankName', '开户银行'), required('accountName', '账户名称'), required('accountNumber', '账号'),
      flag('businessFlag', '对公账户'), flag('disabledFlag', '禁用'), remark],
    create: '/enterprise/bank/create-bank', edit: '/enterprise/bank/update-bank',
    remove: byId('/enterprise/bank/remove-bank', 'bankId', 'delete')
  },
  enterpriseInvoices: {
    title: '发票信息', id: 'invoiceId', url: '/enterprise/invoice/query-invoice-page',
    filters: [field('keywords', '开票抬头或纳税人识别号')],
    columns: [field('invoiceHeads', '开票抬头'), field('taxpayerIdentificationNumber', '纳税人识别号'),
      field('bankName', '开户行'), field('accountNumber', '银行账户'), flag('disabledFlag', '禁用'), remark],
    fields: [required('invoiceHeads', '开票抬头'), required('taxpayerIdentificationNumber', '纳税人识别号'),
      required('bankName', '开户行'), required('accountNumber', '银行账户'), flag('disabledFlag', '禁用'), remark],
    create: '/enterprise/invoice/add-invoice', edit: '/enterprise/invoice/modify-invoice',
    remove: byId('/enterprise/invoice/remove-invoice', 'invoiceId', 'delete')
  },
  expenses: {
    title: '办公费用管理', id: 'applyId', url: '/costapply/query-costapply-list',
    filters: [field('keywords', '申请编号或申请人'), field('departmentName', '部门'), date('applyDateStart', '申请起始日期'), date('applyDateEnd', '申请截止日期')],
    columns: [field('applyNo', '申请编号'), field('deptName', '部门'), field('applyUserName', '申请人'),
      field('totalAmount', '总金额（元）'), date('applyDate', '申请日期'), pick('status', '状态', [option('待审核', 1), option('审核通过', 2), option('审核驳回', 3)]), remark],
    fields: [date('applyDate', '申请日期', true), custom('departmentId', '部门', true), custom('applyUserId', '申请人', true),
      custom('itemList', '费用明细', true), remark],
    create: '/costapply/add-cost-apply', detail: byParam('/costapply/query-costapply-detail', 'applyNo')
  },
  settings: {
    title: '系统参数', id: 'systemConfigId', url: '/system-config/page',
    filters: [field('configName', '参数名称'), field('configKey', '参数键')],
    columns: [field('configName', '参数名称'), field('configKey', '参数键'), field('configValue', '参数值'), remark, createTime],
    fields: [required('configName', '参数名称'), required('configKey', '参数键', true), text('configValue', '参数值', true), remark],
    create: '/system-config', edit: '/system-config', remove: byId('/system-config', 'systemConfigId', 'delete')
  },
  dictionaries: {
    title: '数据字典', id: 'dictKeyId', url: '/dd/query-dict-type',
    filters: [field('keyword', '字典名称或编码')],
    columns: [field('keyName', '字典名称'), field('keyCode', '字典编码'), field('itemCount', '字典项数'), remark],
    fields: [required('keyName', '字典名称'), required('keyCode', '字典编码', true), remark],
    create: '/dd/add-dict-type', edit: '/dd/modify-dict-type', remove: byParam('/dd/remove-dict-type', 'dictKeyId', 'delete')
  },
  dictionaryValues: {
    title: '字典项', id: 'dictValueId', url: '/t-dict-value/query-dict-value-list',
    columns: [field('valueName', '字典项名称'), field('valueCode', '字典值'), num('sort', '排序'), remark],
    fields: [required('valueName', '字典项名称'), required('valueCode', '字典值'), num('sort', '排序'), remark],
    create: '/t-dict-value/add-dict-value', edit: '/t-dict-value/modify-dict-value',
    remove: (row) => ({ method: 'delete', url: recordUrl(recordUrl('/t-dict-value/delete-dict-value', row.dictKeyId), row.dictValueId) })
  },
  mobileApps: {
    title: '移动APP管理', id: 'id', url: '/mobileApp/queryPage', legacyPage: true,
    filters: [pick('platformType', '平台', appPlatforms), field('versionNo', '版本号')],
    columns: [pick('platformType', '平台', appPlatforms), field('versionNo', '版本号'), flag('newestFlag', '最新版本'),
      flag('forceUpdateFlag', '强制更新'), field('updateDesc', '更新内容'), createTime],
    fields: [pick('platformType', '平台', appPlatforms, 1), required('versionNo', '版本号'),
      flag('forceUpdateFlag', '强制更新'), flag('newestFlag', '最新版本', true), custom('appFile', '安装包'), text('updateDesc', '更新说明')],
    create: '/mobileApp/add', edit: '/mobileApp/update', editMethod: 'post', remove: byId('/mobileApp/delete', 'id')
  },
  feedback: {
    title: '意见反馈', id: 'feedbackId', url: '/feedback/query', legacyPage: true,
    filters: [field('searchWord', '提交人或反馈内容'), date('startDate', '开始日期'), date('endDate', '结束日期')],
    columns: [field('feedbackContent', '反馈内容'), field('createUserName', '提交人'), field('departmentName', '部门'), createTime],
    detailFields: [text('feedbackContent', '反馈内容'), field('createUserName', '提交人'), field('departmentName', '部门'),
      createTime, lines('feedbackAttachment', '附件')]
  },
  operationLogs: {
    title: '操作日志', id: 'operateLogId', url: '/operate-log/query-list',
    filters: [field('keyword', '模块或操作关键字'), field('operateUserName', '操作人'), date('startDate', '开始日期'), date('endDate', '结束日期')],
    columns: [field('operateUserName', '操作人'), field('module', '模块'), field('url', '请求地址'),
      pick('successFlag', '执行结果', [option('成功', 1), option('失败', 0)]), createTime],
    detailFields: [field('operateUserName', '操作人'), field('module', '模块'), field('url', '请求地址'),
      field('method', '请求方式'), field('ip', 'IP地址'), text('content', '操作说明'), text('failReason', '失败原因'), createTime],
    detail: byParam('/operate-log/query-detail', 'operateLogId')
  },
  changeLogs: {
    title: '更新日志', id: 'changeLogId', url: '/changelog/query-all',
    filters: [field('version', '版本号'), pick('type', '更新类型', changeTypes), field('publishAuthor', '发布人'),
      date('startDate', '起始日期'), date('endDate', '截止日期')],
    columns: [field('version', '版本号'), pick('type', '类型', changeTypes), field('publishAuthor', '发布人'), date('publicDate', '发布日期')],
    fields: [required('version', '版本号'), pick('type', '更新类型', changeTypes, 1),
      required('publishAuthor', '发布人'), date('publicDate', '发布日期', true), text('content', '更新内容', true), field('link', '链接')],
    detail: byParam('/changelog/query-one', 'changeLogId'), create: '/changelog/add', edit: '/changelog/modify'
  },
  loginLogs: {
    title: '登录日志', id: 'loginLogId', url: '/login-log/query-data-list',
    filters: [field('keyWords', '用户名或IP'), date('beginTime', '开始日期'), date('endTime', '结束日期'),
      pick('loginResult', '登录结果', loginResults)],
    columns: [field('userName', '登录用户'), field('loginIp', 'IP地址'), field('loginIpRegion', '归属地'),
      pick('loginResult', '登录结果', loginResults), createTime],
    detailFields: [field('userName', '登录用户'), field('loginIp', 'IP地址'), field('loginIpRegion', '归属地'),
      pick('loginResult', '登录结果', loginResults), createTime, text('userAgent', '客户端'), remark],
    detail: byId('/login-log/get-detail', 'loginLogId')
  },
  help: {
    title: '帮助文档', id: 'helpDocId', url: '/support/helpDoc/query', legacyPage: true,
    filters: [field('keywords', '标题或作者')],
    columns: [field('title', '标题'), field('helpDocCatalogName', '目录'), field('author', '作者'),
      num('sort', '排序'), field('pageViewCount', '浏览量'), createTime],
    fields: [required('title', '标题'), custom('helpDocCatalogId', '目录', true), required('author', '作者'), num('sort', '排序'),
      contentText, custom('attachment', '附件')],
    detail: byId('/support/helpDoc/getDetail', 'helpDocId'),
    create: '/support/helpDoc/add', edit: '/support/helpDoc/update', editMethod: 'post',
    remove: byId('/support/helpDoc/delete', 'helpDocId')
  }
} satisfies Record<string, Module>

export type ModuleKey = keyof typeof enterpriseModules
