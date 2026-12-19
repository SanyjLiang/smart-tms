<script lang="ts">
</script>

<script lang="ts" setup>
import type { AppRole } from '@/api/business/types'
import { fetchLoginCaptcha, loginByAccount, loginByPhone, sendLoginCode } from '@/api/business/account'
import PolicyReader from '@/components/PolicyReader.vue'
import { useOidcClient } from '@/composables/auth/useOidcClient'

let firstVisit = true

definePage({
  name: 'login',
  type: 'page',
  style: {
    navigationBarTitleText: '用户登录',
    navigationStyle: 'custom',
    titleNView: false,
  },
})
// 路由对象
const router = useRouter()
// 用户状态（用于区分登录模式、保存 token）
const splash = ref(firstVisit)
const mockLogin = import.meta.env.DEV && import.meta.env.VITE_USE_MOCK === 'true'
let splashTimer: ReturnType<typeof setTimeout> | undefined
const loginRole = ref<AppRole>('staff')
// 所属企业全称：员工账号登录与司机登录都要用它换 enterpriseId
const company = ref('零壹物流')
const busy = ref(false)
const sending = ref(false)
// 手机号（司机）
const phone = ref<string>('')
// 验证码（短信验证码，司机）
const smsCode = ref<string>('')
// 账号 / 密码（员工）
const username = ref<string>('')
const password = ref<string>('')
// 图形验证码（员工）
const captchaCode = ref<string>('')
const captchaUuid = ref<string>('')
const captchaImage = ref<string>('')
const captchaLoading = ref(false)
// 版权信息
const copyright = ref<string>('Copyright © 零壹星球')
// 提示信息组件
const toast = useGlobalToast()
// 全局加载组件
const globalLoading = useGlobalLoading()
// 短信验证码倒计时（秒）
const smsCountdown = ref<number>(0)
// 短信倒计时定时器句柄
let smsTimer: ReturnType<typeof setInterval> | null = null

// 规范化手机号输入（仅数字、最多11位）
function normalizePhoneInput(value: string) {
  return value.replace(/\D/g, '').slice(0, 11)
}

// 规范化验证码输入（仅数字、最多8位）
function normalizeSmsCodeInput(value: string) {
  return value.replace(/\D/g, '').slice(0, 8)
}

// 监听输入，确保内容与长度符合要求
watch(phone, (value) => {
  const normalized = normalizePhoneInput(value)
  if (value !== normalized)
    phone.value = normalized
})
watch(smsCode, (value) => {
  const normalized = normalizeSmsCodeInput(value)
  if (value !== normalized)
    smsCode.value = normalized
})

// 员工账号登录：企业 + 账号 + 密码 + 图形验证码
async function loginStaff() {
  const enterpriseName = company.value.trim()
  const account = username.value.trim()
  const pwd = password.value
  const code = captchaCode.value.trim()
  if (!enterpriseName) {
    toast.error({ msg: '请输入所属企业全称', duration: 2000 })
    return
  }
  if (!account) {
    toast.error({ msg: '请输入登录账号', duration: 2000 })
    return
  }
  if (!pwd) {
    toast.error({ msg: '请输入登录密码', duration: 2000 })
    return
  }
  if (!code) {
    toast.error({ msg: '请输入图形验证码', duration: 2000 })
    return
  }
  if (!captchaUuid.value) {
    toast.error({ msg: '图形验证码已失效，请点击刷新', duration: 2000 })
    await refreshCaptcha()
    return
  }
  busy.value = true
  globalLoading.loading('正在登录…')
  try {
    await loginByAccount({
      enterpriseName,
      username: account,
      password: pwd,
      captchaUuid: captchaUuid.value,
      captchaCode: code,
    })
    await router.pushTab({ name: 'home' })
  }
  catch (error) {
    const message = error instanceof Error ? error.message : '登录失败'
    toast.error(/status: 500/.test(message)
      ? '登录服务不可达：请检查 VITE_PROXY_TARGET 是否指向可用的网关'
      : message)
    // 验证码一次性，失败后必须换一张
    captchaCode.value = ''
    await refreshCaptcha()
  }
  finally {
    busy.value = false
    globalLoading.close()
  }
}

// 图形验证码：刷新（进入页面、切到员工 tab、登录失败后都会调用）
async function refreshCaptcha() {
  if (captchaLoading.value)
    return
  captchaLoading.value = true
  try {
    const data = await fetchLoginCaptcha()
    captchaUuid.value = data.uuid
    captchaImage.value = data.imageBase64
  }
  catch {
    captchaUuid.value = ''
    captchaImage.value = ''
  }
  finally {
    captchaLoading.value = false
  }
}

// 登录入口：按角色分流
async function login() {
  if (busy.value || sending.value)
    return
  if (loginRole.value === 'staff') {
    await loginStaff()
    return
  }
  await loginDriver()
}

// 司机手机验证码登录
async function loginDriver() {
  const phoneValue = phone.value.trim()
  const codeValue = smsCode.value.trim()
  // 校验手机号格式
  if (!/^1\d{10}$/.test(phoneValue)) {
    toast.error({ msg: '请输入正确的手机号', duration: 2000 })
    return
  }
  // 校验验证码格式
  if (!/^\d{4,8}$/.test(codeValue)) {
    toast.error({ msg: '请输入4-8位数字验证码', duration: 2000 })
    return
  }
  busy.value = true
  globalLoading.loading('正在登录…')
  try {
    await loginByPhone('driver', phoneValue, codeValue, company.value)
    await router.pushTab({ name: 'home' })
  }
  catch (error) {
    const message = error instanceof Error ? error.message : '登录失败'
    toast.error(/status: 500/.test(message)
      ? '登录服务不可达：请检查 VITE_PROXY_TARGET 是否指向可用的网关'
      : message)
  }
  finally {
    busy.value = false
    globalLoading.close()
  }
}

// OAuth2/OIDC 授权登录
async function oauthLogin() {
  globalLoading.loading('网络加载中...')
  try {
    await useOidcClient().login()
  }
  catch (err: any) {
    toast.error({ msg: err?.message ?? '授权登录暂不可用', duration: 3000 })
  }
  finally {
    globalLoading.close()
  }
}

// 启动短信验证码倒计时
function startSmsCountdown(seconds = 60) {
  smsCountdown.value = seconds
  if (smsTimer) {
    clearInterval(smsTimer)
    smsTimer = null
  }
  smsTimer = setInterval(() => {
    smsCountdown.value -= 1
    if (smsCountdown.value <= 0) {
      smsCountdown.value = 0
      if (smsTimer) {
        clearInterval(smsTimer)
        smsTimer = null
      }
    }
  }, 1000)
}

// 获取短信验证码（当前为模拟发送）
async function sendSmsCode() {
  const phoneValue = phone.value.trim()
  if (!/^1\d{10}$/.test(phoneValue)) {
    toast.error({ msg: '请输入正确的手机号', duration: 2000 })
    return
  }
  if (sending.value || busy.value || smsCountdown.value > 0)
    return

  sending.value = true
  try {
    const seconds = await sendLoginCode(loginRole.value, phoneValue, company.value)
    startSmsCountdown(seconds)
    toast.success('验证码已发送')
  }
  catch (error) {
    toast.error(error instanceof Error ? error.message : '验证码发送失败')
  }
  finally {
    sending.value = false
  }
}
onUnmounted(() => {
  clearTimeout(splashTimer)
  if (smsTimer)
    clearInterval(smsTimer)
})

onMounted(() => {
  if (splash.value) {
    firstVisit = false
    splashTimer = setTimeout(() => {
      splash.value = false
    }, 2000)
  }
  // 本地开发时预填账号，省得每次手输（密码不预填）
  if (import.meta.env.DEV)
    username.value = 'admin'
  if (loginRole.value === 'staff')
    void refreshCaptcha()
})

// 切到员工 tab 时补一张验证码（切回来可能已过期）
watch(loginRole, (role) => {
  if (role === 'staff' && !captchaUuid.value)
    void refreshCaptcha()
})
</script>

<template>
  <view class="login-page">
    <view v-if="splash" class="splash" @click="splash = false">
      <view class="logo">
        零
      </view>
      <view class="title">
        零壹TMS
      </view>
      <view class="progress-track">
        <view class="progress-bar" />
      </view>
      <view class="tip">
        正在进入移动端...
      </view>
    </view>
    <view class="sky">
      <image v-for="i in 3" :key="i" :src="`/static/tms/login-${i - 1}.svg`" />
      <text>零壹TMS</text>
    </view>
    <view class="panel">
      <view class="roles">
        <view :class="{ selected: loginRole === 'staff' }" @click="!busy && !sending && (loginRole = 'staff')">
          我是平台
        </view>
        <view :class="{ selected: loginRole === 'driver' }" @click="!busy && !sending && (loginRole = 'driver')">
          我是司机
        </view>
      </view>
      <view class="fields">
        <!-- 企业：两种角色都需要，用来换 enterpriseId -->
        <wd-input v-model="company" placeholder="请输入企业全称">
          <template #prefix>
            <view class="input-prefix__icon i-carbon:enterprise" />
          </template>
        </wd-input>

        <!-- 员工：账号 + 密码 + 图形验证码 -->
        <template v-if="loginRole === 'staff'">
          <wd-input
            v-model="username"
            placeholder="请输入登录账号"
            size="large"
            center
            :maxlength="32"
            clearable
            clear-trigger="always"
          >
            <template #prefix>
              <view class="input-prefix">
                <view class="i-carbon:user input-prefix__icon" />
              </view>
            </template>
          </wd-input>
          <wd-input
            v-model="password"
            placeholder="请输入登录密码"
            size="large"
            center
            show-password
            :maxlength="32"
            clearable
            clear-trigger="always"
          >
            <template #prefix>
              <view class="input-prefix">
                <view class="i-carbon:password input-prefix__icon input-prefix__icon--sm" />
              </view>
            </template>
          </wd-input>
          <wd-input
            v-model="captchaCode"
            placeholder="请输入图形验证码"
            size="large"
            center
            :maxlength="8"
            clearable
            clear-trigger="always"
          >
            <template #prefix>
              <view class="input-prefix">
                <view class="i-carbon:security input-prefix__icon input-prefix__icon--sm" />
              </view>
            </template>
            <template #suffix>
              <view class="captcha-box" @click="refreshCaptcha">
                <text v-if="mockLogin" class="captcha-tip">
                  模拟码 1234
                </text>
                <image
                  v-else-if="captchaImage"
                  :src="captchaImage"
                  class="captcha-img"
                  mode="aspectFit"
                />
                <text v-else class="captcha-tip">
                  {{ captchaLoading ? '加载中' : '点击刷新' }}
                </text>
              </view>
            </template>
          </wd-input>
          <wd-text text="看不清验证码？">
            <template #suffix>
              <wd-text text="换一张" type="primary" @click="refreshCaptcha" />
            </template>
          </wd-text>
        </template>

        <!-- 司机：手机号 + 短信验证码 -->
        <template v-else>
          <wd-input
            v-model="phone"
            placeholder="请输入手机号"
            size="large"
            center
            type="number"
            inputmode="numeric"
            :maxlength="11"
            clearable
            clear-trigger="always"
            :focus-when-clear="true"
          >
            <template #prefix>
              <view class="input-prefix">
                <view class="i-carbon:phone input-prefix__icon" />
              </view>
            </template>
          </wd-input>
          <wd-input
            v-model="smsCode"
            placeholder="请输入验证码"
            size="large"
            center
            type="number"
            inputmode="numeric"
            :maxlength="8"
            clearable
            clear-trigger="always"
            :focus-when-clear="true"
          >
            <template #prefix>
              <view class="input-prefix">
                <view class="i-carbon:password input-prefix__icon input-prefix__icon--sm" />
              </view>
            </template>
            <template #suffix>
              <wd-button
                size="small"
                :disabled="smsCountdown > 0"
                round
                class="sms-btn"
                @click="sendSmsCode"
              >
                {{ smsCountdown > 0 ? `${smsCountdown}s` : '获取验证码' }}
              </wd-button>
            </template>
          </wd-input>
          <wd-text text="未收到验证码？">
            <template #suffix>
              <wd-text text="重新获取" type="primary" @click="sendSmsCode" />
            </template>
          </wd-text>
        </template>
      </view>
      <view class="btn-box">
        <wd-button type="primary" :round="false" size="large" block @click="login">
          登录
        </wd-button>
      </view>
      <view class="more">
        <text @click="oauthLogin">
          授权登录
        </text>
      </view>
      <PolicyReader />
      <view class="copyright">
        {{ copyright }}
      </view>
    </view>
  </view>
</template>

<style scoped>
.splash {
    position: fixed;
    inset: 0;
    z-index: 1000;
    height: 100vh;
    display: flex;
    flex-direction: column;
    align-items: center;
    justify-content: center;
    background: #001529;
    overflow: hidden;
}

/* Logo 渐入 */
.logo {
    width: 72px;
    height: 72px;
    background: #2d7aff;
    border-radius: 18px;
    font-size: 36px;
    font-weight: 700;
    color: #fff;
    display: flex;
    align-items: center;
    justify-content: center;
    box-shadow: 0 8px 32px rgba(45, 122, 255, 0.45);
    animation: fadeInUp .5s ease-out both;
}

.title {
    color: #fff;
    font-size: 24px;
    font-weight: 700;
    letter-spacing: 1px;
    margin-top: 18px;
    animation: fadeInUp .5s ease-out .15s both;
}

/* 加载进度条：2 秒走完，与跳转时间同步 */
.progress-track {
    width: 240px;
    height: 4px;
    background: rgba(255, 255, 255, 0.15);
    border-radius: 2px;
    margin-top: 32px;
    overflow: hidden;
}

.progress-bar {
    width: 100%;
    height: 100%;
    background: #2d7aff;
    border-radius: 2px;
    transform-origin: left;
    animation: progress 2s ease-in-out forwards;
}

.tip {
    color: #a6adb4;
    font-size: 13px;
    margin-top: 14px;
    letter-spacing: 2px;
    animation: fadeInUp .5s ease-out .3s both;
}

@keyframes fadeInUp {
    from { opacity: 0; transform: translateY(12px); }
    to   { opacity: 1; transform: translateY(0); }
}

@keyframes progress {
    from { transform: scaleX(0); }
    to   { transform: scaleX(1); }
}

.login-page { --wot-input-inner-color:#333; --wot-text-main:#333; min-height:100vh; background:white; color:#444; }
.sky { height:200px; position:relative; display:flex; align-items:center; justify-content:center; background:linear-gradient(#aed8ff,#d9ecff 60%,#f2f8ff); font-size:24px; font-weight:700; }
.sky image { position:absolute; left:5%; top:25%; width:90px; height:40px; }
.sky image:nth-child(2) { left:auto; right:5%; top:48%; width:70px; }
.sky image:nth-child(3) { top:65%; left:25%; width:56px; }
.panel { position:relative; margin-top:-20px; border-radius:20px 20px 0 0; padding:30px; background:white; }
.roles,.more { display:flex; font-size:14px; }
.roles { background:#f7f7f7; border:1px solid #ebedf0; border-radius:6px; }
.roles view { text-align:center; flex:1; line-height:36px; }
.selected { color:#1890ff; background:white; border-radius:6px; box-shadow:0 1px 4px #0001; }
.fields :deep(.wd-input) { background:#f7f7f7; border-radius:4px; margin-top:15px; padding:0 12px; min-height:50px; display:flex; align-items:center; }
.input-prefix__icon { font-size:18px; color:#8f959e; margin-right:10px; }
.captcha-img { display:block; width:98px; height:38px; }
.captcha-tip { font-size:12px; color:#1890ff; }
.btn-box { margin-top:24px; --wot-primary-6:#1890ff; }
.more { margin:18px 0; justify-content:flex-end; color:#1890ff; }
.copyright { text-align:center; font-size:12px; color:#999; margin-top:30px; }
</style>
