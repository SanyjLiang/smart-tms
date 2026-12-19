import type { CostDTO } from './approval'
import type { DriverCostRow } from './driver-expense'
import type { ApiResult, BackendPage, PageResult } from './http'
import type {
  CarCostCategory,
  CarCostForm,
  CarCostTabulation,
  CostCategoryDTO,
  CostType,
  DataSelectionNameDTO,
  ModuleType,
} from './types'
import { commonGet } from '@/api/core/endpoint-probe'
import { exactIntegerResponse } from '@/api/core/exact-json'
import alovaInstance from '@/api/core/instance'
import { useUserStore } from '@/store/userStore'
import { mapCostCategory, toFileList } from './adapters'
import { fetchInwayAuditDetail, mapCost } from './approval'
import { EXPENSE_SCENES } from './dict'
import { driverExpenseBody, mapDriverCost } from './driver-expense'
import { callApi, clone, paginate, toPageQuery, toPageResult, unwrap } from './http'
import { MOCK_TABULATIONS } from './mock'
import { MOCK_COST_CATEGORIES, MOCK_VEHICLE_NAMES } from './mock-dto'
import { FLOW_AUDIT_STATUS } from './types'

/** 费用项（数据选择）：`GET /cost/query-categories?costType=&payMode=&categoryName=` */
export function fetchCarCostCategories(costType?: CostType): Promise<CarCostCategory[]> {
  return callApi(
    () => {
      const rows = MOCK_COST_CATEGORIES
        .filter(item => costType == null || item.costType === costType)
        .sort((a, b) => (a.sort ?? 0) - (b.sort ?? 0))
      return clone(rows.map(mapCostCategory))
    },
    async () => {
      // 费用科目：C1 `/cost/query-categories`、C5 `/dataselect/cost-category/query` …
      // 路径差异见 core/endpoint-probe.ts
      const res = await commonGet<CostCategoryDTO[]>(
        'costCategory',
        costType == null ? {} : { costType },
        exactIntegerResponse,
      )
      return (unwrap(res) ?? []).map(mapCostCategory)
    },
  )
}

export function fetchCarCostTabulations(query: {
  waybillId?: string
  waybillNumber?: string
  moduleType?: ModuleType
  keywords?: string
  auditStatus?: 1 | 2 | 3
  pageNum: number
  pageSize: number
}): Promise<PageResult<CarCostTabulation>> {
  return callApi(
    () => {
      const rows = MOCK_TABULATIONS.filter((item) => {
        if (query.waybillId && item.waybillId !== query.waybillId)
          return false
        if (query.auditStatus && item.auditStatus !== [FLOW_AUDIT_STATUS.WAIT, FLOW_AUDIT_STATUS.PASS, FLOW_AUDIT_STATUS.REJECT][query.auditStatus - 1])
          return false
        if (query.moduleType != null && item.moduleType !== query.moduleType)
          return false
        if (query.keywords) {
          const text = `${item.waybillNumber ?? ''}${item.vehicleNumber ?? ''}${item.categoryName ?? ''}`
          if (!text.includes(query.keywords))
            return false
        }
        return true
      })
      return paginate(clone(rows), query.pageNum, query.pageSize)
    },
    async () => {
      const getPage = async (pageIndex: number, pageSize: number) => {
        if (useUserStore().role === 'staff') {
          const result = await alovaInstance.Get<ApiResult<BackendPage<CostDTO>>>('/car/cost/tabulation/page', {
            ...exactIntegerResponse,
            params: { pageIndex, pageSize, moduleType: query.moduleType ?? 1, auditStatus: query.auditStatus ?? 1, keywords: query.waybillNumber || query.keywords },
          })
          return toPageResult(unwrap(result), mapCost)
        }
        const res = await alovaInstance.Get<ApiResult<BackendPage<DriverCostRow>>>('/driver-cost/page', {
          ...exactIntegerResponse,
          params: { pageIndex, pageSize, costType: query.moduleType, keyword: query.waybillNumber || query.keywords },
        })
        return toPageResult(unwrap(res), mapDriverCost)
      }
      if (!query.waybillId)
        return getPage(query.pageNum, query.pageSize)
      // C4 只支持运单号模糊搜索，同号前缀和分页结果仍需按运单 ID 核对。
      const rows: CarCostTabulation[] = []
      let pageIndex = 1
      let page
      do {
        page = await getPage(pageIndex++, 100)
        rows.push(...page.list.filter(row => row.waybillId === query.waybillId))
      } while (page.list.length && pageIndex <= (page.pages ?? 1))
      return paginate(rows, query.pageNum, query.pageSize)
    },
  )
}

export function fetchCostDetail(row: Pick<CarCostTabulation, 'tabulationId' | 'moduleType' | 'moduleId'>): Promise<CarCostTabulation> {
  return callApi(() => {
    const record = MOCK_TABULATIONS.find(item => item.tabulationId === row.tabulationId)
    if (!record)
      throw new Error('未查到对应费用明细')
    return clone(record)
  }, async () => {
    if (useUserStore().role === 'staff')
      return fetchInwayAuditDetail(row.tabulationId, row.moduleType, row.moduleId)
    type Detail = DriverCostRow & { vouchers?: string[], remark?: string, auditRemark?: string }
    const response = await alovaInstance.Get<ApiResult<Detail>>(
      `/driver-cost/${encodeURIComponent(row.tabulationId)}`,
      exactIntegerResponse,
    )
    const data = unwrap(response)
    if (!data || String(data.costId) !== row.tabulationId)
      throw new Error('未查到对应费用明细')
    return { ...mapDriverCost(data), remark: data.remark, auditRemark: data.auditRemark, attachment: toFileList(data.vouchers) }
  })
}

export function submitCarCost(form: CarCostForm): Promise<void> {
  const meta = EXPENSE_SCENES[form.scene]

  const real = async () => {
    const user = useUserStore()
    if (user.role !== 'driver' || !user.userInfo.id)
      throw new Error('请使用司机账号提交费用')
    const body = driverExpenseBody(form, user.userInfo.id)
    unwrap(await alovaInstance.Post<ApiResult<unknown>>(meta.endpoint, body))
  }

  return callApi(
    () => {
      MOCK_TABULATIONS.unshift({
        tabulationId: `t${Date.now()}`,
        waybillId: form.waybillId,
        waybillNumber: form.waybillNumber,
        vehicleId: form.vehicleId,
        moduleId: `m${Date.now()}`,
        moduleType: meta.kind === 'apply'
          ? (form.scene === 'advance' ? 1 : 2)
          : (form.scene === 'cash' ? 3 : form.scene === 'oil' ? 4 : form.scene === 'etc' ? 5 : 6),
        costType: meta.costType,
        categoryId: form.categoryId,
        // 批注：在途费用页要展示「费用项 / 支出油卡」两行，mock 里补上名称
        categoryName: MOCK_COST_CATEGORIES.find(item => item.categoryId === form.categoryId)?.categoryName,
        oilCardId: form.oilCardId,
        amount: form.amount,
        attachment: clone(form.attachment ?? []),
        remark: form.remark,
        auditStatus: FLOW_AUDIT_STATUS.WAIT,
        createTime: form.createTime ?? new Date().toLocaleString('zh-CN', { hour12: false }),
      })
      return undefined
    },
    real,
  )
}

/**
 * 车辆名称列表（费用表单里「暂无运单直接上报」时选车）。
 *
 * 按 C8 规范走 `data-selection/query-vehicle`（后端只给 id + 名称，
 * 没有部门/车队/司机等字段；需要更多再让后端补）。
 */
export function fetchVehicleNameList(params: { keyword?: string, pageNum?: number, pageSize?: number } = {}): Promise<DataSelectionNameDTO[]> {
  const pageNum = params.pageNum ?? 1
  const pageSize = params.pageSize ?? 50
  return callApi(
    () => clone(MOCK_VEHICLE_NAMES),
    async () => {
      const res = await commonGet<BackendPage<DataSelectionNameDTO>>(
        'vehicleNames',
        { ...toPageQuery({ pageNum, pageSize }), ...(params.keyword ? { keyword: params.keyword } : {}) },
        exactIntegerResponse,
      )
      return toPageResult(unwrap(res), row => row).list
    },
  )
}
