import type { EntityRecord, SelectOption } from '@/composables/useSelectOptions'

/** 实体选择器属性模型 */
export interface EntitySelectProps {
  /** 绑定值，单选为值，多选为值数组 */
  modelValue?: any
  /** 值字段名，默认 id */
  valueKey?: string
  /** 显示字段名，默认 name */
  labelKey?: string
  /** 是否多选 */
  multiple?: boolean
  /** 静态选项，与 loadOptions 二选一 */
  options?: EntityRecord[]
  /** 异步数据源 */
  loadOptions?: (params?: Record<string, any>) => Promise<EntityRecord[]> | EntityRecord[]
  /** 联动参数，变化时自动重查 */
  params?: Record<string, any>
  /** 是否远程搜索 */
  remote?: boolean
  /** 远程搜索参数名，默认 keyword */
  searchKey?: string
  /** 是否可清空，默认 true */
  clearable?: boolean
  /** 是否可本地筛选（静态选项较多时开启） */
  filterable?: boolean
  /** 是否禁用 */
  disabled?: boolean
  /** 占位文本 */
  placeholder?: string
  /** 组件宽度，默认 100% */
  width?: string
  /** 组件尺寸 */
  size?: 'large' | 'default' | 'small'
  /** 无值时是否自动选中第一项，默认关闭 */
  defaultFirst?: boolean
  /** 远程搜索防抖时间，默认 300ms */
  debounce?: number
}

/** 实体选择器事件 */
export interface EntitySelectEmits {
  /** 值变化 */
  (event: 'update:modelValue', value: any): void
  /** 值变化，同时回传选中对象，便于业务直接取用 */
  (event: 'change', value: any, rows: EntityRecord | EntityRecord[] | null): void
  /** 选项加载完成 */
  (event: 'loaded', options: SelectOption[]): void
}
