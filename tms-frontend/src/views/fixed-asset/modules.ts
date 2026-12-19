import type { AssetOption } from '@/apis/fixed-asset'

export type OptionSource =
  | 'categories'
  | 'locations'
  | 'departments'
  | 'employees'
  | 'locationTypes'
  | 'sources'
  | 'repairCompanies'

export interface AssetField {
  key: string
  label: string
  kind?: 'text' | 'textarea' | 'number' | 'date' | 'datetime' | 'month' | 'switch' | 'files'
  required?: boolean
  options?: AssetOption[]
  source?: OptionSource
  defaultValue?: string | number | boolean
  max?: number
  precision?: number
  multiple?: boolean
  accept?: string
}

export interface AssetColumn {
  key: string
  label: string
  options?: AssetOption[]
}

interface AssetAction {
  label: string
  endpoint: string
  status?: number[]
  postIds?: boolean
  danger?: boolean
}

export interface AssetModule {
  title: string
  path: string
  id: string
  list: string
  detail?: string
  add?: string
  update?: string
  columns: AssetColumn[]
  fields?: AssetField[]
  dates?: [string, string]
  actions?: AssetAction[]
  assetStatuses?: number[]
  mode?: 'category' | 'purchase' | 'inventory' | 'depreciation' | 'report'
  filters?: AssetField[]
}

const options = (labels: Record<number, string>): AssetOption[] =>
  Object.entries(labels).map(([value, label]) => ({ value: Number(value), label }))

export const assetStates = options({
  1: '在用',
  5: '闲置',
  10: '借用',
  15: '领用',
  20: '调拨中',
  25: '维修中',
  30: '领用待确认',
  35: '借用待确认',
  40: '作废'
})
export const inventoryStates = options({ 5: '未盘点', 10: '盘平', 15: '盘盈', 20: '盘亏' })
const inventoryTypes = options({ 1: '扫码盘点', 2: '数量盘点' })
const flowStates = options({ 1: '已提交', 2: '已驳回', 3: '已完成' })
const repairStates = options({ 1: '待审核', 2: '审核驳回', 11: '维修中', 12: '维修完成' })
const scrapStates = options({ 1: '待审核', 2: '审核驳回', 3: '审核通过' })

const remark: AssetField = { key: 'remark', label: '备注', kind: 'textarea', max: 255 }
const location: AssetField = {
  key: 'locationId',
  label: '存放位置',
  source: 'locations',
  required: true
}
const category: AssetField = {
  key: 'categoryId',
  label: '所属分类',
  source: 'categories',
  required: true
}
const source: AssetField = { key: 'sourceId', label: '资产来源', source: 'sources', required: true }
const locationType: AssetField = { key: 'type', label: '存放类型', source: 'locationTypes' }
const department: AssetField = { key: 'departmentId', label: '使用部门', source: 'departments' }
const user: AssetField = { key: 'userId', label: '使用人', source: 'employees' }
const company: AssetField = {
  key: 'repairCompany',
  label: '维修厂家',
  source: 'repairCompanies',
  required: true
}
const disabled: AssetField = {
  key: 'disabledFlag',
  label: '禁用',
  kind: 'switch',
  defaultValue: false
}
const created = { key: 'createTime', label: '创建时间' }
const creator = { key: 'createUserName', label: '创建人' }
const standardDates: [string, string] = ['startTime', 'endTime']
const statusColumn = (opts: AssetOption[]): AssetColumn => ({
  key: 'status',
  label: '状态',
  options: opts
})

export const assetFields: AssetField[] = [
  { key: 'assetNo', label: '资产编号', max: 100 },
  { key: 'assetName', label: '资产名称', required: true, max: 200 },
  category,
  location,
  source,
  { key: 'brand', label: '品牌', max: 255 },
  { key: 'model', label: '规格型号', max: 255 },
  { key: 'serialId', label: '设备序列号', max: 255 },
  { key: 'unit', label: '单位', max: 255 },
  { key: 'supplierName', label: '供应商', max: 255 },
  { key: 'purchaseTime', label: '购买日期', kind: 'date' },
  {
    key: 'price',
    label: '购买价格',
    kind: 'number',
    precision: 4,
    max: 99_999_999_999.9999,
    defaultValue: 0,
    required: true
  },
  { key: 'monthCount', label: '使用期限（月）', kind: 'number', precision: 0 },
  {
    key: 'residualValueRate',
    label: '残值率（%）',
    kind: 'number',
    precision: 0,
    max: 100,
    defaultValue: 0,
    required: true
  },
  department,
  user,
  { key: 'managerId', label: '负责人', source: 'employees' },
  { key: 'expireTime', label: '到期日期', kind: 'date' },
  { key: 'repairExpireTime', label: '维保到期日', kind: 'date' },
  { key: 'supplierContactName', label: '供应商联系人', max: 255 },
  { key: 'supplierContactPhone', label: '供应商电话', max: 255 },
  { key: 'supplierRemark', label: '维保说明', kind: 'textarea', max: 255 },
  { key: 'attachment', label: '物品照片', kind: 'files', accept: 'image/*' },
  remark
]

export const assetColumns: AssetColumn[] = [
  { key: 'assetNo', label: '资产编号' },
  { key: 'assetName', label: '资产名称' },
  { key: 'categoryName', label: '所属分类' },
  { key: 'locationName', label: '存放位置' },
  { key: 'sourceId', label: '资产来源' },
  { key: 'model', label: '规格型号' },
  { key: 'departmentName', label: '使用部门' },
  { key: 'userName', label: '使用人' },
  { key: 'price', label: '购买价格' },
  statusColumn(assetStates),
  created
]

export const depreciationColumns: AssetColumn[] = [
  { key: 'assetNo', label: '资产编号' },
  { key: 'assetName', label: '资产名称' },
  { key: 'price', label: '原值' },
  { key: 'initialDepreciationAmount', label: '期初折旧金额' },
  { key: 'depreciationAmount', label: '本次折旧金额' },
  { key: 'monthResidualValueRate', label: '月折旧率' },
  { key: 'endingDepreciationAmount', label: '期末折旧金额' }
]

function approval(base: string): AssetAction[] {
  return [
    { label: '确认', endpoint: `${base}/complete`, status: [1] },
    { label: '驳回', endpoint: `${base}/reject`, status: [1], danger: true }
  ]
}

function custody(
  key: 'requisition' | 'revert' | 'borrow' | 'back',
  title: string,
  assetStatus: number
): AssetModule {
  const loan = key === 'borrow' || key === 'back'
  const idBase = loan ? 'borrowBack' : 'requisitionRevert'
  const base = `/asset/${key}`
  const fields: AssetField[] = [
    { ...department, label: `${title.slice(2)}部门`, required: true },
    { ...user, label: `${title.slice(2)}人`, required: true },
    { key: 'useTime', label: `${title.slice(2)}日期`, kind: 'date', required: true }
  ]
  if (!loan) fields.push({ ...location, label: `${title.slice(2)}后存放位置`, required: false })
  if (key === 'borrow') fields.push({ key: 'backTime', label: '预计归还日期', kind: 'date' })
  return {
    title,
    path: `/fixed-asset/${key}`,
    id: `${idBase}Id`,
    list: `${base}/queryPage`,
    detail: `/asset/${idBase.toLowerCase()}/detail`,
    add: `${base}/add`,
    fields: [...fields, remark],
    assetStatuses: [assetStatus],
    dates: standardDates,
    filters: [department],
    actions: assetStatus === 5 ? approval(base) : undefined,
    columns: [
      { key: `${idBase}No`, label: '单据编号' },
      { key: 'departmentName', label: fields[0]!.label },
      { key: 'userName', label: fields[1]!.label },
      { key: 'useTime', label: fields[2]!.label },
      ...(key === 'borrow' ? [{ key: 'backTime', label: '预计归还日期' }] : []),
      ...(!loan ? [{ key: 'locationName', label: '存放位置' }] : []),
      statusColumn(flowStates),
      creator,
      created
    ]
  }
}

function movement(key: 'allocation' | 'transfer', title: string): AssetModule {
  const base = `/asset/${key}`
  const fields: AssetField[] = [
    { ...location, key: 'fromLocationId', label: key === 'allocation' ? '调出位置' : '转出位置' },
    { ...location, key: 'toLocationId', label: key === 'allocation' ? '调入位置' : '转入位置' }
  ]
  return {
    title,
    path: `/fixed-asset/${key}`,
    id: `${key}Id`,
    list: `${base}/queryPage`,
    detail: `${base}/detail`,
    add: `${base}/add`,
    dates: standardDates,
    fields: [...fields, remark],
    filters: fields,
    assetStatuses: [5],
    actions: approval(base),
    columns: [
      { key: `${key}No`, label: '单据编号' },
      { key: 'fromLocationName', label: fields[0]!.label },
      { key: 'toLocationName', label: fields[1]!.label },
      statusColumn(flowStates),
      creator,
      created
    ]
  }
}

export const assetModules: AssetModule[] = [
  {
    title: '存放位置',
    path: '/fixed-asset/location',
    id: 'locationId',
    list: '/location/page/query',
    detail: '/location/get',
    add: '/location/create',
    update: '/location/update',
    fields: [
      { key: 'locationName', label: '位置名称', required: true, max: 200 },
      locationType,
      disabled,
      remark
    ],
    filters: [
      locationType,
      { key: 'disabledFlag', label: '状态', options: options({ 0: '已启用', 1: '已禁用' }) }
    ],
    columns: [
      { key: 'locationName', label: '位置名称' },
      { key: 'type', label: '存放类型' },
      { key: 'disabledFlag', label: '状态' },
      { key: 'remark', label: '备注' },
      creator,
      created
    ],
    actions: [{ label: '删除', endpoint: '/location/delete', danger: true }]
  },
  {
    title: '分类管理',
    path: '/fixed-asset/category',
    id: 'categoryId',
    list: '/category/tree',
    detail: '/category',
    add: '/category/add',
    update: '/category/update',
    mode: 'category',
    fields: [
      { key: 'categoryName', label: '分类名称', required: true, max: 100 },
      { ...category, key: 'parentId', label: '上级分类', required: false },
      { key: 'sort', label: '排序', kind: 'number', precision: 0, defaultValue: 0 },
      disabled,
      remark
    ],
    columns: [
      { key: 'categoryName', label: '分类名称' },
      { key: 'parentName', label: '上级分类' }
    ],
    actions: [{ label: '删除', endpoint: '/category/del', danger: true }]
  },
  {
    title: '资产清单',
    path: '/fixed-asset/asset',
    id: 'assetId',
    list: '/asset/queryPage',
    detail: '/asset/detail',
    add: '/asset/add',
    update: '/asset/update',
    dates: standardDates,
    columns: assetColumns,
    fields: assetFields,
    filters: [
      category,
      location,
      department,
      { key: 'status', label: '资产状态', options: assetStates }
    ],
    actions: [{ label: '删除', endpoint: '/asset/delete', status: [5], danger: true }]
  },
  {
    title: '资产采购',
    path: '/fixed-asset/purchase',
    id: 'purchaseId',
    list: '/asset/purchase/queryPage',
    detail: '/asset/purchase/detail',
    add: '/asset/purchase/add',
    mode: 'purchase',
    dates: standardDates,
    fields: [{ key: 'purchaseNo', label: '采购编号', max: 100 }, source, remark],
    filters: [source, category],
    columns: [
      { key: 'purchaseNo', label: '采购编号' },
      { key: 'sourceId', label: '资产来源' },
      { key: 'remark', label: '备注' },
      creator,
      created
    ]
  },
  custody('requisition', '资产领用', 5),
  custody('revert', '资产退还', 15),
  custody('borrow', '资产借用', 5),
  custody('back', '资产归还', 10),
  movement('allocation', '资产调拨'),
  movement('transfer', '资产转移'),
  {
    title: '维修登记',
    path: '/fixed-asset/repair/repair-list',
    id: 'repairId',
    list: '/repair/queryPage',
    detail: '/repair/getDetail',
    add: '/repair/add',
    dates: ['businessDateBegin', 'businessDateEnd'],
    fields: [
      company,
      { key: 'businessDate', label: '业务日期', kind: 'date', required: true },
      { key: 'applyUserId', label: '申请人', source: 'employees', required: true },
      { key: 'repairCost', label: '维修费用', kind: 'number', precision: 2 },
      { key: 'content', label: '维修内容', kind: 'textarea' },
      { key: 'mountingsFiles', label: '配件附件', kind: 'files' },
      { key: 'invoiceFiles', label: '发票附件', kind: 'files' },
      remark
    ],
    assetStatuses: [1, 5, 10, 15],
    actions: [
      { label: '审核通过', endpoint: '/repair/pass', postIds: true, status: [1] },
      { label: '驳回', endpoint: '/repair/reject', postIds: true, status: [1], danger: true },
      { label: '维修完成', endpoint: '/repair/finish', postIds: true, status: [11] }
    ],
    columns: [
      { key: 'repairCode', label: '维修单号' },
      { key: 'repairCompany', label: '维修厂家' },
      { key: 'businessDate', label: '业务日期' },
      { key: 'applyUserName', label: '申请人' },
      { key: 'repairCost', label: '维修费用' },
      statusColumn(repairStates),
      created
    ]
  },
  {
    title: '资产报废',
    path: '/fixed-asset/scrap',
    id: 'scrapId',
    list: '/scrap/queryPage',
    detail: '/scrap/getDetail',
    add: '/scrap/add',
    dates: ['scrapTimeBegin', 'scrapTimeEnd'],
    assetStatuses: [5],
    fields: [
      { key: 'scrapTime', label: '报废时间', kind: 'datetime', required: true },
      { key: 'scrapExplain', label: '报废说明', kind: 'textarea', required: true }
    ],
    actions: [
      { label: '审核通过', endpoint: '/scrap/pass', postIds: true, status: [1], danger: true },
      { label: '驳回', endpoint: '/scrap/reject', postIds: true, status: [1] }
    ],
    columns: [
      { key: 'scrapCode', label: '报废单号' },
      { key: 'scrapTime', label: '报废时间' },
      { key: 'applyUserName', label: '申请人' },
      { key: 'departmentName', label: '部门' },
      { key: 'scrapExplain', label: '报废说明' },
      statusColumn(scrapStates),
      created
    ]
  },
  {
    title: '盘点',
    path: '/fixed-asset/check',
    id: 'checkId',
    list: '/asset/check/queryPage',
    detail: '/asset/check/detail',
    add: '/asset/check/add',
    mode: 'inventory',
    dates: standardDates,
    filters: [location],
    fields: [
      { key: 'checkName', label: '盘点名称', required: true },
      { key: 'checkType', label: '盘点方式', options: inventoryTypes, required: true },
      location,
      {
        key: 'employeeIdList',
        label: '盘点人',
        source: 'employees',
        multiple: true,
        required: true
      },
      remark
    ],
    columns: [
      { key: 'checkNo', label: '盘点编号' },
      { key: 'checkName', label: '盘点名称' },
      { key: 'checkType', label: '盘点方式', options: inventoryTypes },
      { key: 'locationName', label: '盘点位置' },
      { key: 'completeFlag', label: '完成状态' },
      { key: 'completeTime', label: '完成时间' },
      creator,
      created
    ]
  },
  {
    title: '折旧明细表',
    path: '/fixed-asset/statement/depreciation',
    id: 'assetId',
    list: '/report/depreciation/queryPage',
    detail: '/asset/detail',
    mode: 'report',
    filters: [category],
    columns: [
      { key: 'assetNo', label: '资产编号' },
      { key: 'assetName', label: '资产名称' },
      { key: 'categoryName', label: '所属分类' },
      { key: 'price', label: '原值' },
      { key: 'monthCount', label: '使用期限（月）' },
      { key: 'usedMonthCount', label: '已用月数' },
      { key: 'surplusMonthCount', label: '剩余月数' },
      { key: 'totalDepreciation', label: '累计折旧' },
      { key: 'residualValue', label: '资产余值' },
      { key: 'residualValueRate', label: '残值率（%）' }
    ]
  },
  {
    title: '资产折旧',
    path: '/fixed-asset/depreciation',
    id: 'depreciationId',
    list: '/depreciation/queryPage',
    detail: '/depreciation/detail',
    add: '/depreciation/add',
    mode: 'depreciation',
    dates: standardDates,
    fields: [{ key: 'depreciationDate', label: '计提月份', kind: 'month', required: true }, remark],
    columns: [
      { key: 'depreciationNo', label: '折旧编号' },
      { key: 'depreciationDate', label: '计提日期' },
      { key: 'remark', label: '备注' },
      creator,
      created
    ],
    actions: [{ label: '撤销', endpoint: '/depreciation/cancel', danger: true }]
  }
]
