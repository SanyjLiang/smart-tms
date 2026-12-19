import { createLocalTable, createNo, nowText, slicePage } from '@/utils/local-store'

/**
 * 合同模板（t_contract_template）
 *
 * 后端模板维护接口尚未下发（合同里只能选模板），这里用本地表承载，
 * 接口就绪后替换本文件函数即可，页面不用改。
 */

export interface ContractTemplateRow {
  templateId: string
  /** 模板编号，展示用（后端无此字段，由前端按前缀生成） */
  templateNo: string
  templateName: string
  /** 适用范围 */
  applyScope: ContractScope
  /** 0 启用 1 停用（t_contract_template.disable_flag） */
  disableFlag: 0 | 1
  content: string
  /** 使用次数（示例统计，接口就绪后由后端提供） */
  usedCount: number
  creatorName: string
  remark: string
  updateTime: string
  createTime: string
}

export type ContractScope = 'all' | 'shipper' | 'carrier' | 'vehicle' | 'driver' | 'other'

export interface ContractTemplateQuery {
  keyword?: string
  applyScope?: ContractScope | 'all'
  disableFlag?: 0 | 1 | 'all'
  dateRange?: string[]
  [key: string]: unknown
}

export interface ContractTemplateDraft {
  templateName: string
  applyScope: ContractScope
  disableFlag: 0 | 1
  content: string
  remark?: string
}

export const CONTRACT_SCOPE_OPTIONS: Array<{ value: ContractScope; label: string }> = [
  { value: 'all', label: '全部业务' },
  { value: 'shipper', label: '货主合同' },
  { value: 'carrier', label: '承运商合同' },
  { value: 'vehicle', label: '车辆挂靠' },
  { value: 'driver', label: '司机劳动合同' },
  { value: 'other', label: '其他' }
]

/** 可在模板内容中插入的变量，合同创建时替换为实际值 */
export const TEMPLATE_VARIABLES: Array<{ value: string; label: string }> = [
  { value: 'contractNo', label: '合同编号' },
  { value: 'partyA', label: '甲方名称' },
  { value: 'partyB', label: '乙方名称' },
  { value: 'signDate', label: '签订日期' },
  { value: 'plateNumber', label: '车牌号' },
  { value: 'driverName', label: '司机姓名' },
  { value: 'shipperName', label: '货主名称' },
  { value: 'freightAmount', label: '运费金额' },
  { value: 'loadingPlace', label: '装货地' },
  { value: 'unloadingPlace', label: '卸货地' },
  { value: 'settleMode', label: '结算方式' }
]

export function contractScopeText(value: ContractScope) {
  return CONTRACT_SCOPE_OPTIONS.find((item) => item.value === value)?.label ?? '其他'
}

const SHIPPER_TEMPLATE = `货物运输合同

合同编号：{{contractNo}}
甲方（托运方）：{{partyA}}
乙方（承运方）：{{partyB}}

一、运输事项
起点：{{loadingPlace}}
终点：{{unloadingPlace}}
货物由乙方安排车辆运输，车牌号：{{plateNumber}}，司机：{{driverName}}。

二、费用与结算
本次运输费用合计人民币 {{freightAmount}} 元，结算方式：{{settleMode}}。
甲方应在货物签收后 30 日内完成对账并支付运费。

三、双方权利义务
1. 甲方应如实提供货物信息并保证包装符合运输要求；
2. 乙方应按约定时间完成运输，运输途中发生货损由乙方按实际损失赔付。

四、其他
本合同自双方签字盖章之日起生效，一式两份，双方各执一份。

甲方（盖章）：                    乙方（盖章）：
签订日期：{{signDate}}`

const CARRIER_TEMPLATE = `承运商合作协议

合同编号：{{contractNo}}
甲方：{{partyA}}
乙方：{{partyB}}（承运商）

一、合作范围
乙方为甲方提供整车 / 零担运输服务，运输线路与结算价格见附件。

二、结算
运费按月结算，甲方在收到乙方对账单后 15 个工作日内付款，结算方式：{{settleMode}}。

三、风险与责任
运输在途风险由乙方承担，乙方须为车辆投保承运人责任险。

签订日期：{{signDate}}`

const VEHICLE_TEMPLATE = `车辆挂靠经营协议

合同编号：{{contractNo}}
挂靠单位（甲方）：{{partyA}}
车主（乙方）：{{partyB}}
车辆信息：{{plateNumber}}

一、乙方自愿将上述车辆挂靠在甲方名下经营，车辆产权归乙方所有。
二、甲方负责办理营运证照年审，费用由乙方承担。
三、乙方须服从甲方的安全管理制度，按时参加安全培训。
四、车辆保险、税收、规费由乙方承担。

签订日期：{{signDate}}`

const DRIVER_TEMPLATE = `劳动合同

合同编号：{{contractNo}}
甲方（用人单位）：{{partyA}}
乙方（劳动者）：{{partyB}}

一、工作岗位：货运驾驶员，主要承运车辆：{{plateNumber}}。
二、合同期限：自 {{signDate}} 起，试用期 1 个月。
三、劳动报酬：底薪 + 计件提成，按月发放。
四、乙方应遵守道路交通安全法规与甲方安全操作规程。

甲方（盖章）：                    乙方（签字）：
签订日期：{{signDate}}`

const SEED_TIME = '2026-01-02 10:00:00'

const templateSeed = (): ContractTemplateRow[] => [
  {
    templateId: 'CT1',
    templateNo: 'TPL-0001',
    templateName: '货主运输合同（标准版）',
    applyScope: 'shipper',
    disableFlag: 0,
    content: SHIPPER_TEMPLATE,
    usedCount: 26,
    creatorName: 'admin',
    remark: '默认货主合同模板，含运输事项与结算条款',
    updateTime: SEED_TIME,
    createTime: SEED_TIME
  },
  {
    templateId: 'CT2',
    templateNo: 'TPL-0002',
    templateName: '承运商合作协议',
    applyScope: 'carrier',
    disableFlag: 0,
    content: CARRIER_TEMPLATE,
    usedCount: 8,
    creatorName: 'admin',
    remark: '',
    updateTime: SEED_TIME,
    createTime: SEED_TIME
  },
  {
    templateId: 'CT3',
    templateNo: 'TPL-0003',
    templateName: '车辆挂靠经营协议',
    applyScope: 'vehicle',
    disableFlag: 0,
    content: VEHICLE_TEMPLATE,
    usedCount: 12,
    creatorName: 'diaodu',
    remark: '挂靠车辆签约使用',
    updateTime: SEED_TIME,
    createTime: SEED_TIME
  },
  {
    templateId: 'CT4',
    templateNo: 'TPL-0004',
    templateName: '司机劳动合同（旧版）',
    applyScope: 'driver',
    disableFlag: 1,
    content: DRIVER_TEMPLATE,
    usedCount: 0,
    creatorName: 'admin',
    remark: '已停用，等待法务更新条款',
    updateTime: SEED_TIME,
    createTime: SEED_TIME
  }
]

const templates = createLocalTable<ContractTemplateRow>('tms:system:contract-template:v1', templateSeed)

function nextTemplateNo() {
  const max = templates
    .all()
    .reduce((current, row) => Math.max(current, Number(row.templateNo.replace(/\D/g, '')) || 0), 0)
  return `TPL-${String(max + 1).padStart(4, '0')}`
}

/** 模板列表 */
export async function listContractTemplatesPage(query: ContractTemplateQuery, pageIndex = 1, pageSize = 15) {
  const keyword = String(query.keyword ?? '').trim()
  const applyScope = query.applyScope
  const disableFlag = query.disableFlag
  const [start, end] = query.dateRange ?? []
  const rows = templates
    .all()
    .filter((row) => !applyScope || applyScope === 'all' || row.applyScope === applyScope)
    .filter((row) => disableFlag === undefined || disableFlag === 'all' || row.disableFlag === Number(disableFlag))
    .filter(
      (row) =>
        !keyword ||
        row.templateName.includes(keyword) ||
        row.templateNo.includes(keyword) ||
        row.content.includes(keyword)
    )
    .filter((row) => {
      if (!start || !end) return true
      const date = row.updateTime.slice(0, 10)
      return date >= String(start) && date <= String(end)
    })
    .sort((a, b) => a.disableFlag - b.disableFlag || b.updateTime.localeCompare(a.updateTime))
  return slicePage(rows, pageIndex, pageSize)
}

/** 模板下拉选项（合同表单选择模板） */
export function contractTemplateOptions() {
  return templates
    .all()
    .filter((row) => row.disableFlag === 0)
    .map((row) => ({ value: row.templateId, label: row.templateName }))
}

export function getContractTemplate(templateId: string) {
  return templates.all().find((row) => row.templateId === templateId)
}

/** 新增 / 修改模板 */
export async function saveContractTemplate(draft: ContractTemplateDraft, templateId?: string) {
  const templateName = String(draft.templateName ?? '').trim()
  if (!templateName) throw new Error('请输入模板名称')
  const content = String(draft.content ?? '').trim()
  if (!content) throw new Error('请输入模板内容')
  const exists = templates.all().find((row) => row.templateName === templateName && row.templateId !== templateId)
  if (exists) throw new Error('模板名称已存在')

  if (templateId) {
    const current = templates.all().find((row) => row.templateId === templateId)
    if (!current) throw new Error('模板不存在或已被删除')
    const next: ContractTemplateRow = {
      ...current,
      templateName,
      applyScope: draft.applyScope,
      disableFlag: draft.disableFlag,
      content,
      remark: String(draft.remark ?? current.remark),
      updateTime: nowText()
    }
    templates.update(next, 'templateId')
    return next
  }

  const row: ContractTemplateRow = {
    templateId: createNo('CT'),
    templateNo: nextTemplateNo(),
    templateName,
    applyScope: draft.applyScope,
    disableFlag: draft.disableFlag,
    content,
    usedCount: 0,
    creatorName: 'admin',
    remark: String(draft.remark ?? ''),
    updateTime: nowText(),
    createTime: nowText()
  }
  templates.insert(row)
  return row
}

/** 复制模板（新模板默认停用，避免误用） */
export async function duplicateContractTemplate(templateId: string) {
  const current = templates.all().find((row) => row.templateId === templateId)
  if (!current) throw new Error('模板不存在')
  const row: ContractTemplateRow = {
    ...current,
    templateId: createNo('CT'),
    templateNo: nextTemplateNo(),
    templateName: `${current.templateName}（复制）`,
    disableFlag: 1,
    usedCount: 0,
    updateTime: nowText(),
    createTime: nowText()
  }
  templates.insert(row)
  return row
}

/** 启用 / 停用 */
export async function toggleContractTemplate(templateId: string) {
  const current = templates.all().find((row) => row.templateId === templateId)
  if (!current) throw new Error('模板不存在')
  const next: ContractTemplateRow = {
    ...current,
    disableFlag: current.disableFlag === 0 ? 1 : 0,
    updateTime: nowText()
  }
  templates.update(next, 'templateId')
  return next
}

/** 删除模板 */
export async function removeContractTemplates(templateIds: string[]) {
  if (!templateIds.length) return 0
  templates.remove(templateIds, 'templateId')
  return templateIds.length
}

/** 模板统计 */
export function contractTemplateStats() {
  const list = templates.all()
  return {
    total: list.length,
    enabled: list.filter((row) => row.disableFlag === 0).length,
    disabled: list.filter((row) => row.disableFlag === 1).length,
    usedCount: list.reduce((sum, row) => sum + row.usedCount, 0)
  }
}

/** 变量替换：把 {{var}} 换成合同上的实际值，未提供时保留占位 */
export function renderContractTemplate(content: string, values: Record<string, string | number>) {
  return content.replace(/\{\{\s*([a-zA-Z0-9_]+)\s*\}\}/g, (match, key: string) =>
    values[key] === undefined || values[key] === '' ? match : String(values[key])
  )
}

/** 模板中已使用的变量 */
export function variablesOf(content: string) {
  const keys = [...content.matchAll(/\{\{\s*([a-zA-Z0-9_]+)\s*\}\}/g)].map((item) => item[1])
  return [...new Set(keys)]
}

/** 恢复示例数据 */
export function resetContractTemplateData() {
  templates.reset()
  return templates.all().length
}
