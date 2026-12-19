<script lang="ts" setup>
import type { DriverProfile } from '@/api/mobile/drivers'
import type { FormSection } from '@/components/vehicle-form/types'
import { fetchDriver, saveDriver } from '@/api/mobile/drivers'
import VehicleFormPage from '@/components/vehicle-form/page.vue'

definePage({ name: 'driver-form', style: { navigationStyle: 'custom', navigationBarTitleText: '司机档案' } })

const router = useRouter()
const toast = useGlobalToast()
const profile = ref<DriverProfile>({ driverId: '', driverName: '', telephone: '', businessMode: 1, status: 1 })
const id = ref('')
const loading = ref(false)
const submitting = ref(false)
const error = ref('')

const basic: FormSection = {
  title: '司机信息',
  fields: [
    { prop: 'driverName', label: '姓名', type: 'input', required: true },
    { prop: 'telephone', label: '手机号', type: 'input', required: true },
    { prop: 'businessMode', label: '经营方式', type: 'select', options: [{ value: '1', label: '自营' }, { value: '2', label: '外协' }], required: true },
    { prop: 'vehicleClass', label: '准驾车型', type: 'input' },
    { prop: 'drivingLicenseNo', label: '驾驶证号', type: 'input' },
    { prop: 'remark', label: '备注', type: 'textarea' },
  ],
}
const documents: FormSection = {
  title: '证件资料',
  fields: [
    { prop: 'idCardFrontPic', label: '身份证人像面', type: 'upload' },
    { prop: 'idCardBackPic', label: '身份证国徽面', type: 'upload' },
    { prop: 'drivingLicenseFrontPic', label: '驾驶证正面', type: 'upload' },
    { prop: 'drivingLicenseBackPic', label: '驾驶证副页', type: 'upload' },
    { prop: 'validPeriodTo', label: '驾驶证有效期至', type: 'date' },
    { prop: 'qualificationCertificate', label: '从业资格证号', type: 'input' },
    { prop: 'qualificationCertificatePic', label: '从业资格证照片', type: 'upload' },
    { prop: 'qualificationCertificateEndDate', label: '资格证有效期至', type: 'date' },
  ],
}
const sections = computed(() => id.value ? [basic] : [basic, documents])

async function load() {
  loading.value = true
  error.value = ''
  try {
    profile.value = await fetchDriver(id.value)
  }
  catch (err) {
    error.value = err instanceof Error ? err.message : '司机档案加载失败'
  }
  finally {
    loading.value = false
  }
}

onLoad((query) => {
  id.value = String(query?.id ?? '')
  if (id.value)
    void load()
})

function updateField({ prop, value }: { prop: string, value: string }) {
  profile.value = { ...profile.value, [prop]: prop === 'businessMode' ? Number(value) : value }
}

async function submit() {
  if (loading.value || submitting.value || error.value)
    return
  const driverName = profile.value.driverName.trim()
  const telephone = profile.value.telephone.trim()
  if (!driverName || !/^1\d{10}$/.test(telephone)) {
    toast.error('请填写姓名和有效手机号')
    return
  }
  submitting.value = true
  try {
    await saveDriver({ ...profile.value, driverName, telephone })
    toast.success('司机档案已提交')
    router.back()
  }
  catch (err) {
    toast.error(err instanceof Error ? err.message : '提交失败')
  }
  finally {
    submitting.value = false
  }
}
</script>

<template>
  <view v-if="loading" class="p-4">
    <wd-loading />
  </view>
  <wd-button v-else-if="error" plain @click="load">
    {{ error }}，重试
  </wd-button>
  <vehicle-form-page
    v-else
    :title="id ? '编辑司机' : '新增司机'"
    :sections="sections"
    :model="profile"
    :submitting="submitting"
    @field-change="updateField"
    @submit="submit"
    @cancel="router.back()"
  />
</template>
