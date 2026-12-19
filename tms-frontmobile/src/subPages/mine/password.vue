<script lang="ts" setup>
import { changePassword } from '@/api/business/account'

definePage({
  name: 'password',
  layout: 'page',
  style: {
    navigationBarTitleText: '修改密码',
  },
})

const toast = useGlobalToast()
const globalLoading = useGlobalLoading()
const router = useRouter()

const model = reactive<{
  oldPassword: string
  password: string
  confirmPassword: string
}>({
  oldPassword: '',
  password: '',
  confirmPassword: '',
})

async function submit() {
  if (!model.oldPassword) {
    toast.error({ msg: '请输入旧密码', duration: 2000 })
    return
  }
  if (!model.password) {
    toast.error({ msg: '请输入新密码', duration: 2000 })
    return
  }
  if (model.password !== model.confirmPassword) {
    toast.error({ msg: '两次输入的密码不一致', duration: 2000 })
    return
  }

  try {
    globalLoading.loading('网络加载中...')
    await changePassword(model.oldPassword, model.password, model.confirmPassword)
    useUserStore().clearAuth()
    toast.success('密码已修改，请重新登录')
    router.replaceAll({ name: 'login' })
  }
  catch (error) {
    toast.error(error instanceof Error ? error.message : '密码修改失败')
  }
  finally {
    globalLoading.close()
  }
}
</script>

<template>
  <view class="input-box bg-white dark:bg-[var(--wot-dark-background2)]">
    <wd-input
      v-model="model.oldPassword"
      placeholder="请输入旧密码"
      size="large"
      center
      clearable
      clear-trigger="always"
      :focus-when-clear="true"
      show-password
    >
      <template #prefix>
        <view class="i-carbon:locked text-20px dark:text-white" />
      </template>
    </wd-input>

    <wd-input
      v-model="model.password"
      placeholder="请输入新密码"
      size="large"
      center
      clearable
      clear-trigger="always"
      :focus-when-clear="true"
      show-password
    >
      <template #prefix>
        <view class="i-carbon:locked text-20px dark:text-white" />
      </template>
    </wd-input>

    <wd-input
      v-model="model.confirmPassword"
      placeholder="请再次输入新密码"
      size="large"
      center
      clearable
      clear-trigger="always"
      :focus-when-clear="true"
      show-password
    >
      <template #prefix>
        <view class="i-carbon:locked text-20px dark:text-white" />
      </template>
    </wd-input>
  </view>

  <view class="btn-box">
    <wd-button type="primary" :round="false" size="large" block @click="submit">
      确认修改
    </wd-button>
  </view>
</template>

<style scoped>
.input-box {
  padding-top: 25px;
  padding-bottom: 25px;
  display: flex;
  flex-direction: column;
  gap: 15px;
  text-align: right;

  :deep(.wd-input) {
    height: 46px;
    border-radius: 0;
    background: rgba(15, 23, 42, 0.04);
    border: 1px solid rgba(15, 23, 42, 0.12);
  }

  :deep(.wd-input__inner) {
    background: transparent;
  }

  :deep(.wd-input__suffix) {
    display: flex;
    align-items: center;
    gap: 10px;
    padding-right: 8px;
  }

  :deep(.wd-button) {
    min-width: 96px;
    padding: 0 10px;
    height: 30px;
    line-height: 30px;
  }

  .wd-text {
    margin-right: 10px;
  }
}

.btn-box {
  display: flex;
  flex-direction: column;
  padding: 20px 10px;
  gap: 20px;
}

.dark {
  .input-box {
    :deep(.wd-input) {
      background: rgba(255, 255, 255, 0.06);
      border-color: rgba(255, 255, 255, 0.14);
    }
  }
}
</style>
