// src/composables/useMobileListPage.ts
import type { Ref } from 'vue'
import type { PageQuery, PageResult } from '@/types/mobile'

export type LoadMoreState = 'loading' | 'error' | 'finished'

export interface UseMobileListPageOptions<T> {
  /** 数据源：入参已合并 pageIndex/pageSize，出参必须是 { rows, total } */
  fetcher: (query: PageQuery) => Promise<PageResult<T>>
  pageSize?: number
  /** 是否在 setup 阶段立即请求第一页，默认 true */
  immediate?: boolean
  /** 额外查询条件（状态页签、关键词），每次请求前读取最新值 */
  params?: () => Record<string, unknown>
  /** 行数据二次加工，例如脱敏、状态转 label */
  transform?: (rows: T[]) => T[]
  /** 行唯一键：加载更多时用于去重（后端偶发重复返回同一条） */
  keyOf?: (row: T) => string | number
  /** 是否自动绑定 onReachBottom，默认 true */
  reachBottom?: boolean
  /** 是否启用下拉刷新（需要页面 definePage 里开启 enablePullDownRefresh） */
  pullDownRefresh?: boolean
  onError?: (error: Error) => void
}

export function useMobileListPage<T>(options: UseMobileListPageOptions<T>) {
  const pageSize = options.pageSize ?? 10
  const rows = ref([]) as Ref<T[]>
  const total = ref(0)
  const pageIndex = ref(1)
  const loading = ref(false)
  const loadingMore = ref(false)
  const finished = ref(false)
  const initialized = ref(false)
  const error = ref('')
  /** 原地刷新中（不显示骨架屏、不改分页，页面可据此决定要不要提示「更新中」） */
  const refreshing = ref(false)

  /** 最近一次失败发生在「首屏/刷新」还是「加载更多」，决定重试是重查还是续查 */
  let lastFailedMode: 'replace' | 'append' = 'replace'
  /**
   * 批注：竞态令牌。
   * 用户连续切换状态页签时会有多个请求在飞，只接受最后一次的结果，
   * 否则可能出现「切到运输中，先返回的全部列表把运输中数据覆盖」的经典 bug。
   */
  let seq = 0

  const count = computed(() => rows.value.length)

  const isEmpty = computed(
    () => initialized.value && !loading.value && !loadingMore.value && !error.value && rows.value.length === 0,
  )

  const hasMore = computed(() => !finished.value && rows.value.length < total.value)

  /** 直接喂给 <wd-loadmore :state="state" /> */
  const state = computed<LoadMoreState | undefined>(() => {
    if (loading.value || loadingMore.value)
      return 'loading'
    if (error.value)
      return 'error'
    if (finished.value)
      return 'finished'
    return undefined
  })

  function mergeRows(current: T[], incoming: T[]): T[] {
    if (!options.keyOf)
      return [...current, ...incoming]
    const keyOf = options.keyOf
    const seen = new Set(current.map(keyOf))
    return [...current, ...incoming.filter(row => !seen.has(keyOf(row)))]
  }

  async function request(targetPage: number, mode: 'replace' | 'append', size = pageSize, silent = false): Promise<boolean> {
    const token = ++seq
    error.value = ''
    if (!silent) {
      if (mode === 'replace')
        loading.value = true
      else loadingMore.value = true
    }

    try {
      const result = await options.fetcher({
        ...(options.params?.() ?? {}),
        pageIndex: targetPage,
        pageSize: size,
      } as PageQuery)

      // 批注：过期响应直接丢弃，连 loading 都不动（它属于更晚的那次请求）。
      if (token !== seq)
        return false

      const raw = Array.isArray(result?.rows) ? result.rows : []
      const list = options.transform ? options.transform(raw) : raw
      const serverTotal = Number(result?.total ?? 0)

      total.value = Number.isFinite(serverTotal) && serverTotal > 0 ? serverTotal : Math.max(total.value, rows.value.length + list.length)
      rows.value = mode === 'replace' ? list : mergeRows(rows.value, list)
      pageIndex.value = targetPage
      initialized.value = true

      /**
       * 批注：三个结束条件任一成立即「没有更多」。
       * 1) 不满一页；2) 已拿到 total 条；3) 后端本页返回 0 条。
       */
      finished.value = list.length < size || (total.value > 0 && rows.value.length >= total.value) || list.length === 0
      return true
    }
    catch (err) {
      if (token !== seq)
        return false
      const message = (err as Error)?.message || '加载失败'
      error.value = message
      lastFailedMode = mode
      options.onError?.(err as Error)
      return false
    }
    finally {
      if (token === seq) {
        if (!silent) {
          loading.value = false
          loadingMore.value = false
        }
      }
      // 批注：下拉刷新必须在 finally 里关闭，否则异常时下拉动画会一直转。
      if (options.pullDownRefresh) {
        try {
          uni.stopPullDownRefresh()
        }
        catch {
          // 非下拉刷新触发的请求，忽略即可
        }
      }
    }
  }

  /** 查询/切换筛选：从第 1 页重新加载，保留旧数据直到新数据返回，避免列表闪烁 */
  async function search() {
    finished.value = false
    await request(1, 'replace')
  }

  async function refresh() {
    await search()
  }

  /**
   * 原地刷新「已加载的第 1..pageIndex 页」，页码与滚动位置都不动。
   *
   * 批注：用于「从详情/凭证页返回后只有个别记录变了」的场景。
   * 做法是一次把已加载的页合并成一个请求（pageSize × 页数），
   * 拿回来整段替换 —— 不新增页、不重置分页，用户原来的浏览位置保持不变。
   * 请求失败时保留旧数据（error 置上，页面可提示「刷新失败，稍后重试」）。
   */
  async function refreshLoaded(): Promise<boolean> {
    const pages = Math.max(1, pageIndex.value)
    // 批注：一次拉「已加载页数 × 每页条数」，页数太多时不合并（避免一次请求上百条），
    // 退回重查第 1 页；正常列表（1~3 页）不会走到这里。
    if (pages > 10) {
      await search()
      return true
    }
    refreshing.value = true
    try {
      const ok = await request(1, 'replace', pageSize * pages, true)
      // 批注：request 成功会把 pageIndex 写成 1，这里恢复成刷新前的位置，loadMore 才能接着往下翻
      if (ok)
        pageIndex.value = pages
      return ok
    }
    finally {
      refreshing.value = false
    }
  }

  async function loadMore() {
    if (loading.value || loadingMore.value || finished.value || error.value)
      return
    await request(pageIndex.value + 1, 'append')
  }

  /** 失败重试：首屏失败重查第 1 页，加载更多失败续查下一页 */
  async function retry() {
    if (lastFailedMode === 'append') {
      await request(pageIndex.value + 1, 'append')
      return
    }
    await search()
  }

  /** 查询条件变化时调用：清空错误与结束标记，但不清空 rows（由随后的 search 覆盖） */
  function reset() {
    error.value = ''
    finished.value = false
  }

  /**
   * 删除后回退：
   * 批注：删掉最后一条时当前页会变空，必须回退一页重新查询，
   * 否则页面出现「空白 + 没有更多」的假死状态（验收项「删除后空页回退」）。
   */
  async function remove(predicate: (row: T) => boolean) {
    const next = rows.value.filter(row => !predicate(row))
    const removed = rows.value.length - next.length
    if (!removed)
      return

    rows.value = next
    total.value = Math.max(0, total.value - removed)

    if (next.length === 0 && pageIndex.value > 1) {
      finished.value = false
      await request(pageIndex.value - 1, 'replace')
      return
    }
    if (next.length < pageSize && !finished.value) {
      await loadMore()
    }
  }

  if (options.immediate !== false) {
    void search()
  }

  // 批注：composable 只能在 setup 期间调用，所以这里注册页面生命周期是安全的。
  if (options.reachBottom !== false) {
    onReachBottom(() => {
      void loadMore()
    })
  }

  if (options.pullDownRefresh) {
    onPullDownRefresh(() => {
      void refresh()
    })
  }

  return {
    rows,
    total,
    count,
    pageIndex,
    pageSize,
    loading,
    loadingMore,
    finished,
    initialized,
    error,
    refreshing,
    isEmpty,
    hasMore,
    state,
    search,
    refresh,
    refreshLoaded,
    loadMore,
    retry,
    reset,
    remove,
  }
}
