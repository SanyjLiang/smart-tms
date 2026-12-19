import type { MyTableColumn } from '../mytable/type'

export type StatusValue = string | number
export interface StatusOption {
  value: StatusValue
  label: string
  color?: string
  count?: number
}

export interface NumberBounds {
  min?: number
  max?: number
}
/** 表头筛选值：文本 / 枚举 / 多选 / 数值区间 / 日期区间（[起, 止]） */
export type DateBounds = [string, string]
export type HeaderValue = string | number | NumberBounds | DateBounds | Array<string | number>

/** 远程下拉选项（表头筛选与查询表单共用） */
export interface FilterOption {
  value: string | number
  label: string
}

/**
 * 表头筛选器配置
 *
 * - text：文本包含，回车生效
 * - select：枚举等值
 * - multi-select：枚举多选
 * - entity：远程实体下拉（货主、司机、车辆、车队、柜型、人员等）
 * - month：月份（如业务时间）
 * - range：数值区间（重量、载重这类）
 * - daterange：日期区间（创建时间、到期时间这类）
 */
export type ColumnFilter =
  | { type: 'text' }
  | { type: 'select'; options: StatusOption[] }
  | { type: 'multi-select'; options: StatusOption[] }
  | {
      type: 'entity'
      /** 是否多选 */
      multiple?: boolean
      /** 占位文案，默认“全部” */
      placeholder?: string
      /** 选项数据源 */
      loadOptions: () => Promise<FilterOption[]>
    }
  | { type: 'month' }
  | { type: 'range' }
  | { type: 'daterange' }

export interface ListColumn extends MyTableColumn {
  filter?: ColumnFilter
}

export interface ListQuery<Q> {
  filters: Q
  headers: Record<string, HeaderValue>
  status?: StatusValue
  // 无分页报表不传分页参数。
  pageIndex?: number
  pageSize?: number
}
export type LoadList<Q, R> = (query: ListQuery<Q>) => Promise<{ rows: R[]; total: number }>
