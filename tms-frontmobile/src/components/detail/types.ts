/** 详情区块通用类型 */

/** 单个字段定义（供 DetailFieldList 使用） */
export interface DetailField {
  label: string
  value?: string | number | null
  /** 跨列（2 列布局时占满一行） */
  span?: number
  /** 是否可复制 */
  copyable?: boolean
  /** 值前缀，如金额符号 */
  prefix?: string
}
