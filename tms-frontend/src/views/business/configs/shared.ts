import { ref } from 'vue'
import type { FormRules } from 'element-plus'
import type { ListColumn, StatusOption } from '@/components/listpage/type'
import type { MyFormItemAttr } from '@/components/myform/type'
import { getEmployeeOptions } from '@/apis/organization'
import { createLocalTable, createNo, nowText, slicePage } from '@/utils/local-store'

/**
 * 基础资料类实体的公共配置层
 *
 * 背景：本轮要补齐 20 个左右的基础资料模块（费用项目、货物、柜型、保险、油卡……），
 * 它们的页面结构完全一致：搜索 + 状态页签 + 表格 + 新增/编辑弹窗 + 详情抽屉 + 删除。
 * 所以把「增删改查的骨架」收敛到这里，各模块只声明字段、列、示例数据。
 *
 * 数据层与司机/车辆/挂车一致，走 `utils/local-store`（localStorage）。
 * TODO 后端接口就绪后，把 `defineCrud` 生成的 list/save/remove 换成对应模块的 HTTP 调用。
 */

/** 实体行（字段集合由配置决定） */
export type EntityRow = Record<string, any>

/** 审核状态（车辆类实体统一：1 待审核 2 审核通过 3 审核驳回） */
export const AUDIT_OPTIONS: StatusOption[] = [
  { value: 1, label: '待审核', color: 'var(--el-color-warning)' },
  { value: 2, label: '审核通过', color: 'var(--el-color-success)' },
  { value: 3, label: '审核驳回', color: 'var(--el-color-danger)' }
]

/** 审核状态页签 */
export const AUDIT_TABS: StatusOption[] = [{ value: 'all', label: '全部' }, ...AUDIT_OPTIONS]

/** 启用状态（配置类实体统一：1 启用 2 停用） */
export const ENABLE_OPTIONS: StatusOption[] = [
  { value: 1, label: '启用', color: 'var(--el-color-success)' },
  { value: 2, label: '禁用', color: 'var(--el-color-info)' }
]

/** 启用状态页签 */
export const ENABLE_TABS: StatusOption[] = [{ value: 'all', label: '全部' }, ...ENABLE_OPTIONS]

/** 经营方式（1 内管车 / 2 挂靠车 / 3 外派车） */
export const BUSINESS_MODE_OPTIONS = [
  { value: 1, label: '内管' },
  { value: 2, label: '挂靠' },
  { value: 3, label: '外派' }
]

/** 经营方式页签（原型：全部 / 内管 / 挂靠 / 外派） */
export const BUSINESS_MODE_TABS: StatusOption[] = [
  { value: 'all', label: '全部' },
  ...BUSINESS_MODE_OPTIONS
]

/** 手机号等文本里的数字不能当区间用，统一在 matchHeaders 里兜底 */

/**
 * 负责人（员工）选项
 *
 * 必须是组织结构服务里的真实员工 ID（雪花 ID，按字符串传）：
 * 后端 `managerId` 是 Long，之前这里用 'M001' 这类占位值，
 * `Number('M001')` 得到 NaN，挂车/车辆保存就被后端 Long 转换打回。
 * 页面挂载时调 `loadManagerOptions()` 拉一次，失败就保持空列表（负责人是选填）。
 */
export const MANAGER_OPTIONS = ref<Array<{ value: string; label: string }>>([])

let managerOptionsLoading: Promise<void> | null = null

/** 拉取企业员工（只拉一次，失败允许下次重试） */
export function loadManagerOptions(): Promise<void> {
  if (!managerOptionsLoading) {
    managerOptionsLoading = getEmployeeOptions()
      .then((list) => {
        MANAGER_OPTIONS.value = list.map((item) => ({ value: item.value, label: item.label }))
      })
      .catch(() => {
        MANAGER_OPTIONS.value = []
        managerOptionsLoading = null
      })
  }
  return managerOptionsLoading
}

/** 列表工具栏可用的操作按钮 */
export type EntityAction =
  | 'create'
  | 'batchAudit'
  | 'assignManager'
  | 'changeBusinessMode'
  | 'batchDisable'
  | 'batchEnable'
  | 'quickCreate'
  | 'export'

/** 实体配置 */
export interface EntityConfig {
  /** 实体标识（路由 meta.entity / ENTITY_ROUTES） */
  key: string
  /** 页面标题 */
  title: string
  /** 主键字段名 */
  rowKey: string
  /** 表格 id（列设置记忆用），默认 `${key}-list` */
  tableId?: string
  /** 搜索字段 */
  fields: MyFormItemAttr[]
  /** 查询条件默认值 */
  defaults: () => Record<string, unknown>
  /** 表格列 */
  columns: ListColumn[]
  /** 新增/编辑表单字段；可传函数，用于「打开表单时再取最新下拉选项」 */
  formItems: MyFormItemAttr[] | (() => MyFormItemAttr[])
  /** 表单校验规则 */
  rules: FormRules
  /** 新增时的空表单 */
  emptyDraft: () => Record<string, unknown>
  /** 状态字段名，默认 auditStatus；配置类实体传 status */
  statusKey?: string
  /** 状态选项，默认 AUDIT_OPTIONS */
  statusOptions?: StatusOption[]
  /** 状态页签，默认 AUDIT_TABS */
  tabs?: StatusOption[]
  /** 单元格枚举渲染：字段名 → 选项（用于「是否默认」「费用类型」这类枚举列） */
  cellOptions?: Record<string, Array<{ value: string | number; label: string; color?: string }>>
  /** 工具栏按钮（按顺序渲染），默认只有新增 + 导出 */
  actions?: EntityAction[]
  /** 导出文件名（不含扩展名），默认取 title */
  exportName?: string
  /** 批量修改（审核、分配负责人、改经营方式都走它） */
  patch?: (ids: string[], patch: Record<string, unknown>) => Promise<void>
  /** 快速新建字段（不传则不显示「快速新建」按钮） */
  quickItems?: MyFormItemAttr[]
  /** 快速新建保存 */
  quickSave?: (draft: Record<string, unknown>) => Promise<void>
  /** 列表查询 */
  list: (query: {
    filters: Record<string, unknown>
    /** 每列表头筛选（列 prop → 值） */
    headers?: Record<string, unknown>
    status?: string | number
    pageIndex?: number
    pageSize?: number
  }) => Promise<{ rows: EntityRow[]; total: number }>
  /** 保存（传主键为编辑） */
  save: (draft: Record<string, unknown>, id?: string) => Promise<void>
  /** 批量删除 */
  remove: (ids: string[]) => Promise<void>
}

/**
 * 表头筛选匹配
 *
 * 三种值形态：
 * - 数值区间 `{min,max}` → 行值按数字比较
 * - 日期区间 `['2026-01-01','2026-01-31']` → 行值截取前 10 位做字符串比较
 * - 文本 / 枚举 → 先精确相等，再退化为「包含」，兼顾枚举和模糊搜索
 */
export function matchHeaders(row: EntityRow, headers?: Record<string, unknown>) {
  if (!headers) return true
  for (const [prop, value] of Object.entries(headers)) {
    if (value === undefined || value === null || value === '') continue
    const cell = row[prop]
    if (Array.isArray(value)) {
      const [start, end] = value as [string, string]
      const date = String(cell ?? '').slice(0, 10)
      if (!date) return false
      if (start && date < start) return false
      if (end && date > end) return false
      continue
    }
    if (typeof value === 'object') {
      const { min, max } = value as { min?: number; max?: number }
      const num = Number(cell)
      if (cell === undefined || cell === null || cell === '' || Number.isNaN(num)) return false
      if (min !== undefined && num < min) return false
      if (max !== undefined && num > max) return false
      continue
    }
    const text = String(cell ?? '')
    if (text === String(value)) continue
    if (text.toLowerCase().includes(String(value).toLowerCase())) continue
    return false
  }
  return true
}

/** 通用状态筛选 */
export function filterByStatus(
  rows: EntityRow[],
  status: string | number | undefined,
  key: string
) {
  if (status === undefined || status === 'all') return rows
  return rows.filter((row) => row[key] === status)
}

/** 通用关键字匹配 */
export function matchKeyword(row: EntityRow, keyword: string, keys: string[]) {
  if (!keyword) return true
  const lower = keyword.toLowerCase()
  return keys.some((key) =>
    String(row[key] ?? '')
      .toLowerCase()
      .includes(lower)
  )
}

/** 判断日期字符串是否落在日期选择器返回的闭区间内 */
export function inDateRange(value: unknown, range: unknown) {
  if (!Array.isArray(range) || range.length < 2) return true
  const [start, end] = range
  const date = String(value ?? '').slice(0, 10)
  return !start || !end || (date >= String(start) && date <= String(end))
}

/** 通用保存逻辑 */
export function saveRow(
  table: ReturnType<typeof createLocalTable<EntityRow>>,
  rowKey: string,
  draft: Record<string, unknown>,
  id?: string,
  statusKey = 'auditStatus',
  statusDefault = 1
) {
  if (id) {
    const current = table.all().find((row) => row[rowKey] === id)
    if (!current) throw new Error('记录不存在或已被删除')
    table.update({ ...current, ...draft, [rowKey]: id }, rowKey)
    return id
  }
  const created: EntityRow = {
    ...(draft as Record<string, unknown>),
    [rowKey]: createNo('NEW'),
    [statusKey]: draft[statusKey] ?? statusDefault,
    createTime: nowText()
  }
  table.insert(created)
  return created[rowKey]
}

/** defineCrud 的入参 */
export interface CrudOptions {
  /** 实体 key（与 ENTITY_ROUTES 对应） */
  key: string
  /** 页面标题 */
  title: string
  /** localStorage 键 */
  storageKey: string
  /** 主键字段名 */
  rowKey: string
  /** 示例数据（仅本地表为空时写入） */
  seed: () => EntityRow[]
  /** 自定义查询字段；不传时仅提供关键字查询 */
  fields?: MyFormItemAttr[]
  /** 是否显示创建时间范围筛选，默认显示 */
  showCreateTimeFilter?: boolean
  /** 搜索框提示 */
  keywordPlaceholder: string
  /** 关键字参与匹配的字段 */
  keywordKeys: string[]
  /** 表格列（不含操作列） */
  columns: ListColumn[]
  /** 新增/编辑表单字段（可传函数，用于动态下拉选项） */
  formItems: MyFormItemAttr[] | (() => MyFormItemAttr[])
  /** 校验规则 */
  rules?: FormRules
  /** 新增空表单 */
  emptyDraft: () => EntityRow
  /** 状态字段名，默认 auditStatus */
  statusKey?: string
  /** 状态选项 */
  statusOptions?: StatusOption[]
  /** 状态页签 */
  tabs?: StatusOption[]
  /** 单元格枚举渲染：字段名 → 选项 */
  cellOptions?: Record<string, Array<{ value: string | number; label: string; color?: string }>>
  /** 额外过滤（例如按类型、按日期） */
  filter?: (row: EntityRow, filters: Record<string, unknown>) => boolean
  /** 列表行展示前转换（例如把关联 ID 转成名称、兼容旧本地数据） */
  transform?: (row: EntityRow) => EntityRow
  /** 排序字段，默认 createTime */
  sortKey?: string
  /** 工具栏按钮，默认 ['create', 'export'] */
  actions?: EntityAction[]
  /** 快速新建字段（不传则不显示快速新建） */
  quickItems?: MyFormItemAttr[]
  /** 快速新建保存 */
  quickSave?: (draft: Record<string, unknown>) => Promise<void>
}

/**
 * 由字段声明生成完整的实体配置
 * 20 个模块共用一份增删改查实现，各模块只剩「字段 + 示例数据」的差异
 */
export function defineCrud(options: CrudOptions): EntityConfig {
  const {
    key,
    title,
    storageKey,
    rowKey,
    seed,
    fields,
    showCreateTimeFilter = true,
    keywordPlaceholder,
    keywordKeys,
    columns,
    formItems,
    rules = {},
    emptyDraft,
    statusKey = 'auditStatus',
    statusOptions = AUDIT_OPTIONS,
    tabs = AUDIT_TABS,
    cellOptions,
    filter,
    transform,
    sortKey = 'createTime',
    actions = ['create', 'export'],
    quickItems,
    quickSave
  } = options

  const table = createLocalTable<EntityRow>(storageKey, seed)

  const baseFields = fields ?? [
    {
      type: 'input' as const,
      prop: 'keyword',
      label: '关键字',
      fprops: { placeholder: keywordPlaceholder, clearable: true }
    }
  ]
  const queryFields = showCreateTimeFilter
    ? [
        ...baseFields,
        {
          type: 'date' as const,
          prop: 'createTimeRange',
          label: '创建时间',
          fprops: {
            type: 'daterange',
            valueFormat: 'YYYY-MM-DD',
            startPlaceholder: '开始日期',
            endPlaceholder: '结束日期'
          }
        }
      ]
    : baseFields

  return {
    key,
    title,
    rowKey,
    tableId: `${key}-list`,
    statusKey,
    statusOptions,
    tabs,
    cellOptions,
    actions,
    quickItems,
    quickSave,
    fields: queryFields,
    defaults: () => ({
      keyword: '',
      ...Object.fromEntries(
        queryFields
          .filter((field) => field.prop !== 'keyword')
          .map((field) => [field.prop, undefined])
      )
    }),
    columns,
    formItems,
    rules,
    emptyDraft,
    list: async (query) => {
      const keyword = String(query.filters.keyword ?? '').trim()
      const source = transform ? table.all().map(transform) : table.all()
      const rows = filterByStatus(source, query.status, statusKey)
        .filter((row) => matchKeyword(row, keyword, keywordKeys))
        .filter((row) => matchHeaders(row, query.headers))
        .filter((row) => {
          return inDateRange(row.createTime, query.filters.createTimeRange)
        })
        .filter((row) => (filter ? filter(row, query.filters) : true))
        .sort((a, b) => String(b[sortKey] ?? '').localeCompare(String(a[sortKey] ?? '')))
      return slicePage(rows, query.pageIndex, query.pageSize)
    },
    save: async (draft, id) => {
      saveRow(table, rowKey, draft, id, statusKey, statusOptions[0]?.value as number)
    },
    patch: async (ids, patch) => {
      const targets = new Set(ids.map(String))
      table.replace(
        table.all().map((row) => (targets.has(String(row[rowKey])) ? { ...row, ...patch } : row))
      )
    },
    remove: async (ids) => table.remove(ids, rowKey)
  }
}
