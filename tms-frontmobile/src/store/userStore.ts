import type { AppRole } from '@/api/business/types'
import type { AmapSelectedLocation } from '@/composables/types/amap'
import { defineStore } from 'pinia'

/**
 * 登录模式
 *
 * - ''：未登录
 * - 'sms'：手机号验证码登录（后端颁发 token）
 * - 'oidc'：OAuth2/OIDC 授权登录（oidc-client-ts 管理 access_token）
 */
export type LoginMode = '' | 'sms' | 'oidc'

/**
 * 当前用户装，包括下面数据：
 *  用户基本信息
 *  用户功能列表
 */
export const useUserStore = defineStore('user', {
  state: () => {
    return {
      /**
       * 用户基础信息（展示用）
       */
      userInfo: {
        id: '',
        nickName: '',
        phone: '',
        sex: '',
        /** 用户确认后的家庭住址及 GCJ-02 坐标。 */
        homeLocation: null,
      } as { id: string, nickName: string, phone: string, sex: string, homeLocation: AmapSelectedLocation | null },
      /**
       * 当前登录模式，用于在退出登录/注入鉴权头时选择不同策略
       */
      loginMode: '' as LoginMode,
      /**
       * 角色：员工端 / 司机端。登录接口返回后写入；未写入时 useRole 按员工端兜底
       */
      role: '' as AppRole | '',
      /**
       * 后端返回的权限码集合，'*:*:*' 视为超管
       */
      permissions: [] as string[],
      /**
       * 手机号验证码登录的 token（仅 loginMode === 'sms' 时使用）
       */
      token: '' as string,
      /**
       * tokenHead（如 Bearer），与 token 拼接为 Authorization 头
       */
      tokenHead: '' as string,
      /**
       * 刷新凭证（若后端提供），按需用于续期/换取新 token
       */
      refreshToken: '' as string,
      /**
       * 功能入口列表（示例数据）
       */
      funs: [
        { id: 1, name: '功能1', icon: 'i-carbon:settings', router: '' },
        { id: 2, name: '功能2', icon: 'i-carbon:application-virtual', router: '' },
        { id: 3, name: '功能3', icon: 'i-carbon:assembly', router: '' },
        { id: 4, name: '功能4', icon: 'i-carbon:favorite', router: '' },
        { id: 5, name: '功能5', icon: 'i-carbon:settings', router: '' },
        { id: 6, name: '功能6', icon: 'i-carbon:application-virtual', router: '' },
        { id: 7, name: '功能7', icon: 'i-carbon:assembly', router: '' },
        { id: 8, name: '功能8', icon: 'i-carbon:favorite', router: '' },
        { id: 9, name: '关 于', icon: 'i-carbon:user', router: 'about' },
      ] as Array<{ id: number, name: string, icon: string, router: string }>,
    }
  },
  actions: {
    /**
     * 设置登录模式
     * @param mode 登录模式
     */
    setLoginMode(mode: LoginMode) {
      this.loginMode = mode
    },
    /**
     * 设置当前登录身份（员工端 / 司机端，未知传空串）
     */
    setRole(role: AppRole | '') {
      this.role = role
    },
    /**
     * 设置短信登录凭证，并将登录模式切换为 sms
     * @param payload token 相关数据
     * @param payload.token 访问凭证
     * @param payload.tokenHead 凭证头（如 Bearer）
     * @param payload.refreshToken 刷新凭证（若后端提供）
     */
    setSmsAuth(payload: { token: string, tokenHead?: string, refreshToken?: string }) {
      this.loginMode = 'sms'
      this.token = payload.token
      this.tokenHead = payload.tokenHead ?? ''
      this.refreshToken = payload.refreshToken ?? ''
    },
    /**
     * 登录成功后写入角色与权限码，与 setSmsAuth 一起调用
     */
    setIdentity(role: AppRole, permissions: string[] = []) {
      this.role = role
      this.permissions = permissions
    },
    /** OIDC 令牌由 OIDC 客户端单独清除。 */
    clearAuth() {
      this.userInfo = { id: '', nickName: '', phone: '', sex: '', homeLocation: null }
      this.loginMode = ''
      this.token = ''
      this.tokenHead = ''
      this.refreshToken = ''
      this.role = ''
      this.permissions = []
    },
  },
})
