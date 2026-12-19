import { createLocalTable, createNo, nowText, slicePage } from '@/utils/local-store'

/** 单据类型 */
export const DOCUMENT_BUSINESS_TYPES = [
  { value: 1, label: '运单' },
  { value: 2, label: '应付单' },
  { value: 3, label: '应收单' },
  { value: 4, label: '合同' },
  { value: 5, label: '应付油卡' }
] as const

/** 操作类型 */
export const DOCUMENT_OPERATE_TYPES = [
  { value: 1, label: '创建' },
  { value: 2, label: '修改' },
  { value: 3, label: '审核通过' },
  { value: 4, label: '审核驳回' },
  { value: 5, label: '付款' },
  { value: 6, label: '作废' },
  { value: 7, label: '导出' }
] as const

export type DocumentBusinessType = (typeof DOCUMENT_BUSINESS_TYPES)[number]['value']
export type DocumentOperateType = (typeof DOCUMENT_OPERATE_TYPES)[number]['value']

export const DOCUMENT_BUSINESS_OPTIONS = DOCUMENT_BUSINESS_TYPES.map((item) => ({ ...item }))
export const DOCUMENT_OPERATE_OPTIONS = DOCUMENT_OPERATE_TYPES.map((item) => ({ ...item }))

export const DOCUMENT_OPERATE_TAG: Record<number, string> = {
  1: 'info',
  2: 'primary',
  3: 'success',
  4: 'danger',
  5: 'warning',
  6: 'danger',
  7: 'info'
}

export function documentBusinessText(value?: number) {
  return DOCUMENT_BUSINESS_TYPES.find((item) => item.value === value)?.label ?? '—'
}

export function documentOperateText(value?: number) {
  return DOCUMENT_OPERATE_TYPES.find((item) => item.value === value)?.label ?? '—'
}

/**
 * 单据日志行（对应后端 t_data_tracer「各种单据操作记录」）
 *
 * 与「操作日志」的区别：操作日志记录的是谁访问了哪个接口；单据日志记录的是
 * 某张单据本身发生了哪些业务变更（字段改动、审核、付款等），可按业务单据追溯。
 */
export interface DocumentLogRow {
  dataTracerId: string
  businessId: string
  businessType: number
  businessTypeDesc: string
  businessNo: string
  operateType: number
  operateTypeDesc: string
  operateContent: string
  /** 字段变更 JSON：{"before":{"freightAmount":3200},"after":{"freightAmount":3600}} */
  diff?: string
  operatorId: string
  operatorName: string
  operatorType: number
  operatorTypeDesc: string
  extraData?: string
  ip?: string
  userAgent?: string
  createTime: string
}

export interface DocumentLogQuery {
  keyword: string
  businessType?: number
  operateType?: number
  dateRange: string[]
}

export interface DocumentLogDraft {
  businessId: string
  businessType: number
  businessNo: string
  operateType: number
  operateContent: string
  diff?: string
  operatorName: string
  extraData?: string
}

export interface DocumentDiffField {
  field: string
  label: string
  before: string
  after: string
}

const FIELD_LABELS: Record<string, string> = {
  freightAmount: '运费金额',
  payStatus: '付款状态',
  auditStatus: '审核状态',
  driverName: '司机',
  vehicleNumber: '车牌号',
  loadingPlace: '装货地',
  unloadingPlace: '卸货地',
  receivableAmount: '应收金额',
  settleMode: '结算方式',
  contractStatus: '合同状态',
  oilCardAmount: '充值金额'
}

function fieldText(value: unknown) {
  if (value === null || value === undefined || value === '') return '—'
  if (typeof value === 'boolean') return value ? '是' : '否'
  if (typeof value === 'object') return JSON.stringify(value)
  return String(value)
}

/** 解析变更 JSON，供日志详情以「字段 / 变更前 / 变更后」展示 */
export function parseDocumentDiff(diff?: string): DocumentDiffField[] {
  if (!diff) return []
  try {
    const parsed = JSON.parse(diff) as {
      before?: Record<string, unknown>
      after?: Record<string, unknown>
    }
    const fields = new Set([...Object.keys(parsed.before ?? {}), ...Object.keys(parsed.after ?? {})])
    return [...fields].map((field) => ({
      field,
      label: FIELD_LABELS[field] ?? field,
      before: fieldText(parsed.before?.[field]),
      after: fieldText(parsed.after?.[field])
    }))
  } catch {
    return []
  }
}

const SEED_TIME = '2026-12-08 09:30:00'

function createSeed(): DocumentLogRow[] {
  const rows: Array<[string, number, string, string, number, string, string | undefined, string, string | undefined]> = [
    ['WB20261201001', 1, '202612010001', '创建', 1, '从「成都青白江」到「重庆沙坪坝」，司机 张伟 / 川A12345，货主 成都远达物流', undefined, '系统', '127.0.0.1'],
    ['WB20261201001', 1, '202612010001', '修改', 2, '调整运费金额', '{"before":{"freightAmount":3200},"after":{"freightAmount":3600}}', '李芳', '10.10.2.31'],
    ['WB20261201001', 1, '202612010001', '审核通过', 3, '审核通过，进入待付款', undefined, '王强', '10.10.2.12'],
    ['PO20261205001', 2, '202612050001', '创建', 1, '应付单生成，应付金额 3200 元', undefined, '系统', '127.0.0.1'],
    ['PO20261205001', 2, '202612050001', '付款', 5, '现金付款 3200 元，付款银行 中国工商银行成都分行', '{"before":{"payStatus":"待付款"},"after":{"payStatus":"已付款"}}', '李芳', '10.10.2.31'],
    ['SO20261205001', 3, '202612050001', '创建', 1, '应收单生成，应收金额 4800 元，结算方式 月结', undefined, '系统', '127.0.0.1'],
    ['SO20261205001', 3, '202612050001', '修改', 2, '结算方式由「现结」调整为「月结」', '{"before":{"settleMode":"现结"},"after":{"settleMode":"月结"}}', '王强', '10.10.2.12'],
    ['CT20261206001', 4, '202612060001', '创建', 1, '签订运输合同，签约方 成都远达物流，合同金额 120000 元', undefined, '王强', '10.10.2.12'],
    ['CT20261206001', 4, '202612060001', '审核通过', 3, '合同审核通过并归档', '{"before":{"contractStatus":"待审核"},"after":{"contractStatus":"已生效"}}', '王强', '10.10.2.12'],
    ['RC20261207001', 5, '202612070001', '创建', 1, '司机 刘强 申请油卡充值 2000 元，卡号 2000123456', undefined, '刘强', '127.0.0.1'],
    ['RC20261207001', 5, '202612070001', '审核驳回', 4, '充值金额超出单次限额，请拆分申请', undefined, '王强', '10.10.2.12'],
    ['WB20261201002', 1, '202612010002', '创建', 1, '从「上海浦东」到「杭州余杭」，司机 王磊 / 浙A88888，货主 上海申通物流', undefined, '系统', '127.0.0.1'],
    ['WB20261201002', 1, '202612010002', '修改', 2, '更换司机与车辆', '{"before":{"driverName":"王磊","vehicleNumber":"浙A88888"},"after":{"driverName":"陈涛","vehicleNumber":"浙A66666"}}', '李芳', '10.10.2.31'],
    ['PO20261208001', 2, '202612080001', '作废', 6, '货主取消订单，应付单作废', '{"before":{"payStatus":"待付款"},"after":{"payStatus":"已作废"}}', '李芳', '10.10.2.31'],
    ['WB20261201001', 1, '202612010001', '导出', 7, '导出运单明细', undefined, '王强', '10.10.2.12']
  ]
  return rows.map(([businessId, businessType, businessNo, operateDesc, operateType, content, diff, operatorName, ip], index) => ({
    dataTracerId: `TRC${String(20261200001 + index)}`,
    businessId,
    businessType,
    businessTypeDesc: documentBusinessText(businessType),
    businessNo,
    operateType,
    operateTypeDesc: operateDesc,
    operateContent: content,
    diff,
    operatorId: `U${1001 + index}`,
    operatorName: operatorName ?? '系统',
    operatorType: operatorName === '系统' ? 3 : 1,
    operatorTypeDesc: operatorName === '系统' ? '系统' : '员工',
    ip,
    userAgent: 'Mozilla/5.0 (Windows NT 10.0; Win64; x64) Chrome/131.0',
    createTime: `2026-12-${String(1 + (index % 8)).padStart(2, '0')} ${String(9 + (index % 9)).padStart(2, '0')}:${String((index * 7) % 60).padStart(2, '0')}:00`
  }))
}

export const documentLogs = createLocalTable<DocumentLogRow>('tms:system:document-log:v1', createSeed)

export async function listDocumentLogsPage(query: DocumentLogQuery, pageIndex = 1, pageSize = 15) {
  const keyword = query.keyword.trim()
  const rows = documentLogs
    .all()
    .filter((row) => !query.businessType || row.businessType === query.businessType)
    .filter((row) => !query.operateType || row.operateType === query.operateType)
    .filter(
      (row) =>
        !keyword ||
        [row.businessNo, row.businessId, row.operateContent, row.operatorName].some((value) =>
          String(value ?? '').includes(keyword)
        )
    )
    .filter((row) => {
      const [from, to] = query.dateRange ?? []
      if (!from || !to) return true
      const date = row.createTime.slice(0, 10)
      return date >= from && date <= to
    })
    .sort((a, b) => b.createTime.localeCompare(a.createTime))
  return slicePage(rows, pageIndex, pageSize)
}

export function documentLogStats() {
  const rows = documentLogs.all()
  const today = nowText().slice(0, 10)
  const operators = new Set(rows.map((row) => row.operatorName))
  const documents = new Set(rows.map((row) => `${row.businessType}-${row.businessId}`))
  return {
    total: rows.length,
    today: rows.filter((row) => row.createTime.startsWith(today)).length,
    operators: operators.size,
    documents: documents.size
  }
}

export function getDocumentLog(tracerId: string) {
  return documentLogs.all().find((row) => row.dataTracerId === tracerId)
}

/**
 * 供其它业务模块写入单据日志的统一入口。
 *
 * 后端就绪后由服务端自动记录（t_data_tracer），前端不再调用；当前用于本地演示数据。
 */
export function recordDocumentLog(draft: DocumentLogDraft) {
  const row: DocumentLogRow = {
    dataTracerId: createNo('TRC'),
    businessId: draft.businessId,
    businessType: draft.businessType,
    businessTypeDesc: documentBusinessText(draft.businessType),
    businessNo: draft.businessNo,
    operateType: draft.operateType,
    operateTypeDesc: documentOperateText(draft.operateType),
    operateContent: draft.operateContent,
    diff: draft.diff,
    operatorId: 'LOCAL',
    operatorName: draft.operatorName,
    operatorType: 1,
    operatorTypeDesc: '员工',
    extraData: draft.extraData,
    createTime: nowText()
  }
  documentLogs.insert(row)
  return row
}

export function resetDocumentLogData() {
  documentLogs.reset()
}
