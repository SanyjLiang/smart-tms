import { afterEach, beforeEach, expect, it, vi } from 'vitest'
import { DOMWrapper, enableAutoUnmount, flushPromises, mount } from '@vue/test-utils'
import { createMemoryHistory, createRouter, RouterView } from 'vue-router'
import { createPinia } from 'pinia'
import ElementPlus from 'element-plus'

const { request } = vi.hoisted(() => ({ request: vi.fn() }))
vi.mock('@/plugins/http', () => ({ DataUpType: { form: 0, json: 1 }, useHttp: () => ({ request }) }))
vi.mock('@/apis/login', () => ({ getEnterprise: async () => ({ enterpriseId: '1' }) }))
vi.mock('@/stores/user', () => ({ useUserStore: () => ({ getUser: { enterpriseId: '1' } }) }))

import { getModuleDetail, listModule, removeModule, saveModule } from '@/views/enterprise/service'
import { listFlowTemplates, loadFlow, saveFlow } from '@/views/enterprise/flow-config'
import { submitApprovalReview, submitExpenseReview } from '@/views/enterprise/review'
import businessRoutes from '@/router/main/business'
import AuditDialog from '@/components/business/audit-dialog/AuditDialog.vue'

const success = (data: unknown) => ({ code: 10000, data })

enableAutoUnmount(afterEach)
beforeEach(() => {
  request.mockReset()
  vi.stubGlobal('ResizeObserver', class {
    observe() {}
    unobserve() {}
    disconnect() {}
  })
})
afterEach(() => vi.unstubAllGlobals())

async function openPage(path: string) {
  const router = createRouter({ history: createMemoryHistory(), routes: businessRoutes })
  await router.push(path)
  const view = mount(RouterView, { global: { plugins: [createPinia(), ElementPlus, router] } })
  await flushPromises()
  return view
}

it('发布公告时为立即发布提供时间，并按 J4 格式保留定时发布时间', async () => {
  request.mockResolvedValue(success('发布成功'))
  const form = {
    title: '联调公告', noticeTypeId: '1', noticePushType: 1, allVisibleFlag: true,
    author: '测试员', source: '测试部门', contentText: '公告正文'
  }

  await saveModule('notices', { ...form, scheduledPublishFlag: false })
  await saveModule('notices', {
    ...form, scheduledPublishFlag: true, publishTime: '2027-02-01T09:30:00'
  })

  expect(request).toHaveBeenNthCalledWith(1, 'post', '/j4-bizoffice/notice/add', expect.objectContaining({
    data: expect.objectContaining({
      scheduledPublishFlag: false, publishTime: expect.stringMatching(/^\d{4}-\d{2}-\d{2} \d{2}:\d{2}:\d{2}$/)
    })
  }))
  expect(request).toHaveBeenNthCalledWith(2, 'post', '/j4-bizoffice/notice/add', expect.objectContaining({
    data: expect.objectContaining({ scheduledPublishFlag: true, publishTime: '2027-02-01 09:30:00' })
  }))
})

it('APP轮播分页省略零条记录的列表时显示正常空态', async () => {
  request.mockResolvedValue(success({ pageIndex: 1, pageSize: 10, total: 0, pages: 0 }))
  const view = await openPage('/pic-list')

  expect(view.text()).toContain('暂无记录')
  expect(view.text()).not.toContain('服务返回的列表格式不正确')
  expect(request).toHaveBeenCalledWith('get', '/j4-bizoffice/pic/query-pic-page', expect.anything())
})

it('分页包含记录总数但缺少列表字段时仍报告格式错误', async () => {
  request.mockResolvedValue(success({ pageIndex: 1, pageSize: 10, total: 1, pages: 1 }))
  await expect(listModule('banners', {}, 1, 10)).rejects.toThrow('服务返回的列表格式不正确')
})

it('销售目标按 J4 契约分页，并使用原始 ID 完成详情和增删改', async () => {
  const targetId = '9007199254740999'
  const form = { employeeId: '9007199254740998', year: 2026, month: 12, target: '175000.25' }
  const item = { ...form, targetId }
  request.mockResolvedValueOnce(success({ rows: [item], total: 1 }))
    .mockResolvedValueOnce(success(item))
    .mockResolvedValue(success(null))

  const base = '/j4-bizoffice/performance/sales-target/'
  await expect(listModule('salesTargets', { keyword: '李', year: 2026 }, 1, 10)).resolves.toEqual({
    rows: [item], total: 1
  })
  await expect(getModuleDetail('salesTargets', { targetId })).resolves.toEqual(item)
  await saveModule('salesTargets', form)
  await saveModule('salesTargets', form, item)
  await removeModule('salesTargets', item)

  expect(request.mock.calls).toEqual([
    ['get', base + 'query-sales-target-page', expect.objectContaining({
      params: { keyword: '李', year: 2026, pageIndex: 1, pageSize: 10 }
    })],
    ['get', base + 'query-sales-target-detail', expect.objectContaining({ params: { targetId } })],
    ['post', base + 'add-sales-target', expect.objectContaining({ data: form })],
    ['put', base + 'modify-sales-target', expect.objectContaining({ data: item })],
    ['delete', base + 'remove-sales-target/' + targetId, expect.anything()]
  ])
})

it('流程配置读取单元素数组，兼容旧节点配置并提交对象', async () => {
  const template = { flowId: '1', flowName: '运单调度审核', flowType: 1 }
  const task = { taskName: '审核', taskType: 2, parentId: '0' }
  const detail = success([{ ...template, taskList: [
    { ...task, taskConfig: '{"handlerType":2,"configIdList":[9007199254740999]}' }
  ] }])
  request.mockResolvedValueOnce(success([template]))
    .mockResolvedValueOnce(detail)
    .mockResolvedValueOnce(detail)
    .mockResolvedValue(success(null))

  await expect(listFlowTemplates()).resolves.toEqual([template])
  const flow = await loadFlow('1')
  const body = { ...template, taskList: [
    { ...task, taskConfig: { handlerType: 2, configIdList: ['9007199254740999'] } }
  ] }
  expect(flow).toEqual(body)
  await saveFlow('1', flow, JSON.stringify(flow))
  expect(request.mock.calls).toEqual([
    ['get', '/j4-bizoffice/enterprise/flowconfig/query-flow-list', expect.anything()],
    ['get', '/j4-bizoffice/enterprise/flowconfig/query-flow-detail', expect.objectContaining({ params: { flowId: '1' } })],
    ['get', '/j4-bizoffice/enterprise/flowconfig/query-flow-detail', expect.objectContaining({ params: { flowId: '1' } })],
    ['put', '/j4-bizoffice/enterprise/flowconfig/modify-flow-config', expect.objectContaining({ data: body })]
  ])
})

it('流程保存不发送跨企业或会留下失效父节点 ID 的请求', async () => {
  const flow = { flowId: '1', flowName: '运单调度审核', flowType: 1, taskList: [] }
  await expect(saveFlow('2', flow, JSON.stringify(flow))).rejects.toThrow('当前登录企业')
  await expect(saveFlow('1', {
    ...flow,
    taskList: [{ taskId: '25', taskName: '审批节点', taskType: 2, parentId: '24' }]
  }, JSON.stringify(flow))).rejects.toThrow('上下级关系')
  expect(request).not.toHaveBeenCalled()
})

it('销售目标菜单进入实际业务页并渲染列表', async () => {
  request.mockResolvedValue(success({
    rows: [{ targetId: '1', employeeName: '测试员工', year: 2026, month: 12, target: '98000.50' }],
    total: 1
  }))
  const view = await openPage('/report/employee-sales-target')
  expect(view.text()).toContain('员工业绩 · 销售目标')
  expect(view.text()).toContain('测试员工')
  expect(view.text()).toContain('98000.50')
})

it('企业详情的流程页签可查看节点并拦截破坏上下级关系的编辑', async () => {
  const template = { flowId: '1', flowName: '运单审核', flowType: 1 }
  request.mockImplementation((_method, url: string) => {
    if (url.endsWith('/query-enterprise')) return success({ enterpriseId: '1', enterpriseName: '测试企业' })
    if (url.endsWith('/query-flow-list')) return success([template])
    if (url.endsWith('/query-flow-detail')) return success([{ ...template, taskList: [
      { taskId: '24', taskName: '开始', taskType: 1, parentId: '0' },
      { taskId: '25', taskName: '财务审核', taskType: 2, parentId: '24' }
    ] }])
    return success({ rows: [], total: 0 })
  })
  const view = await openPage('/business/oa/enterprise/enterprise-detail?enterpriseId=1')
  await view.get('#tab-flowConfig').trigger('click')
  await flushPromises()
  expect(view.text()).toContain('财务审核')
  expect(view.text()).toContain('现有上下级关系暂时只能查看')
  expect(view.findAll('button').find((button) => button.text() === '保存流程配置')?.element.disabled).toBe(true)
})

it('批量审批提交时间线里的实例任务 ID，保留大整数精度', async () => {
  request.mockResolvedValue(success(null))
  await submitApprovalReview([
    { id: '7', currentTaskId: '11', auditRecordList: [{ instanceTaskId: '9007199254740999', auditStatus: '待审核' }] },
    { id: '8', currentTaskId: '12', auditRecordList: [{ instanceTaskId: '9007199254741000', auditStatus: '审核中' }] }
  ], 4, '请补充材料')

  expect(request).toHaveBeenCalledExactlyOnceWith('put', '/j4-bizoffice/flow/instance/update-audit', expect.objectContaining({
    data: {
      auditStatus: 4,
      auditRemark: '请补充材料',
      instanceTaskIdList: ['9007199254740999', '9007199254741000']
    }
  }))
})

it('有任一单据的待审任务不唯一时不提交整批审批', async () => {
  await expect(submitApprovalReview([
    { id: '1', auditRecordList: [{ instanceTaskId: '1', auditStatus: '待审核' }] },
    { id: '2', businessCode: 'YD002', auditRecordList: [
      { instanceTaskId: '2', auditStatus: '待审核' },
      { instanceTaskId: '3', auditStatus: '审核中' }
    ] }
  ], 3, '')).rejects.toThrow('YD002')
  expect(request).not.toHaveBeenCalled()
})

it('费用驳回提交申请 ID 数组并返回部分失败的业务编号', async () => {
  request.mockResolvedValue(success(['9007199254741000']))
  const rows = [
    { applyId: '9007199254740999', applyNo: 'FY01', status: 1 },
    { applyId: '9007199254741000', applyNo: 'FY02', status: '待审核' }
  ]
  await expect(submitExpenseReview(rows, 'reject')).resolves.toEqual({ succeeded: 1, failed: ['FY02'] })
  expect(request).toHaveBeenCalledExactlyOnceWith('put', '/j4-bizoffice/costapply/review-reject', expect.objectContaining({
    data: ['9007199254740999', '9007199254741000']
  }))
})

it('办公费用页面允许选择待审核行，批量通过部分失败后提示并刷新列表', async () => {
  request.mockImplementation((method: string, url: string) => {
    if (method === 'put' && url.endsWith('/review-approve')) return success(['12'])
    return success({ total: 3, rows: [
      { applyId: '11', applyNo: 'FY01', status: 1 },
      { applyId: '12', applyNo: 'FY02', status: 1 },
      { applyId: '13', applyNo: 'FY03', status: 2 }
    ] })
  })
  const view = await openPage('/oa/cost')
  const boxes = view.findAll<HTMLInputElement>('.el-table__body input[type=checkbox]')
  expect(boxes.map((box) => box.element.disabled)).toEqual([false, false, true])
  await boxes[0]!.setValue(true)
  await boxes[1]!.setValue(true)
  const submit = view.findAll('button').find((button) => button.text() === '批量通过')!
  await submit.trigger('click')
  await flushPromises()
  const confirm = [...document.body.querySelectorAll<HTMLButtonElement>('.el-message-box__btns button')]
    .find((button) => button.textContent?.trim() === '确认')
  expect(confirm).toBeDefined()
  confirm!.click()
  await flushPromises()
  expect(view.text()).toContain('成功 1 条，失败 1 条。失败单据：FY02')
  expect(submit.element.disabled).toBe(true)
  expect(request.mock.calls.filter(([method]) => method === 'get')).toHaveLength(2)
})

it('审批列表将两条选中单据的当前待审任务一起提交', async () => {
  request.mockImplementation((method: string, url: string) => {
    if (method === 'put') return success(null)
    if (url.includes('/instance/21/detail')) {
      return success({ currentTaskId: '21', auditRecordList: [{ instanceTaskId: '121', auditStatus: '待审核' }] })
    }
    if (url.includes('/instance/22/detail')) {
      return success({ currentTaskId: '22', auditRecordList: [{ instanceTaskId: '122', auditStatus: '审核中' }] })
    }
    return success({ total: 2, rows: [
      { id: '21', businessCode: 'YD21', auditStatus: '待审核' },
      { id: '22', businessCode: 'YD22', auditStatus: '审核中' }
    ] })
  })
  const view = await openPage('/business/oa/flow')
  for (const box of view.findAll<HTMLInputElement>('.el-table__body input[type=checkbox]')) {
    await box.setValue(true)
  }
  await view.findAll('button').find((button) => button.text() === '批量审核')!.trigger('click')
  await flushPromises()
  const dialog = view.getComponent(AuditDialog)
  expect(dialog.vm.getPayload()).toMatchObject({ count: 2, mode: 'batch' })
  const form = document.body.querySelector('.audit-form') ?? dialog.find('.audit-form').element
  await new DOMWrapper(form.querySelector<HTMLInputElement>('input[type=radio]')!).setValue(true)
  const submit = [...form.closest('.el-dialog')!.querySelectorAll('button')].find((button) =>
    button.textContent?.trim() === '提交'
  )
  expect(submit).toBeDefined()
  submit!.click()
  await flushPromises()
  expect(request).toHaveBeenCalledWith('put', '/j4-bizoffice/flow/instance/update-audit', expect.objectContaining({
    data: { auditStatus: 3, auditRemark: '', instanceTaskIdList: ['121', '122'] }
  }))
})
