<script lang="ts" setup>
import { bindPhone as updatePhone, sendBindingCode } from '@/api/business/account'

const props = defineProps<{ change?: boolean }>()
const router = useRouter()
const toast = useGlobalToast()
const globalLoading = useGlobalLoading()

const userStore = useUserStore()
const { userInfo } = storeToRefs(userStore)

const hasBoundPhone = computed(() => Boolean(userInfo.value?.phone))

const model = reactive<{
  phone: string
  code: string
}>({
  phone: '',
  code: '',
})

const smsCountdown = ref(0)
let smsTimer: ReturnType<typeof setInterval> | null = null

function normalizePhoneInput(value: string) {
  return value.replace(/\D/g, '').slice(0, 11)
}

function normalizeCodeInput(value: string) {
  return value.replace(/\D/g, '').slice(0, 8)
}

watch(() => model.phone, (value) => {
  const normalized = normalizePhoneInput(value)
  if (value !== normalized)
    model.phone = normalized
})

watch(() => model.code, (value) => {
  const normalized = normalizeCodeInput(value)
  if (value !== normalized)
    model.code = normalized
})

onMounted(() => {
  if (Boolean(props.change) !== hasBoundPhone.value)
    router.replace({ name: hasBoundPhone.value ? 'phone-change' : 'phone-bind' })
})

const sending = ref(false)
const saving = ref(false)
onUnmounted(() => {
  if (smsTimer)
    clearInterval(smsTimer)
})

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

async function sendBindPhoneCode() {
  if (!/^1\d{10}$/.test(model.phone)) {
    toast.error({ msg: '请输入正确的手机号', duration: 2000 })
    return
  }
  if (smsCountdown.value > 0 || sending.value)
    return
  sending.value = true
  try {
    await sendBindingCode(model.phone)
    startSmsCountdown()
    toast.success('验证码已发送')
  }
  catch (error) {
    toast.error(error instanceof Error ? error.message : '发送失败')
  }
  finally {
    sending.value = false
  }
}

async function bindPhone() {
  if (saving.value)
    return
  if (!/^1\d{10}$/.test(model.phone)) {
    toast.error({ msg: '请输入正确的手机号', duration: 2000 })
    return
  }
  if (!/^\d{4,8}$/.test(model.code)) {
    toast.error({ msg: '请输入验证码', duration: 2000 })
    return
  }
  try {
    saving.value = true
    globalLoading.loading('正在保存…')
    await updatePhone(model.phone, model.code)
    toast.success('手机号已更新')
    router.back()
  }
  catch (error) {
    toast.error(error instanceof Error ? error.message : '保存失败')
  }
  finally {
    saving.value = false
    globalLoading.close()
  }
}
</script>

<template>
  <view class="page">
    <wd-cell v-if="change" title="当前手机号" :value="userInfo.phone.replace(/(\d{3})\d{4}(\d{4})/, '$1****$2')" />
    <view class="input-box bg-white dark:bg-[var(--wot-dark-background2)]">
      <wd-input
        v-model="model.phone"
        placeholder="请输入新手机号"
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
          <view class="i-carbon:phone text-22px dark:text-white" />
        </template>
      </wd-input>

      <wd-input
        v-model="model.code"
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
          <view class="i-carbon:password text-19px dark:text-white" />
        </template>
        <template #suffix>
          <wd-button size="small" :disabled="smsCountdown > 0" :round="false" @click="sendBindPhoneCode">
            {{ smsCountdown > 0 ? `${smsCountdown}s` : '获取验证码' }}
          </wd-button>
        </template>
      </wd-input>
    </view>

    <view class="btn-box">
      <wd-button type="primary" :round="false" size="large" block @click="bindPhone">
        {{ change ? '确认更换' : '确认绑定' }}
      </wd-button>
    </view>
  </view>
</template>

<style scoped>
.page {
  padding: 14px 12px 0;
}

.input-box {
  padding-top: 15px;
  padding-bottom: 15px;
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
}

.btn-box {
  display: flex;
  flex-direction: column;
  padding: 15px 10px 0;
  gap: 12px;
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
