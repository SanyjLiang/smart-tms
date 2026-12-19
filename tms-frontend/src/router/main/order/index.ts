import type { RouteRecordRaw } from 'vue-router'

const form = () => import('@/views/order/OrderFormPage.vue')

export default [
  { path: '/order', redirect: '/order/list' },
  {
    path: '/order/list',
    name: 'OrderList',
    meta: { label: '订单列表' },
    component: () => import('@/views/order/OrderList.vue')
  },
  {
    path: '/order/add',
    alias: ['/order/create', '/order/operate'],
    name: 'OrderCreate',
    meta: {
      label: '新增订单'
    },
    component: form
  },
  {
    // 编辑订单：与新建复用同一个 Index.vue，页面按 route.name=OrderEdit 切换回填与 update 提交
    path: '/order/edit/:orderId',
    name: 'OrderEdit',
    meta: {
      label: '编辑订单'
    },
    component: form
  },
  {
    path: '/order/detail',
    name: 'OrderDetail',
    meta: { label: '订单详情' },
    component: () => import('@/views/order/OrderDetail.vue')
  }
] satisfies RouteRecordRaw[]
