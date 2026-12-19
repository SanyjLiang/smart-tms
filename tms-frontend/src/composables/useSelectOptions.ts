import { ref, shallowRef, watch } from 'vue'

/** 选择器统一选项结构 */
export interface SelectOption {
  /** 选项值 */
  value: any
  /** 显示文本 */
  label: string
  /** 是否禁用 */
  disabled?: boolean
  /** 原始数据，用于 change 事件回传完整对象 */
  raw?: Record<string, any>
}

/** 数据源返回的原始记录 */
export type EntityRecord = Record<string, any>

/**
 * 把后端记录或静态选项统一转换成 { value, label, raw }
 * @param list 原始数据
 * @param valueKey 值字段名
 * @param labelKey 显示字段名
 */
export function normalizeOptions(
  list: EntityRecord[] | undefined,
  valueKey = 'id',
  labelKey = 'name'
): SelectOption[] {
  if (!Array.isArray(list)) return []
  return list.map((item) => {
    // 已经是 { value, label } 结构时直接复用
    if (item && 'value' in item && 'label' in item && !(valueKey in item)) {
      return { value: item.value, label: String(item.label), disabled: item.disabled, raw: item.raw ?? item }
    }
    return {
      value: item?.[valueKey],
      label: String(item?.[labelKey] ?? item?.[valueKey] ?? ''),
      disabled: Boolean(item?.disabled),
      raw: item
    }
  })
}

/** useSelectOptions 参数 */
export interface UseSelectOptionsOptions {
  /** 值字段名 */
  valueKey?: string
  /** 显示字段名 */
  labelKey?: string
  /** 异步数据源 */
  loadOptions?: (params?: Record<string, any>) => Promise<EntityRecord[]> | EntityRecord[]
  /** 联动参数（getter，内部会监听其变化自动重查） */
  params?: () => Record<string, any> | undefined
  /** 是否挂载即加载，默认 true */
  immediate?: boolean
  /** 是否远程搜索模式，默认 false */
  remote?: boolean
  /** 远程搜索参数名，默认 keyword */
  searchKey?: string
}

/**
 * 选择器选项加载逻辑
 * 统一处理：静态选项 / 异步加载 / 联动参数变化重查 / 请求竞态 / 结果缓存
 */
export function useSelectOptions(opts: UseSelectOptionsOptions = {}) {
  const options = shallowRef<SelectOption[]>([])
  const loading = ref(false)
  const error = ref<Error | null>(null)

  /** 请求序号，用于丢弃过期响应 */
  let requestId = 0
  /** 已选项缓存，保证不在当前结果中的已选项也能正确回显 */
  const selectedCache = new Map<any, SelectOption>()
  /** 查询结果缓存 */
  const cache = new Map<string, SelectOption[]>()

  /** 生成缓存键：联动参数 + 关键字 */
  function buildKey(keyword = '') {
    const params = opts.params?.() ?? {}
    return JSON.stringify({ params, keyword })
  }

  /**
   * 加载选项
   * @param keyword 远程搜索关键字
   * @param force 是否跳过缓存
   */
  async function load(keyword = '', force = false) {
    // 没有数据源时使用静态选项
    if (!opts.loadOptions) return options.value

    const key = buildKey(keyword)
    if (!force && cache.has(key)) {
      options.value = cache.get(key) as SelectOption[]
      return options.value
    }

    const current = ++requestId
    loading.value = true
    error.value = null
    try {
      const query: Record<string, any> = { ...(opts.params?.() ?? {}) }
      if (keyword) query[opts.searchKey ?? 'keyword'] = keyword
      const raw = await opts.loadOptions(query)
      // 过期响应直接丢弃，避免快速输入时结果错乱
      if (current !== requestId) return options.value

      // 已选项合并进当前结果，避免回显丢失
      const normalized = mergeSelected(normalizeOptions(raw, opts.valueKey, opts.labelKey))
      cache.set(key, normalized)
      options.value = normalized
      return normalized
    } catch (err) {
      if (current === requestId) error.value = err as Error
      return options.value
    } finally {
      if (current === requestId) loading.value = false
    }
  }

  /**
   * 合并已选缓存
   * @param list 当前查询结果
   */
  function mergeSelected(list: SelectOption[]) {
    const exist = new Set(list.map((item) => item.value))
    const missing: SelectOption[] = []
    selectedCache.forEach((option, value) => {
      if (!exist.has(value)) missing.push(option)
    })
    return [...missing, ...list]
  }

  /**
   * 记录已选项（外部选择后调用），保证后续查询结果里仍能显示
   * @param values 已选值
   * @param rows 已选对象
   */
  function remember(values: any[], rows: EntityRecord[] = []) {
    const list = Array.isArray(values) ? values : [values]
    list.forEach((value, index) => {
      if (value === undefined || value === null || value === '') return
      const row = rows[index] ?? rows.find((item) => item?.[opts.valueKey ?? 'id'] === value)
      selectedCache.set(value, {
        value,
        label: String(row?.[opts.labelKey ?? 'name'] ?? selectedCache.get(value)?.label ?? value),
        raw: row
      })
    })
  }

  /**
   * 按值补全选项（用于编辑回显时，值已知但没有对应选项对象）
   * @param values 值或值数组
   */
  function ensure(values: any | any[]) {
    if (values === undefined || values === null || values === '') return
    const list = Array.isArray(values) ? values : [values]
    list.forEach((value) => {
      if (value === undefined || value === null || value === '') return
      if (!selectedCache.has(value) && !options.value.some((item) => item.value === value)) {
        selectedCache.set(value, { value, label: String(value) })
        options.value = mergeSelected(options.value)
      }
    })
  }

  /** 清空缓存并重新加载 */
  function refresh() {
    cache.clear()
    return load('', true)
  }

  // 联动参数变化时自动重查
  if (opts.params) {
    watch(
      () => opts.params?.() ?? {},
      () => {
        cache.clear()
        // 参数变化后旧选项可能失效，清掉已选缓存中的选项（值本身由业务决定是否清空）
        load()
      },
      { deep: true }
    )
  }

  return { options, loading, error, load, refresh, remember, ensure, selectedCache }
}
