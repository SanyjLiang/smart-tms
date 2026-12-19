<script lang="ts" setup>
import type { TrailerFormModel } from '@/components/vehicle-form/types'
import { onLoad } from '@dcloudio/uni-app'
import { reactive, ref } from 'vue'
import { fetchTrailerDetail, saveTrailer } from '@/api/mobile/vehicle'
import { trailerSections, validateTrailer } from '@/components/vehicle-form/schema/trailer'
import { createTrailerModel } from '@/components/vehicle-form/types'

definePage({
  name: 'trailer-form',
  type: 'page',
  style: {
    navigationStyle: 'custom',
    navigationBarTitleText: '挂车信息',
  },
})

const router = useRouter()
const toast = useGlobalToast()

const model = reactive<TrailerFormModel>(createTrailerModel())
const submitting = ref(false)
const loading = ref(false)

onLoad(async (query) => {
  const id = String(query?.id ?? '')
  if (!id)
    return
  loading.value = true
  try {
    const detail = await fetchTrailerDetail(id)
    Object.assign(model, detail)
  }
  catch (error) {
    toast.error((error as Error).message || '挂车详情加载失败')
  }
  finally {
    loading.value = false
  }
})

async function handleSubmit() {
  if (submitting.value)
    return
  const error = validateTrailer(model)
  if (error) {
    toast.error(error)
    return
  }
  submitting.value = true
  try {
    await saveTrailer(model)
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
    title="挂车信息"
    :sections="trailerSections"
    :model="model"
    :submitting="submitting || loading"
    submit-text="提交审核"
    @field-change="handleFieldChange"
    @submit="handleSubmit"
    @cancel="handleCancel"
  />
</template>
