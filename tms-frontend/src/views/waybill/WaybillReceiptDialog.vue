<template>
  <el-dialog
    v-model="visible"
    title="上传回单"
    width="min(520px, 92vw)"
    append-to-body
    destroy-on-close
    :close-on-click-modal="false"
    @open="initForm"
  >
    <el-form label-width="72px" label-suffix=":">
      <el-form-item label="回单" required>
        <FileUpload
          v-model="files"
          :upload-fn="uploadFile"
          :limit="1"
          accept="image/*,.pdf"
          list-type="picture-card"
          tip="支持图片或 PDF，单个不超过 10MB"
        />
      </el-form-item>
    </el-form>

    <template #footer>
      <el-button @click="visible = false">取消</el-button>
      <el-button type="primary" :loading="submitting" @click="submit">保存</el-button>
    </template>
  </el-dialog>
</template>

<script setup lang="ts">
import { computed, ref } from 'vue'
import { ElMessage } from 'element-plus'
import { uploadWaybillReceipt } from '@/apis/waybill'
import { uploadWaybillFile } from '@/apis/waybill/options'
import FileUpload from '@/components/file-upload/FileUpload.vue'
import type { FileItem } from '@/components/file-upload/type'

const props = defineProps<{
  modelValue: boolean
  waybillId?: string | number
}>()

const emit = defineEmits<{
  'update:modelValue': [value: boolean]
  success: []
}>()

const visible = computed({
  get: () => props.modelValue,
  set: (value: boolean) => emit('update:modelValue', value)
})

const submitting = ref(false)
const files = ref<FileItem[]>([])

async function uploadFile(file: File): Promise<FileItem> {
  const { key, name } = await uploadWaybillFile(file)
  return { id: key, url: key, name, size: file.size, type: file.type, status: 'success' }
}

function initForm() {
  files.value = []
}

async function submit() {
  if (props.waybillId == null || submitting.value) return
  const attachment = files.value[0]?.id
  if (!attachment) {
    ElMessage.warning('请先上传回单')
    return
  }
  submitting.value = true
  try {
    await uploadWaybillReceipt({ waybillId: props.waybillId, receiptAttachment: attachment })
    ElMessage.success('回单已上传')
    visible.value = false
    emit('success')
  } catch (error) {
    ElMessage.error(error instanceof Error ? error.message : '上传回单失败')
  } finally {
    submitting.value = false
  }
}
</script>
