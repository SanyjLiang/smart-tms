import { describe, expect, it, vi } from 'vitest'
import { effectScope, nextTick, ref } from 'vue'
import { useTablePage } from '@/composables/useTablePage'
import { useTableColumns } from '@/composables/useTableColumns'
import { scenarios, queryExample } from '@/views/sample/listpage/scenarios'
import type { ListColumn, ListQuery } from '@/components/listpage/type'

type Filters = { keyword: string }
function deferred<T>() {
  let resolve!: (value: T) => void
  let reject!: (reason: Error) => void
  const promise = new Promise<T>((ok, fail) => {
    resolve = ok
    reject = fail
  })
  return { promise, resolve, reject }
}
const defaults = () => ({ keyword: '' })
const blank = () => ({ rows: [] as string[], total: 46 })
describe('列表公共查询', () => {
  it('翻页只加载一次，未提交的条件不参与翻页；查询和重置都回到首页', async () => {
    const load = vi.fn(async (_q: ListQuery<Filters>) => blank())
    const p = useTablePage(defaults, load)
    p.draft.value.keyword = '广州'
    await p.paginate({ pageIndex: 3, pageSize: 10 })
    await p.paginate({ pageIndex: 3, pageSize: 10 })
    expect(load).toHaveBeenCalledTimes(1)
    expect(load.mock.calls[0]![0]).toMatchObject({ pageIndex: 3, filters: { keyword: '' } })
    await p.search()
    expect(load.mock.lastCall![0]).toMatchObject({ pageIndex: 1, filters: { keyword: '广州' } })
    await p.setHeader('code', 'HZ')
    await p.setStatus('active')
    await p.paginate({ pageIndex: 2, pageSize: 10 })
    await p.paginate({ pageIndex: 2, pageSize: 20 })
    expect(load.mock.lastCall![0]).toMatchObject({ pageIndex: 1, pageSize: 20 })
    await p.reset()
    expect(load.mock.lastCall![0]).toMatchObject({
      pageIndex: 1,
      filters: defaults(),
      headers: {},
      status: undefined
    })
  })
  it('旧请求的成功和失败都不会覆盖新结果，也不提前结束加载', async () => {
    const first = deferred<ReturnType<typeof blank>>()
    const second = deferred<ReturnType<typeof blank>>()
    const third = deferred<ReturnType<typeof blank>>()
    const load = vi
      .fn()
      .mockReturnValueOnce(first.promise)
      .mockReturnValueOnce(second.promise)
      .mockReturnValueOnce(third.promise)
    const p = useTablePage(defaults, load)
    const a = p.refresh(),
      b = p.search(),
      c = p.search()
    first.resolve({ rows: ['旧'], total: 1 })
    await a
    expect(p.loading.value).toBe(true)
    third.resolve({ rows: ['新'], total: 1 })
    await c
    second.reject(new Error('旧错误'))
    await b
    expect(p.page.value.rows).toEqual(['新'])
    expect(p.error.value).toBe('')
  })
  it('删除末页最后一条时回退，失败后用原条件重试', async () => {
    const load = vi.fn(async (_q: ListQuery<Filters>) => ({ rows: ['保留记录'], total: 10 }))
    const p = useTablePage(defaults, load)
    await p.paginate({ pageIndex: 2, pageSize: 10 })
    expect(load.mock.calls.map(([q]) => q.pageIndex)).toEqual([2, 1])
    load.mockRejectedValueOnce(new Error('网络异常'))
    await p.setHeader('code', 'A')
    expect(p.error.value).toBe('网络异常')
    await p.refresh()
    expect(load.mock.lastCall![0].headers).toEqual({ code: 'A' })
    expect(p.error.value).toBe('')
  })
})
describe('四个业务场景', () => {
  for (const scene of scenarios)
    it(scene.title, async () => {
      const load = vi.fn(async (q: ListQuery<Filters>) => queryExample(scene, q))
      const p = useTablePage(defaults, load, scene.paginated, 10, scene.tabs?.[0]?.value)
      await p.refresh()
      expect(p.page.value.rows).toHaveLength(scene.paginated ? 10 : 12)
      if (!scene.paginated) {
        expect(load.mock.lastCall![0]).not.toHaveProperty('pageSize')
        await p.paginate({ pageIndex: 2, pageSize: 10 })
        expect(load).toHaveBeenCalledTimes(1)
        expect(p.page.value.rows.reduce((sum, r) => sum + r.amount, 0)).toBe(234)
      } else if (scene.tabs) {
        await p.setStatus('1')
        expect(p.page.value.total).toBe(16)
        expect(p.page.value.rows.every((r) => r.status === '1')).toBe(true)
      } else {
        await p.paginate({ pageIndex: 2, pageSize: 10 })
        const code = p.page.value.rows[0]!.code
        await p.setHeader('code', code)
        expect(p.page.value.rows.map((r) => r.code)).toEqual([code])
        p.draft.value.keyword = '不存在'
        await p.search()
        expect(p.page.value.total).toBe(0)
      }
    })
})
it('列设置按用户和表格隔离，保留顺序并合并新增列', async () => {
  const columns = ref<ListColumn[]>(['a', 'b'].map((prop) => ({ prop, label: prop })))
  const user = ref('alice'),
    id = ref('vehicles')
  const scope = effectScope()
  const c = scope.run(() =>
    useTableColumns(
      () => columns.value,
      () => id.value,
      () => user.value
    )
  )!
  c.move('b', -1)
  c.toggle('a')
  c.toggle('b')
  expect(c.visible.value.map((v) => v.prop)).toEqual(['b'])
  columns.value.push({ prop: 'c', label: 'c' })
  await nextTick()
  expect(c.visible.value.map((v) => v.prop)).toEqual(['b', 'c'])
  user.value = 'bob'
  await nextTick()
  expect(c.visible.value).toHaveLength(3)
  user.value = 'alice'
  id.value = 'other'
  await nextTick()
  expect(c.visible.value).toHaveLength(3)
  id.value = 'vehicles'
  await nextTick()
  expect(c.visible.value.map((v) => v.prop)).toEqual(['b', 'c'])
  c.restore()
  expect(c.visible.value.map((v) => v.prop)).toEqual(['a', 'b', 'c'])
  scope.stop()
})

it('无用户标识时，新列按当前内存偏好合并；切换表格后不串用偏好', async () => {
  const columns = ref<ListColumn[]>(['a', 'b', 'c'].map((prop) => ({ prop, label: prop })))
  const id = ref('vehicles')
  const scope = effectScope()
  const c = scope.run(() =>
    useTableColumns(
      () => columns.value,
      () => id.value,
      () => undefined
    )
  )!
  try {
    c.move('b', -1)
    c.toggle('a')
    columns.value.push({ prop: 'd', label: 'd' })
    await nextTick()
    expect(c.visible.value.map((x) => x.prop)).toEqual(['b', 'c', 'd'])
    id.value = 'shippers'
    await nextTick()
    expect(c.visible.value.map((x) => x.prop)).toEqual(['a', 'b', 'c', 'd'])
  } finally {
    scope.stop()
  }
})
