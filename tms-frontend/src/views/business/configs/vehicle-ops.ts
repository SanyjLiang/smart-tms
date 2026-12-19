import { USE_REAL_API } from '@/config/env'
import { defineCrud, ENABLE_OPTIONS, ENABLE_TABS, inDateRange, type EntityConfig } from './shared'
import * as maintainApi from '@/apis/maintain'
import * as oilApi from '@/apis/oilcard'
import type {
  InsuranceVO,
  MaintenanceVO,
  RepairPlantVO,
  RepairVO,
  ReviewVO
} from '@/apis/maintain/type'
import type { EtcVO, OilCardVO } from '@/apis/oilcard/type'

/**
 * 车辆运营类实体
 *
 * 维修管理 / 维修地点 / 保险管理 / 审车登记 / 车辆保养 → J7-MAINTAIN
 * 油卡管理 / ETC 管理                                  → J7-OILCARD
 *
 * 数据源由 `src/config/env.ts` 的 `USE_REAL_API` 决定（即 .env 的两个 mock 开关）：
 * - `true`：直接调后端（列表字段已按后端 VO 对齐，后端没数据就是空表）
 * - 其他  ：走本地示例数据（localStorage），方便没联调时演示
 *
 * 字段命名统一用后端字段（moduleType/moduleId/repairPlantId/contents…），
 * 这样两套数据源共用一份表单和列配置，切开关不用改页面。
 */

/** 是否走真实接口 */
const REAL = USE_REAL_API

/** 下拉选项 */
export interface Option {
  value: number | string
  label: string
}

/* ============================ 公共枚举 ============================ */

/** 维修对象 / 保险对象类型 */
export const MODULE_TYPE_OPTIONS = [
  { value: 1, label: '车辆' },
  { value: 2, label: '挂车' }
]

/** 保险类型（后端口径） */
export const INSURANCE_TYPE_OPTIONS = [
  { value: 1, label: '商业险' },
  { value: 2, label: '交强险' },
  { value: 3, label: '超赔险' },
  { value: 4, label: '雇主责任险' },
  { value: 5, label: '车船税' },
  { value: 6, label: '驾乘险' }
]

/** 油卡类型 */
export const OIL_CARD_TYPE_OPTIONS = [
  { value: 1, label: '主卡' },
  { value: 2, label: '副卡' }
]

/** 燃料类型（后端为数字，缺字典表，先按常见口径） */
export const FUEL_TYPE_OPTIONS = [
  { value: 1, label: '柴油' },
  { value: 2, label: '汽油' },
  { value: 3, label: '天然气' }
]

/** 是否定点加油 */
export const FIXED_POINT_OPTIONS = [
  { value: true, label: '是' },
  { value: false, label: '否' }
]

/** 启用/禁用（油卡、ETC、维修地点后端用 disabledFlag：0 启用 1 禁用） */
export const DISABLED_OPTIONS = [
  { value: 0, label: '启用', color: 'var(--el-color-success)' },
  { value: 1, label: '禁用', color: 'var(--el-color-info)' }
]
export const DISABLED_TABS = [{ value: 'all', label: '全部' }, ...DISABLED_OPTIONS]

const colorize = (options: Array<{ value: number; label: string }>) =>
  options.map((item) => ({ ...item, color: 'var(--el-color-primary)' }))

const labelOf = (options: Array<{ value: unknown; label: string }>, value: unknown) =>
  options.find((item) => String(item.value) === String(value))?.label ?? '—'

/**
 * ID 统一按「纯数字字符串」交给后端
 *
 * 车辆/司机 ID 都是 19 位雪花 ID，超过 JS 安全整数范围。
 * 之前保存维修、保险、保养时写 `Number(draft.moduleId)`，
 * 2132281093465903105 会变成 2132281093465903100，
 * 后端按这个错 ID 查不到车辆，就报「维修车辆不存在或已删除」。
 */
const idText = (value: unknown): string | undefined => {
  if (value === undefined || value === null) return undefined
  const text = String(value).trim()
  return /^\d+$/.test(text) ? text : undefined
}

/** 金额合计 */
const sumAmount = (items?: Array<{ repairAmount?: number }>) =>
  (items ?? []).reduce((total, item) => total + Number(item.repairAmount ?? 0), 0)

/* ============================ 引用数据缓存 ============================ */

/** 车辆下拉（来自 J6 车辆接口，失败时为空） */
let vehicleOptions: Option[] = []
/** 车辆下拉上次拉取时间：车辆会被删/新增，缓存不能永久有效 */
let vehicleOptionsAt = 0
/** 车辆下拉缓存有效期（毫秒） */
const VEHICLE_OPTIONS_TTL = 30_000
let driverOptions: Option[] = []
/** 维修地点下拉（来自 J7 维修地点接口） */
let plantOptions: Option[] = []
/** 主卡下拉 */
let masterCardOptions: Option[] = []

function readLocalOptions(storageKey: string, valueKey: string, labelKey: string): Option[] {
  try {
    const rows = JSON.parse(localStorage.getItem(storageKey) || '[]') as Array<Record<string, any>>
    return rows
      .map((row) => ({
        value: String(row[valueKey] ?? ''),
        label: String(row[labelKey] ?? '')
      }))
      .filter((item) => item.value && item.label)
  } catch {
    return []
  }
}

/** 车辆选项（供表单与列表共用；本地模式直接读取车辆管理同一份数据） */
export const getVehicleOptions = () =>
  vehicleOptions.length
    ? vehicleOptions
    : REAL
      ? []
      : readLocalOptions('tms:vehicle:v1', 'id', 'vehicleNumber')
/** 司机选项（ETC 绑定司机使用；真实模式只能来自后端，见 ensureRefs） */
export const getDriverOptions = () =>
  driverOptions.length
    ? driverOptions
    : REAL
      ? []
      : readLocalOptions('tms:driver:v1', 'id', 'driverName')
/** 维修地点选项 */
export const getPlantOptions = () =>
  plantOptions.length
    ? plantOptions
    : readLocalOptions('tms:repair-place:v2', 'repairPlantId', 'repairPlantName')

/**
 * 预加载下拉引用数据
 * 只在真实接口模式下拉取，失败时静默（页面仍可手动输入 ID）
 */
async function ensureRefs() {
  if (!REAL) return
  /*
   * 车辆下拉每次按 TTL 刷新
   *
   * 原来只在为空时拉一次，删掉车辆后缓存里还留着那台车，
   * 维修/保养的车辆下拉仍能选到已删除的车。
   */
  if (!vehicleOptions.length || Date.now() - vehicleOptionsAt > VEHICLE_OPTIONS_TTL) {
    try {
      vehicleOptions = await import('@/apis/affairs').then((api) => api.listVehicleOptions())
      vehicleOptionsAt = Date.now()
    } catch {
      vehicleOptions = []
      vehicleOptionsAt = 0
    }
  }
  if (!driverOptions.length) {
    try {
      // 真实接口模式下必须问后端要司机，不能读 localStorage（那里没有真实司机）
      const page = await import('@/apis/affairs').then((api) =>
        api.listDrivers({ pageIndex: 1, pageSize: 500 })
      )
      driverOptions = ((page.rows ?? []) as Array<Record<string, any>>)
        .map((row) => ({
          value: String(row.id ?? row.driverId ?? ''),
          label: String(row.driverName ?? row.name ?? '')
        }))
        .filter((item) => item.value && item.label)
    } catch {
      driverOptions = []
    }
  }
  if (!plantOptions.length) {
    try {
      const page = await maintainApi.listRepairPlants({ pageNum: 1, pageSize: 200 })
      plantOptions = page.rows.map((row) => ({
        value: String(row.repairPlantId ?? ''),
        label: row.repairPlantName
      }))
    } catch {
      plantOptions = []
    }
  }
  if (!masterCardOptions.length) {
    try {
      const cards = await oilApi.listMasterCards()
      masterCardOptions = cards.map((card) => ({ value: card.oilCardId, label: card.oilCardNo }))
    } catch {
      masterCardOptions = []
    }
  }
}

/* ============================ 维修管理 ============================ */

/** 把后端 VO 归一成列表行 */
function toRepairRow(row: RepairVO) {
  return {
    ...row,
    contentText: (row.contents ?? []).map((item) => item.repairContent).join('、'),
    cost: sumAmount(row.contents)
  }
}

const vehicleRepairBase = defineCrud({
  key: 'vehicleRepair',
  title: '维修管理',
  storageKey: 'tms:vehicle-repair:v2',
  rowKey: 'repairId',
  fields: [
    {
      type: 'input',
      prop: 'keyword',
      label: '关键字',
      fprops: { placeholder: '维修厂家 / 维修人', clearable: true }
    },
    {
      type: 'date',
      prop: 'repairDate',
      label: '维修时间',
      fprops: {
        type: 'daterange',
        valueFormat: 'YYYY-MM-DD',
        startPlaceholder: '开始日期',
        endPlaceholder: '结束日期'
      }
    }
  ],
  keywordPlaceholder: '维修厂家 / 维修人',
  keywordKeys: ['repairPlantName', 'repairPerson', 'moduleName'],
  statusKey: 'disabledFlag',
  statusOptions: DISABLED_OPTIONS,
  tabs: [],
  cellOptions: { moduleType: colorize(MODULE_TYPE_OPTIONS) },
  filter: (row, filters) => inDateRange(row.repairDate, filters.repairDate),
  columns: [
    { prop: 'moduleName', label: '维修对象', 'min-width': 130, fixed: 'left' },
    { prop: 'moduleType', label: '对象类型', width: '110' },
    { prop: 'repairPlantName', label: '维修厂家', 'min-width': 170 },
    { prop: 'repairPerson', label: '维修人', width: '110' },
    { prop: 'repairDate', label: '维修时间', 'min-width': 120 },
    { prop: 'contentText', label: '维修内容', 'min-width': 200 },
    { prop: 'cost', label: '费用(元)', width: '110' },
    { prop: 'createTime', label: '创建时间', 'min-width': 170 }
  ],
  formItems: () => [
    {
      type: 'select',
      prop: 'moduleType',
      label: '维修对象',
      required: true,
      fprops: { options: MODULE_TYPE_OPTIONS }
    },
    {
      type: 'select',
      prop: 'moduleId',
      label: '车辆/挂车',
      required: true,
      tip: '数据来自车辆管理；下拉为空时可手填车辆ID',
      fprops: { options: getVehicleOptions(), filterable: true, allowCreate: true }
    },
    {
      type: 'select',
      prop: 'repairPlantId',
      label: '维修厂家',
      required: true,
      tip: '数据来自「维修地点」',
      fprops: { options: getPlantOptions(), filterable: true, allowCreate: true }
    },
    {
      type: 'input',
      prop: 'repairPerson',
      label: '维修人',
      fprops: { placeholder: '请输入维修人' }
    },
    {
      type: 'date',
      prop: 'repairDate',
      label: '维修时间',
      required: true,
      fprops: { type: 'date', valueFormat: 'YYYY-MM-DD', style: { width: '100%' } }
    },
    {
      type: 'input',
      prop: 'repairContent',
      label: '维修内容',
      required: true,
      tip: '后端是明细列表，这里录一条；多明细后续可扩展',
      fprops: { placeholder: '如 更换刹车片' }
    },
    {
      type: 'number',
      prop: 'repairAmount',
      label: '维修费用(元)',
      fprops: { min: 0, precision: 2 }
    },
    { type: 'textarea', prop: 'remark', label: '备注', fprops: { rows: 2 }, span: 2 }
  ],
  rules: {
    moduleType: [{ required: true, message: '请选择维修对象', trigger: 'change' }],
    moduleId: [{ required: true, message: '请选择车辆/挂车', trigger: 'change' }],
    repairPlantId: [{ required: true, message: '请选择维修厂家', trigger: 'change' }],
    repairDate: [{ required: true, message: '请选择维修时间', trigger: 'change' }],
    repairContent: [{ required: true, message: '请输入维修内容', trigger: 'blur' }]
  },
  emptyDraft: () => ({
    moduleType: 1,
    moduleId: '',
    repairPlantId: '',
    repairPerson: '',
    repairDate: '',
    repairContent: '',
    repairAmount: 0,
    remark: ''
  }),
  seed: () =>
    [
      ['川GS1022', '杭州顺畅汽修厂', '李师傅', '更换刹车片', 860],
      ['豫A88888', '宁波港区维修中心', '王师傅', '更换轮胎两条', 2400],
      ['川GS1021', '杭州顺畅汽修厂', '李师傅', '发动机异响检修', 3600]
    ].map(([moduleName, plant, person, content, cost], index) => ({
      repairId: 10001 + index,
      moduleType: 1,
      moduleId: 1001 + index,
      moduleName,
      repairPlantId: 2001,
      repairPlantName: plant,
      repairPerson: person,
      repairDate: `2026-11-${String(26 - index * 3).padStart(2, '0')}`,
      contents: [{ repairContent: String(content), repairAmount: Number(cost) }],
      contentText: String(content),
      cost: Number(cost),
      remark: '',
      disabledFlag: 0,
      createTime: `2026-11-${String(26 - index * 3).padStart(2, '0')} 14:20:00`
    }))
})

export const vehicleRepair: EntityConfig = REAL
  ? {
      ...vehicleRepairBase,
      list: async (query) => {
        await ensureRefs()
        const page = await maintainApi.listRepairs({
          pageIndex: query.pageIndex ?? 1,
          pageSize: query.pageSize ?? 10
        })
        const keyword = String(query.filters.keyword ?? '')
          .trim()
          .toLowerCase()
        const rows = page.rows.map(toRepairRow).filter((row) => {
          if (!keyword) return true
          return [row.repairPlantName, row.repairPerson, row.moduleName].some((value) =>
            String(value ?? '')
              .toLowerCase()
              .includes(keyword)
          )
        })
        return { rows, total: page.total }
      },
      save: async (draft, id) => {
        const payload = {
          moduleType: Number(draft.moduleType),
          moduleId: idText(draft.moduleId) ?? '',
          // 维修地点 ID 同样是 19 位雪花 ID，转 number 会变成「厂家不存在或已删除」
          repairPlantId: idText(draft.repairPlantId) ?? '',
          repairPerson: String(draft.repairPerson ?? ''),
          repairDate: String(draft.repairDate ?? ''),
          contents: [
            {
              repairContent: String(draft.repairContent ?? ''),
              repairAmount: Number(draft.repairAmount ?? 0)
            }
          ],
          remark: String(draft.remark ?? '')
        }
        if (id) await maintainApi.updateRepair({ ...payload, repairId: id })
        else await maintainApi.addRepair(payload)
      },
      remove: async (ids) => {
        for (const id of ids) await maintainApi.deleteRepair(id)
      }
    }
  : vehicleRepairBase

/* ============================ 维修地点 ============================ */

function toPlantRow(row: RepairPlantVO) {
  return {
    ...row,
    address: [row.addressArea, row.addressDetail].filter(Boolean).join(' ')
  }
}

const repairPlaceBase = defineCrud({
  key: 'repairPlace',
  title: '维修地点',
  storageKey: 'tms:repair-place:v2',
  rowKey: 'repairPlantId',
  keywordPlaceholder: '维修厂名称 / 联系人',
  keywordKeys: ['repairPlantName', 'contactName', 'address'],
  statusKey: 'disabledFlag',
  statusOptions: DISABLED_OPTIONS,
  tabs: DISABLED_TABS,
  columns: [
    { prop: 'repairPlantName', label: '维修厂名称', 'min-width': 180, fixed: 'left' },
    { prop: 'address', label: '维修厂地址', 'min-width': 240 },
    { prop: 'contactName', label: '联系人', width: '110' },
    { prop: 'contactPhone', label: '联系方式', 'min-width': 140 },
    { prop: 'createTime', label: '创建时间', 'min-width': 170 }
  ],
  formItems: [
    {
      type: 'input',
      prop: 'repairPlantName',
      label: '维修厂名称',
      required: true,
      fprops: { placeholder: '请输入维修厂名称' }
    },
    {
      type: 'input',
      prop: 'contactName',
      label: '联系人',
      fprops: { placeholder: '请输入联系人' }
    },
    {
      type: 'input',
      prop: 'contactPhone',
      label: '联系电话',
      fprops: { placeholder: '请输入联系电话' }
    },
    {
      type: 'input',
      prop: 'addressArea',
      label: '地址区域',
      fprops: { placeholder: '如 浙江省杭州市余杭区' }
    },
    {
      type: 'input',
      prop: 'addressDetail',
      label: '详细地址',
      fprops: { placeholder: '请输入详细地址' }
    },
    { type: 'textarea', prop: 'remark', label: '备注', fprops: { rows: 2 }, span: 2 }
  ],
  rules: {
    repairPlantName: [{ required: true, message: '请输入维修厂名称', trigger: 'blur' }]
  },
  emptyDraft: () => ({
    repairPlantName: '',
    contactName: '',
    contactPhone: '',
    addressArea: '',
    addressDetail: '',
    remark: ''
  }),
  seed: () =>
    [
      ['杭州顺畅汽修厂', '浙江省杭州市余杭区', '良渚街道 12 号'],
      ['宁波港区维修中心', '浙江省宁波市北仑区', '港区大道 66 号'],
      ['郑州豫通修理厂', '河南省郑州市管城区', '南三环 8 号']
    ].map(([name, area, detail], index) => ({
      repairPlantId: 2001 + index,
      repairPlantName: name,
      contactName: ['李强', '王海', '赵磊'][index],
      contactPhone: '1370000' + String(3000 + index),
      addressArea: area,
      addressDetail: detail,
      address: `${area} ${detail}`,
      remark: '',
      disabledFlag: 0,
      createTime: `2026-11-${String(17 - index).padStart(2, '0')} 10:30:00`
    }))
})

export const repairPlace: EntityConfig = REAL
  ? {
      ...repairPlaceBase,
      list: async (query) => {
        const page = await maintainApi.listRepairPlants({
          searchWord: String(query.filters.keyword ?? '').trim() || undefined,
          disabledFlag: query.status === 'all' ? undefined : Number(query.status),
          pageNum: query.pageIndex ?? 1,
          pageSize: query.pageSize ?? 10
        })
        plantOptions = page.rows.map((row) => ({
          value: String(row.repairPlantId ?? ''),
          label: row.repairPlantName
        }))
        return { rows: page.rows.map(toPlantRow), total: page.total }
      },
      save: async (draft, id) => {
        const payload = {
          repairPlantName: String(draft.repairPlantName ?? ''),
          contactName: String(draft.contactName ?? ''),
          contactPhone: String(draft.contactPhone ?? ''),
          addressArea: String(draft.addressArea ?? ''),
          addressDetail: String(draft.addressDetail ?? ''),
          remark: String(draft.remark ?? '')
        }
        if (id) await maintainApi.updateRepairPlant({ ...payload, repairPlantId: id })
        else await maintainApi.addRepairPlant(payload)
      },
      remove: async (ids) => {
        for (const id of ids) await maintainApi.deleteRepairPlant(id)
      }
    }
  : repairPlaceBase

/* ============================ 保险管理 ============================ */

function toInsuranceRow(row: InsuranceVO) {
  return {
    ...row,
    insuranceTypeText: row.insuranceTypeName || labelOf(INSURANCE_TYPE_OPTIONS, row.insuranceType),
    moduleTypeText: row.moduleTypeName || labelOf(MODULE_TYPE_OPTIONS, row.moduleType)
  }
}

const insuranceBase = defineCrud({
  key: 'insurance',
  title: '保险管理',
  storageKey: 'tms:insurance:v2',
  rowKey: 'insuranceId',
  fields: [
    {
      type: 'input',
      prop: 'keyword',
      label: '保单号',
      fprops: { placeholder: '保单号 / 保险公司 / 保险对象', clearable: true }
    },
    {
      type: 'select',
      prop: 'insuranceType',
      label: '保险类型',
      fprops: { options: INSURANCE_TYPE_OPTIONS, clearable: true, placeholder: '全部' }
    },
    {
      type: 'select',
      prop: 'moduleType',
      label: '保险对象',
      fprops: { options: MODULE_TYPE_OPTIONS, clearable: true, placeholder: '全部' }
    }
  ],
  keywordPlaceholder: '保单号 / 保险公司 / 保险对象',
  keywordKeys: ['policyNumber', 'insuranceCompanyName', 'moduleName'],
  statusKey: 'disabledFlag',
  statusOptions: DISABLED_OPTIONS,
  tabs: [],
  cellOptions: {
    insuranceTypeText: colorize(INSURANCE_TYPE_OPTIONS),
    moduleTypeText: colorize(MODULE_TYPE_OPTIONS)
  },
  filter: (row, filters) => {
    if (filters.insuranceType && Number(row.insuranceType) !== Number(filters.insuranceType)) {
      return false
    }
    if (filters.moduleType && Number(row.moduleType) !== Number(filters.moduleType)) {
      return false
    }
    return true
  },
  columns: [
    { prop: 'policyNumber', label: '保单号', 'min-width': 180, fixed: 'left' },
    { prop: 'insuranceCompanyName', label: '保险公司', 'min-width': 180 },
    { prop: 'insuranceTypeText', label: '保险类型', width: '120' },
    { prop: 'moduleTypeText', label: '保险对象类型', width: '130' },
    { prop: 'moduleName', label: '保险对象', 'min-width': 140 },
    { prop: 'insuranceAmount', label: '保额', width: '110' },
    { prop: 'policyInsuranceAmount', label: '保险费用(元)', width: '130' },
    { prop: 'effectDate', label: '投保时间', 'min-width': 120 },
    { prop: 'expireDate', label: '到期时间', 'min-width': 120 }
  ],
  formItems: () => [
    {
      type: 'input',
      prop: 'policyNumber',
      label: '保单号',
      required: true,
      fprops: { placeholder: '请输入保单号' }
    },
    {
      type: 'input',
      prop: 'insuranceCompanyCode',
      label: '保险公司代码',
      required: true,
      tip: '后端用代码关联保险公司，名称由后端回显',
      fprops: { placeholder: '如 PICC' }
    },
    {
      type: 'select',
      prop: 'insuranceType',
      label: '保险类型',
      required: true,
      fprops: { options: INSURANCE_TYPE_OPTIONS }
    },
    {
      type: 'select',
      prop: 'moduleType',
      label: '保险对象类型',
      required: true,
      fprops: { options: MODULE_TYPE_OPTIONS }
    },
    {
      type: 'select',
      prop: 'moduleId',
      label: '保险对象',
      required: true,
      tip: '数据来自车辆管理；下拉为空时可手填车辆ID',
      fprops: { options: getVehicleOptions(), filterable: true, allowCreate: true }
    },
    { type: 'number', prop: 'insuranceAmount', label: '保额', fprops: { min: 0, precision: 2 } },
    {
      type: 'number',
      prop: 'policyInsuranceAmount',
      label: '保险费用(元)',
      fprops: { min: 0, precision: 2 }
    },
    {
      type: 'date',
      prop: 'effectDate',
      label: '投保时间',
      fprops: { type: 'date', valueFormat: 'YYYY-MM-DD', style: { width: '100%' } }
    },
    {
      type: 'date',
      prop: 'expireDate',
      label: '到期时间',
      required: true,
      fprops: { type: 'date', valueFormat: 'YYYY-MM-DD', style: { width: '100%' } }
    },
    {
      type: 'date',
      prop: 'enrollDate',
      label: '登记日期',
      fprops: { type: 'date', valueFormat: 'YYYY-MM-DD', style: { width: '100%' } }
    },
    { type: 'textarea', prop: 'remark', label: '备注', fprops: { rows: 2 }, span: 2 }
  ],
  rules: {
    policyNumber: [{ required: true, message: '请输入保单号', trigger: 'blur' }],
    insuranceCompanyCode: [{ required: true, message: '请输入保险公司代码', trigger: 'blur' }],
    insuranceType: [{ required: true, message: '请选择保险类型', trigger: 'change' }],
    moduleType: [{ required: true, message: '请选择保险对象类型', trigger: 'change' }],
    moduleId: [{ required: true, message: '请选择保险对象', trigger: 'change' }],
    expireDate: [{ required: true, message: '请选择到期时间', trigger: 'change' }]
  },
  emptyDraft: () => ({
    policyNumber: '',
    insuranceCompanyCode: '',
    insuranceType: 2,
    moduleType: 1,
    moduleId: '',
    insuranceAmount: 0,
    policyInsuranceAmount: 0,
    effectDate: '',
    expireDate: '',
    enrollDate: '',
    remark: ''
  }),
  seed: () =>
    [
      ['PICC20261101001', '中国人保', 2, '川GS1022', 100, 4800, '2026-11-01', '2027-10-31'],
      ['PICC20261101002', '中国人保', 1, '豫A88888', 200, 12600, '2026-11-05', '2027-11-04']
    ].map(([policyNumber, company, type, moduleName, amount, premium, start, end], index) => ({
      insuranceId: 10001 + index,
      policyNumber,
      insuranceCompanyCode: 'PICC',
      insuranceCompanyName: company,
      insuranceType: Number(type),
      insuranceTypeText: labelOf(INSURANCE_TYPE_OPTIONS, type),
      moduleType: 1,
      moduleTypeText: '车辆',
      moduleId: 1001 + index,
      moduleName,
      insuranceAmount: amount,
      policyInsuranceAmount: premium,
      effectDate: start,
      expireDate: end,
      enrollDate: start,
      disabledFlag: 0,
      createTime: `${start} 09:30:00`
    }))
})

export const insurance: EntityConfig = REAL
  ? {
      ...insuranceBase,
      list: async (query) => {
        await ensureRefs()
        const page = await maintainApi.listInsurances({
          policyNumber: String(query.filters.keyword ?? '').trim() || undefined,
          insuranceType: query.filters.insuranceType
            ? Number(query.filters.insuranceType)
            : undefined,
          moduleType: query.filters.moduleType ? Number(query.filters.moduleType) : undefined,
          pageIndex: query.pageIndex ?? 1,
          pageSize: query.pageSize ?? 10
        })
        return { rows: page.rows.map(toInsuranceRow), total: page.total }
      },
      save: async (draft, id) => {
        const payload = {
          moduleType: Number(draft.moduleType),
          moduleId: idText(draft.moduleId) ?? '',
          insuranceCompanyCode: String(draft.insuranceCompanyCode ?? ''),
          policyNumber: String(draft.policyNumber ?? ''),
          insuranceType: Number(draft.insuranceType),
          insuranceAmount: Number(draft.insuranceAmount ?? 0),
          policyInsuranceAmount: Number(draft.policyInsuranceAmount ?? 0),
          effectDate: String(draft.effectDate ?? ''),
          expireDate: String(draft.expireDate ?? ''),
          enrollDate: String(draft.enrollDate ?? ''),
          remark: String(draft.remark ?? '')
        }
        if (id) await maintainApi.updateInsurance({ ...payload, insuranceId: id })
        else await maintainApi.addInsurance(payload)
      },
      remove: async (ids) => {
        await maintainApi.deleteInsurances(ids)
      }
    }
  : insuranceBase

/* ============================ 审车登记 ============================ */

const vehicleReviewBase = defineCrud({
  key: 'vehicleReview',
  title: '审车登记',
  storageKey: 'tms:vehicle-review:v2',
  rowKey: 'reviewId',
  fields: [
    {
      type: 'input',
      prop: 'keyword',
      label: '关键字',
      fprops: { placeholder: '车牌号 / 审车人', clearable: true }
    },
    {
      type: 'date',
      prop: 'reviewRange',
      label: '审车时间',
      fprops: {
        type: 'daterange',
        valueFormat: 'YYYY-MM-DD',
        startPlaceholder: '开始日期',
        endPlaceholder: '结束日期'
      }
    }
  ],
  keywordPlaceholder: '车牌号 / 审车人',
  keywordKeys: ['vehicleNumber', 'reviewPerson', 'reviewPlant'],
  statusKey: 'disabledFlag',
  statusOptions: DISABLED_OPTIONS,
  tabs: [],
  filter: (row, filters) => inDateRange(row.reviewDate, filters.reviewRange),
  columns: [
    { prop: 'vehicleNumber', label: '车辆号', width: '140', fixed: 'left' },
    { prop: 'reviewDate', label: '审车时间', 'min-width': 170 },
    { prop: 'reviewAmount', label: '审车费用(元)', width: '130' },
    { prop: 'reviewPerson', label: '审车人', width: '110' },
    { prop: 'reviewPlant', label: '审车地点', 'min-width': 180 },
    { prop: 'remark', label: '审车备注', 'min-width': 180 }
  ],
  formItems: () => [
    {
      type: 'select',
      prop: 'vehicleId',
      label: '车辆',
      required: true,
      tip: '数据来自车辆管理；下拉为空时可手填车辆ID',
      fprops: { options: getVehicleOptions(), filterable: true, allowCreate: true }
    },
    {
      type: 'date',
      prop: 'reviewDate',
      label: '审车时间',
      required: true,
      fprops: { type: 'datetime', valueFormat: 'YYYY-MM-DD HH:mm:ss', style: { width: '100%' } }
    },
    {
      type: 'number',
      prop: 'reviewAmount',
      label: '审车费用(元)',
      fprops: { min: 0, precision: 2 }
    },
    {
      type: 'input',
      prop: 'reviewPerson',
      label: '审车人',
      fprops: { placeholder: '请输入审车人' }
    },
    {
      type: 'input',
      prop: 'reviewPlant',
      label: '审车地点',
      fprops: { placeholder: '请输入审车地点' }
    },
    { type: 'textarea', prop: 'remark', label: '审车备注', fprops: { rows: 2 }, span: 2 }
  ],
  rules: {
    vehicleId: [{ required: true, message: '请选择车辆', trigger: 'change' }],
    reviewDate: [{ required: true, message: '请选择审车时间', trigger: 'change' }]
  },
  emptyDraft: () => ({
    vehicleId: '',
    reviewDate: '',
    reviewAmount: 0,
    reviewPerson: '',
    reviewPlant: '',
    remark: ''
  }),
  seed: () =>
    [
      ['川GS1022', '2026-11-12 09:00:00', 680, '张伟', '成都车管所'],
      ['豫A88888', '2026-10-28 09:00:00', 720, '李强', '郑州车管所']
    ].map(([vehicleNumber, reviewDate, amount, person, plant], index) => ({
      reviewId: 10001 + index,
      vehicleId: 1001 + index,
      vehicleNumber,
      reviewDate,
      reviewAmount: amount,
      reviewPerson: person,
      reviewPlant: plant,
      remark: '',
      disabledFlag: 0,
      createTime: `${String(reviewDate).slice(0, 10)} 10:00:00`
    }))
})

export const vehicleReview: EntityConfig = REAL
  ? {
      ...vehicleReviewBase,
      list: async (query) => {
        await ensureRefs()
        const page = await maintainApi.listReviews({
          pageIndex: query.pageIndex ?? 1,
          pageSize: query.pageSize ?? 10,
          reviewPerson: String(query.filters.keyword ?? '').trim() || undefined,
          reviewDateStart: (query.filters.reviewRange as string[] | undefined)?.[0],
          reviewDateEnd: (query.filters.reviewRange as string[] | undefined)?.[1]
        })
        return { rows: page.rows, total: page.total }
      },
      save: async (draft, id) => {
        const payload = {
          vehicleId: idText(draft.vehicleId) ?? '',
          reviewDate: String(draft.reviewDate ?? ''),
          reviewAmount: Number(draft.reviewAmount ?? 0),
          reviewPerson: String(draft.reviewPerson ?? ''),
          reviewPlant: String(draft.reviewPlant ?? ''),
          remark: String(draft.remark ?? '')
        }
        if (id) await maintainApi.updateReview({ ...payload, reviewId: id })
        else await maintainApi.addReview(payload)
      },
      remove: async (ids) => {
        for (const id of ids) await maintainApi.deleteReview(id)
      }
    }
  : vehicleReviewBase

/* ============================ 车辆保养 ============================ */

const vehicleMaintenanceBase = defineCrud({
  key: 'vehicleMaintenance',
  title: '车辆保养',
  storageKey: 'tms:vehicle-maintenance:v2',
  rowKey: 'maintenanceId',
  fields: [
    {
      type: 'input',
      prop: 'keyword',
      label: '关键字',
      fprops: { placeholder: '车牌号 / 保养内容', clearable: true }
    },
    {
      type: 'date',
      prop: 'maintenanceRange',
      label: '保养时间',
      fprops: {
        type: 'daterange',
        valueFormat: 'YYYY-MM-DD',
        startPlaceholder: '开始日期',
        endPlaceholder: '结束日期'
      }
    }
  ],
  keywordPlaceholder: '车牌号 / 保养内容',
  keywordKeys: ['vehicleNumber', 'maintenanceContent', 'maintenancePerson'],
  statusKey: 'disabledFlag',
  statusOptions: DISABLED_OPTIONS,
  tabs: [],
  filter: (row, filters) => inDateRange(row.maintenanceDate, filters.maintenanceRange),
  columns: [
    { prop: 'vehicleNumber', label: '车辆号', width: '140', fixed: 'left' },
    { prop: 'maintenanceDate', label: '保养时间', 'min-width': 170 },
    { prop: 'nextMaintenanceDate', label: '下次保养时间', 'min-width': 170 },
    { prop: 'maintenanceContent', label: '保养内容', 'min-width': 200 },
    { prop: 'mileage', label: '保养里程(km)', width: '130' },
    { prop: 'nextMaintenanceMileage', label: '下次保养里程(km)', width: '150' },
    { prop: 'maintenancePerson', label: '保养人', width: '110' },
    { prop: 'maintenancePlant', label: '保养地点', 'min-width': 160 }
  ],
  formItems: () => [
    {
      type: 'select',
      prop: 'vehicleId',
      label: '车辆',
      required: true,
      tip: '数据来自车辆管理；下拉为空时可手填车辆ID',
      fprops: { options: getVehicleOptions(), filterable: true, allowCreate: true }
    },
    {
      type: 'date',
      prop: 'maintenanceDate',
      label: '保养时间',
      required: true,
      fprops: { type: 'datetime', valueFormat: 'YYYY-MM-DD HH:mm:ss', style: { width: '100%' } }
    },
    {
      type: 'date',
      prop: 'nextMaintenanceDate',
      label: '下次保养时间',
      fprops: { type: 'datetime', valueFormat: 'YYYY-MM-DD HH:mm:ss', style: { width: '100%' } }
    },
    {
      type: 'input',
      prop: 'maintenanceContent',
      label: '保养内容',
      required: true,
      fprops: { placeholder: '如 更换机油机滤' }
    },
    {
      type: 'number',
      prop: 'maintenanceAmount',
      label: '保养费用(元)',
      required: true,
      tip: '后端把 contents[0].maintenanceAmount 当必填',
      fprops: { min: 0, precision: 2, style: { width: '100%' } }
    },
    { type: 'number', prop: 'mileage', label: '保养里程(km)', fprops: { min: 0, precision: 0 } },
    {
      type: 'number',
      prop: 'nextMaintenanceMileage',
      label: '下次保养里程(km)',
      fprops: { min: 0, precision: 0 }
    },
    {
      type: 'input',
      prop: 'maintenancePerson',
      label: '保养人',
      fprops: { placeholder: '请输入保养人' }
    },
    {
      type: 'input',
      prop: 'maintenancePlant',
      label: '保养地点',
      fprops: { placeholder: '请输入保养地点' }
    },
    { type: 'textarea', prop: 'remark', label: '备注', fprops: { rows: 2 }, span: 2 }
  ],
  rules: {
    vehicleId: [{ required: true, message: '请选择车辆', trigger: 'change' }],
    maintenanceDate: [{ required: true, message: '请选择保养时间', trigger: 'change' }],
    maintenanceContent: [{ required: true, message: '请输入保养内容', trigger: 'blur' }],
    maintenanceAmount: [{ required: true, message: '请输入保养费用', trigger: 'blur' }]
  },
  emptyDraft: () => ({
    vehicleId: '',
    maintenanceDate: '',
    nextMaintenanceDate: '',
    maintenanceContent: '',
    maintenanceAmount: 0,
    mileage: 0,
    nextMaintenanceMileage: 0,
    maintenancePerson: '',
    maintenancePlant: '',
    remark: ''
  }),
  seed: () =>
    [
      [
        '川GS1022',
        '2026-11-08 09:00:00',
        '2027-02-08 09:00:00',
        '更换机油、机滤、空滤',
        82000,
        90000
      ],
      [
        '豫A88888',
        '2026-10-30 09:00:00',
        '2027-01-30 09:00:00',
        '四轮保养、更换刹车油',
        156000,
        164000
      ]
    ].map(([vehicleNumber, date, next, content, mileage, nextMileage], index) => ({
      maintenanceId: 10001 + index,
      vehicleId: 1001 + index,
      vehicleNumber,
      maintenanceDate: date,
      nextMaintenanceDate: next,
      maintenanceContent: content,
      mileage,
      nextMaintenanceMileage: nextMileage,
      maintenancePerson: ['王师傅', '李师傅'][index],
      maintenancePlant: ['杭州顺畅汽修厂', '宁波港区维修中心'][index],
      remark: '',
      disabledFlag: 0,
      createTime: `${String(date).slice(0, 10)} 15:00:00`
    }))
})

export const vehicleMaintenance: EntityConfig = REAL
  ? {
      ...vehicleMaintenanceBase,
      list: async (query) => {
        await ensureRefs()
        const page = await maintainApi.listMaintenances({
          pageIndex: query.pageIndex ?? 1,
          pageSize: query.pageSize ?? 10,
          vehicleNumber: String(query.filters.keyword ?? '').trim() || undefined,
          maintenanceDateStart: (query.filters.maintenanceRange as string[] | undefined)?.[0],
          maintenanceDateEnd: (query.filters.maintenanceRange as string[] | undefined)?.[1]
        })
        return { rows: page.rows, total: page.total }
      },
      save: async (draft, id) => {
        const content = String(draft.maintenanceContent ?? '')
        const payload = {
          vehicleId: idText(draft.vehicleId) ?? '',
          maintenanceDate: String(draft.maintenanceDate ?? ''),
          nextMaintenanceDate: String(draft.nextMaintenanceDate ?? ''),
          mileage: Number(draft.mileage ?? 0),
          nextMaintenanceMileage: Number(draft.nextMaintenanceMileage ?? 0),
          maintenancePerson: String(draft.maintenancePerson ?? ''),
          maintenancePlant: String(draft.maintenancePlant ?? ''),
          remark: String(draft.remark ?? ''),
          // maintenanceAmount 在后端是必填（缺了报 [contents[0].maintenanceAmount]保养费用不能为空）
          contents: content
            ? [
                {
                  maintenanceContent: content,
                  maintenanceAmount: Number(draft.maintenanceAmount ?? 0)
                }
              ]
            : []
        }
        if (id) await maintainApi.updateMaintenance({ ...payload, maintenanceId: id })
        else await maintainApi.addMaintenance(payload)
      },
      remove: async (ids) => {
        for (const id of ids) await maintainApi.deleteMaintenance(id)
      }
    }
  : vehicleMaintenanceBase

/* ============================ 油卡管理 ============================ */

function toOilCardRow(row: OilCardVO) {
  return {
    ...row,
    typeText: row.typeName || labelOf(OIL_CARD_TYPE_OPTIONS, row.type),
    fuelTypeText: row.fuelTypeName || labelOf(FUEL_TYPE_OPTIONS, row.fuelType),
    fixedPointText: row.fixedPointFlag ? '是' : '否',
    disabledFlag: row.disabledFlag ? 1 : 0
  }
}

const oilCardBase = defineCrud({
  key: 'oilCard',
  title: '油卡管理',
  storageKey: 'tms:oil-card:v2',
  rowKey: 'oilCardId',
  fields: [
    {
      type: 'input',
      prop: 'keyword',
      label: '关键字',
      fprops: { placeholder: '油卡卡号 / 司机 / 车牌', clearable: true }
    },
    {
      type: 'select',
      prop: 'fuelType',
      label: '燃料类型',
      fprops: { options: FUEL_TYPE_OPTIONS, clearable: true, placeholder: '全部' }
    }
  ],
  keywordPlaceholder: '油卡卡号 / 司机 / 车牌',
  keywordKeys: ['oilCardNo', 'driverName', 'vehicleNumber'],
  statusKey: 'disabledFlag',
  statusOptions: DISABLED_OPTIONS,
  tabs: DISABLED_TABS,
  cellOptions: {
    typeText: colorize(OIL_CARD_TYPE_OPTIONS),
    fuelTypeText: colorize(FUEL_TYPE_OPTIONS)
  },
  filter: (row, filters) => !filters.fuelType || Number(row.fuelType) === Number(filters.fuelType),
  columns: [
    { prop: 'oilCardNo', label: '油卡卡号', 'min-width': 170, fixed: 'left' },
    { prop: 'masterOilCardNo', label: '主卡卡号', 'min-width': 170 },
    { prop: 'typeText', label: '油卡类型', width: '100' },
    { prop: 'brand', label: '油卡品牌', width: '110' },
    { prop: 'fixedPointText', label: '是否定点', width: '100' },
    { prop: 'fuelTypeText', label: '燃料类型', width: '100' },
    { prop: 'driverName', label: '持卡司机', width: '110' },
    { prop: 'vehicleNumber', label: '当前持卡车', width: '130' },
    { prop: 'balance', label: '当前余额(元)', width: '130' }
  ],
  formItems: () => [
    {
      type: 'input',
      prop: 'oilCardNo',
      label: '油卡卡号',
      required: true,
      fprops: { placeholder: '请输入油卡卡号' }
    },
    {
      type: 'select',
      prop: 'type',
      label: '油卡类型',
      required: true,
      fprops: { options: OIL_CARD_TYPE_OPTIONS }
    },
    {
      type: 'select',
      prop: 'masterOilCardId',
      label: '所属主卡',
      tip: '仅副卡需要选；主卡留空',
      fprops: { options: masterCardOptions, filterable: true, clearable: true }
    },
    { type: 'input', prop: 'brand', label: '油卡品牌', fprops: { placeholder: '如 中石化' } },
    {
      type: 'select',
      prop: 'fuelType',
      label: '燃料类型',
      fprops: { options: FUEL_TYPE_OPTIONS }
    },
    {
      type: 'select',
      prop: 'fixedPointFlag',
      label: '是否定点',
      fprops: { options: FIXED_POINT_OPTIONS }
    },
    {
      type: 'number',
      prop: 'beginBalance',
      label: '期初余额(元)',
      fprops: { min: 0, precision: 2 }
    },
    { type: 'number', prop: 'balance', label: '当前余额(元)', fprops: { min: 0, precision: 2 } },
    {
      type: 'number',
      prop: 'preRechargeAmount',
      label: '计划充值(元)',
      fprops: { min: 0, precision: 2 }
    },
    { type: 'input', prop: 'password', label: '油卡密码', fprops: { placeholder: '选填' } }
  ],
  rules: {
    oilCardNo: [{ required: true, message: '请输入油卡卡号', trigger: 'blur' }],
    type: [{ required: true, message: '请选择油卡类型', trigger: 'change' }]
  },
  emptyDraft: () => ({
    oilCardNo: '',
    type: 1,
    masterOilCardId: '',
    brand: '',
    fuelType: 1,
    fixedPointFlag: false,
    beginBalance: 0,
    balance: 0,
    preRechargeAmount: 0,
    password: ''
  }),
  seed: () =>
    [
      ['100011330001', '', 1, '无忌', '川GS1022', 50000, 38600],
      ['100011330002', '100011330001', 2, '张翠山', '豫A88888', 0, 4200],
      ['100011330003', '100011330001', 2, '成昆', '川GS1021', 0, 1500]
    ].map(([no, masterNo, type, driver, vehicle, begin, balance], index) => ({
      oilCardId: Number(10001 + index),
      oilCardNo: String(no),
      masterOilCardId: Number(masterNo ? 10001 : 0),
      masterOilCardNo: String(masterNo),
      type: Number(type),
      typeText: labelOf(OIL_CARD_TYPE_OPTIONS, type),
      brand: '中石化',
      fuelType: 1,
      fuelTypeText: '柴油',
      fixedPointFlag: false,
      fixedPointText: '否',
      driverName: String(driver),
      vehicleNumber: String(vehicle),
      beginBalance: Number(begin),
      balance: Number(balance),
      disabledFlag: 0,
      createTime: `2026-11-${String(15 - index).padStart(2, '0')} 09:00:00`
    }))
})

export const oilCard: EntityConfig = REAL
  ? {
      ...oilCardBase,
      list: async (query) => {
        await ensureRefs()
        const page = await oilApi.listOilCards({
          pageIndex: query.pageIndex ?? 1,
          pageSize: query.pageSize ?? 10,
          keyword: String(query.filters.keyword ?? '').trim() || undefined,
          fuelType: query.filters.fuelType ? Number(query.filters.fuelType) : undefined,
          disabledFlag: query.status === 'all' ? undefined : Number(query.status)
        })
        return { rows: page.rows.map(toOilCardRow), total: page.total }
      },
      save: async (draft, id) => {
        const payload = {
          oilCardNo: String(draft.oilCardNo ?? ''),
          type: Number(draft.type),
          masterOilCardId: idText(draft.masterOilCardId) ?? '0',
          brand: String(draft.brand ?? ''),
          fuelType: Number(draft.fuelType ?? 1),
          fixedPointFlag: Boolean(draft.fixedPointFlag),
          beginBalance: Number(draft.beginBalance ?? 0),
          balance: Number(draft.balance ?? 0),
          preRechargeAmount: Number(draft.preRechargeAmount ?? 0),
          password: String(draft.password ?? '')
        }
        if (id) await oilApi.updateOilCard({ ...payload, oilCardId: id })
        else await oilApi.addOilCard(payload)
      },
      remove: async (ids) => {
        await oilApi.deleteOilCards(ids)
      }
    }
  : oilCardBase

/* ============================ ETC 管理 ============================ */

function toEtcRow(row: EtcVO) {
  const raw = row as EtcVO & Record<string, any>
  const drivers = getDriverOptions()
  const vehicles = getVehicleOptions()
  const legacyDriverIndex = Number(row.userId) >= 2000 ? Number(row.userId) - 2001 : -1
  const legacyVehicleIndex = Number(row.useVehicleId) >= 1000 ? Number(row.useVehicleId) - 1001 : -1
  const driver =
    drivers.find((item) => String(item.value) === String(row.userId)) ??
    (legacyDriverIndex >= 0 ? drivers[legacyDriverIndex] : undefined)
  const vehicle =
    vehicles.find((item) => String(item.value) === String(row.useVehicleId)) ??
    (legacyVehicleIndex >= 0 ? vehicles[legacyVehicleIndex] : undefined)
  return {
    ...row,
    driverName: raw.driverName || driver?.label || '',
    vehicleNumber: raw.vehicleNumber || vehicle?.label || '',
    disabledFlag: Number(row.disabledFlag ?? 0)
  }
}

const etcCardBase = defineCrud({
  key: 'etcCard',
  title: 'ETC管理',
  storageKey: 'tms:etc:v2',
  rowKey: 'etcId',
  keywordPlaceholder: 'ETC卡号 / 车牌',
  keywordKeys: ['etcNo', 'vehicleNumber'],
  statusKey: 'disabledFlag',
  statusOptions: DISABLED_OPTIONS,
  tabs: DISABLED_TABS,
  transform: (row) => toEtcRow(row as EtcVO),
  columns: [
    { prop: 'etcNo', label: 'ETC卡号', 'min-width': 180, fixed: 'left' },
    { prop: 'driverName', label: '使用司机', width: '120' },
    { prop: 'vehicleNumber', label: '绑定车牌', width: '140' },
    { prop: 'disabledFlag', label: 'ETC状态', width: '100' },
    { prop: 'createTime', label: '创建时间', 'min-width': 170 }
  ],
  formItems: () => [
    {
      type: 'input',
      prop: 'etcNo',
      label: 'ETC卡号',
      required: true,
      fprops: { placeholder: '请输入 ETC 卡号' }
    },
    {
      type: 'select',
      prop: 'userId',
      label: '使用司机',
      required: true,
      tip: '数据来自司机管理',
      fprops: { options: getDriverOptions(), filterable: true }
    },
    {
      type: 'select',
      prop: 'useVehicleId',
      label: '绑定车辆',
      required: true,
      tip: '数据来自车辆管理；下拉为空时可手填车辆ID',
      fprops: { options: getVehicleOptions(), filterable: true, allowCreate: true }
    },
    {
      type: 'input',
      prop: 'password',
      label: 'ETC密码',
      required: true,
      fprops: { placeholder: '请输入 ETC 密码' }
    },
    { type: 'select', prop: 'disabledFlag', label: '状态', fprops: { options: DISABLED_OPTIONS } },
    { type: 'textarea', prop: 'remark', label: '备注', fprops: { rows: 2 }, span: 2 }
  ],
  rules: {
    etcNo: [{ required: true, message: '请输入 ETC 卡号', trigger: 'blur' }],
    userId: [{ required: true, message: '请选择使用司机', trigger: 'change' }],
    useVehicleId: [{ required: true, message: '请选择绑定车辆', trigger: 'change' }],
    password: [{ required: true, message: '请输入 ETC 密码', trigger: 'blur' }]
  },
  emptyDraft: () => ({
    etcNo: '',
    userId: '',
    useVehicleId: '',
    password: '',
    disabledFlag: 0,
    remark: ''
  }),
  seed: () =>
    [
      ['3701000000001', 'SJ10001', 'CL20001', '无忌', '川GS1022'],
      ['3701000000002', 'SJ10002', 'CL20002', '张翠山', '川GS1021'],
      ['3701000000003', 'SJ10003', 'CL20003', '成昆', '豫A88888']
    ].map(([etcNo, userId, vehicleId, driverName, vehicleNumber], index) => ({
      etcId: 10001 + index,
      etcNo: String(etcNo),
      userId,
      driverName,
      useVehicleId: vehicleId,
      vehicleNumber,
      disabledFlag: 0,
      createTime: `2026-11-${String(14 - index).padStart(2, '0')} 10:00:00`
    }))
})

export const etcCard: EntityConfig = REAL
  ? {
      ...etcCardBase,
      list: async (query) => {
        await ensureRefs()
        const page = await oilApi.listEtcs({
          pageIndex: query.pageIndex ?? 1,
          pageSize: query.pageSize ?? 10,
          keywords: String(query.filters.keyword ?? '').trim() || undefined,
          disabledFlag: query.status === 'all' ? -1 : Number(query.status)
        })
        return { rows: page.rows.map(toEtcRow), total: page.total }
      },
      save: async (draft, id) => {
        const payload = {
          etcNo: String(draft.etcNo ?? ''),
          // 司机 ID / 车辆 ID 都是雪花 ID，按字符串传，转 number 后端就查不到
          userId: idText(draft.userId) ?? '',
          useVehicleId: idText(draft.useVehicleId) ?? '',
          password: String(draft.password ?? ''),
          disabledFlag: Number(draft.disabledFlag ?? 0),
          remark: String(draft.remark ?? '')
        }
        if (id) await oilApi.updateEtc({ ...payload, etcId: id })
        else await oilApi.addEtc(payload)
      },
      remove: async (ids) => {
        await oilApi.deleteEtcs(ids)
      }
    }
  : etcCardBase

/* ============================ 汇总 ============================ */

export const VEHICLE_OPS_CONFIGS: Record<string, EntityConfig> = {
  vehicleRepair,
  repairPlace,
  insurance,
  vehicleReview,
  vehicleMaintenance,
  oilCard,
  etcCard
}
