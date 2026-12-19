<!-- src/pages/mine/index.vue -->
<script lang="ts" setup>
import { logoutSms } from '@/api/business/account'
import { auditStatusMeta } from '@/api/business/dict'
import { useOidcClient } from '@/composables/auth/useOidcClient'
import { maskName, maskPhone } from '@/utils/format'

definePage({
  name: 'mine',
  layout: 'tabbar',
  style: {
    navigationBarTitleText: '我的',
    navigationStyle: 'custom',
    titleNView: false,
  },
})

const router = useRouter()
const toast = useGlobalToast()
const dialog = useGlobalDialog()
const loading = useGlobalLoading()
const userStore = useUserStore()
const { userInfo } = storeToRefs(userStore)
const { isDriver, roleLabel } = useRole()

/**
 * 批注：司机档案的审核状态由登录/档案接口下发，这里以扩展字段读取；
 * 员工端没有「个人资料审核」概念，直接不展示。
 */
const auditStatus = computed(() => {
  const status = (userInfo.value as typeof userInfo.value & { auditStatus?: number | string }).auditStatus
  return status == null || status === '' ? undefined : auditStatusMeta(Number(status))
})

const menus = computed(() => {
  const list: Array<{ key: string, title: string, label?: string, value?: string }> = []

  if (!isDriver.value) {
    list.push({ key: 'message', title: '消息通知' })
  }
  list.push({ key: 'feedback', title: '意见反馈', label: '欢迎吐槽' })
  list.push({ key: 'privacy', title: '隐私条款' })
  list.push({ key: 'agreement', title: '用户协议' })
  list.push({ key: 'service', title: '联系客服' })
  return list
})

function handleMenu(key: string) {
  switch (key) {
    case 'profile':
      router.push({ name: 'profile' })
      break
    case 'message':
    case 'feedback':
    case 'service':
      router.push({ name: key })
      break
    case 'privacy':
    case 'agreement':
      router.push({ name: 'policy', params: { kind: key } })
      break
    default:
      break
  }
}

function handleLogout() {
  // 批注：退出登录必须二次确认；确认后清空本地登录态并整栈回到登录页
  dialog.confirm({
    title: '退出登录',
    msg: '确定要退出当前账号吗？',
    success: async () => {
      loading.loading('正在退出…')
      const oidc = userStore.loginMode === 'oidc'
      try {
        if (oidc) {
          userStore.clearAuth()
          await useOidcClient().logout()
        }
        else {
          await logoutSms()
        }
      }
      catch {
        toast.info('已退出本机，服务端退出状态待确认')
      }
      finally {
        userStore.clearAuth()
        loading.close()
        router.replaceAll({ name: 'login' })
      }
    },
  })
}
</script>

<template>
  <view class="mine-page">
    <!-- 身份卡：批注：员工显示应用名 + 账号，司机显示姓名 + 审核状态 + 手机号 -->
    <view class="banner" />
    <view class="profile-card">
      <view class="profile-card__head" @click="handleMenu('profile')">
        <image class="avatar" src="/static/tms/avatar.svg" />
        <view class="profile-card__meta">
          <view class="profile-card__name-row">
            <text class="profile-card__name">
              {{ isDriver ? maskName(userInfo?.nickName) : (userInfo?.nickName || '零壹TMS') }}
            </text>
            <!-- 批注：审核状态只对司机展示，且只在有待审核状态时高亮 -->
            <wd-tag
              v-if="isDriver && auditStatus"
              :type="auditStatus.type"
              variant="light"
              size="small"
            >
              {{ auditStatus.label }}
            </wd-tag>
          </view>
          <text class="profile-card__sub">
            {{ maskPhone(userInfo?.phone) }}
          </text>
        </view>
        <view class="i-carbon:edit edit" />
      </view>

      <view class="profile-card__footer">
        <text class="profile-card__role">
          {{ roleLabel }}
        </text>
        <text class="profile-card__id">
          账号 ID：{{ userInfo?.id || '--' }}
        </text>
      </view>
    </view>

    <!-- 功能列表：批注：用 wd-cell-group 统一分割线与点击反馈，和现有 mine 页保持同源 -->
    <view class="mine-group">
      <wd-cell-group border custom-class="mine-cells">
        <wd-cell
          v-for="menu in menus"
          :key="menu.key"
          :title="menu.title"
          :label="menu.label"
          :value="menu.value"
          is-link
          @click="handleMenu(menu.key)"
        />
      </wd-cell-group>
    </view>

    <view class="mine-logout">
      <wd-button type="danger" size="large" :round="false" block @click="handleLogout">
        退出登录
      </wd-button>
    </view>

    <view class="mine-version">
      <text>零壹 TMS 移动端 v2.0.0</text>
    </view>
  </view>
</template>

<style scoped>
.mine-page { background:#f5f6f8; min-height:100vh; padding-bottom:90px; box-sizing:border-box; }
.banner { height:180px; background:linear-gradient(135deg,#4aa8ff,#2d7aff); }
.profile-card { margin:-104px 12px 0; border-radius:12px; background:white; color:#1f2329; padding:22px 20px; }
.avatar { width:52px; height:52px; }
.edit { margin-left:auto; color:#2d7aff; font-size:21px; }
.dark .mine-page { background:#252938; }
.profile-card__head,.profile-card__name-row,.profile-card__footer { display:flex; align-items:center; gap:14px; }
.profile-card__name { font-size:21px; font-weight:600; }
.profile-card__sub { display:block; margin-top:6px; font-size:15px; }
.profile-card__footer { justify-content:space-between; margin-top:12px; font-size:12px; color:#646a73; }
.mine-group { overflow:hidden; margin:14px 12px 16px; border-radius:12px; }
.mine-logout { margin:12px; }
.mine-version { font-size:12px; color:#8f959e; text-align:center; }
</style>
