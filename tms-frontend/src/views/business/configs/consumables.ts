import { defineCrud, type EntityConfig } from './shared'

/**
 * 耗材（低值易耗品）相关实体
 * 耗材清单 / 耗材入库 / 耗材领用 / 耗材盘点
 */

/** 耗材分类 */
export const CONSUMABLE_CATEGORY_OPTIONS = [
  { value: 1, label: '办公用品' },
  { value: 2, label: '维修配件' },
  { value: 3, label: '劳保用品' },
  { value: 4, label: '其他' }
]

/** 入库来源 */
export const PURCHASE_SOURCE_OPTIONS = [
  { value: 1, label: '采购入库' },
  { value: 2, label: '调拨入库' },
  { value: 3, label: '退料入库' }
]

/** 盘点状态 */
export const CHECK_STATUS_OPTIONS = [
  { value: 1, label: '盘点中', color: 'var(--el-color-warning)' },
  { value: 2, label: '已完成', color: 'var(--el-color-success)' }
]
const CHECK_TABS = [{ value: 'all', label: '全部' }, ...CHECK_STATUS_OPTIONS]

const colorize = (options: Array<{ value: number; label: string }>) =>
  options.map((item) => ({ ...item, color: 'var(--el-color-primary)' }))

/* ============================ 耗材清单 ============================ */

const consumable: EntityConfig = defineCrud({
  key: 'consumable',
  title: '耗材清单',
  storageKey: 'tms:consumable:v1',
  rowKey: 'consumableId',
  keywordPlaceholder: '耗材编号 / 名称',
  keywordKeys: ['code', 'name'],
  statusKey: 'status',
  statusOptions: [{ value: 1, label: '正常', color: 'var(--el-color-success)' }],
  tabs: [{ value: 'all', label: '全部' }],
  cellOptions: { category: colorize(CONSUMABLE_CATEGORY_OPTIONS) },
  columns: [
    { prop: 'code', label: '耗材编号', width: '150', fixed: 'left' },
    { prop: 'category', label: '所属分类', width: '120' },
    { prop: 'name', label: '耗材名称', 'min-width': 180 },
    { prop: 'company', label: '所属公司', 'min-width': 150 },
    { prop: 'avgPrice', label: '均价(元)', width: '110' },
    { prop: 'stock', label: '库存', width: '90' },
    { prop: 'stockCost', label: '库存成本(元)', width: '130' },
    { prop: 'warnStock', label: '预警库存', width: '110' },
    { prop: 'remark', label: '备注', 'min-width': 160 },
    { prop: 'createTime', label: '创建时间', 'min-width': 170 }
  ],
  formItems: [
    {
      type: 'input',
      prop: 'code',
      label: '耗材编号',
      required: true,
      fprops: { placeholder: '请输入耗材编号' }
    },
    {
      type: 'select',
      prop: 'category',
      label: '所属分类',
      required: true,
      fprops: { options: CONSUMABLE_CATEGORY_OPTIONS }
    },
    {
      type: 'input',
      prop: 'name',
      label: '耗材名称',
      required: true,
      fprops: { placeholder: '请输入耗材名称' }
    },
    { type: 'input', prop: 'company', label: '所属公司', fprops: { placeholder: '默认零壹物流' } },
    { type: 'number', prop: 'avgPrice', label: '均价(元)', fprops: { min: 0, precision: 2 } },
    { type: 'number', prop: 'stock', label: '库存', fprops: { min: 0, precision: 0 } },
    { type: 'number', prop: 'warnStock', label: '预警库存', fprops: { min: 0, precision: 0 } },
    { type: 'textarea', prop: 'remark', label: '备注', fprops: { rows: 2 } }
  ],
  rules: {
    code: [{ required: true, message: '请输入耗材编号', trigger: 'blur' }],
    category: [{ required: true, message: '请选择所属分类', trigger: 'change' }],
    name: [{ required: true, message: '请输入耗材名称', trigger: 'blur' }]
  },
  emptyDraft: () => ({
    code: '',
    category: 1,
    name: '',
    company: '零壹物流',
    avgPrice: 0,
    stock: 0,
    warnStock: 0,
    remark: ''
  }),
  seed: () =>
    [
      ['HC001', 1, 'A4 复印纸', 22.5, 120, 10],
      ['HC002', 2, '空气滤芯', 85, 36, 10],
      ['HC003', 2, '机油滤芯', 45, 8, 10],
      ['HC004', 3, '反光背心', 18, 60, 20]
    ].map(([code, category, name, price, stock, warn], index) => ({
      consumableId: 'HC' + String(10001 + index),
      code,
      category,
      name,
      company: '零壹物流',
      avgPrice: price,
      stock,
      stockCost: Number(price) * Number(stock),
      warnStock: warn,
      remark: '',
      status: 1,
      createTime: `2026-11-${String(16 - index).padStart(2, '0')} 09:20:00`
    }))
})

/* ============================ 耗材入库 ============================ */

const consumablePurchase: EntityConfig = defineCrud({
  key: 'consumablePurchase',
  title: '耗材入库',
  storageKey: 'tms:consumable-purchase:v1',
  rowKey: 'purchaseId',
  keywordPlaceholder: '入库编号 / 耗材名称',
  keywordKeys: ['code', 'consumableName', 'location'],
  statusKey: 'status',
  statusOptions: [{ value: 1, label: '已入库', color: 'var(--el-color-success)' }],
  tabs: [{ value: 'all', label: '全部' }],
  cellOptions: { source: colorize(PURCHASE_SOURCE_OPTIONS) },
  columns: [
    { prop: 'code', label: '入库编号', width: '160', fixed: 'left' },
    { prop: 'consumableName', label: '耗材名称', 'min-width': 160 },
    { prop: 'quantity', label: '入库数量', width: '110' },
    { prop: 'price', label: '单价(元)', width: '110' },
    { prop: 'amount', label: '金额(元)', width: '120' },
    { prop: 'location', label: '所属位置', 'min-width': 150 },
    { prop: 'source', label: '资产来源', width: '120' },
    { prop: 'remark', label: '备注', 'min-width': 160 },
    { prop: 'createTime', label: '创建时间', 'min-width': 170 }
  ],
  formItems: [
    {
      type: 'input',
      prop: 'consumableName',
      label: '耗材名称',
      required: true,
      fprops: { placeholder: '请输入耗材名称' }
    },
    {
      type: 'number',
      prop: 'quantity',
      label: '入库数量',
      required: true,
      fprops: { min: 1, precision: 0 }
    },
    { type: 'number', prop: 'price', label: '单价(元)', fprops: { min: 0, precision: 2 } },
    { type: 'input', prop: 'location', label: '所属位置', fprops: { placeholder: '如 一号仓库' } },
    {
      type: 'select',
      prop: 'source',
      label: '资产来源',
      fprops: { options: PURCHASE_SOURCE_OPTIONS }
    },
    { type: 'textarea', prop: 'remark', label: '备注', fprops: { rows: 2 } }
  ],
  rules: {
    consumableName: [{ required: true, message: '请输入耗材名称', trigger: 'blur' }],
    quantity: [{ required: true, message: '请输入入库数量', trigger: 'blur' }]
  },
  emptyDraft: () => ({
    consumableName: '',
    quantity: 1,
    price: 0,
    location: '一号仓库',
    source: 1,
    remark: ''
  }),
  seed: () =>
    [
      ['A4 复印纸', 100, 22.5, '一号仓库'],
      ['空气滤芯', 30, 85, '维修库'],
      ['反光背心', 50, 18, '一号仓库']
    ].map(([name, quantity, price, location], index) => ({
      purchaseId: 'RK' + String(10001 + index),
      code: 'RK2026110' + String(index + 1),
      consumableName: name,
      quantity,
      price,
      amount: Number(quantity) * Number(price),
      location,
      source: 1,
      remark: '',
      status: 1,
      createTime: `2026-11-${String(12 - index).padStart(2, '0')} 10:30:00`
    }))
})

/* ============================ 耗材领用 ============================ */

const consumableRequisition: EntityConfig = defineCrud({
  key: 'consumableRequisition',
  title: '耗材领用',
  storageKey: 'tms:consumable-requisition:v1',
  rowKey: 'requisitionId',
  keywordPlaceholder: '领用编号 / 领用人 / 部门',
  keywordKeys: ['code', 'receiver', 'dept'],
  statusKey: 'status',
  statusOptions: [{ value: 1, label: '已领用', color: 'var(--el-color-success)' }],
  tabs: [{ value: 'all', label: '全部' }],
  columns: [
    { prop: 'code', label: '领用编号', width: '160', fixed: 'left' },
    { prop: 'requisitionDate', label: '领用日期', width: '130' },
    { prop: 'consumableName', label: '耗材名称', 'min-width': 160 },
    { prop: 'quantity', label: '领用数量', width: '110' },
    { prop: 'location', label: '所属位置', 'min-width': 140 },
    { prop: 'dept', label: '领用部门', width: '130' },
    { prop: 'receiver', label: '领用人', width: '110' },
    { prop: 'description', label: '领用说明', 'min-width': 180 }
  ],
  formItems: [
    {
      type: 'date',
      prop: 'requisitionDate',
      label: '领用日期',
      required: true,
      fprops: { type: 'date', valueFormat: 'YYYY-MM-DD', style: { width: '100%' } }
    },
    {
      type: 'input',
      prop: 'consumableName',
      label: '耗材名称',
      required: true,
      fprops: { placeholder: '请输入耗材名称' }
    },
    {
      type: 'number',
      prop: 'quantity',
      label: '领用数量',
      required: true,
      fprops: { min: 1, precision: 0 }
    },
    { type: 'input', prop: 'location', label: '所属位置', fprops: { placeholder: '如 一号仓库' } },
    { type: 'input', prop: 'dept', label: '领用部门', fprops: { placeholder: '如 调度部' } },
    { type: 'input', prop: 'receiver', label: '领用人', fprops: { placeholder: '请输入领用人' } },
    { type: 'textarea', prop: 'description', label: '领用说明', fprops: { rows: 2 } }
  ],
  rules: {
    requisitionDate: [{ required: true, message: '请选择领用日期', trigger: 'change' }],
    consumableName: [{ required: true, message: '请输入耗材名称', trigger: 'blur' }],
    quantity: [{ required: true, message: '请输入领用数量', trigger: 'blur' }]
  },
  emptyDraft: () => ({
    requisitionDate: '',
    consumableName: '',
    quantity: 1,
    location: '一号仓库',
    dept: '调度部',
    receiver: '',
    description: ''
  }),
  seed: () =>
    [
      ['A4 复印纸', 5, '调度部', '无忌'],
      ['机油滤芯', 2, '车队', '张翠山'],
      ['反光背心', 10, '安全部', '成昆']
    ].map(([name, quantity, dept, receiver], index) => ({
      requisitionId: 'LY' + String(10001 + index),
      code: 'LY2026110' + String(index + 1),
      requisitionDate: `2026-11-${String(11 - index).padStart(2, '0')}`,
      consumableName: name,
      quantity,
      location: '一号仓库',
      dept,
      receiver,
      description: '日常办公/车辆维护使用',
      status: 1,
      createTime: `2026-11-${String(11 - index).padStart(2, '0')} 11:00:00`
    }))
})

/* ============================ 耗材盘点 ============================ */

const consumableCheck: EntityConfig = defineCrud({
  key: 'consumableCheck',
  title: '耗材盘点',
  storageKey: 'tms:consumable-check:v1',
  rowKey: 'checkId',
  keywordPlaceholder: '盘点编号 / 盘点名称',
  keywordKeys: ['code', 'name', 'location'],
  statusKey: 'status',
  statusOptions: CHECK_STATUS_OPTIONS,
  tabs: CHECK_TABS,
  columns: [
    { prop: 'code', label: '盘点编号', width: '160', fixed: 'left' },
    { prop: 'name', label: '盘点名称', 'min-width': 180 },
    { prop: 'location', label: '盘点位置', 'min-width': 150 },
    { prop: 'status', label: '盘点状态', width: '110' },
    { prop: 'finishTime', label: '完成时间', 'min-width': 170 },
    { prop: 'remark', label: '备注', 'min-width': 180 },
    { prop: 'createTime', label: '创建时间', 'min-width': 170 }
  ],
  formItems: [
    {
      type: 'input',
      prop: 'name',
      label: '盘点名称',
      required: true,
      fprops: { placeholder: '如 2026年11月耗材盘点' }
    },
    {
      type: 'input',
      prop: 'location',
      label: '盘点位置',
      required: true,
      fprops: { placeholder: '如 一号仓库' }
    },
    {
      type: 'select',
      prop: 'status',
      label: '盘点状态',
      fprops: { options: CHECK_STATUS_OPTIONS }
    },
    {
      type: 'date',
      prop: 'finishTime',
      label: '完成时间',
      fprops: { type: 'datetime', valueFormat: 'YYYY-MM-DD HH:mm:ss', style: { width: '100%' } }
    },
    { type: 'textarea', prop: 'remark', label: '备注', fprops: { rows: 2 } }
  ],
  rules: {
    name: [{ required: true, message: '请输入盘点名称', trigger: 'blur' }],
    location: [{ required: true, message: '请输入盘点位置', trigger: 'blur' }]
  },
  emptyDraft: () => ({ name: '', location: '一号仓库', status: 1, finishTime: '', remark: '' }),
  seed: () =>
    [
      ['2026年11月耗材盘点', '一号仓库', 2, '2026-11-15 17:30:00'],
      ['2026年10月耗材盘点', '维修库', 2, '2026-10-31 18:00:00'],
      ['2026年12月耗材盘点', '一号仓库', 1, '']
    ].map(([name, location, status, finishTime], index) => ({
      checkId: 'PD' + String(10001 + index),
      code: 'PD2026' + String(1100 + index),
      name,
      location,
      status,
      finishTime,
      remark: '',
      createTime: `2026-11-${String(10 - index).padStart(2, '0')} 09:00:00`
    }))
})

export const CONSUMABLE_CONFIGS: Record<string, EntityConfig> = {
  consumable,
  consumablePurchase,
  consumableRequisition,
  consumableCheck
}
