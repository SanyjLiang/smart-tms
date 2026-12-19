import { enterpriseMock, enterpriseRequest, sameId } from '@/apis/enterprise'
import type { EnterpriseRow } from '@/apis/enterprise'
import { mockList, setMockList } from './mock'

export function isPendingApproval(status: unknown) {
  return [1, 2, '1', '2', '待审核', '审核中', '待处理'].includes(status as string | number)
}

export function isPendingExpense(row: EnterpriseRow) {
  return row.applyId != null && [1, '1', '待审核', '待审批'].includes(row.status)
}

function approvalTaskId(detail: EnterpriseRow): string {
  const timeline: EnterpriseRow[] = Array.isArray(detail.auditRecordList) ? detail.auditRecordList : []
  const pending = timeline.filter((task) =>
    task.instanceTaskId != null && isPendingApproval(task.auditStatus))
  const [task] = pending
  if (task && pending.length === 1) return String(task.instanceTaskId)
  if (!pending.length && enterpriseMock && detail.currentTaskId && isPendingApproval(detail.auditStatus)) {
    return String(detail.currentTaskId)
  }
  const label = detail.businessCode ?? detail.id
  throw new Error(`单据 ${label} 无法确定唯一待审任务，请刷新后核对审批详情`)
}

export async function submitApprovalReview(details: EnterpriseRow[], status: number, remark: string) {
  if (!details.length || (status !== 3 && status !== 4)) throw new Error('请选择有效的审核结果和单据')
  const instanceTaskIdList = [...new Set(details.map(approvalTaskId))]
  if (!enterpriseMock) {
    await enterpriseRequest('put', '/flow/instance/update-audit', {
      auditStatus: status, auditRemark: remark, instanceTaskIdList
    })
    return
  }
  const label = status === 3 ? '通过' : '驳回'
  const rows = mockList('approvals')
  for (const id of instanceTaskIdList) {
    const row = rows.find((item) => isPendingApproval(item.auditStatus) && sameId(item.currentTaskId, id))
    if (!row) throw new Error('有审批任务已变化，请刷新后重试')
    const timeline: EnterpriseRow[] = row.auditRecordList ?? []
    const entry = { instanceTaskId: id, taskName: '审核', auditStatus: label, auditRemark: remark }
    row.auditRecordList = timeline.some((task) => sameId(task.instanceTaskId, id))
      ? timeline.map((task) => sameId(task.instanceTaskId, id) ? { ...task, ...entry } : task)
      : [...timeline, entry]
    row.auditStatus = label
    row.currentTaskId = null
  }
  setMockList('approvals', rows)
}

export async function submitExpenseReview(rows: EnterpriseRow[], action: 'approve' | 'reject') {
  const ids = [...new Set(rows.filter(isPendingExpense).map((row) => String(row.applyId)))]
  if (!ids.length || ids.length !== rows.length || ids.length > 100) {
    throw new Error('请选择 1 至 100 条不同的待审核费用单')
  }

  let failedIds: string[]
  if (enterpriseMock) {
    const expenses = mockList('expenses')
    const eligible = new Set(expenses.filter(isPendingExpense).map((row) => String(row.applyId)))
    failedIds = ids.filter((id) => !eligible.has(id))
    setMockList('expenses', expenses.map((row) => eligible.has(String(row.applyId)) && ids.includes(String(row.applyId))
      ? { ...row, status: action === 'approve' ? 2 : 3 } : row))
  } else {
    const failures = await enterpriseRequest<(string | number)[]>('put', '/costapply/review-' + action, ids)
    if (!Array.isArray(failures)) throw new Error('费用审核结果格式异常，请刷新后核对状态')
    failedIds = [...new Set(failures.map(String))]
  }
  const failed = failedIds.map((id) => String(rows.find((row) => sameId(row.applyId, id))?.applyNo ?? id))
  return { succeeded: Math.max(0, ids.length - failed.length), failed }
}
