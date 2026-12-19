import { ref } from 'vue'
import { USE_REAL_API } from '@/config/env'
import { defineCrud, type EntityConfig, type EntityRow } from './shared'
import * as bmApi from '@/apis/business-material'
import type { ContractTemplateNameVO } from '@/apis/business-material/type'
import {
  REGION_CASCADER_PROPS,
  REGION_OPTIONS,
  regionNamesOf,
  regionPathOf,
  regionTextOf
} from './region'

/**
 * 业务资料：货物 / 业务类型 / 船公司 / 报关行 / 柜型 / 堆场 / 费用项目 / 合同类型 / 合同模板
 *
 * 数据源由 `src/config/env.ts` 的 `USE_REAL_API` 决定（即 .env 的两个 mock 开关）：
 * - true：调 J3-BUSINESS-MATERIAL 真实接口（接口见 `src/apis/business-material`）
 * - 其他：走本地示例数据（localStorage），方便后端没起来时演示
 *
 * 字段命名一律用后端口径（businessTypeCode / customsBrokerCode / contactPhone / disabledFlag …），
 * 这样两套数据源共用一份表单和列配置。之前这里用的是 code、name、phone 这类自造字段，
 * 后端一条都对不上，所以这些页面只能跑假数据。
 */

/** 是否走真实接口 */
const REAL = USE_REAL_API

/* ============================ 公共枚举与工具 ============================ */

/** 是否默认：1 是 0 否 */
export const YES_NO_OPTIONS = [
  { value: 1, label: '是' },
  { value: 0, label: '否' }
]

/** 运输类型：1 去程 2 回程 3 短驳 */
export const TRIP_TYPE_OPTIONS = [
  { value: 1, label: '去程' },
  { value: 2, label: '回程' },
  { value: 3, label: '短驳' }
]

/** 启用状态（后端 disabledFlag：0 启用 1 禁用） */
const DISABLED_OPTIONS = [
  { value: 0, label: '启用', color: 'var(--el-color-success)' },
  { value: 1, label: '禁用', color: 'var(--el-color-info)' }
]
const DISABLED_TABS = [{ value: 'all', label: '全部' }, ...DISABLED_OPTIONS]

/** 货物类型（后端是字符串字段，没有字典表，先给常用值） */
export const GOODS_TYPE_OPTIONS = [
  { value: '普货', label: '普货' },
  { value: '冷藏货物', label: '冷藏货物' },
  { value: '危险品', label: '危险品' },
  { value: '大件货物', label: '大件货物' }
]

/** 费用项目类型：1 应付 50 应收（后端枚举就是这个口径） */
export const COST_TYPE_OPTIONS = [
  { value: 1, label: '应付' },
  { value: 50, label: '应收' }
]

/** 费用项目分类：1 运费 10 异常费用 15 油卡 100 其他 */
export const COST_CATEGORY_OPTIONS = [
  { value: 1, label: '运费' },
  { value: 10, label: '异常费用' },
  { value: 15, label: '油卡' },
  { value: 100, label: '其他' }
]

/** 合同模板类型：1 委托运输协议 5 公路运输合同 10 集装箱运输合同 */
export const TEMPLATE_TYPE_OPTIONS = [
  { value: 1, label: '委托运输协议' },
  { value: 5, label: '公路运输合同' },
  { value: 10, label: '集装箱运输合同' }
]

const colorize = (options: Array<{ value: string | number; label: string }>, color = 'var(--el-color-primary)') =>
  options.map((item) => ({ ...item, color }))

const costTypeCell = colorize(COST_TYPE_OPTIONS)
const costCategoryCell = colorize(COST_CATEGORY_OPTIONS, 'var(--el-color-info)')

/** 文本兜底（表单可能给 undefined） */
const text = (value: unknown) => (value === undefined || value === null ? '' : String(value))

/** 数字兜底 */
const num = (value: unknown, fallback = 0) => {
  const parsed = Number(value)
  return Number.isFinite(parsed) ? parsed : fallback
}

/** 创建时间区间 `['2026-01-01','2026-01-31']` → 后端的 createTimeBegin / createTimeEnd */
function dateRange(value: unknown): [string | undefined, string | undefined] {
  if (!Array.isArray(value) || value.length < 2) return [undefined, undefined]
  const [start, end] = value as unknown[]
  return [start ? String(start) : undefined, end ? String(end) : undefined]
}

/** 状态页签值 → disabledFlag（'all' 或不传表示不筛） */
function disabledFlagOf(status: unknown): number | undefined {
  if (status === undefined || status === null || status === '' || status === 'all') return undefined
  const parsed = Number(status)
  return Number.isFinite(parsed) ? parsed : undefined
}

/** 列表分页参数 */
const pageOf = (query: { pageIndex?: number; pageSize?: number }) => ({
  pageIndex: query.pageIndex ?? 1,
  pageSize: query.pageSize ?? 10
})

/* ============================ 货物管理 ============================ */

const goodsBase = defineCrud({
  key: 'goods',
  title: '货物管理',
  storageKey: 'tms:goods:v1',
  rowKey: 'goodsId',
  keywordPlaceholder: '货物名称',
  keywordKeys: ['goodsName', 'goodsType'],
  tabs: [],
  cellOptions: { goodsType: colorize(GOODS_TYPE_OPTIONS) },
  columns: [
    { prop: 'goodsName', label: '货物名称', 'min-width': 180, fixed: 'left' },
    { prop: 'goodsType', label: '货物类型', width: '140' },
    { prop: 'sort', label: '排序', width: '90' },
    { prop: 'createTime', label: '创建时间', 'min-width': 170 }
  ],
  formItems: [
    {
      type: 'input',
      prop: 'goodsName',
      label: '货物名称',
      required: true,
      fprops: { placeholder: '如 家用电器', maxlength: 50 }
    },
    {
      type: 'select',
      prop: 'goodsType',
      label: '货物类型',
      required: true,
      fprops: { options: GOODS_TYPE_OPTIONS, placeholder: '请选择货物类型', filterable: true, allowCreate: true }
    },
    { type: 'number', prop: 'sort', label: '排序', fprops: { min: 0, precision: 0 } }
  ],
  rules: {
    goodsName: [{ required: true, message: '请输入货物名称', trigger: 'blur' }],
    goodsType: [{ required: true, message: '请选择货物类型', trigger: 'change' }]
  },
  emptyDraft: () => ({ goodsName: '', goodsType: '普货', sort: 1 }),
  seed: () =>
    ['钢材', '水泥', '冷藏生鲜', '锂电池', '大型设备'].map((name, index) => ({
      goodsId: 'HW' + String(10001 + index),
      goodsName: name,
      goodsType: ['普货', '普货', '冷藏货物', '危险品', '大件货物'][index],
      sort: index + 1,
      createTime: `2026-11-${String(25 - index).padStart(2, '0')} 09:${String(15 + index).padStart(2, '0')}:00`
    }))
})

export const goods: EntityConfig = REAL
  ? {
      ...goodsBase,
      list: async (query) => {
        const [begin, end] = dateRange(query.filters.createTimeRange)
        const page = await bmApi.goodsApi.list({
          ...pageOf(query),
          keyword: text(query.filters.keyword).trim(),
          createTimeBegin: begin,
          createTimeEnd: end
        })
        return { rows: page.rows as EntityRow[], total: page.total }
      },
      save: async (draft, id) => {
        const payload = {
          goodsName: text(draft.goodsName).trim(),
          goodsType: text(draft.goodsType).trim(),
          sort: num(draft.sort, 0)
        }
        if (id) await bmApi.goodsApi.update({ ...payload, goodsId: id })
        else await bmApi.goodsApi.add(payload)
      },
      remove: async (ids) => {
        await bmApi.goodsApi.remove(ids)
      }
    }
  : goodsBase

/* ============================ 业务类型 ============================ */

const businessTypeBase = defineCrud({
  key: 'businessType',
  title: '业务类型',
  storageKey: 'tms:business-type:v1',
  rowKey: 'businessTypeId',
  keywordPlaceholder: '业务代码 / 业务名称',
  keywordKeys: ['businessTypeCode', 'businessTypeName'],
  statusKey: 'disabledFlag',
  statusOptions: DISABLED_OPTIONS,
  tabs: DISABLED_TABS,
  cellOptions: { defaultFlag: colorize(YES_NO_OPTIONS), tripType: colorize(TRIP_TYPE_OPTIONS) },
  columns: [
    { prop: 'businessTypeCode', label: '业务代码', width: '150', fixed: 'left' },
    { prop: 'businessTypeName', label: '业务名称', 'min-width': 160 },
    { prop: 'tripType', label: '运输类型', width: '110' },
    { prop: 'defaultFlag', label: '是否默认', width: '100' },
    { prop: 'createUserName', label: '创建人', width: '120' },
    { prop: 'createTime', label: '创建时间', 'min-width': 170 }
  ],
  formItems: [
    {
      type: 'input',
      prop: 'businessTypeCode',
      label: '业务代码',
      required: true,
      tip: '不可重复，如 EXPORT_SEA',
      fprops: { placeholder: '请输入业务代码', maxlength: 50 }
    },
    {
      type: 'input',
      prop: 'businessTypeName',
      label: '业务名称',
      required: true,
      fprops: { placeholder: '如 出口海运', maxlength: 50 }
    },
    {
      type: 'select',
      prop: 'tripType',
      label: '运输类型',
      required: true,
      fprops: { options: TRIP_TYPE_OPTIONS, placeholder: '请选择运输类型' }
    },
    {
      type: 'select',
      prop: 'defaultFlag',
      label: '是否默认',
      fprops: { options: YES_NO_OPTIONS, placeholder: '请选择' }
    },
    {
      type: 'select',
      prop: 'disabledFlag',
      label: '状态',
      fprops: { options: DISABLED_OPTIONS, placeholder: '请选择' }
    }
  ],
  rules: {
    businessTypeCode: [{ required: true, message: '请输入业务代码', trigger: 'blur' }],
    businessTypeName: [{ required: true, message: '请输入业务名称', trigger: 'blur' }],
    tripType: [{ required: true, message: '请选择运输类型', trigger: 'change' }]
  },
  emptyDraft: () => ({
    businessTypeCode: '',
    businessTypeName: '',
    tripType: 1,
    defaultFlag: 0,
    disabledFlag: 0
  }),
  seed: () =>
    [
      ['CY_IN', '集装箱进口'],
      ['CY_OUT', '集装箱出口'],
      ['FTL', '整车运输']
    ].map(([businessTypeCode, businessTypeName], index) => ({
      businessTypeId: 'YW' + String(10001 + index),
      businessTypeCode,
      businessTypeName,
      tripType: 1,
      defaultFlag: index === 0 ? 1 : 0,
      disabledFlag: 0,
      createUserName: '零运',
      createTime: `2026-11-${String(24 - index).padStart(2, '0')} 10:${String(12 + index).padStart(2, '0')}:00`
    }))
})

export const businessType: EntityConfig = REAL
  ? {
      ...businessTypeBase,
      list: async (query) => {
        const [begin, end] = dateRange(query.filters.createTimeRange)
        const page = await bmApi.businessTypeApi.list({
          ...pageOf(query),
          keyword: text(query.filters.keyword).trim(),
          createTimeBegin: begin,
          createTimeEnd: end,
          disabledFlag: disabledFlagOf(query.status)
        })
        return { rows: page.rows as EntityRow[], total: page.total }
      },
      save: async (draft, id) => {
        const payload = {
          businessTypeCode: text(draft.businessTypeCode).trim(),
          businessTypeName: text(draft.businessTypeName).trim(),
          tripType: num(draft.tripType, 1),
          defaultFlag: num(draft.defaultFlag, 0),
          disabledFlag: num(draft.disabledFlag, 0)
        }
        if (id) await bmApi.businessTypeApi.update({ ...payload, businessTypeId: id })
        else await bmApi.businessTypeApi.add(payload)
      },
      remove: async (ids) => {
        await bmApi.businessTypeApi.remove(ids)
      }
    }
  : businessTypeBase

/* ============================ 船公司 ============================ */

const businessCompanyBase = defineCrud({
  key: 'businessCompany',
  title: '船公司',
  storageKey: 'tms:business-company:v1',
  rowKey: 'companyId',
  keywordPlaceholder: '公司编号 / 公司名称',
  keywordKeys: ['companyCode', 'companyName', 'contact'],
  statusKey: 'disabledFlag',
  statusOptions: DISABLED_OPTIONS,
  tabs: DISABLED_TABS,
  columns: [
    { prop: 'companyCode', label: '公司编号', width: '140', fixed: 'left' },
    { prop: 'companyName', label: '公司名称', 'min-width': 200 },
    { prop: 'contact', label: '联系人', width: '110' },
    { prop: 'contactPhone', label: '联系人电话', 'min-width': 140 },
    { prop: 'remark', label: '备注', 'min-width': 180 },
    { prop: 'createTime', label: '创建时间', 'min-width': 170 }
  ],
  formItems: [
    {
      type: 'input',
      prop: 'companyCode',
      label: '公司编号',
      required: true,
      tip: '不可重复，如 COSCO',
      fprops: { placeholder: '请输入公司编号', maxlength: 50 }
    },
    {
      type: 'input',
      prop: 'companyName',
      label: '公司名称',
      required: true,
      fprops: { placeholder: '请输入公司名称', maxlength: 100 }
    },
    { type: 'input', prop: 'contact', label: '联系人', fprops: { placeholder: '请输入联系人' } },
    {
      type: 'input',
      prop: 'contactPhone',
      label: '联系人电话',
      fprops: { placeholder: '请输入联系电话' }
    },
    { type: 'textarea', prop: 'remark', label: '备注', fprops: { rows: 2, placeholder: '选填' } },
    {
      type: 'select',
      prop: 'disabledFlag',
      label: '状态',
      fprops: { options: DISABLED_OPTIONS, placeholder: '请选择' }
    }
  ],
  rules: {
    companyCode: [{ required: true, message: '请输入公司编号', trigger: 'blur' }],
    companyName: [{ required: true, message: '请输入公司名称', trigger: 'blur' }]
  },
  emptyDraft: () => ({
    companyCode: '',
    companyName: '',
    contact: '',
    contactPhone: '',
    remark: '',
    disabledFlag: 0
  }),
  seed: () =>
    [
      ['COSCO', '中远海运集装箱运输有限公司'],
      ['MSK', '马士基（中国）航运有限公司']
    ].map(([companyCode, companyName], index) => ({
      companyId: 'CC' + String(10001 + index),
      companyCode,
      companyName,
      contact: ['王海', '李静'][index],
      contactPhone: '0571-8888' + String(1000 + index),
      remark: '',
      disabledFlag: 0,
      createTime: `2026-11-${String(23 - index).padStart(2, '0')} 11:${String(10 + index).padStart(2, '0')}:00`
    }))
})

export const businessCompany: EntityConfig = REAL
  ? {
      ...businessCompanyBase,
      list: async (query) => {
        const [begin, end] = dateRange(query.filters.createTimeRange)
        const page = await bmApi.companyApi.list({
          ...pageOf(query),
          keyword: text(query.filters.keyword).trim(),
          createTimeBegin: begin,
          createTimeEnd: end,
          disabledFlag: disabledFlagOf(query.status)
        })
        return { rows: page.rows as EntityRow[], total: page.total }
      },
      save: async (draft, id) => {
        const payload = {
          companyCode: text(draft.companyCode).trim(),
          companyName: text(draft.companyName).trim(),
          contact: text(draft.contact).trim(),
          contactPhone: text(draft.contactPhone).trim(),
          remark: text(draft.remark).trim(),
          disabledFlag: num(draft.disabledFlag, 0)
        }
        if (id) await bmApi.companyApi.update({ ...payload, companyId: id })
        else await bmApi.companyApi.add(payload)
      },
      remove: async (ids) => {
        await bmApi.companyApi.remove(ids)
      }
    }
  : businessCompanyBase

/* ============================ 报关行 ============================ */

const customsBrokerBase = defineCrud({
  key: 'customsBroker',
  title: '报关行',
  storageKey: 'tms:customs-broker:v1',
  rowKey: 'customsBrokerId',
  keywordPlaceholder: '报关行编号 / 名称 / 简称',
  keywordKeys: ['customsBrokerCode', 'customsBrokerName', 'customsBrokerShortName'],
  statusKey: 'disabledFlag',
  statusOptions: DISABLED_OPTIONS,
  tabs: DISABLED_TABS,
  columns: [
    { prop: 'customsBrokerCode', label: '报关行编号', width: '150', fixed: 'left' },
    { prop: 'customsBrokerName', label: '报关行名称', 'min-width': 200 },
    { prop: 'customsBrokerShortName', label: '简称', width: '130' },
    { prop: 'regionName', label: '地区', 'min-width': 170 },
    { prop: 'address', label: '详细地址', 'min-width': 200 },
    { prop: 'contact', label: '联系人', width: '100' },
    { prop: 'contactPhone', label: '联系人电话', 'min-width': 140 },
    { prop: 'createTime', label: '创建时间', 'min-width': 170 }
  ],
  formItems: [
    {
      type: 'input',
      prop: 'customsBrokerCode',
      label: '报关行编号',
      required: true,
      fprops: { placeholder: '请输入报关行编号', maxlength: 50 }
    },
    {
      type: 'input',
      prop: 'customsBrokerShortName',
      label: '简称',
      required: true,
      fprops: { placeholder: '请输入简称', maxlength: 50 }
    },
    {
      type: 'input',
      prop: 'customsBrokerName',
      label: '报关行名称',
      fprops: { placeholder: '请输入全称', maxlength: 100 }
    },
    {
      type: 'cascader',
      prop: 'regionCodes',
      label: '省 / 市 / 区',
      span: 2,
      fprops: {
        options: REGION_OPTIONS,
        props: REGION_CASCADER_PROPS,
        filterable: true,
        separator: ' / '
      }
    },
    { type: 'input', prop: 'address', label: '详细地址', span: 2, fprops: { placeholder: '选填' } },
    { type: 'input', prop: 'contact', label: '联系人', fprops: { placeholder: '请输入联系人' } },
    {
      type: 'input',
      prop: 'contactPhone',
      label: '联系人电话',
      fprops: { placeholder: '请输入联系电话' }
    },
    { type: 'textarea', prop: 'remark', label: '备注', span: 3, fprops: { rows: 2, placeholder: '选填' } },
    {
      type: 'select',
      prop: 'disabledFlag',
      label: '状态',
      fprops: { options: DISABLED_OPTIONS, placeholder: '请选择' }
    }
  ],
  rules: {
    customsBrokerCode: [{ required: true, message: '请输入报关行编号', trigger: 'blur' }],
    customsBrokerShortName: [{ required: true, message: '请输入简称', trigger: 'blur' }]
  },
  emptyDraft: () => ({
    customsBrokerCode: '',
    customsBrokerShortName: '',
    customsBrokerName: '',
    regionCodes: [],
    address: '',
    contact: '',
    contactPhone: '',
    remark: '',
    disabledFlag: 0
  }),
  seed: () =>
    [['SINOTRANS', '中外运报关有限公司', '中外运报关']].map(([code, name, short], index) => ({
      customsBrokerId: 'BG' + String(10001 + index),
      customsBrokerCode: code,
      customsBrokerName: name,
      customsBrokerShortName: short,
      regionName: '浙江省 / 杭州市 / 西湖区',
      provinceName: '浙江省',
      cityName: '杭州市',
      districtName: '西湖区',
      address: '',
      contact: '李伟',
      contactPhone: '021-58881234',
      disabledFlag: 0,
      createTime: '2026-11-22 15:20:00'
    }))
})

export const customsBroker: EntityConfig = REAL
  ? {
      ...customsBrokerBase,
      list: async (query) => {
        const [begin, end] = dateRange(query.filters.createTimeRange)
        const page = await bmApi.customsBrokerApi.list({
          ...pageOf(query),
          keyword: text(query.filters.keyword).trim(),
          createTimeBegin: begin,
          createTimeEnd: end,
          disabledFlag: disabledFlagOf(query.status)
        })
        const rows = (page.rows as EntityRow[]).map((row) => ({
          ...row,
          regionCodes: regionPathOf(row),
          regionName: regionTextOf(row)
        }))
        return { rows, total: page.total }
      },
      save: async (draft, id) => {
        const region = regionNamesOf(draft.regionCodes)
        const payload = {
          customsBrokerCode: text(draft.customsBrokerCode).trim(),
          customsBrokerShortName: text(draft.customsBrokerShortName).trim(),
          customsBrokerName: text(draft.customsBrokerName).trim(),
          province: region.province,
          provinceName: region.provinceName,
          city: region.city,
          cityName: region.cityName,
          district: region.district,
          districtName: region.districtName,
          address: text(draft.address).trim(),
          contact: text(draft.contact).trim(),
          contactPhone: text(draft.contactPhone).trim(),
          remark: text(draft.remark).trim(),
          disabledFlag: num(draft.disabledFlag, 0)
        }
        if (id) await bmApi.customsBrokerApi.update({ ...payload, customsBrokerId: id })
        else await bmApi.customsBrokerApi.add(payload)
      },
      remove: async (ids) => {
        await bmApi.customsBrokerApi.remove(ids)
      }
    }
  : customsBrokerBase

/* ============================ 柜型 ============================ */

const cabinetBase = defineCrud({
  key: 'cabinet',
  title: '柜型',
  storageKey: 'tms:cabinet:v1',
  rowKey: 'cabinetId',
  keywordPlaceholder: '柜型名称',
  keywordKeys: ['cabinetName'],
  statusKey: 'disabledFlag',
  statusOptions: DISABLED_OPTIONS,
  tabs: DISABLED_TABS,
  cellOptions: { defaultFlag: colorize(YES_NO_OPTIONS) },
  columns: [
    { prop: 'cabinetName', label: '柜型名称', 'min-width': 180, fixed: 'left' },
    { prop: 'tare', label: '皮重(kg)', width: '120' },
    { prop: 'defaultFlag', label: '是否默认', width: '100' },
    { prop: 'createUserName', label: '创建人', width: '120' },
    { prop: 'createTime', label: '创建时间', 'min-width': 170 }
  ],
  formItems: [
    {
      type: 'input',
      prop: 'cabinetName',
      label: '柜型名称',
      required: true,
      fprops: { placeholder: '如 40HQ', maxlength: 50 }
    },
    {
      type: 'number',
      prop: 'tare',
      label: '柜型皮重(kg)',
      required: true,
      fprops: { min: 0, precision: 2, placeholder: '如 3800' }
    },
    {
      type: 'select',
      prop: 'defaultFlag',
      label: '是否默认',
      fprops: { options: YES_NO_OPTIONS, placeholder: '请选择' }
    },
    {
      type: 'select',
      prop: 'disabledFlag',
      label: '状态',
      fprops: { options: DISABLED_OPTIONS, placeholder: '请选择' }
    }
  ],
  rules: {
    cabinetName: [{ required: true, message: '请输入柜型名称', trigger: 'blur' }],
    tare: [{ required: true, message: '请输入柜型皮重', trigger: 'blur' }]
  },
  emptyDraft: () => ({ cabinetName: '', tare: 0, defaultFlag: 0, disabledFlag: 0 }),
  seed: () =>
    [
      ['20GP', 2200],
      ['40HQ', 3800],
      ['45HQ', 4800]
    ].map(([cabinetName, tare], index) => ({
      cabinetId: 'GX' + String(10001 + index),
      cabinetName,
      tare,
      defaultFlag: index === 0 ? 1 : 0,
      disabledFlag: 0,
      createTime: `2026-11-${String(20 - index).padStart(2, '0')} 09:30:00`
    }))
})

export const cabinet: EntityConfig = REAL
  ? {
      ...cabinetBase,
      list: async (query) => {
        const [begin, end] = dateRange(query.filters.createTimeRange)
        const page = await bmApi.cabinetApi.list({
          ...pageOf(query),
          keyword: text(query.filters.keyword).trim(),
          createTimeBegin: begin,
          createTimeEnd: end,
          disabledFlag: disabledFlagOf(query.status)
        })
        return { rows: page.rows as EntityRow[], total: page.total }
      },
      save: async (draft, id) => {
        const payload = {
          cabinetName: text(draft.cabinetName).trim(),
          tare: num(draft.tare, 0),
          defaultFlag: num(draft.defaultFlag, 0),
          disabledFlag: num(draft.disabledFlag, 0)
        }
        if (id) await bmApi.cabinetApi.update({ ...payload, cabinetId: id })
        else await bmApi.cabinetApi.add(payload)
      },
      remove: async (ids) => {
        await bmApi.cabinetApi.remove(ids)
      }
    }
  : cabinetBase

/* ============================ 堆场 ============================ */

const yardBase = defineCrud({
  key: 'yard',
  title: '堆场',
  storageKey: 'tms:yard:v1',
  rowKey: 'yardId',
  keywordPlaceholder: '堆场名称 / 编号',
  keywordKeys: ['yardName', 'yardCode'],
  statusKey: 'disabledFlag',
  statusOptions: DISABLED_OPTIONS,
  tabs: DISABLED_TABS,
  columns: [
    { prop: 'yardCode', label: '堆场编号', width: '150', fixed: 'left' },
    { prop: 'yardName', label: '堆场名称', 'min-width': 200 },
    { prop: 'regionName', label: '地区', 'min-width': 170 },
    { prop: 'address', label: '详细地址', 'min-width': 200 },
    { prop: 'contact', label: '联系人', width: '100' },
    { prop: 'contactPhone', label: '联系人电话', 'min-width': 140 },
    { prop: 'createTime', label: '创建时间', 'min-width': 170 }
  ],
  formItems: [
    {
      type: 'input',
      prop: 'yardCode',
      label: '堆场编号',
      required: true,
      tip: '不可重复，如 YARD-SH-01',
      fprops: { placeholder: '请输入堆场编号', maxlength: 50 }
    },
    {
      type: 'input',
      prop: 'yardName',
      label: '堆场名称',
      required: true,
      fprops: { placeholder: '如 上海洋山堆场', maxlength: 100 }
    },
    {
      type: 'cascader',
      prop: 'regionCodes',
      label: '省 / 市 / 区',
      required: true,
      span: 2,
      fprops: {
        options: REGION_OPTIONS,
        props: REGION_CASCADER_PROPS,
        filterable: true,
        separator: ' / '
      }
    },
    { type: 'input', prop: 'address', label: '详细地址', span: 2, fprops: { placeholder: '选填' } },
    {
      type: 'input',
      prop: 'contact',
      label: '联系人',
      required: true,
      fprops: { placeholder: '请输入联系人' }
    },
    {
      type: 'input',
      prop: 'contactPhone',
      label: '联系人电话',
      required: true,
      fprops: { placeholder: '请输入联系电话' }
    },
    {
      type: 'select',
      prop: 'disabledFlag',
      label: '状态',
      fprops: { options: DISABLED_OPTIONS, placeholder: '请选择' }
    }
  ],
  rules: {
    yardCode: [{ required: true, message: '请输入堆场编号', trigger: 'blur' }],
    yardName: [{ required: true, message: '请输入堆场名称', trigger: 'blur' }],
    regionCodes: [{ required: true, message: '请选择省市区', trigger: 'change', type: 'array' }],
    contact: [{ required: true, message: '请输入联系人', trigger: 'blur' }],
    contactPhone: [{ required: true, message: '请输入联系人电话', trigger: 'blur' }]
  },
  emptyDraft: () => ({
    yardCode: '',
    yardName: '',
    regionCodes: [],
    address: '',
    contact: '',
    contactPhone: '',
    disabledFlag: 0
  }),
  seed: () =>
    ['上海洋山堆场', '宁波北仑堆场'].map((yardName, index) => ({
      yardId: 'DC' + String(10001 + index),
      yardCode: 'YARD-' + String(101 + index),
      yardName,
      regionName: index === 0 ? '上海市 / 上海市 / 浦东新区' : '浙江省 / 宁波市 / 北仑区',
      address: '',
      contact: ['赵磊', '钱峰'][index],
      contactPhone: '021-5888567' + index,
      disabledFlag: 0,
      createTime: `2026-11-${String(18 - index).padStart(2, '0')} 10:00:00`
    }))
})

export const yard: EntityConfig = REAL
  ? {
      ...yardBase,
      list: async (query) => {
        const [begin, end] = dateRange(query.filters.createTimeRange)
        const page = await bmApi.yardApi.list({
          ...pageOf(query),
          keyword: text(query.filters.keyword).trim(),
          createTimeBegin: begin,
          createTimeEnd: end,
          disabledFlag: disabledFlagOf(query.status)
        })
        const rows = (page.rows as EntityRow[]).map((row) => ({
          ...row,
          regionCodes: regionPathOf(row),
          regionName: regionTextOf(row)
        }))
        return { rows, total: page.total }
      },
      save: async (draft, id) => {
        const region = regionNamesOf(draft.regionCodes)
        const payload = {
          yardCode: text(draft.yardCode).trim(),
          yardName: text(draft.yardName).trim(),
          province: region.province,
          provinceName: region.provinceName,
          city: region.city,
          cityName: region.cityName,
          district: region.district,
          districtName: region.districtName,
          address: text(draft.address).trim(),
          contact: text(draft.contact).trim(),
          contactPhone: text(draft.contactPhone).trim(),
          disabledFlag: num(draft.disabledFlag, 0)
        }
        if (id) await bmApi.yardApi.update({ ...payload, yardId: id })
        else await bmApi.yardApi.add(payload)
      },
      remove: async (ids) => {
        await bmApi.yardApi.remove(ids)
      }
    }
  : yardBase

/* ============================ 费用项目 ============================ */

/** 费用项目示例数据：费用项目和业务表单选项共用，避免先打开表单时下拉为空 */
export const costItemSeed = () =>
  [
    ['运费', 50, 1],
    ['装货费', 1, 1],
    ['过路费', 1, 10],
    ['油卡充值', 1, 15]
  ].map(([name, type, category], index) => ({
    costItemId: 'FY' + String(10001 + index),
    name,
    type,
    category,
    seq: index + 1,
    remark: '',
    createUserName: '零运',
    createTime: `2026-11-${String(18 - index).padStart(2, '0')} 16:${String(9 + index).padStart(2, '0')}:00`
  }))

const costItemBase = defineCrud({
  key: 'costItem',
  title: '费用项目',
  storageKey: 'tms:cost-item:v1',
  rowKey: 'costItemId',
  keywordPlaceholder: '费用名称',
  keywordKeys: ['name'],
  tabs: [],
  cellOptions: { type: costTypeCell, category: costCategoryCell },
  columns: [
    { prop: 'name', label: '费用名称', 'min-width': 160, fixed: 'left' },
    { prop: 'type', label: '费用类型', width: '110' },
    { prop: 'category', label: '费用分类', width: '120' },
    { prop: 'seq', label: '排序', width: '90' },
    { prop: 'remark', label: '备注', 'min-width': 200 },
    { prop: 'createUserName', label: '创建人', width: '120' },
    { prop: 'createTime', label: '创建时间', 'min-width': 170 }
  ],
  formItems: [
    {
      type: 'input',
      prop: 'name',
      label: '费用名称',
      required: true,
      fprops: { placeholder: '如 装货费 / 过路费', maxlength: 50 }
    },
    {
      type: 'select',
      prop: 'type',
      label: '费用类型',
      required: true,
      fprops: { options: COST_TYPE_OPTIONS, placeholder: '请选择费用类型' }
    },
    {
      type: 'select',
      prop: 'category',
      label: '费用分类',
      required: true,
      fprops: { options: COST_CATEGORY_OPTIONS, placeholder: '请选择费用分类' }
    },
    { type: 'number', prop: 'seq', label: '排序', fprops: { min: 0, precision: 0 } },
    { type: 'textarea', prop: 'remark', label: '备注', fprops: { rows: 2, placeholder: '选填' } }
  ],
  rules: {
    name: [{ required: true, message: '请输入费用名称', trigger: 'blur' }],
    type: [{ required: true, message: '请选择费用类型', trigger: 'change' }],
    category: [{ required: true, message: '请选择费用分类', trigger: 'change' }]
  },
  emptyDraft: () => ({ name: '', type: 1, category: 1, seq: 1, remark: '' }),
  seed: costItemSeed
})

export const costItem: EntityConfig = REAL
  ? {
      ...costItemBase,
      list: async (query) => {
        // 这个域的查询参数不是 keyword，而是 name（后端按名称模糊匹配）
        const page = await bmApi.listCostItems({
          ...pageOf(query),
          name: text(query.filters.keyword).trim()
        })
        return { rows: page.rows as EntityRow[], total: page.total }
      },
      save: async (draft, id) => {
        const payload = {
          name: text(draft.name).trim(),
          seq: num(draft.seq, 1),
          type: num(draft.type, 1),
          category: num(draft.category, 1),
          remark: text(draft.remark).trim()
        }
        if (id) await bmApi.costItemApi.update({ ...payload, costItemId: id })
        else await bmApi.costItemApi.add(payload)
      },
      remove: async (ids) => {
        await bmApi.costItemApi.remove(ids)
      }
    }
  : costItemBase

/* ============================ 合同模板 ============================ */

/**
 * 合同模板下拉选项
 *
 * 合同类型的 `templateId` 必须指向一条真实模板，所以新增合同类型前要先拉一次模板列表。
 * 用 ref 持有：表单每次打开时取最新值（`formItems` 传函数即可）。
 */
const CONTRACT_TEMPLATE_OPTIONS = ref<Array<{ value: string; label: string }>>([])
let contractTemplateLoading: Promise<void> | null = null

function loadContractTemplateOptions(): Promise<void> {
  if (!REAL) return Promise.resolve()
  if (!contractTemplateLoading) {
    contractTemplateLoading = bmApi
      .listContractTemplateNames()
      .then((list: ContractTemplateNameVO[]) => {
        CONTRACT_TEMPLATE_OPTIONS.value = list.map((item) => ({
          value: String(item.templateId),
          label: item.templateName
        }))
      })
      .catch(() => {
        CONTRACT_TEMPLATE_OPTIONS.value = []
        contractTemplateLoading = null
      })
  }
  return contractTemplateLoading
}

const contractTemplateBase = defineCrud({
  key: 'contractTemplate',
  title: '合同模板',
  storageKey: 'tms:contract-template:v1',
  rowKey: 'templateId',
  keywordPlaceholder: '模板名称',
  keywordKeys: ['templateName'],
  statusKey: 'disableFlag',
  statusOptions: DISABLED_OPTIONS,
  tabs: DISABLED_TABS,
  columns: [
    { prop: 'templateName', label: '模板名称', 'min-width': 220, fixed: 'left' },
    { prop: 'disableFlag', label: '状态', width: '100' },
    { prop: 'createUserName', label: '创建人', width: '120' },
    { prop: 'createTime', label: '创建时间', 'min-width': 170 }
  ],
  formItems: [
    {
      type: 'input',
      prop: 'templateName',
      label: '模板名称',
      required: true,
      fprops: { placeholder: '如 标准出口运输合同', maxlength: 50 }
    },
    {
      type: 'select',
      prop: 'disableFlag',
      label: '状态',
      fprops: { options: DISABLED_OPTIONS, placeholder: '请选择' }
    },
    {
      type: 'textarea',
      prop: 'templateContent',
      label: '模板内容',
      required: true,
      span: 3,
      fprops: { rows: 10, placeholder: '甲方：{{companyName}}；乙方：{{carrierName}}；运输条款……' }
    }
  ],
  rules: {
    templateName: [{ required: true, message: '请输入模板名称', trigger: 'blur' }],
    templateContent: [{ required: true, message: '请输入模板内容', trigger: 'blur' }]
  },
  emptyDraft: () => ({ templateName: '', templateContent: '', disableFlag: 0 }),
  seed: () =>
    [['标准出口运输合同', '甲方：{{companyName}}；乙方：{{carrierName}}']].map(([templateName, content]) => ({
      templateId: 'MB10001',
      templateName,
      templateContent: content,
      disableFlag: 0,
      createUserName: '零运',
      createTime: '2026-11-12 09:00:00'
    }))
})

export const contractTemplate: EntityConfig = REAL
  ? {
      ...contractTemplateBase,
      list: async (query) => {
        const [begin, end] = dateRange(query.filters.createTimeRange)
        const page = await bmApi.contractTemplateApi.list({
          ...pageOf(query),
          keyword: text(query.filters.keyword).trim(),
          createTimeBegin: begin,
          createTimeEnd: end,
          // 注意：这个域的字段名是 disableFlag（少个 d）
          disableFlag: disabledFlagOf(query.status)
        })
        return { rows: page.rows as EntityRow[], total: page.total }
      },
      save: async (draft, id) => {
        const payload = {
          templateName: text(draft.templateName).trim(),
          templateContent: text(draft.templateContent),
          disableFlag: num(draft.disableFlag, 0)
        }
        if (id) await bmApi.contractTemplateApi.update({ ...payload, templateId: id })
        else await bmApi.contractTemplateApi.add(payload)
        // 模板变了，合同类型的下拉要跟着刷新
        contractTemplateLoading = null
      },
      remove: async (ids) => {
        await bmApi.contractTemplateApi.remove(ids)
        contractTemplateLoading = null
      }
    }
  : contractTemplateBase

/* ============================ 合同类型 ============================ */

const contractTypeBase = defineCrud({
  key: 'contractType',
  title: '合同类型',
  storageKey: 'tms:contract-type:v1',
  rowKey: 'contractTypeId',
  keywordPlaceholder: '合同类型名称',
  keywordKeys: ['name'],
  tabs: [],
  cellOptions: { templateType: colorize(TEMPLATE_TYPE_OPTIONS) },
  columns: [
    { prop: 'name', label: '合同类型名称', 'min-width': 180, fixed: 'left' },
    { prop: 'templateType', label: '模板类型', width: '150' },
    { prop: 'seq', label: '排序', width: '90' },
    { prop: 'remark', label: '备注', 'min-width': 200 },
    { prop: 'createUserName', label: '创建人', width: '120' },
    { prop: 'createTime', label: '创建时间', 'min-width': 170 }
  ],
  formItems: () => [
    {
      type: 'input',
      prop: 'name',
      label: '合同类型名称',
      required: true,
      fprops: { placeholder: '如 集装箱运输合同', maxlength: 50 }
    },
    {
      type: 'select',
      prop: 'templateId',
      label: '合同模板',
      required: true,
      fprops: {
        options: CONTRACT_TEMPLATE_OPTIONS.value,
        placeholder: CONTRACT_TEMPLATE_OPTIONS.value.length ? '请选择合同模板' : '暂无模板，请先在「合同模板」里新增',
        filterable: true
      }
    },
    {
      type: 'select',
      prop: 'templateType',
      label: '模板类型',
      fprops: { options: TEMPLATE_TYPE_OPTIONS, placeholder: '请选择模板类型' }
    },
    { type: 'number', prop: 'seq', label: '排序', fprops: { min: 0, precision: 0 } },
    { type: 'textarea', prop: 'remark', label: '备注', fprops: { rows: 2, placeholder: '选填' } }
  ],
  rules: {
    name: [{ required: true, message: '请输入合同类型名称', trigger: 'blur' }],
    templateId: [{ required: true, message: '请选择合同模板', trigger: 'change' }]
  },
  emptyDraft: () => ({ name: '', templateId: '', templateType: 1, seq: 1, remark: '' }),
  seed: () =>
    [
      ['委托运输协议', 1],
      ['公路运输合同', 5],
      ['集装箱运输合同', 10]
    ].map(([name, templateType], index) => ({
      contractTypeId: 'HT' + String(10001 + index),
      name,
      templateId: 'MB10001',
      templateType,
      seq: index + 1,
      remark: '',
      createUserName: '零运',
      createTime: `2026-11-${String(19 - index).padStart(2, '0')} 14:${String(11 + index).padStart(2, '0')}:00`
    }))
})

export const contractType: EntityConfig = REAL
  ? {
      ...contractTypeBase,
      list: async (query) => {
        await loadContractTemplateOptions()
        const [begin, end] = dateRange(query.filters.createTimeRange)
        const page = await bmApi.contractTypeApi.list({
          ...pageOf(query),
          keyword: text(query.filters.keyword).trim(),
          createTimeBegin: begin,
          createTimeEnd: end
        })
        return { rows: page.rows as EntityRow[], total: page.total }
      },
      save: async (draft, id) => {
        const payload = {
          name: text(draft.name).trim(),
          seq: num(draft.seq, 1),
          remark: text(draft.remark).trim(),
          // templateId 是 int64，按字符串传，避免 19 位 ID 被截断
          templateId: text(draft.templateId),
          templateType: num(draft.templateType, 1)
        }
        if (id) await bmApi.contractTypeApi.update({ ...payload, contractTypeId: id })
        else await bmApi.contractTypeApi.add(payload)
      },
      remove: async (ids) => {
        await bmApi.contractTypeApi.remove(ids)
      }
    }
  : contractTypeBase

/* ============================ 配置导出 ============================ */

export const BASE_DATA_CONFIGS: Record<string, EntityConfig> = {
  goods,
  businessType,
  businessCompany,
  customsBroker,
  cabinet,
  yard,
  costItem,
  contractTemplate,
  contractType
}
