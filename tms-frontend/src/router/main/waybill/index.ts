import type { RouteRecordRaw } from 'vue-router'

const routes: RouteRecordRaw[] = [
  { path: '/waybill', redirect: '/waybill/waybill-list' },
  {
    path: '/waybill/waybill-list',
    alias: '/waybill/list',
    name: 'WaybillList',
    meta: { label: '运单列表', keepAlive: true },
    component: () => import('@/views/waybill/Index.vue')
  },
  {
    path: '/waybill/waybill-detail/:waybillId',
    name: 'WaybillDetail',
    meta: { label: '运单详情' },
    component: () => import('@/views/waybill/WaybillDetail.vue')
  }
]

export default routes
