import { beforeAll, beforeEach, afterEach, expect, it, vi } from 'vitest'
import { enableAutoUnmount, flushPromises, mount } from '@vue/test-utils'
import { createMemoryHistory, createRouter, RouterView } from 'vue-router'
import { createPinia } from 'pinia'
import ElementPlus from 'element-plus'
import orderRoutes from '@/router/main/order'
import waybillRoutes from '@/router/main/waybill'
import { useUserStore } from '@/stores/user'
import {
  defaultFilters,
  findOrder,
  remaining,
  loadOrders,
  dispatchOrder
} from '@/apis/order/order-store'
import { createOrder } from '@/apis/order'
import type { OrderAddDTO } from '@/apis/order/type'
import BaseInfoSection from '@/views/order/create/components/BaseInfoSection.vue'

enableAutoUnmount(afterEach)
beforeEach(() => localStorage.clear())
beforeAll(() => {
  vi.stubGlobal(
    'ResizeObserver',
    class {
      observe() {}
      unobserve() {}
      disconnect() {}
    }
  )
  Element.prototype.scrollIntoView ??= () => {}
})
const payload: OrderAddDTO = {
  shipperId: 1001,
  scheduleId: 2001,
  businessTypeCode: 1002996,
  splitTransportFlag: false,
  loadTime: '2026-12-02 08:00:00',
  unloadTime: '2026-12-03 17:00:00',
  singleTripReceiveAmount: 300,
  singleTripFreightAmount: 150,
  goodsList: [{ goodsName: '验收货物', goodsType: '0100', goodsQuantity: 8, goodsUnit: 30 }],
  pathList: [
    { type: 2, province: '330000', city: '330100', address: '发货仓' },
    { type: 3, province: '330000', city: '330200', address: '收货仓' }
  ]
}

async function start(path: string) {
  const router = createRouter({
    history: createMemoryHistory(),
    routes: [...orderRoutes, ...waybillRoutes]
  })
  const pinia = createPinia()
  const user = useUserStore(pinia)
  user.user = { id: 'dispatcher1', username: '调度一', userType: 'manager' }
  await router.push(path)
  const page = mount(RouterView, { global: { plugins: [pinia, router, ElementPlus] } })
  await flushPromises()
  const click = async (label: string) => {
    const button = page.findAll('button').find((b) => b.text() === label)!
    await button.trigger('click')
    await flushPromises()
  }
  return { page, router, click, user }
}
it('点击订单号往返详情保留状态页签和页码，单选、多选更新操作入口', async () => {
  const { router, page, click } = await start('/order/list?page=2&hideCancelled=0')
  const first = page.get('.el-table__body tbody tr a')
  const number = first.text()
  expect(page.get('.el-table__body').findAll('tr')).toHaveLength(5)
  expect(page.findAll('button').find((b) => b.text() === '编辑订单')!.element.disabled).toBe(true)
  await first.trigger('click')
  await vi.waitFor(() => expect(page.text()).toContain('货物明细'))
  expect(page.text()).toContain(number)
  await page.get('a').trigger('click')
  await vi.waitFor(() => expect(router.currentRoute.value.name).toBe('OrderList'))
  expect(router.currentRoute.value.query.page).toBe('2')
  await page.get('input[placeholder="请输入货主名称"]').setValue('易运')
  await page.get('form').trigger('submit')
  await vi.waitFor(() => expect(router.currentRoute.value.query.consignor).toBe('易运'))
  expect(router.currentRoute.value.query.page).toBeUndefined()
  const boxes = page.findAll('.el-table__body input[type=checkbox]')
  await boxes[0]!.setValue(true)
  expect(page.findAll('button').find((b) => b.text() === '编辑订单')!.element.disabled).toBe(false)
  await boxes[1]!.setValue(true)
  expect(page.findAll('button').find((b) => b.text() === '编辑订单')!.element.disabled).toBe(true)
  await click('重置')
  await page.get('#tab-70').trigger('click')
  await vi.waitFor(() => expect(page.get('.el-table__body').findAll('tr')).toHaveLength(3))
})
it('Cat 的表单保存、编辑同一订单，分配后进入 Change 的关联运单', async () => {
  const { router, page, click } = await start('/order/add')
  Object.assign(page.getComponent(BaseInfoSection).props('model'), structuredClone(payload))
  await click('保存')
  await vi.waitFor(() => expect(router.currentRoute.value.name).toBe('OrderList'))
  const first = page.get('.el-table__body tbody tr a')
  const number = first.text()
  await first.trigger('click')
  await vi.waitFor(() => expect(page.text()).toContain('货物明细'))
  const id = String(router.currentRoute.value.query.orderId)
  await click('编辑订单')
  await vi.waitFor(() => expect(page.findComponent(BaseInfoSection).exists()).toBe(true))
  const model = page.getComponent(BaseInfoSection).props('model')
  expect(model.goodsList[0]?.goodsName).toBe('验收货物')
  model.remark = '收货前联系'
  await click('保存')
  await vi.waitFor(() => expect(page.text()).toContain('收货前联系'))
  await click('分配司机')
  const dialog = document.querySelector('.el-dialog')!
  const set = (selector: string, value: string) => {
    const input = dialog.querySelector<HTMLInputElement>(selector)!
    input.value = value
    input.dispatchEvent(new Event('input', { bubbles: true }))
  }
  set('[placeholder="请输入司机姓名"]', '王师傅')
  set('[placeholder="请输入车牌号"]', '沪A12345')
  await flushPromises()
  const confirm = [...dialog.querySelectorAll('button')].find((b) =>
    b.textContent?.includes('确认分配')
  )!
  confirm.click()
  await vi.waitFor(() => expect(findOrder('dispatcher1', id)?.waybills).toHaveLength(1))
  const order = findOrder('dispatcher1', id)!
  expect(remaining(order, 0)).toBe(0)
  await vi.waitFor(() => expect(page.text()).toContain(order.waybills[0]!.id))
  const link = page.findAll('a').find((a) => a.text() === order.waybills[0]!.id)!
  await link.trigger('click')
  await vi.waitFor(() => expect(router.currentRoute.value.name).toBe('WaybillDetail'))
  await vi.waitFor(() => expect(page.text()).toContain('王师傅'))
  expect(page.text()).toContain(number)
  expect(page.text()).toContain('验收货物')
  expect(findOrder('other', id)).toBeUndefined()
})
it('取消订单后刷新状态，不再允许调度', async () => {
  const { router, page, click } = await start('/order/list')
  const id = String(await createOrder(payload))
  await router.push({ name: 'OrderDetail', query: { orderId: id } })
  await flushPromises()
  await click('取消订单')
  const confirm = [...document.querySelectorAll('button')].find(
    (b) => b.textContent?.trim() === '确定取消'
  )!
  confirm.click()
  await vi.waitFor(() => expect(page.text()).toContain('已取消'))
  await expect(dispatchOrder('dispatcher1', id, '司机', '车牌', 0, 1)).rejects.toThrow()
  expect(
    loadOrders('dispatcher1', { filters: defaultFilters(), headers: {} }).rows.some(
      (o) => o.orderId === id
    )
  ).toBe(false)
})
it('损坏的本机记录不影响查询，旧版订单仍可打开', () => {
  const prefix = 'tms:orders:review:'
  localStorage.setItem(
    prefix + 'old',
    JSON.stringify({
      orderNo: 'old',
      consignor: '验收货主',
      scheduleName: '张三',
      transportType: '普货运输',
      goodsName: '纸箱',
      placingLocation: '上海',
      unloadingLocation: '苏州',
      createdAt: 10,
      status: 50
    })
  )
  for (const [index, value] of ['{', 'null', '{}'].entries())
    localStorage.setItem(prefix + index, value)
  expect(findOrder('review', 'old')?.payload.pathList?.[0]?.address).toBe('上海')
  expect(
    loadOrders('review', { filters: { ...defaultFilters(), consignor: '验收货主' }, headers: {} })
      .total
  ).toBe(1)
  expect(localStorage.getItem(prefix + '0')).toBe('{')
})

it('部分调度后校验剩余数量，货物类型、销售和日期可以组合筛选', async () => {
  const { user } = await start('/order/list')
  const uid = user.user!.id
  const demo = loadOrders(uid, {
    filters: {
      ...defaultFilters(),
      salesName: '陈晨',
      goodsType: '0100',
      dates: ['2026-11-15', '2026-11-15']
    },
    headers: {}
  })
  expect(demo.total).toBe(1)
  const id = String(await createOrder(payload))
  await dispatchOrder(uid, id, '张师傅', '沪A12345', 0, 3.125)
  await expect(dispatchOrder(uid, id, '张师傅', '沪A12345', 0, 5)).rejects.toThrow()
  const updated = findOrder(uid, id)!
  expect(updated.waybills).toHaveLength(1)
  expect(remaining(updated, 0)).toBe(4.875)
})
