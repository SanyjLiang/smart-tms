<script setup lang="ts">
import type { FileVO } from '@/api/business/types'
import { sendFeedback } from '@/api/business/mine'
import { UPLOAD_FOLDER } from '@/api/business/upload'

definePage({ name: 'feedback', style: { navigationBarTitleText: '意见反馈', navigationBarBackgroundColor: '#2d7aff', navigationBarTextStyle: 'white' } })
const toast = useGlobalToast()
const feedback = ref('')
const photos = ref<FileVO[]>([])
const submitting = ref(false)
const uploads = ref({ uploading: 0, failed: 0 })
const blocked = computed(() => !feedback.value.trim() || submitting.value || uploads.value.uploading > 0 || uploads.value.failed > 0)

async function submitFeedback() {
  if (blocked.value)
    return
  submitting.value = true
  try {
    await sendFeedback(feedback.value, photos.value.map(file => file.fileKey))
    setTimeout(() => uni.navigateBack(), 700)
    feedback.value = ''
    photos.value = []
    toast.success('反馈已提交')
  }
  catch (e) {
    toast.error(e instanceof Error ? e.message : '提交失败，请重试')
  }
  finally {
    submitting.value = false
  }
}
</script>

<template>
  <view class="feedback">
    <view>反馈内容</view>
    <textarea v-model="feedback" :disabled="submitting" :maxlength="140" placeholder="请输入意见反馈内容" />
    <view class="counter">
      {{ feedback.length }}/140
    </view>
    <voucher-upload v-model="photos" label="反馈图片" :folder-type="UPLOAD_FOLDER.FEEDBACK" :max="6" :disabled="submitting" @state-change="uploads = $event" />
    <wd-button block :disabled="blocked" :loading="submitting" @click="submitFeedback">
      提交
    </wd-button>
  </view>
</template>

<style scoped>
.feedback { margin:12px; border-radius:10px; padding:18px 16px; background:#fff; color:#1f2329; font-size:15px; }
.feedback textarea { box-sizing:border-box; margin-top:12px; padding:12px; width:100%; height:130px; background:#f5f6f8; }
.counter { margin:8px 0 16px; color:#646a73; font-size:12px; }
.counter { text-align:right; }
</style>
