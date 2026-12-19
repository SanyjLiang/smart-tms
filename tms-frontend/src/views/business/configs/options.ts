import { USE_REAL_API } from '@/config/env'
import { createLocalTable } from '@/utils/local-store'
import { fleetTable } from '@/views/fleet/fleet-data'
import { listCostItems } from '@/apis/business-material'
import { COST_CATEGORY_OPTIONS, COST_TYPE_OPTIONS, costItemSeed } from './base-data'

/**
 * 基础资料 → 业务表单的选项来源
 *
 * 车队管理、费用项目这类「字典型」数据，最终要喂给调度/费用/订单等表单做下拉选项。
 * 这里把「读表 → 转 options」收敛成函数，业务表单直接引用即可，不用关心数据从哪来。
 *
 * 两种数据源（由 `USE_REAL_API` 决定，和费用项目页保持一致）：
 * - 真实接口：`loadCostItemOptions()` 拉一次 `/cost-item/query-list` 缓存起来，
 *   `getCostItemOptions()` 同步读缓存（下拉渲染是同步的，不能 await）
 * - 本地模式：读 localStorage 里的示例数据
 *
 * 页面内新增费用项目后要让下拉跟着变，调用一次 `loadCostItemOptions({ force: true })` 即可。
 */

/** 是否走真实接口 */
const REAL = USE_REAL_API

/** 与费用项目页共用的存储键（同 key 即同表） */
const costItemTable = createLocalTable<Record<string, any>>('tms:cost-item:v1', costItemSeed)

export interface CostItemOption {
  label: string
  value: string
  type?: number
  category?: number
}

/** 真实接口缓存（null 表示还没拉过） */
let remoteCostItems: CostItemOption[] | null = null
let loading: Promise<void> | null = null

/** 费用项目选项（仅启用状态，按 seq 升序） */
export function getCostItemOptions(): CostItemOption[] {
  if (REAL) return remoteCostItems ?? []
  return costItemTable
    .all()
    .filter((row) => Number(row.status ?? 1) === 1)
    .sort((a, b) => Number(a.seq ?? 0) - Number(b.seq ?? 0))
    .map((row) => ({
      label: String(row.name ?? ''),
      value: String(row.costItemId ?? ''),
      type: row.type,
      category: row.category
    }))
}

/**
 * 拉取真实费用项目（失败静默，保持上一次缓存）
 *
 * @param options.force 传 true 时忽略缓存重新拉（新增/删除后刷新用）
 */
export function loadCostItemOptions(options?: { force?: boolean }): Promise<void> {
  if (!REAL) return Promise.resolve()
  if (options?.force) {
    remoteCostItems = null
    loading = null
  }
  if (remoteCostItems) return Promise.resolve()
  if (!loading) {
    loading = (async () => {
      /*
       * 后端 pageSize 上限 100，超出直接报「[pageSize]每页条数不能超过100」，
       * 所以按 100 一页循环拉，最多拉 10 页（1000 条足够做下拉）。
       */
      const collected: Array<CostItemOption & { seq: number }> = []
      for (let pageIndex = 1; pageIndex <= 10; pageIndex += 1) {
        const page = await listCostItems({ pageIndex, pageSize: 100 })
        const rows = page.rows ?? []
        collected.push(
          ...rows.map((row) => ({
            label: String(row.name ?? ''),
            value: String(row.costItemId ?? ''),
            type: row.type,
            category: row.category,
            seq: Number(row.seq ?? 0)
          }))
        )
        if (!rows.length || collected.length >= (page.total ?? 0)) break
      }
      remoteCostItems = collected
        .sort((a, b) => a.seq - b.seq)
        .map(({ seq: _seq, ...option }) => option)
    })().catch(() => {
      loading = null
    })
  }
  return loading
}

/** 费用项目分类/类型选项（表单联动时用） */
export const getCostTypeOptions = () => COST_TYPE_OPTIONS
export const getCostCategoryOptions = () => COST_CATEGORY_OPTIONS

/** 车队选项（仅审核通过的车队） */
export function getFleetOptions() {
  return fleetTable
    .all()
    .filter((row) => Number(row.auditStatus) === 2)
    .map((row) => ({ label: row.fleetName, value: row.id, captainName: row.captainName }))
}
