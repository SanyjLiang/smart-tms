const routes = [
  {
    path: '/shipper',
    redirect: '/shipper/list'
  },
  {
    path: '/shipper/list',
    name: 'ShipperList',
    meta: {
      label: '货主管理'
    },
    component: () => import('@/views/shipper/Index.vue')
  },
  {
    path: '/shipper/add',
    name: 'ShipperAdd',
    meta: {
      label: '新建货主',
      keepAlive: false
    },
    component: () => import('@/views/shipper/CreatePage.vue')
  },
  {
    // 编辑复用同一个表单组件，靠路由参数区分
    path: '/shipper/edit/:shipperId',
    name: 'ShipperEdit',
    meta: {
      label: '编辑货主',
      keepAlive: false
    },
    component: () => import('@/views/shipper/CreatePage.vue')
  }
]

export default routes