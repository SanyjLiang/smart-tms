<script lang="ts" setup>
import type { RecordField } from '@/types/mobile'
import { auditDriver, driverAuditStatus, fetchDriver } from '@/api/mobile/drivers'
import { auditTrailer, auditVehicle, fetchTrailerDetail, fetchVehicleDetail } from '@/api/mobile/vehicle'
import { getAuditStatus } from '@/constants/mobile'

definePage({ name: 'certificate-detail', style: { navigationBarTitleText: '证件详情' } })

type Kind = 'driver' | 'vehicle' | 'trailer'
interface CertificateDetail {
  name: string
  status?: string
  fields: RecordField[]
  photos: { label: string, file?: string }[]
}

const id = ref('')
const kind = ref<Kind>()
const status = ref('')
const detail = ref<CertificateDetail>()
const loading = ref(false)
const submitting = ref(false)
const visible = ref(false)
const error = ref('')
const toast = useGlobalToast()
const router = useRouter()
const { isStaff } = useRole()

const nameByKind = { driver: '司机', vehicle: '车辆', trailer: '挂车' }
const submitAudit = { driver: auditDriver, vehicle: auditVehicle, trailer: auditTrailer }

async function loadCertificate(type: Kind, id: string): Promise<CertificateDetail> {
  if (type === 'driver') {
    const row = await fetchDriver(id)
    return {
      name: row.driverName,
      status: driverAuditStatus(row.auditStatus),
      fields: [
        { label: '手机号', value: row.telephone },
        { label: '驾驶证号', value: row.drivingLicenseNo || row.drivingLicense },
        { label: '准驾车型', value: row.vehicleClass },
        { label: '驾照有效期至', value: row.validPeriodTo },
        { label: '从业资格证号', value: row.qualificationCertificate },
        { label: '资格证有效期至', value: row.qualificationCertificateEndDate },
        { label: '备注', value: row.remark },
      ],
      photos: [
        { label: '身份证人像面', file: row.idCardFrontPicUrl || row.idCardFrontPic },
        { label: '身份证国徽面', file: row.idCardBackPicUrl || row.idCardBackPic },
        { label: '驾驶证正面', file: row.drivingLicenseFrontPicUrl || row.drivingLicenseFrontPic },
        { label: '驾驶证副页', file: row.drivingLicenseBackPicUrl || row.drivingLicenseBackPic },
        { label: '从业资格证', file: row.qualificationCertificatePicUrl || row.qualificationCertificatePic },
      ],
    }
  }

  const row = type === 'vehicle' ? await fetchVehicleDetail(id) : await fetchTrailerDetail(id)
  const fields: RecordField[] = [
    { label: '所有人', value: row.owner },
    { label: '车辆类型', value: row.vehicleType },
    { label: '车辆识别代号', value: row.vin },
    { label: '注册日期', value: row.registerDate },
    { label: '发证日期', value: row.issueDate },
  ]
  const photos = [
    { label: '行驶证主页', file: row.drivingLicenseFile },
    { label: '行驶证副页', file: row.drivingLicenseCopyFile },
  ]
  if ('roadTransportCertNo' in row) {
    fields.push({ label: '道路运输证号', value: row.roadTransportCertNo }, { label: '道路运输证有效期至', value: row.roadTransportExpireDate })
    photos.push({ label: '道路运输证', file: row.roadTransportFile })
  }
  return { name: row.plateNo, status: row.auditStatus, fields, photos }
}

async function load() {
  loading.value = true
  error.value = ''
  try {
    if (!id.value || !kind.value)
      throw new Error('缺少有效的证件编号')
    detail.value = await loadCertificate(kind.value, id.value)
    uni.setNavigationBarTitle({ title: `${nameByKind[kind.value]}证件详情` })
  }
  catch (err) {
    detail.value = undefined
    error.value = err instanceof Error ? err.message : '证件加载失败'
  }
  finally {
    loading.value = false
  }
}

onLoad((query) => {
  id.value = String(query?.id ?? '')
  const type = query?.kind
  if (type === 'driver' || type === 'vehicle' || type === 'trailer')
    kind.value = type
  status.value = String(query?.status ?? '')
})
onShow(load)

const currentStatus = computed(() => detail.value?.status || status.value)

async function audit(payload: { auditStatus: 3 | 4, auditRemark: string }) {
  if (!kind.value || !isStaff.value || submitting.value || currentStatus.value !== 'pending')
    return
  const passed = payload.auditStatus === 3
  if (!passed && !payload.auditRemark) {
    toast.error('请输入驳回原因')
    return
  }
  submitting.value = true
  try {
    await submitAudit[kind.value](id.value, passed ? 2 : 3, payload.auditRemark)
    toast.success(passed ? '审核通过' : '已驳回')
    visible.value = false
    router.back()
  }
  catch (err) {
    toast.error(err instanceof Error ? err.message : '审核失败')
  }
  finally {
    submitting.value = false
  }
}
</script>

<template>
  <view class="pb-6">
    <view v-if="loading" class="p-4">
      <wd-loading />
    </view>
    <wd-button v-else-if="error" plain @click="load">
      {{ error }}，重试
    </wd-button>
    <template v-else-if="detail">
      <detail-section :title="detail.name">
        <template #right>
          <wd-tag :type="getAuditStatus(currentStatus).color">
            {{ getAuditStatus(currentStatus).label }}
          </wd-tag>
        </template>
        <detail-field-list :fields="detail.fields" />
      </detail-section>
      <detail-section v-for="photo in detail.photos" :key="photo.label" :title="photo.label">
        <detail-photo-group :files="photo.file || ''" layout="grid" />
      </detail-section>
      <view class="flex gap-2 p-3">
        <wd-button v-if="isStaff && kind === 'driver'" plain @click="router.push({ name: 'driver-form', params: { id } })">
          编辑司机
        </wd-button>
        <wd-button v-if="isStaff && currentStatus === 'pending'" @click="visible = true">
          证件审核
        </wd-button>
      </view>
      <audit-dialog v-model:visible="visible" :loading="submitting" @confirm="audit" />
    </template>
  </view>
</template>
