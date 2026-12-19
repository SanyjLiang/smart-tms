import { defineStore } from 'pinia'
import type { Menu, Oauth2TokenDTO, UserInfo } from '@/apis/login/type'
import { buildSidebarMenus, collectMenuHrefs, mergeBusinessMenu, normalizeMenus, remapMenuHrefs } from '@/config/business'
import { MOCK_ENABLED } from '@/mocks'
import { MOCK_AVATAR, MOCK_USER, mockMenus } from '@/mocks/login'
import { DataUpType, useHttp } from '@/plugins/http'
import { useAuthManager } from '@/plugins/auth-manager'

export const useUserStore = defineStore('user', {
  state: () => ({
    // 记录token
    token: null as string | null,
    // 记录refreshToken
    refreshToken: null as string | null,
    // 保存一个标识信息，指示登陆后需要加载的初始化数据是否完成
    loaded: false,
    // 保存当前用户
    user: null as UserInfo | null,
    // 菜单数据
    menus: [] as Array<Menu>
  }),
  getters: {
    // 获取token
    getToken: (state) => {
      // 1. 优先使用当前state的token
      if (state.token) return state.token
      // 2. 开发与测试环境，尝试降级到localStorage方便调试
      if (import.meta.env.DEV || import.meta.env.TEST) {
        const ltoken = localStorage.getItem('token')
        if (ltoken) return ltoken
      }
      // 3. 统一的兜底获取逻辑
      try {
        return useAuthManager().accessToken.value
      } catch (error: any) {
        console.error('获取accessToken失败:', error.message)
        return ''
      }
    },
    // 是否已加载
    isLoaded: (state) => state.loaded,
    // 获取当前用户
    getUser: (state) => state.user,
    // 获取菜单
    getMenus: (state) => state.menus
  },
  actions: {
    // 加载用户
    async loadUser() {
      // 本地 Mock 模式：直接使用假用户（头像用内联 SVG，不依赖外网）
      if (MOCK_ENABLED) {
        this.user = { avatar: MOCK_AVATAR, ...MOCK_USER } as UserInfo
      } else {
        // 发送获取当前用户信息请求
        const data = await useHttp().get<UserInfo>('/login/current-user')
        if (data.data) this.user = data.data
      }
      if (!this.user?.avatar) {
        this.user = {
          avatar: 'https://cube.elemecdn.com/3/7c/3ea6beec64369c2642b92c6726f1epng.png',
          ...this.user
        } as UserInfo
      }
    },
    // 加载菜单
    async loadMenus(isMenuRoutable: (href: string) => boolean) {
      // 本地 Mock 模式：直接使用假菜单（业务管理 + 货主/订单/运单）
      if (MOCK_ENABLED) {
        this.menus = mergeBusinessMenu(mockMenus())
        return
      }
      try {
        // 发送获取菜单请求（后端 MenuTreeVO：menuType 1目录/2菜单/3功能点，visibleFlag 1显示）
        const data = await useHttp().get<Array<Menu>>('/login/get-menus')
        const menus = remapMenuHrefs(normalizeMenus(Array.isArray(data.data) ? data.data : []))
        const hasUsableMenu = collectMenuHrefs(menus).some(isMenuRoutable)
        // 联调环境的菜单记录尚未配置可访问路径时，使用本地开发菜单。
        this.menus = import.meta.env.DEV && !hasUsableMenu ? buildSidebarMenus() : menus
      } catch (error) {
        console.error('[menu] 加载后端授权菜单失败：', error)
        this.menus = []
      }
    },
    // 退出登录：通知后端失效令牌后清理本地登录态（接口失败不阻塞清理）
    async logout() {
      if (!MOCK_ENABLED) {
        try {
          await useHttp().post('/login/logout')
        } catch (error) {
          console.warn('[login] 调用登出接口失败，忽略并清理本地登录态', error)
        }
      }
      this.resetSaveData()
    },
    // 加载刷新凭证
    loadRefreshToken() {
      if (!this.refreshToken) this.refreshToken = localStorage.getItem('refreshToken')
    },
    // 刷新token
    async reloadToken() {
      // 先加载刷新凭证
      this.loadRefreshToken()
      // 如果没有刷新凭证，直接返回
      if (!this.refreshToken) return
      // 发送刷新凭证请求
      const data = await useHttp().post<Oauth2TokenDTO>(
        '/login/refresh-token',
        {
          refreshToken: this.refreshToken,
          token: this.token
        },
        {
          upType: DataUpType.form
        }
      )
      //设置Token相关属性
      this.setToken(data.data)
    },
    // 设置是否加载完成
    setLoaded(loaded: boolean) {
      this.loaded = loaded
    },
    // 设置token
    setToken(data: any) {
      this.token = data.token
      this.refreshToken = data.refreshToken
      if (this.token) localStorage.setItem('token', this.token)
      if (this.refreshToken) localStorage.setItem('refreshToken', this.refreshToken)
    },
    // 重置数据
    resetSaveData() {
      this.loaded = false
      this.user = null
      this.token = null
      this.refreshToken = null
      localStorage.removeItem('token')
      localStorage.removeItem('refreshToken')
    }
  }
})
