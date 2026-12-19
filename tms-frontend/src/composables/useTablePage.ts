import { computed, getCurrentScope, onScopeDispose, ref, shallowRef, toRaw } from 'vue'
import type { ListQuery, LoadList, StatusValue, HeaderValue } from '@/components/listpage/type'

/** 草稿只在点击查询时生效；翻页、刷新和重试使用上一次提交的条件。 */
export function useTablePage<Q extends Record<string, unknown>, R>(
  defaults: () => Q,
  load: LoadList<Q, R>,
  paginated = true,
  initialSize = 10,
  defaultStatus?: StatusValue
) {
  const copy = (value: Q) => structuredClone(toRaw(value))
  const draft = ref<Q>(copy(defaults()))
  let applied = copy(defaults())
  const headers = shallowRef<ListQuery<Q>['headers']>({})
  const status = ref<StatusValue | undefined>(defaultStatus)
  const pageIndex = ref(1),
    pageSize = ref(initialSize)
  const rows = shallowRef<R[]>([]),
    total = ref(0)
  const loading = ref(false),
    error = ref('')
  let revision = 0
  if (getCurrentScope())
    onScopeDispose(() => {
      revision++
    })

  async function refresh() {
    const id = ++revision
    loading.value = true
    error.value = ''
    try {
      // 删除最后一页的末条后回退到实际末页，再取一次对应数据。
      while (id === revision) {
        const result = await load({
          filters: copy(applied),
          headers: { ...headers.value },
          status: status.value,
          ...(paginated ? { pageIndex: pageIndex.value, pageSize: pageSize.value } : {})
        })
        if (id !== revision) return
        const last = Math.max(1, Math.ceil(result.total / pageSize.value))
        if (paginated && pageIndex.value > last) {
          pageIndex.value = last
          continue
        }
        rows.value = result.rows
        total.value = result.total
        return
      }
    } catch (cause) {
      if (id === revision) {
        rows.value = []
        // 保留分页总数，避免分页器自动跳页并掩盖错误。
        error.value = cause instanceof Error && cause.message ? cause.message : '列表加载失败'
      }
    } finally {
      if (id === revision) loading.value = false
    }
  }
  function fromFirst() {
    pageIndex.value = 1
    return refresh()
  }
  function search() {
    applied = copy(draft.value as Q)
    return fromFirst()
  }
  function reset() {
    draft.value = copy(defaults())
    headers.value = {}
    status.value = defaultStatus
    return search()
  }
  function retainHeaders(keys: string[]) {
    const allowed = new Set(keys)
    const active = Object.entries(headers.value)
    const keep = active.filter(([key]) => allowed.has(key))
    if (active.length === keep.length) return
    headers.value = Object.fromEntries(keep)
    return fromFirst()
  }
  function setHeader(key: string, value: HeaderValue | undefined) {
    const next = { ...headers.value }
    if (value === undefined || value === '') delete next[key]
    else next[key] = value
    const prev = headers.value[key],
      current = next[key]
    const sameBounds =
      typeof prev === 'object' &&
      typeof current === 'object' &&
      !Array.isArray(prev) &&
      !Array.isArray(current) &&
      prev.min === current.min &&
      prev.max === current.max
    if (prev === current || sameBounds) return
    headers.value = next
    return fromFirst()
  }
  function setStatus(value: StatusValue) {
    if (status.value === value) return
    status.value = value
    return fromFirst()
  }
  function paginate(next: { pageIndex: number; pageSize: number }) {
    if (!paginated) return
    const index = next.pageSize === pageSize.value ? next.pageIndex : 1
    if (index === pageIndex.value && next.pageSize === pageSize.value) return
    pageSize.value = next.pageSize
    pageIndex.value = index
    return refresh()
  }
  const page = computed(() => ({
    pageIndex: pageIndex.value,
    pageSize: pageSize.value,
    total: total.value,
    rows: rows.value
  }))
  return {
    draft,
    headers,
    status,
    page,
    loading,
    error,
    search,
    reset,
    refresh,
    paginate,
    setStatus,
    retainHeaders,
    setHeader
  }
}
