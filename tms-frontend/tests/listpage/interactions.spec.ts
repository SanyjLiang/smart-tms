import { afterEach, beforeAll, describe, expect, it, vi } from 'vitest'
import { mount, flushPromises, enableAutoUnmount } from '@vue/test-utils'
import ElementPlus, { ElPagination, ElSelect } from 'element-plus'
import { nextTick } from 'vue'
import ListPage from '@/components/listpage/ListPage.vue'
import Example from '@/views/sample/listpage/Index.vue'
import TableColumnSettings from '@/components/listpage/TableColumnSettings.vue'
import StatusTabs from '@/components/listpage/StatusTabs.vue'
import { queryExample, scenarios, type ExampleRow } from '@/views/sample/listpage/scenarios'
import type { ListQuery } from '@/components/listpage/type'

enableAutoUnmount(afterEach)
beforeAll(() => {
  vi.stubGlobal(
    'ResizeObserver',
    class {
      observe() {}
      unobserve() {}
      disconnect() {}
    }
  )
})
const global = { plugins: [ElementPlus], stubs: { IconArrowUpBold: true, IconArrowDownBold: true } }
const pause = async () => {
  await flushPromises()
  await nextTick()
  await flushPromises()
}
function mountList() {
  const s = scenarios[0]!
  const load = vi.fn(async (q: ListQuery<{ keyword: string }>) => queryExample(s, q))
  const view = mount(ListPage<ExampleRow, { keyword: string }>, {
    global,
    props: {
      tableId: 'test',
      title: s.title,
      rowKey: 'id',
      columns: s.columns,
      fields: s.fields,
      selectable: true,
      defaults: () => ({ keyword: '' }),
      load
    }
  })
  return { view, load }
}
describe('实际 Element Plus 组件交互', () => {
  it('翻页、修改每页条数、搜索与重置分别只发一次请求', async () => {
    const { view, load } = mountList()
    await pause()
    expect(load).toHaveBeenCalledTimes(1)
    await view.get('.btn-next').trigger('click')
    await pause()
    expect(load).toHaveBeenCalledTimes(2)
    expect(load.mock.lastCall![0].pageIndex).toBe(2)
    const sizeSelect = view.getComponent(ElPagination).getComponent(ElSelect)
    sizeSelect.vm.$emit('update:modelValue', 20)
    sizeSelect.vm.$emit('change', 20)
    await pause()
    expect(load).toHaveBeenCalledTimes(3)
    expect(load.mock.lastCall![0]).toMatchObject({ pageSize: 20, pageIndex: 1 })
    await view.get('.bar-body input').setValue('HZ1007')
    await view
      .findAll('button')
      .find((b) => b.text() === '查询')!
      .trigger('click')
    await pause()
    expect(load).toHaveBeenCalledTimes(4)
    expect(view.findAll('.el-table__body tbody tr')).toHaveLength(1)
    await view
      .findAll('button')
      .find((b) => b.text() === '重置')!
      .trigger('click')
    await pause()
    expect(load).toHaveBeenCalledTimes(5)
    expect(load.mock.lastCall![0].filters.keyword).toBe('')
  })
  it('跨页取消选择后再翻回不会重新出现', async () => {
    const { view } = mountList()
    await pause()
    const ids = () => {
      const events = view.emitted<[ExampleRow[]]>('selection-change') ?? []
      return events[events.length - 1]?.[0].map((r) => r.id) ?? []
    }
    await view.get('.el-table__body input[type=checkbox]').setValue(true)
    await pause()
    await view.get('.btn-next').trigger('click')
    await pause()
    await view.get('.el-table__body input[type=checkbox]').setValue(true)
    await pause()
    expect(ids()).toEqual([1, 16])
    await view.get('.btn-prev').trigger('click')
    await pause()
    await view.get('.el-table__body input[type=checkbox]').setValue(false)
    await pause()
    await view.get('.btn-next').trigger('click')
    await pause()
    expect(ids()).toEqual([16])
  })
  it('主动刷新后不再向操作栏提供已经删除的选中记录', async () => {
    const { view, load } = mountList()
    await pause()
    await view.get('.el-table__body input[type=checkbox]').setValue(true)
    await pause()
    const selections = () => view.emitted<[ExampleRow[]]>('selection-change') ?? []
    expect(
      selections()
        .slice(-1)[0]?.[0]
        .map((r) => r.id)
    ).toEqual([1])
    load.mockResolvedValueOnce({ rows: [], total: 0 })
    await view.get('button[aria-label="刷新"]').trigger('click')
    await pause()
    expect(view.findAll('.el-table__body tbody tr')).toHaveLength(0)
    expect(selections().slice(-1)[0]?.[0]).toEqual([])
  })
  it('隐藏已筛选的列只查询一次，保留其他列条件', async () => {
    const { view, load } = mountList()
    await pause()
    for (const [label, value] of [
      ['货主编号', 'HZ1007'],
      ['货主名称', '远帆物流']
    ] as const) {
      const field = view.get('input[aria-label="' + label + '表头筛选"]')
      await field.setValue(value)
      await field.trigger('keyup.enter')
      await pause()
    }
    const before = load.mock.calls.length
    view.getComponent(TableColumnSettings).vm.$emit('toggle', 'code')
    await pause()
    expect(view.find('input[aria-label="货主编号表头筛选"]').exists()).toBe(false)
    expect(load).toHaveBeenCalledTimes(before + 1)
    expect(load.mock.lastCall![0]).toMatchObject({ headers: { name: '远帆物流' }, pageIndex: 1 })
    expect(load.mock.lastCall![0].headers).not.toHaveProperty('code')
    expect(view.get('.el-pagination__total').text()).toContain('12')
  })
  it('相同条件再次回车时保留勾选，不重复请求', async () => {
    const { view, load } = mountList()
    await pause()
    const field = view.get('input[aria-label="货主编号表头筛选"]')
    await field.setValue('HZ1007')
    await field.trigger('keyup.enter')
    await pause()
    const checkbox = view.get<HTMLInputElement>('.el-table__body input[type=checkbox]')
    await checkbox.setValue(true)
    await pause()
    const before = load.mock.calls.length
    await field.trigger('keyup.enter')
    await pause()
    expect(load).toHaveBeenCalledTimes(before)
    expect(checkbox.element.checked).toBe(true)
  })
  it('四个场景共用页面，油卡页签可筛选，报表无分页并显示全量合计', async () => {
    const view = mount(Example, { global })
    await pause()
    const radios = view.findAll('input[type=radio]')
    await radios[1]!.setValue(true)
    await pause()
    expect(view.text()).toContain('粤B·12001')
    await radios[2]!.setValue(true)
    await pause()
    await view.getComponent(StatusTabs).get('[role=tab]:last-child').trigger('click')
    await pause()
    expect(view.get('.el-pagination__total').text()).toContain('16')
    await radios[3]!.setValue(true)
    await pause()
    expect(view.findComponent(ElPagination).exists()).toBe(false)
    expect(view.text()).toContain('新增客户合计：234')
    await view.get('[aria-label="新增客户数最小值"]').setValue('30')
    await view.get('.bounds').trigger('submit')
    await pause()
    expect(view.findAll('.el-table__body tbody tr')).toHaveLength(3)
    expect(view.text()).toContain('新增客户合计：99')
  })
})
