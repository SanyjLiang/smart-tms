<script lang="ts" setup>
import type { VehicleFormModel } from '@/components/vehicle-form/types'
import { onLoad } from '@dcloudio/uni-app'
import { reactive, ref } from 'vue'
import { fetchVehicleDetail, saveVehicle } from '@/api/mobile/vehicle'
import { validateVehicle, vehicleSections } from '@/components/vehicle-form/schema/vehicle'
import { createVehicleModel } from '@/components/vehicle-form/types'

definePage({
  name: 'vehicle-form',
  type: 'page',
  style: {
    navigationStyle: 'custom',
    navigationBarTitleText: '车辆信息',
  },
})

const router = useRouter()
const toast = useGlobalToast()

const model = reactive<VehicleFormModel>(createVehicleModel())
const submitting = ref(false)
const loading = ref(false)

onLoad(async (query) => {
  const id = String(query?.id ?? '')
  if (!id)
    return
  loading.value = true
  try {
    const detail = await fetchVehicleDetail(id)
    Object.assign(model, detail)
  }
  catch (error) {
    toast.error((error as Error).message || '车辆详情加载失败')
  }
  finally {
    loading.value = false
  }
})

async function handleSubmit() {
  if (submitting.value)
    return
  const error = validateVehicle(model)
  if (error) {
    toast.error(error)
    return
  }
  submitting.value = true
  try {
    await saveVehicle(model)
    toast.success('提交成功')
    setTimeout(() => router.back(), 300)
  }
  catch (err) {
    toast.error((err as Error).message || '提交失败')
  }
  finally {
    submitting.value = false
  }
}

function handleFieldChange(payload: { prop: string, value: string }) {
  (model as unknown as Record<string, any>)[payload.prop] = payload.value
}

function handleCancel() {
  router.back()
}
</script>

<template>
  <vehicle-form-page
    title="车辆信息"
    :sections="vehicleSections"
    :model="model"
    :submitting="submitting || loading"
    submit-text="提交审核"
    @field-change="handleFieldChange"
    @submit="handleSubmit"
    @cancel="handleCancel"
  />
</template>
