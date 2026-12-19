import { computed, ref, toValue, watch, type MaybeRefOrGetter } from 'vue'
import { useCommonStore } from '@/stores/common'
import type { DictItem } from '@/apis/common/type'
import type { SelectOption } from './useSelectOptions'

/** useDictOptions 参数 */
export interface UseDictOptionsOptions {
  /** 字典编码 */
  code?: MaybeRefOrGetter<string | undefined>
  /** 直接给定的字典项，传入后不再请求后端 */
  items?: MaybeRefOrGetter<DictItem[] | undefined>
  /** 使用字典项的哪个字段作为值，默认 id */
  valueKey?: 'id' | 'code'
  /** 是否挂载即加载，默认 true */
  immediate?: boolean
}

/**
 * 字典选项加载逻辑
 * 统一处理：字典编码切换重查、结果缓存（由 common store 承担）、本地字典项优先
 */
export function useDictOptions(opts: UseDictOptionsOptions = {}) {
  const commonStore = useCommonStore()
  const loading = ref(false)
  const error = ref<Error | null>(null)

  /** 当前字典项 */
  const dictItems = computed<DictItem[]>(() => {
    const local = toValue(opts.items)
    if (local && local.length) return local
    const code = toValue(opts.code)
    if (!code) return []
    return commonStore.getDicts(code)?.items ?? []
  })

  /** 统一选项结构 */
  const options = computed<SelectOption[]>(() => {
    const key = opts.valueKey ?? 'id'
    return dictItems.value.map((item) => ({
      value: (item as any)[key] ?? item.id,
      label: item.label,
      raw: item as unknown as Record<string, any>
    }))
  })

  /**
   * 加载字典数据
   * @param force 是否强制刷新
   */
  async function load(force = false) {
    const local = toValue(opts.items)
    if (local && local.length) return options.value
    const code = toValue(opts.code)
    if (!code) return options.value
    loading.value = true
    error.value = null
    try {
      await commonStore.loadDict(code, force)
    } catch (err) {
      error.value = err as Error
    } finally {
      loading.value = false
    }
    return options.value
  }

  if (opts.immediate !== false) {
    // 编码变化时重新加载；本地字典项存在时无需请求
    watch(
      () => toValue(opts.code),
      () => load(),
      { immediate: true }
    )
  }

  return { options, dictItems, loading, error, load }
}
