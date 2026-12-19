import type { ApiResult, BackendPage } from './http'
import type { CarCostTabulation, FlowAuditStatus, FlowInstanceDetail, FlowTodo, FlowType } from './types'
import { exactIntegerResponse, int64Body, parseExactJson } from '@/api/core/exact-json'
import alovaInstance from '@/api/core/instance'
import { useOidcClient } from '@/composables/auth/useOidcClient'
import { flowTypeOfName, mapWaitFlow, toFileList } from './adapters'
import { callApi, clone, pendingApi, unwrap } from './http'
import { MOCK_INSTANCES, MOCK_INWAY_PENDING } from './mock-approval'
import { MOCK_WAIT_FLOWS } from './mock-dto'
import { FLOW_AUDIT_STATUS, MODULE_TYPE } from './types'

type Scope = 'todo' | 'all'
type AuditDecision = typeof FLOW_AUDIT_STATUS.PASS | typeof FLOW_AUDIT_STATUS.REJECT

interface FlowListItem {
  id: string | number
  flowTypeName: string
  businessCode?: string
  summary?: Record<string, string>
  initiator?: string
  auditStatus?: string | number
  currentHandlerName?: string
  createTime?: string
}

export interface CostDTO extends Omit<CarCostTabulation, 'tabulationId' | 'auditStatus' | 'attachment'> {
  tabulationId: number | string
  auditStatus: number
  attachment?: string
}

function flowStatus(value?: string | number): FlowAuditStatus | undefined {
  const labels: Record<string, FlowAuditStatus> = {
    待审核: 1,
    审核中: 2,
    通过: 3,
    审核通过: 3,
    驳回: 4,
    审核驳回: 4,
    抄送: 5,
    撤销: 9,
  }
  const status = labels[String(value)] ?? Number(value) as FlowAuditStatus
  return Object.values(FLOW_AUDIT_STATUS).includes(status) ? status : undefined
}

function waiting(status?: FlowAuditStatus) {
  return status === FLOW_AUDIT_STATUS.WAIT || status === FLOW_AUDIT_STATUS.PROCESSING
}

function currentEmployeeId() {
  const token = useOidcClient().accessToken.value || useUserStore().token
  const payload = token.split('.')[1]
  if (payload) {
    try {
      const base64 = payload.replace(/-/g, '+').replace(/_/g, '/')
      const bytes = new Uint8Array(uni.base64ToArrayBuffer(base64.padEnd(Math.ceil(base64.length / 4) * 4, '=')))
      const claim = parseExactJson(Array.from(bytes, byte => String.fromCharCode(byte)).join(''))
      const id = String(claim.id ?? '')
      if (Number(claim.userType) === 1 && /^[1-9]\d*$/.test(id))
        return id
    }
    catch {
      // 无法识别凭证时，由登录错误提示引导用户重新授权。
    }
  }
  throw new Error('登录凭证缺少员工身份，请使用员工账号重新登录')
}

async function fetchAllPages<T>(request: (pageIndex: number, pageSize: number) => Promise<BackendPage<T>>) {
  const pageSize = 50
  const first = await request(1, pageSize)
  const rows = [...(first?.rows ?? [])]
  const pages = Math.ceil(Number(first?.total ?? rows.length) / pageSize)
  for (let pageIndex = 2; pageIndex <= pages; pageIndex++) {
    const page = await request(pageIndex, pageSize)
    if (!page?.rows?.length)
      break
    rows.push(...page.rows)
  }
  return rows
}

function mapFlow(row: FlowListItem, scope: Scope): FlowTodo {
  const instanceId = row.id == null ? undefined : String(row.id)
  const auditStatus = flowStatus(row.auditStatus)
  const summary = Object.entries(row.summary ?? {}).map(([label, value]) => ({ label, value }))
  return {
    rowKey: instanceId || [row.businessCode, row.createTime, row.flowTypeName].join('|'),
    instanceId,
    flowType: flowTypeOfName(row.flowTypeName),
    flowTypeName: row.flowTypeName,
    applyUserName: row.initiator,
    businessCode: row.businessCode,
    currentHandler: row.currentHandlerName,
    createTime: row.createTime,
    auditStatus,
    canAudit: scope === 'todo' && Boolean(instanceId) && waiting(auditStatus),
    summary,
  }
}

const mockDecisions = new Map<string, AuditDecision>()

export function fetchFlowTodos(params: {
  scope?: Scope
  flowType?: FlowType
  keyword?: string
} = {}): Promise<FlowTodo[]> {
  const scope = params.scope ?? 'todo'
  function applyFilters(rows: FlowTodo[]) {
    return rows.filter(row => (params.flowType == null || row.flowType === params.flowType)
      && (!params.keyword || Object.values(row).some(value => typeof value === 'string' && value.includes(params.keyword!))))
  }
  return callApi(() => clone(applyFilters(MOCK_WAIT_FLOWS.map((dto) => {
    const row = mapWaitFlow(dto)
    const decision = mockDecisions.get(row.rowKey)
    return { ...row, auditStatus: decision ?? row.auditStatus, canAudit: scope === 'todo' && !decision }
  }).filter(row => scope === 'all' || row.canAudit))), async () => {
    const scopes = scope === 'todo' ? [1] : [1, 2, 3]
    const results = await Promise.all(scopes.map(queryType => fetchAllPages(async (pageIndex, pageSize) =>
      unwrap(await alovaInstance.Get<ApiResult<BackendPage<FlowListItem>>>('/app/platform/flow-approval/query-pending', {
        ...exactIntegerResponse,
        params: { queryType, auditStatus: 0, flowType: params.flowType, pageIndex, pageSize },
      })),
    )))
    const indexed = new Map<string, FlowTodo>()
    for (const item of results.flat()) {
      const row = mapFlow(item, scope)
      if (scope === 'all' || row.canAudit)
        indexed.set(row.rowKey, row)
    }
    return applyFilters([...indexed.values()].sort((a, b) => (b.createTime ?? '').localeCompare(a.createTime ?? '')))
  })
}

// C8 未返回历史节点，详情页以当前账号重新查询到的审批摘要为准。
export function fetchFlowInstance(instanceId: string): Promise<FlowInstanceDetail> {
  return callApi<FlowInstanceDetail>(() => {
    const hit = MOCK_INSTANCES.find(item => item.instanceId === instanceId)
    if (!hit)
      throw new Error('审批实例不存在')
    return clone(hit)
  }, async () => {
    const todo = (await fetchFlowTodos()).find(row => row.instanceId === instanceId)
    const item = todo ?? (await fetchFlowTodos({ scope: 'all' })).find(row => row.instanceId === instanceId)
    if (!item?.auditStatus)
      throw new Error('当前账号未查到该审批或审批状态')
    return {
      instanceId,
      flowType: item.flowType,
      flowTypeName: item.flowTypeName,
      auditStatus: item.auditStatus,
      businessCode: item.businessCode,
      createTime: item.createTime,
      currentHandlerNames: item.currentHandler,
      canAudit: Boolean(todo?.canAudit),
      canCancel: false,
      tasks: [],
      businessFiles: [],
      businessFields: [
        { label: '业务单号', value: item.businessCode },
        { label: '发起人', value: item.applyUserName },
        { label: '当前处理人', value: item.currentHandler },
        { label: '提交时间', value: item.createTime },
        ...(item.summary ?? []),
      ],
    }
  })
}

function auditDecision(status: FlowAuditStatus, remark = ''): AuditDecision {
  if (status !== FLOW_AUDIT_STATUS.PASS && status !== FLOW_AUDIT_STATUS.REJECT)
    throw new Error('请选择审核结果')
  if (status === FLOW_AUDIT_STATUS.REJECT && !remark.trim())
    throw new Error('请输入驳回原因')
  return status
}

export async function submitFlowAudit(payload: {
  instanceId?: string
  rowKey?: string
  auditStatus: FlowAuditStatus
  auditRemark?: string
}): Promise<void> {
  const auditStatus = auditDecision(payload.auditStatus, payload.auditRemark)
  await callApi(() => {
    if (payload.rowKey)
      mockDecisions.set(payload.rowKey, auditStatus)
    const hit = MOCK_INSTANCES.find(item => item.instanceId === payload.instanceId)
    if (hit) {
      hit.auditStatus = auditStatus
      hit.canAudit = false
      const task = hit.tasks.find(item => !item.handleFlag)
      if (task) {
        task.auditStatus = auditStatus
        task.auditRemark = payload.auditRemark ?? ''
        task.auditRecordHandlerNames = '我'
        task.finishTime = new Date().toLocaleString('zh-CN', { hour12: false })
        task.handleFlag = true
      }
    }
  }, async () => {
    if (!payload.instanceId)
      throw new Error('缺少审批实例编号')
    unwrap(await alovaInstance.Post<ApiResult<unknown>>('/app/platform/flow-approval/audit', int64Body({
      instanceId: payload.instanceId,
      employeeId: currentEmployeeId(),
      auditStatus,
      auditRemark: payload.auditRemark?.trim(),
    }, ['instanceId', 'employeeId'])))
  })
}

/**
 * 撤销审批。
 *
 * ⚠️ C8 平台没有撤销接口，网关实测 `/flow/instance/**` 为 404，用 `pendingApi` 明确提示。
 */
export function cancelFlow(instanceId: string): Promise<void> {
  return pendingApi(() => {
    const hit = MOCK_INSTANCES.find(item => item.instanceId === instanceId)
    if (hit) {
      hit.auditStatus = FLOW_AUDIT_STATUS.CANCEL
      hit.canCancel = false
    }
  }, '撤销审批接口后端未提供（C8 平台无对应接口）')
}

const costStatuses = {
  1: FLOW_AUDIT_STATUS.WAIT,
  2: FLOW_AUDIT_STATUS.PASS,
  3: FLOW_AUDIT_STATUS.REJECT,
} as const

export function mapCost(dto: CostDTO): CarCostTabulation {
  return {
    ...dto,
    tabulationId: String(dto.tabulationId),
    moduleId: dto.moduleId == null ? undefined : String(dto.moduleId),
    auditStatus: costStatuses[dto.auditStatus as keyof typeof costStatuses] ?? FLOW_AUDIT_STATUS.WAIT,
    attachment: toFileList(dto.attachment),
  }
}

export function fetchInwayAuditList(status: 1 | 2 | 3 = 1): Promise<CarCostTabulation[]> {
  return callApi(
    () => clone(MOCK_INWAY_PENDING.filter(item => item.auditStatus === costStatuses[status])),
    async () => {
      const groups = await Promise.all(Object.values(MODULE_TYPE).map(moduleType => fetchAllPages(async (pageIndex, pageSize) =>
        unwrap(await alovaInstance.Get<ApiResult<BackendPage<CostDTO>>>('/car/cost/tabulation/page', {
          ...exactIntegerResponse,
          params: { moduleType, auditStatus: status, pageIndex, pageSize },
        })),
      )))
      return groups.flat().map(mapCost).sort((a, b) => (b.createTime ?? '').localeCompare(a.createTime ?? ''))
    },
  )
}

export function fetchInwayAuditDetail(tabulationId: string, moduleType?: number, moduleId?: string) {
  return callApi(() => {
    const record = MOCK_INWAY_PENDING.find(item => item.tabulationId === tabulationId)
    if (!record)
      throw new Error('在途费用记录不存在')
    return clone(record)
  }, async () => {
    if (!moduleType || !moduleId)
      throw new Error('缺少费用明细编号')
    const dto = unwrap(await alovaInstance.Get<ApiResult<CostDTO>>('/car/cost/tabulation/detail', { ...exactIntegerResponse, params: { moduleType, moduleId } }))
    if (!dto || String(dto.tabulationId) !== tabulationId)
      throw new Error('在途费用记录不存在')
    return mapCost(dto)
  })
}

export async function auditInwayCost(payload: {
  tabulationId: string
  auditStatus: FlowAuditStatus
  auditRemark?: string
}): Promise<void> {
  const decision = auditDecision(payload.auditStatus, payload.auditRemark)
  await callApi(() => {
    const row = MOCK_INWAY_PENDING.find(item => item.tabulationId === payload.tabulationId)
    if (!row || !waiting(row.auditStatus))
      throw new Error('费用状态已变更，请刷新后重试')
    row.auditStatus = decision
    row.auditRemark = payload.auditRemark
  }, async () => {
    // C8 平台：费用审核走统一的审批接口 `/app/platform/flow-approval/audit`
    unwrap(await alovaInstance.Post<ApiResult<unknown>>('/app/platform/flow-approval/audit', int64Body({
      tabulationId: payload.tabulationId,
      auditStatus: decision === FLOW_AUDIT_STATUS.PASS ? 2 : 3,
      auditRemark: payload.auditRemark?.trim(),
    }, ['tabulationId'])))
  })
}
