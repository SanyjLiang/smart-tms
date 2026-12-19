<template>
  <div class="file-upload">
    <el-upload
      ref="uploadRef"
      :http-request="customUpload"
      :accept="accept"
      :limit="limit"
      :multiple="multiple"
      v-model:file-list="fileList"
      :auto-upload="autoUpload"
      :list-type="listType"
      :before-upload="handleBeforeUpload"
      :on-remove="handleRemove"
      :on-preview="handlePreview"
      :on-exceed="handleExceed"
      :on-progress="handleProgress"
      :on-success="handleSuccess"
      :on-error="handleError"
      :class="{ 'is-picture': listType === 'picture-card' }"
    >
      <template v-if="listType === 'picture-card'">
        <el-icon><Plus /></el-icon>
      </template>
      <template v-else>
        <el-button type="primary">
          <el-icon><Upload /></el-icon>
          选择文件
        </el-button>
      </template>
      <template #tip>
        <div v-if="tip" class="file-upload-tip">{{ tip }}</div>
      </template>
    </el-upload>
    <div v-if="progressPercent > 0 && progressPercent < 100" class="file-upload-progress">
      <el-progress :percentage="progressPercent" :stroke-width="6" />
    </div>
  </div>
</template>

<script setup lang="ts">
import { ref, watch } from 'vue'
import { ElMessage } from 'element-plus'
import { Plus, Upload } from '@element-plus/icons-vue'
import type {
  UploadInstance,
  UploadProgressEvent,
  UploadRequestOptions,
  UploadUserFile
} from 'element-plus'
import type { FileItem } from './type'

interface Props {
  uploadFn: (file: File, onProgress?: (percent: number) => void) => Promise<FileItem>
  accept?: string
  limit?: number
  maxSize?: number
  multiple?: boolean
  autoUpload?: boolean
  listType?: 'picture-card' | 'text'
  tip?: string
  modelValue?: FileItem[]
  minImageWidth?: number
  minImageHeight?: number
  requireUrl?: boolean
}

const props = withDefaults(defineProps<Props>(), {
  accept: 'image/*',
  limit: 5,
  maxSize: 10,
  multiple: false,
  autoUpload: true,
  listType: 'picture-card',
  tip: '',
  modelValue: () => [],
  minImageWidth: 0,
  minImageHeight: 0,
  requireUrl: true
})

const emit = defineEmits<{
  (e: 'update:modelValue', value: FileItem[]): void
  (e: 'change', value: FileItem[]): void
  (e: 'success', file: FileItem): void
  (e: 'error', err: unknown): void
  (e: 'preview', file: FileItem): void
  (e: 'remove', file: FileItem): void
  (e: 'exceed', files: File[]): void
}>()

type UploadRow = UploadUserFile & { attachment?: FileItem }

const uploadRef = ref<UploadInstance>()
const fileList = ref<UploadRow[]>([])
const progressPercent = ref(0)

/** 仅同步有业务附件数据的成功项，待上传图片的本地预览地址不算上传结果。 */
function normalize(list: UploadRow[]): FileItem[] {
  return list.flatMap((row) =>
    row.status === 'success' && row.attachment ? [{ ...row.attachment, status: 'success' }] : []
  )
}

function syncModel(list = fileList.value) {
  const normalized = normalize(list)
  emit('update:modelValue', normalized)
  emit('change', normalized)
}

function sameAsModel(value: FileItem[] | undefined, current: FileItem[]) {
  if (!value || value.length !== current.length) return false
  return value.every((item, index) => {
    const row = current[index]
    return (
      row != null &&
      row.id === item.id &&
      row.url === item.url &&
      row.name === item.name &&
      row.size === item.size &&
      row.type === item.type &&
      row.status === (item.status ?? 'success')
    )
  })
}

watch(
  () => props.modelValue,
  (value) => {
    // 值与当前已上传文件一致，说明是组件自己刚刚 emit 出去的，跳过重建，
    // 否则会把 el-upload 中正在上传/待上传的文件从列表里冲掉
    if (sameAsModel(value, normalize(fileList.value))) return
    fileList.value = (value || []).map((item) => ({
      name: item.name,
      url: item.url,
      size: item.size,
      status: item.status ?? 'success',
      attachment: { ...item }
    }))
  },
  { immediate: true, deep: true }
)

function checkImageSize(file: File): Promise<boolean> {
  if (!props.minImageWidth && !props.minImageHeight) return Promise.resolve(true)
  return new Promise((resolve) => {
    const img = new Image()
    const objectUrl = URL.createObjectURL(file)
    img.onload = () => {
      URL.revokeObjectURL(objectUrl)
      const valid =
        (!props.minImageWidth || img.width >= props.minImageWidth) &&
        (!props.minImageHeight || img.height >= props.minImageHeight)
      if (!valid)
        ElMessage.error(`图片尺寸过小，最小 ${props.minImageWidth}×${props.minImageHeight}px`)
      resolve(valid)
    }
    img.onerror = () => {
      URL.revokeObjectURL(objectUrl)
      ElMessage.error('图片读取失败')
      resolve(false)
    }
    img.src = objectUrl
  })
}

async function handleBeforeUpload(file: File) {
  if (file.size / 1024 / 1024 > props.maxSize) {
    ElMessage.error(`文件不能超过 ${props.maxSize}MB`)
    return false
  }
  if (props.listType === 'picture-card' && props.accept.includes('image')) {
    return checkImageSize(file)
  }
  return true
}

async function customUpload(options: UploadRequestOptions) {
  const item = await props.uploadFn(options.file, (percent) => {
    const value = Math.max(0, Math.min(99, Math.round(percent)))
    options.onProgress({ percent: value } as UploadProgressEvent)
  })
  if (item?.id == null || item.id === '') throw new Error('上传返回缺少文件 ID')
  if (props.requireUrl && !item.url) throw new Error('上传返回缺少 url')
  return item
}

function resetProgressIfIdle(files: UploadRow[]) {
  if (!files.some((row) => row.status === 'ready' || row.status === 'uploading')) {
    progressPercent.value = 0
  }
}

function handleSuccess(item: FileItem, file: UploadRow, files: UploadRow[]) {
  file.attachment = {
    ...item,
    size: item.size ?? file.size,
    type: item.type ?? file.raw?.type,
    status: 'success'
  }
  if (file.url?.startsWith('blob:') && file.url !== item.url) URL.revokeObjectURL(file.url)
  file.name = item.name
  file.url = item.url
  file.size = file.attachment.size
  syncModel(files)
  resetProgressIfIdle(files)
  emit('success', item)
  ElMessage.success('上传成功')
}

function handleError(error: unknown, _file: UploadRow, files: UploadRow[]) {
  resetProgressIfIdle(files)
  ElMessage.error(error instanceof Error ? error.message : '上传失败')
  emit('error', error)
}

function handleRemove(file: UploadRow, files: UploadRow[]) {
  syncModel(files)
  resetProgressIfIdle(files)
  if (file.attachment) emit('remove', { ...file.attachment })
}

function handlePreview(file: UploadRow) {
  if (file.attachment) emit('preview', { ...file.attachment })
}
function handleExceed(files: File[]) {
  ElMessage.warning(`最多上传 ${props.limit} 个文件`)
  emit('exceed', files)
}
function handleProgress(event: { percent?: number }) {
  progressPercent.value = Math.round(event.percent || 0)
}
function submit() {
  uploadRef.value?.submit()
}
function clear() {
  uploadRef.value?.clearFiles()
  fileList.value = []
  progressPercent.value = 0
  syncModel()
}
defineExpose({ submit, clear })
</script>

<style scoped>
.file-upload {
  width: 100%;
}
.file-upload-tip {
  margin-top: 6px;
  color: #909399;
  font-size: 12px;
  line-height: 1.5;
}
.file-upload-progress {
  margin-top: 10px;
}
.file-upload.is-picture :deep(.el-upload--picture-card),
.file-upload.is-picture :deep(.el-upload-list--picture-card .el-upload-list__item) {
  width: 100px;
  height: 100px;
}
.file-upload.is-picture :deep(.el-upload--picture-card) {
  line-height: 100px;
}
.file-upload :deep(.el-upload-list__item-name) {
  overflow: hidden;
  text-overflow: ellipsis;
  white-space: nowrap;
}
</style>
