import { createRouter, createWebHistory } from 'vue-router'
import { ElMessage } from 'element-plus'
import { useUserStore } from '@/stores/user'
import { useTabStore } from '@/stores/tab'
import { isRoutable } from '@/utils/navigation'
import type { RouteRecordRawArray } from '@/types/Route'

const routes = []
routes.push(
  {
    path: '/:pathMatch(.*)*',
    name: 'NotFound',
    meta: {
      anonymous: true
    },
    component: () => import('../views/status/404.vue')
  },
  {
    path: '/forbidden',
    name: 'Forbidden',
    meta: {
      anonymous: true
    },
    component: () => import('../views/status/403.vue')
  },
  {
    path: '/error',
    name: 'Error',
    meta: {
      anonymous: true
    },
    component: () => import('../views/status/500.vue')
  },
  {
    path: '/signin-callback',
    name: 'SigninCallback',
    meta: {
      anonymous: true
    },
    component: () => import('@/components/auth/SigninCallback.vue')
  }
)

// 读取login模块路由
const loginRouter = import.meta.glob<RouteRecordRawArray>('./login/index.ts', { eager: true })
for (const path in loginRouter) {
  const module = loginRouter[path]
  if (module && module.default) {
    routes.push(...module.default)
  }
}

// 读取main模块路由
const mainRouter = import.meta.glob<RouteRecordRawArray>('./main/index.ts', { eager: true })
for (const path in mainRouter) {
  const module = mainRouter[path]
  if (module && module.default) {
    routes.push(...module.default)
  }
}

// 读取示例演示模块路由
if (import.meta.env.DEV) {
  const sampleRouter = import.meta.glob<RouteRecordRawArray>('./sample/index.ts', { eager: true })
  for (const path in sampleRouter) {
    const module = sampleRouter[path]
    if (module && module.default) {
      routes.push(...module.default)
    }
  }
}

// 定义一个路由对象
const router = createRouter({
  history: createWebHistory(import.meta.env.BASE_URL),
  routes
})

// 添加一个路由的全局前置守卫
router.beforeEach(async function (to, _from) {
  // 放行可匿名访问的页面
  if (to.meta.anonymous) {
    return true
  }

  // 放行示例模块访问
  if (import.meta.env.DEV) {
    if (to.path.indexOf('sample') !== -1) {
      return true
    }
  }

  // 判断本地是否记录token值
  const store = useUserStore()
  const token = store.getToken
  // 如果有token
  if (token) {
    // 判断是否已经加载数据
    const isLoaded = store.isLoaded
    // 如果没有加载
    if (!isLoaded) {
      // 加载用户信息
      await store.loadUser()
      // 加载菜单资源
      await store.loadMenus((href) => isRoutable(router, href))
      // 设置加载完毕
      store.setLoaded(true)
    }

    // #region 处理标签页数据
    const tabstore = useTabStore()
    // 先恢复本地存储中的标签页，再按当前路由同步打开与激活状态
    tabstore.restoreTabs()
    tabstore.syncFromRoute(to)
    // #endregion

    // 允许跳转
    return true
  }
  // 如果没有token值，直接进入登录
  else {
    ElMessage.warning('在未登录时，禁止访问其他页面！')
    return { name: 'Login' }
  }
})

export default router
