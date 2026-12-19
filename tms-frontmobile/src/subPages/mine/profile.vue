<script lang="ts" setup>
import type { AmapSelectedLocation } from '@/composables/types/amap'
import { getProfile, updateProfile } from '@/api/business/account'

definePage({
  name: 'profile',
  type: 'page',
  style: {
    navigationBarTitleText: '个人信息',
  },
})

const router = useRouter()
const toast = useGlobalToast()
const globalLoading = useGlobalLoading()

const userStore = useUserStore()
const { userInfo } = storeToRefs(userStore)
const hasBoundPhone = computed(() => Boolean(userInfo.value.phone))

function maskPhone(value: string) {
  if (!/^1\d{10}$/.test(value))
    return value
  return value.replace(/^(\d{3})\d{4}(\d{4})$/, '$1****$2')
}

const displayPhone = computed(() => {
  const phone = userInfo.value.phone || ''
  return phone ? maskPhone(phone) : '未绑定'
})

const model = reactive<{
  nickName: string
  sex: string
}>({
  nickName: userInfo.value.nickName || '',
  sex: userInfo.value.sex || '未知',
})

const editable = computed(() => userStore.role === 'staff')
const version = ref<string>()
const loaded = ref(false)
onMounted(async () => {
  if (!editable.value)
    return
  try {
    const data = await getProfile()
    model.nickName = data.actualName
    model.sex = ['男', '女'][data.gender] || '未知'
    Object.assign(userStore.userInfo, { nickName: model.nickName, sex: model.sex, phone: data.phone || '' })
    version.value = data.updateTime
    loaded.value = true
  }
  catch (error) {
    toast.error(error instanceof Error ? error.message : '个人信息加载失败')
  }
})
const showSexSheet = ref(false)
/** 家庭住址地图弹窗的显隐状态。 */
const showAddressPicker = ref(false)
/** 表单内暂存地址；仅在用户点击页面“保存”后写入 userStore。 */
const homeLocation = ref<AmapSelectedLocation | null>(userInfo.value.homeLocation || null)
const sexOptions = [
  { label: '男', value: '男' },
  { label: '女', value: '女' },
  { label: '未知', value: '未知' },
]

function openSexPicker() {
  showSexSheet.value = true
}

function closeSexPicker() {
  showSexSheet.value = false
}

function selectSex(option: { label: string, value: string }) {
  model.sex = option.value
  closeSexPicker()
}

/**
 * 地址选择器确认回调。
 *
 * 选择器已经通过 v-model 回填 homeLocation，这里补充用户反馈；
 * 实际持久化仍由页面底部的“保存”按钮统一完成。
 */
function handleAddressConfirm(location: AmapSelectedLocation) {
  homeLocation.value = location
  toast.success({ msg: '家庭住址已更新，保存后生效', duration: 1600 })
}

async function save() {
  if (!model.nickName.trim()) {
    toast.error({ msg: '请输入昵称', duration: 2000 })
    return
  }
  try {
    globalLoading.loading('网络加载中...')
    await updateProfile({ actualName: model.nickName.trim(), gender: sexOptions.findIndex(item => item.value === model.sex), updateTime: version.value })
    userStore.userInfo = {
      ...userStore.userInfo,
      nickName: model.nickName.trim(),
      sex: model.sex,
      // 地址和经纬度作为一个整体持久化，避免只保存文本后无法再次定位。
      homeLocation: homeLocation.value,
    }
    toast.success({ msg: '保存成功', duration: 1200 })
    router.back()
  }
  catch (error) {
    toast.error(error instanceof Error ? error.message : '保存失败')
  }
  finally {
    globalLoading.close()
  }
}

function goBindPhone() {
  router.push({ name: 'phone-bind' })
}

function goChangePhone() {
  router.push({ name: 'phone-change' })
}

function goChangePassword() {
  router.push({ name: 'password' })
}
</script>

<template>
  <title-block title="基础信息" transparent custom-class="mb-0!">
    <wd-cell-group border custom-class="overflow-hidden">
      <wd-input v-model="model.nickName" :readonly="!loaded" label="昵称" label-width="80px" clearable placeholder="请输入昵称" />
      <wd-cell title="手机号">
        <view class="flex items-center justify-end gap-2">
          <text>{{ displayPhone }}</text>
        </view>
      </wd-cell>
      <wd-cell title="性别" :is-link="loaded" @click="loaded && openSexPicker()">
        <view class="flex items-center justify-end gap-2">
          <text>{{ model.sex }}</text>
        </view>
      </wd-cell>
      <!-- 家庭住址通过地图弹窗选择，不直接展示编辑输入框 -->
      <wd-cell v-if="editable" title="家庭住址" is-link @click="showAddressPicker = true">
        <view class="home-address" :class="{ 'is-empty': !homeLocation }">
          {{ homeLocation?.address || '请选择家庭住址' }}
        </view>
      </wd-cell>
    </wd-cell-group>
  </title-block>

  <title-block v-if="editable && loaded" title="账号安全" transparent custom-class="mb-1!">
    <wd-cell-group border custom-class="overflow-hidden">
      <wd-cell v-if="!hasBoundPhone" title="绑定手机号" is-link @click="goBindPhone" />
      <wd-cell v-else title="更换手机号" is-link @click="goChangePhone" />
      <wd-cell title="修改密码" is-link @click="goChangePassword" />
    </wd-cell-group>
  </title-block>

  <view v-if="loaded" class="btn-box">
    <wd-button type="primary" :round="false" size="large" block @click="save">
      保存
    </wd-button>
  </view>

  <wd-action-sheet
    v-model="showSexSheet"
    title="选择性别"
    :close-on-click-action="true"
    @cancel="closeSexPicker"
  >
    <view class="px-4 pb-4">
      <view
        v-for="option in sexOptions"
        :key="option.value"
        class="flex items-center justify-between border-b border-gray-100 py-3 last:border-b-0 dark:border-gray-700"
        @click="selectSex(option)"
      >
        <text class="text-4 text-gray-800 dark:text-gray-200">
          {{ option.label }}
        </text>
        <wd-icon v-if="model.sex === option.value" name="check" color="#3b82f6" size="20px" />
      </view>
    </view>
    <wd-gap :height="50" />
  </wd-action-sheet>

  <!-- 弹窗模式地址选择器；内嵌和弹窗共用同一个选择组件 -->
  <amap-location-picker
    v-model="homeLocation"
    v-model:visible="showAddressPicker"
    mode="popup"
    title="设置家庭住址"
    :height="360"
    confirm-text="使用该位置"
    @confirm="handleAddressConfirm"
  />
</template>

<style scoped>
.home-address {
  max-width: 240px;
  margin-left: auto;
  color: var(--wot-text-secondary);
  font-size: 13px;
  line-height: 1.45;
  text-align: right;
}

.home-address.is-empty {
  color: rgba(15, 23, 42, 0.38);
}

.dark .home-address {
  color: rgba(255, 255, 255, 0.72);
}

.dark .home-address.is-empty {
  color: rgba(255, 255, 255, 0.38);
}

.btn-box {
  display: flex;
  flex-direction: column;
  padding: 20px 10px;
  gap: 20px;
}
</style>
