import { beforeEach, describe, expect, it } from 'vitest'
import {
  fileStats,
  createFile,
  fileCategoryOf,
  formatFileSize,
  listFilesPage,
  removeFiles,
  resetFileData
} from '@/apis/system/file-store'
import {
  contractTemplateOptions,
  listContractTemplatesPage,
  removeContractTemplates,
  renderContractTemplate,
  resetContractTemplateData,
  saveContractTemplate,
  variablesOf
} from '@/apis/system/contract-template-store'
import {
  documentLogStats,
  listDocumentLogsPage,
  parseDocumentDiff,
  resetDocumentLogData
} from '@/apis/system/document-log-store'
import { listPaymentRecords, paymentStats, resetFinanceData } from '@/apis/finance/store'
import businessRoutes from '@/router/main/business/index'

/**
 * 本批补齐的 5 个独立入口验收：
 * 文件管理 / 合同模板 / 费用周报 / 付款记录 / 单据日志。
 */

beforeEach(() => {
  resetFileData()
  resetContractTemplateData()
  resetDocumentLogData()
  resetFinanceData()
})

describe('文件管理', () => {
  it('种子文件可查询、可识别类别并统计容量', async () => {
    const page = await listFilesPage({ keyword: '', folderType: 'all', fileType: '', dateRange: [] }, 1, 20)
    expect(page.total).toBe(6)
    expect(fileStats().total).toBe(6)
    expect(fileStats().folderShipper).toBeGreaterThan(0)
    expect(formatFileSize(1536)).toContain('KB')
    expect(fileCategoryOf('合同扫描.pdf')).toBe('PDF')
  })

  it('新增文件后按文件名搜索，删除后计数回落', async () => {
    createFile({
      fileName: '测试附件.png',
      folderType: 1,
      fileType: 'PNG',
      fileSize: 2048,
      url: 'data:image/png;base64,AAAA'
    })
    const page = await listFilesPage({ keyword: '测试附件', folderType: 'all', fileType: '', dateRange: [] }, 1, 20)
    expect(page.total).toBe(1)
    removeFiles([page.rows[0]!.fileId])
    const after = await listFilesPage({ keyword: '测试附件', folderType: 'all', fileType: '', dateRange: [] }, 1, 20)
    expect(after.total).toBe(0)
  })
})

describe('合同模板', () => {
  it('模板变量渲染与占比统计', async () => {
    const page = await listContractTemplatesPage(
      { keyword: '', applyScope: 'all', disableFlag: 'all', dateRange: [] },
      1, 20
    )
    expect(page.total).toBe(4)
    expect(contractTemplateOptions().length).toBeGreaterThan(0)

    const template = page.rows[0]!
    const variables = variablesOf(template.content)
    expect(variables.length).toBeGreaterThan(0)
    const rendered = renderContractTemplate(template.content, {
      contractNo: 'HT-001',
      partyA: '成都远达物流',
      partyB: '零壹物流',
      plateNumber: '川A12345'
    })
    expect(rendered).toContain('HT-001')
    expect(rendered).toContain('川A12345')
    expect(rendered).not.toContain('{{contractNo}}')
    expect(rendered).not.toContain('{{partyA}}')
  })

  it('模板重名拦截，停用模板不出现在可选列表', async () => {
    const page = await listContractTemplatesPage(
      { keyword: '', applyScope: 'all', disableFlag: 'all', dateRange: [] },
      1, 20
    )
    await expect(
      saveContractTemplate({ templateName: page.rows[0]!.templateName, applyScope: 'all', disableFlag: 0, content: '正文' })
    ).rejects.toThrow()

    const before = contractTemplateOptions().length
    const target = page.rows.find((row) => row.disableFlag === 0)!
    removeContractTemplates([target.templateId])
    expect(contractTemplateOptions().length).toBe(before - 1)
  })
})

describe('费用周报', () => {
  it('按 ISO 自然周汇总车辆费用', async () => {
    const { isoWeekOf, weekPeriodText, listCostWeekReport } = await import('@/apis/finance/store')
    const week = isoWeekOf('2026-12-10')
    expect(week.key).toBe('2026-W50')
    expect(week.start).toBe('2026-12-07')
    expect(week.end).toBe('2026-12-13')
    expect(weekPeriodText(week)).toBe('2026-W50 12-07~12-13')

    const report = await listCostWeekReport({
      filters: { keyword: '', vehicleNumber: '', dateRange: ['2026-12-01', '2026-12-31'] },
      status: 'week',
      pageIndex: 1,
      pageSize: 20
    })
    expect(report.total).toBeGreaterThan(0)
    for (const row of report.rows) {
      expect(row.period).toMatch(/^2026-W\d{2} \d{2}-\d{2}~\d{2}-\d{2}$/)
      expect(row.totalCost).toBeCloseTo(row.cashCost + row.oilCost + row.etcCost + row.ureaCost + row.salaryTotal, 2)
    }
  })
})

describe('付款记录', () => {
  it('已付款单据进入流水，待付款计入概览', async () => {
    const stats = paymentStats()
    expect(stats.paidCount).toBeGreaterThan(0)
    expect(stats.waitingCount).toBeGreaterThan(0)

    const page = await listPaymentRecords({
      filters: { keyword: '', payBankName: '', dateRange: [] },
      status: 'all',
      pageIndex: 1,
      pageSize: 20
    })
    expect(page.total).toBeGreaterThan(0)
    expect(page.rows.every((row) => row.paymentId.startsWith('PAY-'))).toBe(true)
    const paid = page.rows.filter((row) => row.payStatus === 20)
    expect(paid.length).toBe(stats.paidCount)
  })
})

describe('单据日志', () => {
  it('解析字段变更、按关键字与类型过滤', async () => {
    const fields = parseDocumentDiff('{"before":{"freightAmount":3200},"after":{"freightAmount":3600}}')
    expect(fields).toHaveLength(1)
    expect(fields[0]).toMatchObject({ label: '运费金额', before: '3200', after: '3600' })

    const page = await listDocumentLogsPage({ keyword: '', dateRange: [] }, 1, 20)
    expect(page.total).toBeGreaterThan(10)
    expect(documentLogStats().documents).toBeGreaterThan(1)

    const filtered = await listDocumentLogsPage({ keyword: 'WB20261201001', dateRange: [] }, 1, 20)
    expect(filtered.total).toBeGreaterThan(0)
    expect(filtered.rows.every((row) => row.businessId === 'WB20261201001')).toBe(true)

    const waybillOnly = await listDocumentLogsPage({ keyword: '', businessType: 1, dateRange: [] }, 1, 50)
    expect(waybillOnly.rows.every((row) => row.businessTypeDesc === '运单')).toBe(true)
  })
})

describe('路由与菜单接入', () => {
  const expected = [
    '/system-settings/region',
    '/system-settings/file',
    '/base-data/contract-template',
    '/in-transit/weekly',
    '/payable/payment',
    '/system-log/document'
  ]

  it('6 个入口都注册为真实页面而非 ScaffoldPage 占位', () => {
    for (const path of expected) {
      const route = businessRoutes.find((item) => item.path === path)
      expect(route, `${path} 未注册路由`).toBeTruthy()
      expect(route!.meta?.unimplemented).toBeUndefined()
      expect(typeof route!.component).toBe('function')
    }
  })
})
