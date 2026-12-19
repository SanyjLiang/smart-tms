import type { MyTableAttr, MyTableColumn, PageDTO } from '@/components/mytable/type'
import type { MyFormItemAttr } from '@/components/myform/type'

/** 实体选择弹窗属性模型 */
export interface EntityPickerProps {
  /** 绑定值，单选为值，多选为值数组 */
  modelValue?: any
  /** 是否多选，默认 true */
  multiple?: boolean
  /** 行唯一键，默认 id */
  rowKey?: string
  /** 已选值的显示字段，默认 name */
  labelKey?: string
  /** 表格列配置 */
  columns?: MyTableColumn[]
  /** 查询方法，返回统一分页结构 */
  loadData?: (query: Record<string, any>) => Promise<PageDTO<any>> | PageDTO<any>
  /** 默认查询条件 */
  defaultQuery?: Record<string, any>
  /** 搜索字段配置，复用 MySearch */
  searchItems?: MyFormItemAttr[]
  /** 弹窗标题 */
  title?: string
  /** 弹窗宽度，默认 70vw */
  width?: string
  /** 每页条数，默认 10 */
  pageSize?: number
  /** 确认按钮文字 */
  confirmText?: string
  /** 取消按钮文字 */
  cancelText?: string
  /** 最多可选数量，0 表示不限制 */
  max?: number
  /** 初始已选对象，用于回显显示文本 */
  initialRows?: Record<string, any>[]
  /** 表格附加属性 */
  tableAttr?: MyTableAttr
}

/** 实体选择弹窗事件 */
export interface EntityPickerEmits {
  /** 值变化 */
  (event: 'update:modelValue', value: any): void
  /** 确认选择，返回主键与完整行数据 */
  (event: 'confirm', ids: any[], rows: Record<string, any>[]): void
  /** 取消选择 */
  (event: 'cancel'): void
}
