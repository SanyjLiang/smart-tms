<template>
  <div class="login-container">
    <PolygonBackground />
    <div class="glass-card">
      <div class="login-header">
        <h2 class="title">欢迎登录</h2>
        <div v-if="enableAccountLogin" class="mode-tabs">
          <div
            class="tab-item"
            :class="{ active: loginMode === 'account' }"
            @click="loginMode = 'account'"
          >
            账号登录
          </div>
          <div
            class="tab-item"
            :class="{ active: loginMode === 'oauth2' }"
            @click="loginMode = 'oauth2'"
          >
            授权登录
          </div>
        </div>
        <div v-else class="mode-tabs single">
          <div class="tab-item active">授权登录</div>
        </div>
        <div v-if="isMock" class="mock-tip">
          Mock 模式 · 账号密码已预填 admin / 123456，按图片输入验证码即可
        </div>
        <el-alert
          v-if="loadError"
          class="load-error"
          type="error"
          :closable="false"
          show-icon
        >
          <template #title>
            {{ loadError }}
            <el-button link type="primary" @click="initLogin">重试</el-button>
          </template>
        </el-alert>
      </div>

      <div v-if="loginMode === 'account'" class="form-wrapper">
        <el-form :model="formData" status-icon label-width="0">
          <el-form-item v-if="enterpriseName">
            <div class="enterprise-tip">当前企业：{{ enterpriseName }}</div>
          </el-form-item>
          <el-form-item prop="username">
            <el-input
              v-model="formData.username"
              placeholder="请输入账号"
              clearable
              @keyup.enter="submitForm()"
            >
              <template #prefix>
                <el-icon><User /></el-icon>
              </template>
            </el-input>
          </el-form-item>
          <el-form-item prop="password">
            <el-input
              v-model="formData.password"
              type="password"
              placeholder="请输入密码"
              show-password
              clearable
              @keyup.enter="submitForm()"
            >
              <template #prefix>
                <el-icon><Lock /></el-icon>
              </template>
            </el-input>
          </el-form-item>
          <el-form-item prop="captchaCode">
            <div class="captcha-row">
              <el-input
                v-model="formData.captchaCode"
                placeholder="请输入验证码"
                clearable
                @keyup.enter="submitForm()"
              >
                <template #prefix>
                  <el-icon><Key /></el-icon>
                </template>
              </el-input>
              <img
                v-if="captchaImage"
                class="captcha-img"
                :src="captchaImage"
                alt="验证码"
                title="点击刷新验证码"
                @click="refreshCaptcha"
              />
              <el-button v-else class="captcha-img" @click="refreshCaptcha">获取验证码</el-button>
            </div>
          </el-form-item>
          <el-form-item>
            <el-button type="primary" class="login-btn" :loading="submitting" @click="submitForm()">
              立即登录
            </el-button>
          </el-form-item>
        </el-form>
      </div>

      <div v-else class="oauth-wrapper">
        <div class="oauth-content">
          <p class="oauth-tip">选择授权平台</p>
          <div class="oauth-icons">
            <div class="oauth-icon-item" @click="handleOAuth2Login">
              <div class="icon-circle planet-bg">
                <div class="planet-surface"></div>
                <div class="orbit-dot"></div>
              </div>
              <span class="icon-label">01星球</span>
            </div>
            <!-- 可以预留其他平台 -->
            <div class="oauth-icon-item disabled">
              <div class="icon-circle gray-bg">
                <el-icon :size="32"><ChatDotRound /></el-icon>
              </div>
              <span class="icon-label">微信</span>
            </div>
            <div class="oauth-icon-item disabled">
              <div class="icon-circle gray-bg">
                <el-icon :size="32"><Position /></el-icon>
              </div>
              <span class="icon-label">钉钉</span>
            </div>
          </div>
        </div>
      </div>

      <!-- 测试示例访问入口 -->
      <div class="footer-links" v-if="showTestLink">
        <router-link to="/sample" class="sample-link">进入示例演示页面</router-link>
      </div>
    </div>
  </div>
</template>

<script setup lang="ts">
import PolygonBackground from '@/components/background/PolygonBackground.vue'
import { onMounted, reactive, ref, watch } from 'vue'
import { getCaptcha, getEnterprise, login } from '@/apis/login/index'
import { ElMessage } from 'element-plus'
import { useRouter } from 'vue-router'
import { useTabStore } from '@/stores/tab'
import { useUserStore } from '@/stores/user'
import { User, Lock, Key, ChatDotRound, Position } from '@element-plus/icons-vue'
import { useAuthManager } from '@/plugins/auth-manager'
import { closeLoading, showLoading } from '@/apis/http'
import { MOCK_ENABLED } from '@/mocks'

// 是否为开发环境
const isDev = import.meta.env.DEV

// 是否处于本地 Mock 模式（后端未联调，登录走前端假数据）
const isMock = MOCK_ENABLED

// 是否显示「账号登录」页签：开发环境恒开；生产环境由 VITE_ENABLE_ACCOUNT_LOGIN 控制
const enableAccountLogin = isDev || import.meta.env.VITE_ENABLE_ACCOUNT_LOGIN === 'true'

// 登录模式：开发环境默认账号登录；生产环境默认授权登录（账号登录可用时仍保留 OAuth 入口）
const loginMode = ref<'account' | 'oauth2'>(isDev ? 'account' : 'oauth2')

// 是否显示示例演示界面连接
const showTestLink = ref(isDev)

// 登录页基础设施（企业信息 / 验证码）加载失败提示
const loadError = ref('')

// 获取router对象
const $router = useRouter()

// 定义登录数据对象（Mock 模式下预填演示账号）
const formData = reactive({
  username: isMock ? 'admin' : '',
  password: isMock ? '123456' : '',
  captchaCode: ''
})

// 企业信息（登录需要 enterpriseId，由 /login/enterprise 返回）
const enterpriseId = ref<number>()
const enterpriseName = ref('')

// 图形验证码（/login/captcha 返回 uuid + Base64 图片）
const captchaUuid = ref('')
const captchaImage = ref('')

// 登录请求中状态
const submitting = ref(false)

/**
 * 加载企业信息（取 enterpriseId 供登录使用）
 */
async function loadEnterprise() {
  const info = await getEnterprise()
  if (!info?.enterpriseId) {
    loadError.value = '无法获取企业信息，请确认登录服务可访问（GET /login/enterprise）'
    return
  }
  enterpriseId.value = info.enterpriseId
  enterpriseName.value = info.enterpriseName
  loadError.value = ''
}

/**
 * 获取/刷新图形验证码
 */
async function refreshCaptcha() {
  const captcha = await getCaptcha()
  if (!captcha?.uuid || !captcha.imageBase64) {
    loadError.value = '无法获取图形验证码，请确认登录服务可访问（GET /login/captcha）'
    return
  }
  captchaUuid.value = captcha.uuid
  // 后端返回纯 Base64 时补上 data URI 前缀，已是完整地址则原样使用
  captchaImage.value = captcha.imageBase64.startsWith('data:')
    ? captcha.imageBase64
    : `data:image/png;base64,${captcha.imageBase64}`
  formData.captchaCode = ''
  loadError.value = ''
}

/**
 * 初始化登录页：企业信息 + 图形验证码
 */
async function initLogin() {
  if (loginMode.value !== 'account') return
  loadError.value = ''
  await loadEnterprise()
  if (!enterpriseId.value) return
  await refreshCaptcha()
}

/**
 * 执行登录（携带 enterpriseId + 图形验证码）
 */
function doLogin() {
  if (!enterpriseId.value) {
    ElMessage.warning('登录服务未就绪：未获取到企业信息，请检查后端连接后点击重试')
    return
  }
  if (!captchaUuid.value) {
    ElMessage.warning('验证码未加载，请点击验证码图片刷新后重试')
    return
  }
  submitting.value = true
  login(
    {
      enterpriseId: enterpriseId.value,
      username: formData.username,
      password: formData.password,
      captchaUuid: captchaUuid.value,
      captchaCode: formData.captchaCode
    },
    () => {
      // 重置标签页数据
      useTabStore().reset()
      // 跳转到首页
      $router.push('/home')
      // 登录成功提示
      ElMessage.success('登录成功，前往首页')
    },
    (res: any) => {
      ElMessage.error(res?.message || '账号、密码或验证码错误')
      // 失败后刷新验证码，避免重复使用同一个码
      refreshCaptcha()
    }
  ).finally(() => {
    submitting.value = false
  })
}

// 定义登录提交函数
function submitForm() {
  if (!formData.username || !formData.password) {
    ElMessage.warning('请填写账号和密码')
    return
  }
  if (!formData.captchaCode) {
    ElMessage.warning('请输入验证码')
    return
  }
  doLogin()
}

/**
 * 处理 OAuth2 登录
 */
function handleOAuth2Login() {
  // 显示加载中
  showLoading()
  // 重置保存数据
  useUserStore().resetSaveData()
  // 重置标签页数据
  useTabStore().reset()
  // 登录请求
  useAuthManager()
    .login()
    .catch((err) => {
      // 登录失败提示
      ElMessage.error('无法启动OAuth2登录流程')
      console.error(err)
    })
    .finally(() => {
      // 关闭加载中
      closeLoading()
    })
}

// 切换登录方式：从「授权登录」切到「账号登录」时自动加载企业信息与验证码
watch(loginMode, (mode) => {
  if (mode === 'account') void initLogin()
})

// 进入页面：仅账号登录模式需要预取企业信息与验证码
onMounted(() => {
  if (loginMode.value === 'account') void initLogin()
})
</script>

<style scoped>
.login-container {
  height: 100vh;
  display: flex;
  justify-content: center;
  align-items: center;
  overflow: hidden;
}

.glass-card {
  width: 500px;
  padding: 50px;
  background: var(--glass-bg);
  backdrop-filter: var(--glass-blur);
  -webkit-backdrop-filter: var(--glass-blur);
  border: 1px solid var(--glass-border);
  border-radius: 24px;
  box-shadow: var(--glass-shadow);
  transition: all 0.3s ease;
}

.login-header {
  margin-bottom: 40px;
  text-align: center;
}

.title {
  color: var(--title-color);
  font-size: 36px;
  margin-bottom: 25px;
  font-weight: 700;
  letter-spacing: 2px;
}

.mode-tabs {
  display: flex;
  justify-content: center;
  gap: 30px;
  margin-bottom: 15px;
}

.tab-item {
  padding: 10px 20px;
  cursor: pointer;
  color: #606266;
  font-size: 20px;
  position: relative;
  transition: all 0.3s ease;
}

.tab-item:after {
  content: '';
  position: absolute;
  bottom: 0;
  left: 50%;
  width: 0;
  height: 3px;
  background: #409eff;
  transition: all 0.3s ease;
  transform: translateX(-50%);
}

.tab-item.active {
  color: #409eff;
  font-weight: bold;
}

.tab-item.active:after {
  width: 100%;
}

.form-wrapper {
  margin-top: 20px;
}

.enterprise-tip {
  width: 100%;
  padding: 8px 12px;
  border-radius: 10px;
  background: rgba(64, 158, 255, 0.12);
  color: #1e6ef5;
  font-size: 14px;
  text-align: center;
}

.mock-tip {
  margin-top: 10px;
  padding: 6px 10px;
  border-radius: 8px;
  background: rgba(250, 173, 20, 0.16);
  color: #ad6800;
  font-size: 13px;
  text-align: center;
}

.load-error {
  margin-top: 10px;
  text-align: left;
}

.captcha-row {
  display: flex;
  align-items: center;
  gap: 10px;
  width: 100%;
}

.captcha-row :deep(.el-input) {
  flex: 1;
}

.captcha-img {
  width: 116px;
  height: 48px;
  border-radius: 10px;
  border: 1px solid rgba(255, 255, 255, 0.5);
  background-color: #fff;
  object-fit: contain;
  cursor: pointer;
  flex-shrink: 0;
}

.login-btn {
  width: 100%;
  height: 54px;
  font-size: 20px;
  border-radius: 12px;
  background: var(--primary-gradient);
  border: none;
  box-shadow: 0 4px 15px rgba(25, 113, 194, 0.2);
  margin-top: 10px;
}

.login-btn:hover {
  transform: translateY(-2px);
  box-shadow: 0 6px 20px rgba(25, 113, 194, 0.3);
}

.oauth-wrapper {
  padding: 30px 0 10px;
  text-align: center;
}

.oauth-tip {
  color: #909399;
  font-size: 18px;
  margin-bottom: 30px;
}

.oauth-icons {
  display: flex;
  justify-content: center;
  gap: 40px;
}

.oauth-icon-item {
  display: flex;
  flex-direction: column;
  align-items: center;
  gap: 12px;
  cursor: pointer;
  transition: all 0.3s ease;
}

.oauth-icon-item:hover {
  transform: translateY(-5px);
}

.oauth-icon-item.disabled {
  cursor: not-allowed;
  opacity: 0.6;
}

.oauth-icon-item.disabled:hover {
  transform: none;
}

.icon-circle {
  width: 64px;
  height: 64px;
  border-radius: 50%;
  display: flex;
  align-items: center;
  justify-content: center;
  color: white;
  box-shadow: 0 4px 12px rgba(0, 0, 0, 0.1);
}

.planet-bg {
  background: radial-gradient(circle at 30% 30%, #4facfe 0%, #00f2fe 40%, #0072ff 100%);
  position: relative;
  /* 移除 overflow: hidden 以免切割轨道上的光点 */
  box-shadow:
    inset -10px -10px 20px rgba(0, 0, 0, 0.4),
    0 0 20px rgba(79, 172, 254, 0.4);
}

.planet-surface {
  position: absolute;
  width: 100%;
  height: 100%;
  border-radius: 50%; /* 显式设置圆角以保持球体形状 */
  background-image:
    radial-gradient(circle at 70% 80%, rgba(255, 255, 255, 0.1) 0%, transparent 20%),
    radial-gradient(circle at 20% 60%, rgba(255, 255, 255, 0.1) 0%, transparent 15%),
    radial-gradient(circle at 50% 20%, rgba(255, 255, 255, 0.05) 0%, transparent 25%);
  opacity: 0.8;
}

.planet-bg::after {
  content: '';
  position: absolute;
  top: 0;
  left: 0;
  width: 100%;
  height: 100%;
  border-radius: 50%; /* 保持高光层为圆形 */
  background: linear-gradient(135deg, rgba(255, 255, 255, 0.2) 0%, transparent 50%);
  pointer-events: none;
}

.orbit-dot {
  position: absolute;
  top: 50%;
  left: 50%;
  width: 6px;
  height: 6px;
  margin: -3px 0 0 -3px;
  background-color: #fff;
  border-radius: 50%;
  box-shadow: 0 0 15px 2px #fff;
  animation: orbit 2.5s linear infinite;
  z-index: 10;
}

/* 增强的拖尾效果 */
.orbit-dot::before {
  content: '';
  position: absolute;
  top: 0;
  left: 0;
  width: 100%;
  height: 100%;
  border-radius: 50%;
  box-shadow:
    -2px 0 10px 2px rgba(255, 255, 255, 1),
    -6px 0 15px 4px rgba(255, 255, 255, 0.8),
    -12px 0 20px 6px rgba(255, 255, 255, 0.5),
    -20px 0 30px 8px rgba(255, 255, 255, 0.3),
    -35px 0 45px 12px rgba(255, 255, 255, 0.1);
  filter: blur(1px);
}

@keyframes orbit {
  from {
    transform: rotate(0deg) translateY(-32px);
  }
  to {
    transform: rotate(360deg) translateY(-32px);
  }
}

.gray-bg {
  background: #e4e7ed;
  color: #909399;
}

.icon-label {
  font-size: 16px;
  color: #606266;
}

.footer-links {
  margin-top: 35px;
  text-align: center;
  border-top: 1px solid rgba(255, 255, 255, 0.2);
  padding-top: 20px;
}

.sample-link {
  color: #409eff;
  text-decoration: none;
  font-size: 16px;
}

.sample-link:hover {
  text-decoration: underline;
}

:deep(.el-input__wrapper) {
  background-color: rgba(255, 255, 255, 0.5) !important;
  box-shadow: none !important;
  border: 1px solid rgba(255, 255, 255, 0.5);
  border-radius: 10px;
  height: 48px;
}

:deep(.el-input__inner) {
  font-size: 18px;
}

:deep(.el-input__wrapper.is-focus) {
  border-color: #409eff;
}
</style>
