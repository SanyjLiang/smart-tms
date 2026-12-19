import { createLocalTable, slicePage, type LocalTable } from '@/utils/local-store'
import {
  AFFAIRS_REAL_API,
  deleteDrivers,
  deleteTrailers,
  deleteVehicles,
  listDrivers,
  listTrailers,
  listVehicles,
  saveDriver,
  saveTrailer,
  saveVehicle
} from '@/apis/affairs'
import {
  AUDIT_OPTIONS,
  AUDIT_TABS,
  BUSINESS_MODE_OPTIONS,
  BUSINESS_MODE_TABS,
  ENABLE_OPTIONS,
  ENABLE_TABS,
  MANAGER_OPTIONS,
  filterByStatus,
  inDateRange,
  loadManagerOptions,
  matchHeaders,
  matchKeyword,
  saveRow,
  type EntityConfig,
  type EntityRow
} from './configs/shared'
import { BASE_DATA_CONFIGS } from './configs/base-data'
import { VEHICLE_OPS_CONFIGS } from './configs/vehicle-ops'
import { CONSUMABLE_CONFIGS } from './configs/consumables'

const REAL_AFFAIRS = AFFAIRS_REAL_API

const OWNER_TYPE_OPTIONS = [
  { value: 1, label: '个人' },
  { value: 2, label: '企业' }
]

const BUSINESS_MODE_CELL = BUSINESS_MODE_OPTIONS.map((item) => ({
  ...item,
  color: 'var(--el-color-primary)'
}))

/** 车辆类型（原型走数据字典，这里先写死常见项，TODO 换成字典接口） */
const VEHICLE_TYPE_OPTIONS = [
  { value: '重型半挂牵引车', label: '重型半挂牵引车' },
  { value: '重型仓栅式货车', label: '重型仓栅式货车' },
  { value: '重型集装箱货车', label: '重型集装箱货车' },
  { value: '轻型厢式货车', label: '轻型厢式货车' }
]

/** 挂车类型 */
const BRACKET_TYPE_OPTIONS = [
  { value: '重型集装箱半挂车', label: '重型集装箱半挂车' },
  { value: '重型平板半挂车', label: '重型平板半挂车' },
  { value: '轻型厢式挂车', label: '轻型厢式挂车' }
]

/**
 * 基础资料类实体的统一配置入口
 *
 * 司机 / 车辆 / 挂车在本文件定义（字段最多、最贴近原型）；
 * 其余 20 个基础资料模块在 `configs/` 下按域拆分配置，由 `defineCrud` 统一生成增删改查。
 *
 * 与本轮 UI 对齐原型相关的三个约定：
 * 1. 页签 = 经营方式（全部 / 内管 / 挂靠 / 外派），所以 `statusKey` 不再固定是审核状态；
 * 2. 审核状态、状态、车辆类型等改成「列头筛选」（`columns[].filter`），由 `matchHeaders` 统一匹配；
 * 3. 批量审核 / 分配负责人 / 修改经营方式走 `patch`，本地表直接改，接后端后换成批量接口即可。
 *
 * 数据层走 `utils/local-store`（localStorage，仅开发环境写示例数据）。
 * TODO 后端接口就绪后把 `list/save/remove/patch` 换成 `src/apis/{module}` 的 HTTP 调用。
 */

/** 导出给车队管理等页面复用（司机/车辆/下拉与绑定） */
export {
  AUDIT_OPTIONS,
  AUDIT_TABS,
  BUSINESS_MODE_OPTIONS,
  MANAGER_OPTIONS,
  loadManagerOptions,
  driverTable,
  vehicleTable,
  bracketTable,
  type EntityConfig,
  type EntityRow
}

/* ============================ 本地表 ============================ */

const driverSeed = (): EntityRow[] =>
  ['无忌', '张翠山', '成昆', '谢逊', '欧阳锋', '段誉', '虚竹', '乔峰'].map((name, index) => ({
    id: 'SJ' + String(10001 + index),
    driverName: name,
    telephone: '135' + String(10000000 + index * 137).slice(0, 8),
    idCardNo: '3101011990010' + String(1000 + index),
    idCardEffectiveDate: '2031-0' + String(1 + (index % 9)) + '-15',
    drivingLicense: '33010119' + String(900101 + index * 31),
    vehicleClass: ['A2', 'B2', 'A1', 'A2'][index % 4],
    vehicleNumber: index < 4 ? ['川GS1022', '川GS1021', '豫A88888', '豫A66666'][index] : '—',
    managerName: ['零运', '无忌', '张翠山', '谢逊'][index % 4],
    managerId: ['M001', 'M002', 'M003', 'M004'][index % 4],
    businessMode: [1, 1, 2, 3][index % 4],
    auditStatus: [2, 2, 1, 2, 3, 1, 2, 2][index],
    status: index === 2 ? 2 : 1,
    createUserType: index < 6 ? 1 : 2,
    createUserName: '零运',
    createTime: `2026-11-${String(28 - index).padStart(2, '0')} 09:${String(10 + index).padStart(2, '0')}:00`
  }))

const driverTable = createLocalTable<EntityRow>('tms:driver:v2', driverSeed)

const vehicleSeed = (): EntityRow[] =>
  ['川GS1022', '川GS1021', '豫A88888', '豫A66666', '陕A12345', '粤B12345', '沪C88888'].map(
    (plate, index) => ({
      id: 'CL' + String(20001 + index),
      vehicleNumber: plate,
      vehicleType: ['重型半挂牵引车', '重型仓栅式货车', '重型集装箱货车'][index % 3],
      plateColor: ['蓝色', '黄色'][index % 2],
      owner: ['零壹物流', '个人车主'][index % 2],
      ownerType: index % 2 === 0 ? 2 : 1,
      driverName: ['无忌', '张翠山', '成昆', '谢逊'][index % 4],
      bracketNo: index % 2 === 0 ? '豫R' + String(1001 + index) + '挂' : '',
      vin: `LZYT${String(20261100 + index).padStart(8, '0')}`,
      roadTransportCertificateNumber: '浙交运管' + String(330100 + index * 7),
      roadTransportCertificateExpireDate: `2027-0${(index % 9) + 1}-20`,
      vehicleAuditExpireDate: `2027-0${(index % 9) + 1}-10`,
      relyEnterpriseExpireDate: index % 3 === 0 ? `2027-0${(index % 9) + 1}-01` : '',
      maintenance: index % 2 === 0 ? '下次保养 2026-12-20' : '下次保养 2027-01-08',
      managerName: ['零运', '无忌', '张翠山'][index % 3],
      managerId: ['M001', 'M002', 'M003'][index % 3],
      businessMode: [1, 2, 1, 3][index % 4],
      auditStatus: [2, 2, 2, 1, 3, 2, 1][index],
      status: index === 6 ? 2 : 1,
      remark: '',
      createUserName: '零运',
      createTime: `2026-11-${String(27 - index).padStart(2, '0')} 10:${String(10 + index).padStart(2, '0')}:00`
    })
  )

const vehicleTable = createLocalTable<EntityRow>('tms:vehicle:v2', vehicleSeed)

const bracketSeed = (): EntityRow[] =>
  ['豫R1001挂', '豫R1002挂', '川A****02', '豫B****S挂', '陕A5678挂'].map((plate, index) => ({
    id: 'GC' + String(30001 + index),
    bracketNo: plate,
    type: ['重型集装箱半挂车', '重型平板半挂车', '轻型厢式挂车'][index % 3],
    owner: ['零壹物流', '个人车主'][index % 2],
    /** 原型单位是 kg */
    weight: 7500 + index * 500,
    tonnage: 28000 + index * 2000,
    managerName: ['零运', '无忌', '张翠山', '谢逊'][index % 4],
    managerId: ['M001', 'M002', 'M003', 'M004'][index % 4],
    compulsoryTrafficExpireTime: `2027-0${(index % 9) + 1}-18`,
    commercialExpireTime: `2027-0${(index % 9) + 1}-25`,
    businessMode: [1, 2, 1, 3, 1][index],
    auditStatus: [2, 1, 2, 2, 3][index],
    createUserName: '零运',
    createTime: `2026-11-${String(26 - index).padStart(2, '0')} 11:${String(10 + index).padStart(2, '0')}:00`
  }))

const bracketTable = createLocalTable<EntityRow>('tms:bracket:v2', bracketSeed)

/* ============================ 与后端/本地表无关的公共片段 ============================ */

/** 批量修改：真实接口还没提供批量端点，统一给出明确提示，避免"以为改了其实没改" */
async function localPatch(
  table: LocalTable<EntityRow>,
  ids: string[],
  patch: Record<string, unknown>
) {
  if (REAL_AFFAIRS) {
    throw new Error('车务后端暂未提供批量修改接口，批量操作暂不可用')
  }
  const targets = new Set(ids.map(String))
  table.replace(
    table.all().map((row) => (targets.has(String(row.id)) ? { ...row, ...patch } : row))
  )
}

/* ============================ 司机 ============================ */

const driverConfig: EntityConfig = {
  key: 'driver',
  title: '司机管理',
  rowKey: 'id',
  statusKey: 'businessMode',
  statusOptions: BUSINESS_MODE_OPTIONS,
  tabs: BUSINESS_MODE_TABS,
  actions: ['create', 'batchAudit', 'assignManager', 'changeBusinessMode', 'batchEnable', 'batchDisable', 'export'],
  fields: [
    {
      type: 'input',
      prop: 'keyword',
      label: '关键字',
      fprops: { placeholder: '司机姓名 / 手机号', clearable: true }
    },
    {
      type: 'date',
      prop: 'createTimeRange',
      label: '创建时间',
      fprops: {
        type: 'daterange',
        valueFormat: 'YYYY-MM-DD',
        startPlaceholder: '开始日期',
        endPlaceholder: '结束日期'
      }
    }
  ],
  defaults: () => ({ keyword: '', createTimeRange: undefined }),
  cellOptions: {
    businessMode: BUSINESS_MODE_CELL,
    status: ENABLE_OPTIONS,
    auditStatus: AUDIT_OPTIONS
  },
  columns: [
    {
      prop: 'driverName',
      label: '司机姓名',
      'min-width': 150,
      fixed: 'left',
      filter: { type: 'text' }
    },
    { prop: 'telephone', label: '手机号', 'min-width': 130, filter: { type: 'text' } },
    { prop: 'businessMode', label: '经营方式', width: '110', filter: { type: 'select', options: BUSINESS_MODE_OPTIONS } },
    { prop: 'vehicleNumber', label: '关联车辆', 'min-width': 130 },
    { prop: 'drivingLicense', label: '驾驶证号', 'min-width': 170, filter: { type: 'text' } },
    { prop: 'idCardEffectiveDate', label: '身份证有效期', 'min-width': 140 },
    { prop: 'auditStatus', label: '审核状态', width: '110', filter: { type: 'select', options: AUDIT_OPTIONS } },
    { prop: 'status', label: '状态', width: '90', filter: { type: 'select', options: ENABLE_OPTIONS } },
    { prop: 'managerName', label: '负责人', width: '110', filter: { type: 'select', options: MANAGER_OPTIONS.value } },
    { prop: 'createUserName', label: '创建人', width: '110', filter: { type: 'text' } },
    { prop: 'createTime', label: '创建时间', 'min-width': 170, filter: { type: 'daterange' } }
  ],
  formItems: () => [
    {
      type: 'input',
      prop: 'driverName',
      label: '司机姓名',
      required: true,
      fprops: { placeholder: '请输入司机姓名' }
    },
    {
      type: 'input',
      prop: 'telephone',
      label: '手机号',
      required: true,
      fprops: { placeholder: '请输入手机号', maxlength: 11 }
    },
    { type: 'input', prop: 'idCardNo', label: '身份证号', fprops: { placeholder: '请输入身份证号' } },
    { type: 'input', prop: 'shorthandCode', label: '速记码', fprops: { placeholder: '如 ZS' } },
    { type: 'input', prop: 'vehicleClass', label: '准驾车型', fprops: { placeholder: '如 A2' } },
    {
      type: 'select',
      prop: 'managerId',
      label: '负责人',
      fprops: { options: MANAGER_OPTIONS.value, clearable: true }
    },
    {
      type: 'select',
      prop: 'businessMode',
      label: '经营方式',
      fprops: { options: BUSINESS_MODE_OPTIONS }
    }
  ],
  rules: {
    driverName: [{ required: true, message: '请输入司机姓名', trigger: 'blur' }],
    telephone: [{ required: true, message: '请输入手机号', trigger: 'blur' }]
  },
  emptyDraft: () => ({
    driverName: '',
    telephone: '',
    idCardNo: '',
    shorthandCode: '',
    vehicleClass: 'A2',
    managerId: '',
    businessMode: 1
  }),
  quickItems: [
    { type: 'input', prop: 'driverName', label: '司机姓名', required: true },
    { type: 'input', prop: 'telephone', label: '手机号', required: true },
    {
      type: 'select',
      prop: 'businessMode',
      label: '经营方式',
      fprops: { options: BUSINESS_MODE_OPTIONS }
    }
  ],
  quickSave: async (draft) => {
    saveRow(driverTable, 'id', { ...draft, createUserName: '零运' }, undefined, 'auditStatus', 1)
  },
  list: async (query) => {
    const keyword = String(query.filters.keyword ?? '').trim()
    if (REAL_AFFAIRS) {
      const page = await listDrivers({
        pageIndex: query.pageIndex ?? 1,
        pageSize: query.pageSize ?? 15,
        keyWords: keyword || undefined,
        businessMode:
          query.status === 'all' || query.status === undefined ? undefined : query.status,
        auditStatus: (query.headers?.auditStatus as number | undefined) ?? undefined,
        status: (query.headers?.status as number | undefined) ?? undefined,
        createStartTime: (query.filters.createTimeRange as string[] | undefined)?.[0],
        createEndTime: (query.filters.createTimeRange as string[] | undefined)?.[1]
      })
      return { rows: page.rows, total: page.total }
    }
    const rows = driverTable
      .all()
      .map((row): EntityRow => ({
        ...row,
        status: row.status ?? 1,
        createUserName: row.createUserName ?? '零运'
      }))
      .filter((row) => {
        if (query.status === 'all' || query.status === undefined) return true
        return row.businessMode === query.status
      })
      .filter((row) => matchHeaders(row, query.headers))
      .filter((row) => inDateRange(row.createTime, query.filters.createTimeRange))
      .filter((row) => matchKeyword(row, keyword, ['driverName', 'telephone', 'drivingLicense']))
      .sort((a, b) => String(b.createTime).localeCompare(String(a.createTime)))
    return slicePage(rows, query.pageIndex, query.pageSize)
  },
  save: async (draft, id) => {
    const merged = {
      ...draft,
      managerName: MANAGER_OPTIONS.value.find((item) => item.value === draft.managerId)?.label
    }
    if (REAL_AFFAIRS) {
      await saveDriver(merged, id)
      return
    }
    saveRow(driverTable, 'id', merged, id, 'auditStatus', 1)
  },
  patch: (ids, patch) =>
    localPatch(
      driverTable,
      ids,
      patch.managerId
        ? {
            ...patch,
            managerName: MANAGER_OPTIONS.value.find((item) => item.value === patch.managerId)?.label
          }
        : patch
    ),
  remove: async (ids) => {
    if (REAL_AFFAIRS) {
      await deleteDrivers(ids)
      return
    }
    driverTable.remove(ids, 'id')
  }
}

/* ============================ 车辆 ============================ */

const vehicleConfig: EntityConfig = {
  key: 'vehicle',
  title: '车辆管理',
  rowKey: 'id',
  statusKey: 'businessMode',
  statusOptions: BUSINESS_MODE_OPTIONS,
  tabs: BUSINESS_MODE_TABS,
  actions: ['create', 'batchAudit', 'assignManager', 'changeBusinessMode', 'batchEnable', 'batchDisable', 'export'],
  fields: [
    {
      type: 'input',
      prop: 'keyword',
      label: '关键字',
      fprops: { placeholder: '车牌号 / 司机', clearable: true }
    },
    {
      type: 'date',
      prop: 'createTimeRange',
      label: '创建时间',
      fprops: {
        type: 'daterange',
        valueFormat: 'YYYY-MM-DD',
        startPlaceholder: '开始日期',
        endPlaceholder: '结束日期'
      }
    }
  ],
  defaults: () => ({ keyword: '', createTimeRange: undefined }),
  cellOptions: {
    businessMode: BUSINESS_MODE_CELL,
    ownerType: OWNER_TYPE_OPTIONS,
    status: ENABLE_OPTIONS,
    auditStatus: AUDIT_OPTIONS
  },
  columns: [
    {
      prop: 'vehicleNumber',
      label: '车牌号',
      'min-width': 130,
      fixed: 'left',
      filter: { type: 'text' }
    },
    { prop: 'auditStatus', label: '审核', width: '110', filter: { type: 'select', options: AUDIT_OPTIONS } },
    { prop: 'status', label: '状态', width: '90', filter: { type: 'select', options: ENABLE_OPTIONS } },
    {
      prop: 'vehicleType',
      label: '车辆类型',
      'min-width': 160,
      filter: { type: 'select', options: VEHICLE_TYPE_OPTIONS }
    },
    { prop: 'businessMode', label: '经营方式', width: '110', filter: { type: 'select', options: BUSINESS_MODE_OPTIONS } },
    { prop: 'bracketNo', label: '关联挂车', 'min-width': 130, filter: { type: 'text' } },
    { prop: 'driverName', label: '关联司机', width: '110' },
    { prop: 'roadTransportCertificateNumber', label: '道路运输证号', 'min-width': 160, filter: { type: 'text' } },
    { prop: 'roadTransportCertificateExpireDate', label: '道运证有效期', 'min-width': 150, filter: { type: 'daterange' } },
    { prop: 'vehicleAuditExpireDate', label: '车审时间', 'min-width': 130, filter: { type: 'daterange' } },
    { prop: 'maintenance', label: '保养', 'min-width': 160 },
    { prop: 'relyEnterpriseExpireDate', label: '挂靠到期时间', 'min-width': 150, filter: { type: 'daterange' } },
    { prop: 'managerName', label: '负责人', width: '110', filter: { type: 'select', options: MANAGER_OPTIONS.value } },
    { prop: 'createTime', label: '创建时间', 'min-width': 170, filter: { type: 'daterange' } },
    { prop: 'remark', label: '备注', 'min-width': 140 }
  ],
  formItems: () => [
    {
      type: 'input',
      prop: 'vehicleNumber',
      label: '车牌号',
      required: true,
      fprops: { placeholder: '请输入车牌号' }
    },
    {
      type: 'select',
      prop: 'vehicleType',
      label: '车辆类型',
      fprops: { options: VEHICLE_TYPE_OPTIONS, clearable: true }
    },
    {
      type: 'input',
      prop: 'vin',
      label: '车架号 VIN',
      required: true,
      fprops: { placeholder: '请输入车辆识别代码' }
    },
    {
      type: 'select',
      prop: 'plateColor',
      label: '车牌颜色',
      fprops: {
        options: [
          { label: '蓝色', value: '蓝色' },
          { label: '黄色', value: '黄色' },
          { label: '绿色', value: '绿色' }
        ]
      }
    },
    { type: 'input', prop: 'owner', label: '所属人', fprops: { placeholder: '请输入所属人' } },
    {
      type: 'select',
      prop: 'ownerType',
      label: '所属人性质',
      fprops: { options: OWNER_TYPE_OPTIONS }
    },
    {
      type: 'input',
      prop: 'driverName',
      label: '关联司机',
      fprops: { placeholder: '请输入司机姓名' }
    },
    {
      type: 'input',
      prop: 'bracketNo',
      label: '绑定挂车',
      fprops: { placeholder: '请输入挂车车牌' }
    },
    {
      type: 'select',
      prop: 'managerId',
      label: '负责人',
      fprops: { options: MANAGER_OPTIONS.value, clearable: true }
    },
    {
      type: 'select',
      prop: 'businessMode',
      label: '经营方式',
      fprops: { options: BUSINESS_MODE_OPTIONS }
    }
  ],
  rules: {
    vehicleNumber: [{ required: true, message: '请输入车牌号', trigger: 'blur' }],
    vin: [{ required: true, message: '请输入车架号 VIN', trigger: 'blur' }]
  },
  emptyDraft: () => ({
    vehicleNumber: '',
    vehicleType: '重型半挂牵引车',
    plateColor: '黄色',
    owner: '零壹物流',
    ownerType: 2,
    vin: '',
    driverName: '',
    bracketNo: '',
    managerId: '',
    businessMode: 1
  }),
  quickItems: [
    { type: 'input', prop: 'vehicleNumber', label: '车牌号', required: true },
    {
      type: 'select',
      prop: 'vehicleType',
      label: '车辆类型',
      fprops: { options: VEHICLE_TYPE_OPTIONS, clearable: true }
    },
    {
      type: 'select',
      prop: 'businessMode',
      label: '经营方式',
      fprops: { options: BUSINESS_MODE_OPTIONS }
    }
  ],
  quickSave: async (draft) => {
    saveRow(vehicleTable, 'id', { ...draft, createUserName: '零运' }, undefined, 'auditStatus', 1)
  },
  list: async (query) => {
    const keyword = String(query.filters.keyword ?? '').trim()
    if (REAL_AFFAIRS) {
      const page = await listVehicles({
        pageIndex: query.pageIndex ?? 1,
        pageSize: query.pageSize ?? 15,
        /*
         * 这里几个字段必须是「空串」而不是 undefined：
         * 后端 VehiclePageQuery.getVehicleKeyWords() 上直接 String.isBlank()，
         * 缺字段时拿到 null 会抛 NPE：
         *   Cannot invoke "String.isBlank()" because ... getVehicleKeyWords() is null
         * enterpriseIdList 同理（List.isEmpty()）。
         */
        vehicleKeyWords: keyword,
        businessMode:
          query.status === 'all' || query.status === undefined ? undefined : query.status,
        ownerType: (query.headers?.ownerType as number | undefined) ?? undefined,
        auditStatus: (query.headers?.auditStatus as number | undefined) ?? undefined,
        createStartTime: (query.filters.createTimeRange as string[] | undefined)?.[0],
        createEndTime: (query.filters.createTimeRange as string[] | undefined)?.[1],
        enterpriseIdList: [],
        vehicleType: ''
      })
      return { rows: page.rows, total: page.total }
    }
    const rows = vehicleTable
      .all()
      .map((row): EntityRow => ({
        ...row,
        ownerType: row.ownerType ?? (row.owner === '个人车主' ? 1 : 2),
        vin: row.vin ?? '',
        status: row.status ?? 1,
        createUserName: row.createUserName ?? '零运'
      }))
      .filter((row) => {
        if (query.status === 'all' || query.status === undefined) return true
        return row.businessMode === query.status
      })
      .filter((row) => matchHeaders(row, query.headers))
      .filter((row) => inDateRange(row.createTime, query.filters.createTimeRange))
      .filter((row) => matchKeyword(row, keyword, ['vehicleNumber', 'driverName', 'owner']))
      .sort((a, b) => String(b.createTime).localeCompare(String(a.createTime)))
    return slicePage(rows, query.pageIndex, query.pageSize)
  },
  save: async (draft, id) => {
    const merged = {
      ...draft,
      managerName: MANAGER_OPTIONS.value.find((item) => item.value === draft.managerId)?.label
    }
    if (REAL_AFFAIRS) {
      await saveVehicle(merged, id)
      return
    }
    saveRow(vehicleTable, 'id', merged, id, 'auditStatus', 1)
  },
  patch: (ids, patch) =>
    localPatch(
      vehicleTable,
      ids,
      patch.managerId
        ? {
            ...patch,
            managerName: MANAGER_OPTIONS.value.find((item) => item.value === patch.managerId)?.label
          }
        : patch
    ),
  remove: async (ids) => {
    if (REAL_AFFAIRS) {
      await deleteVehicles(ids)
      return
    }
    vehicleTable.remove(ids, 'id')
  }
}

/* ============================ 挂车 ============================ */

const bracketConfig: EntityConfig = {
  key: 'bracket',
  title: '挂车管理',
  rowKey: 'id',
  statusKey: 'businessMode',
  statusOptions: BUSINESS_MODE_OPTIONS,
  tabs: BUSINESS_MODE_TABS,
  actions: ['create', 'batchAudit', 'assignManager', 'changeBusinessMode', 'export'],
  fields: [
    {
      type: 'input',
      prop: 'keyword',
      label: '关键字',
      fprops: { placeholder: '挂车车牌号 / 创建人', clearable: true }
    }
  ],
  defaults: () => ({ keyword: '' }),
  cellOptions: {
    businessMode: BUSINESS_MODE_CELL,
    auditStatus: AUDIT_OPTIONS
  },
  columns: [
    {
      prop: 'bracketNo',
      label: '挂车车牌号',
      'min-width': 150,
      fixed: 'left',
      filter: { type: 'text' }
    },
    { prop: 'managerName', label: '负责人', width: '120', filter: { type: 'select', options: MANAGER_OPTIONS.value } },
    { prop: 'businessMode', label: '经营方式', width: '110', filter: { type: 'select', options: BUSINESS_MODE_OPTIONS } },
    { prop: 'weight', label: '重量（kg）', width: '120', filter: { type: 'range' } },
    { prop: 'tonnage', label: '载重（kg）', width: '120', filter: { type: 'range' } },
    { prop: 'type', label: '型号', 'min-width': 160, filter: { type: 'text' } },
    { prop: 'compulsoryTrafficExpireTime', label: '交强险到期时间', 'min-width': 150, filter: { type: 'daterange' } },
    { prop: 'commercialExpireTime', label: '商业险到期时间', 'min-width': 150, filter: { type: 'daterange' } },
    { prop: 'auditStatus', label: '审核状态', width: '110', filter: { type: 'select', options: AUDIT_OPTIONS } },
    { prop: 'createUserName', label: '创建人', width: '110', filter: { type: 'text' } },
    { prop: 'createTime', label: '创建时间', 'min-width': 170, filter: { type: 'daterange' } }
  ],
  formItems: () => [
    {
      type: 'input',
      prop: 'bracketNo',
      label: '挂车车牌号',
      required: true,
      fprops: { placeholder: '请输入挂车车牌号' }
    },
    {
      type: 'select',
      prop: 'type',
      label: '型号',
      fprops: { options: BRACKET_TYPE_OPTIONS, clearable: true }
    },
    { type: 'input', prop: 'owner', label: '所属人', fprops: { placeholder: '请输入所属人' } },
    { type: 'number', prop: 'weight', label: '重量(kg)', fprops: { min: 0, precision: 0 } },
    { type: 'number', prop: 'tonnage', label: '载重(kg)', fprops: { min: 0, precision: 0 } },
    {
      type: 'select',
      prop: 'managerId',
      label: '负责人',
      fprops: { options: MANAGER_OPTIONS.value, clearable: true }
    },
    {
      type: 'select',
      prop: 'businessMode',
      label: '经营方式',
      fprops: { options: BUSINESS_MODE_OPTIONS }
    }
  ],
  rules: {
    bracketNo: [{ required: true, message: '请输入挂车车牌号', trigger: 'blur' }]
  },
  emptyDraft: () => ({
    bracketNo: '',
    type: '重型集装箱半挂车',
    owner: '零壹物流',
    weight: 7500,
    tonnage: 28000,
    managerId: '',
    businessMode: 1
  }),
  quickItems: [
    { type: 'input', prop: 'bracketNo', label: '挂车车牌号', required: true },
    {
      type: 'select',
      prop: 'type',
      label: '型号',
      fprops: { options: BRACKET_TYPE_OPTIONS, clearable: true }
    },
    {
      type: 'select',
      prop: 'businessMode',
      label: '经营方式',
      fprops: { options: BUSINESS_MODE_OPTIONS }
    }
  ],
  quickSave: async (draft) => {
    saveRow(bracketTable, 'id', { ...draft, createUserName: '零运' }, undefined, 'auditStatus', 1)
  },
  list: async (query) => {
    const keyword = String(query.filters.keyword ?? '').trim()
    if (REAL_AFFAIRS) {
      const page = await listTrailers({
        pageIndex: query.pageIndex ?? 1,
        pageSize: query.pageSize ?? 15,
        keyword: keyword || undefined,
        businessMode:
          query.status === 'all' || query.status === undefined ? undefined : query.status,
        auditStatus: (query.headers?.auditStatus as number | undefined) ?? undefined
      })
      return { rows: page.rows, total: page.total }
    }
    const rows = bracketTable
      .all()
      .map((row): EntityRow => ({ ...row, createUserName: row.createUserName ?? '零运' }))
      .filter((row) => {
        if (query.status === 'all' || query.status === undefined) return true
        return row.businessMode === query.status
      })
      .filter((row) => matchHeaders(row, query.headers))
      .filter((row) => matchKeyword(row, keyword, ['bracketNo', 'createUserName', 'type']))
      .sort((a, b) => String(b.createTime).localeCompare(String(a.createTime)))
    return slicePage(rows, query.pageIndex, query.pageSize)
  },
  save: async (draft, id) => {
    const merged = {
      ...draft,
      managerName: MANAGER_OPTIONS.value.find((item) => item.value === draft.managerId)?.label
    }
    if (REAL_AFFAIRS) {
      await saveTrailer(merged, id)
      return
    }
    saveRow(bracketTable, 'id', merged, id, 'auditStatus', 1)
  },
  patch: (ids, patch) =>
    localPatch(
      bracketTable,
      ids,
      patch.managerId
        ? {
            ...patch,
            managerName: MANAGER_OPTIONS.value.find((item) => item.value === patch.managerId)?.label
          }
        : patch
    ),
  remove: async (ids) => {
    if (REAL_AFFAIRS) {
      await deleteTrailers(ids)
      return
    }
    bracketTable.remove(ids, 'id')
  }
}

/* ============================ 配置导出 ============================ */

export const ENTITY_CONFIGS: Record<string, EntityConfig> = {
  driver: driverConfig,
  vehicle: vehicleConfig,
  bracket: bracketConfig,

  /* ---------- 以下由 configs/ 下的模块配置展开，见各文件头部说明 ---------- */
  ...BASE_DATA_CONFIGS,
  ...VEHICLE_OPS_CONFIGS,
  ...CONSUMABLE_CONFIGS
}

/** 按 key 取配置 */
export function getEntityConfig(key?: string): EntityConfig | undefined {
  return key ? ENTITY_CONFIGS[key] : undefined
}