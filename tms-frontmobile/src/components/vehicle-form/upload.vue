<script lang="ts" setup>
import { computed } from 'vue'
import { USE_MOCK } from '@/api/business/http'
import { buildUploadHeader } from '@/api/business/upload'

/**
 * 行内附件上传。
 *
 * c2 的附件字段是 string（不是 FileVO 数组），上传接口是 `/file/upload-file`。
 * mock 模式下关闭自动上传，直接把本地预览地址写进表单，方便 UI 联调；
 * `VITE_USE_MOCK=false` 时才真正上传并解析 `data:string`。
 */
interface Props {
  modelValue?: string
  limit?: number
}

const props = withDefaults(defineProps<Props>(), {
  modelValue: '',
  limit: 1,
})

const emit = defineEmits<{
  (e: 'update:modelValue', value: string): void
}>()

const BASE_URL = (import.meta.env.VITE_API_BASE_URL as string) || ''
const action = `${BASE_URL}/file/upload-file`
const headers = computed(() => buildUploadHeader())

function split(value?: string): string[] {
  return (value || '').split(',').map(item => item.trim()).filter(Boolean)
}

const fileItems = computed(() => split(props.modelValue).map((url, index) => ({
  uid: index + 1,
  url,
  name: `附件${index + 1}`,
  status: 'success',
})))

function emitUrls(urls: string[]) {
  emit('update:modelValue', urls.slice(0, props.limit).join(','))
}

function onChange(event: { fileList?: Array<{ url?: string }> }) {
  if (!USE_MOCK)
    return
  emitUrls((event.fileList || []).map(item => item.url || '').filter(Boolean))
}

function parseUploadResponse(response: any): string {
  let raw = response
  if (typeof raw === 'string') {
    try {
      raw = JSON.parse(raw)
    }
    catch {
      return raw
    }
  }
  if (raw && typeof raw === 'object' && 'data' in raw)
    raw = raw.data
  if (typeof raw === 'string')
    return raw
  if (raw && typeof raw === 'object')
    return String(raw.fileUrl || raw.fileKey || raw.url || '')
  return ''
}

function onSuccess(event: { file?: { response?: any } }) {
  if (USE_MOCK)
    return
  const value = parseUploadResponse(event.file?.response)
  if (!value)
    return
  const next = [...split(props.modelValue), value].slice(0, props.limit)
  emitUrls(next)
}

function onRemove(event: { file?: { url?: string } }) {
  const target = event.file?.url
  if (!target)
    return
  emitUrls(split(props.modelValue).filter(item => item !== target))
}
</script>

<template>
  <view class="vf-upload">
    <wd-upload
      :file-list="(fileItems as any)"
      :action="action"
      :header="headers"
      name="file"
      accept="image"
      :limit="limit"
      :multiple="limit > 1"
      :auto-upload="!USE_MOCK"
      :source-type="['album', 'camera']"
      :size-type="['compressed']"
      @change="onChange"
      @success="onSuccess"
      @remove="onRemove"
    />
    <text v-if="!modelValue" class="vf-upload__hint">
      点击 + 上传，单张图片
    </text>
  </view>
</template>

<style scoped>
.vf-upload {
  display: flex;
  align-items: center;
  gap: 8px;
  padding: 4px 0 6px;
}

.vf-upload__hint {
  font-size: 11px;
  color: var(--wot-text-auxiliary);
}

.dark .vf-upload__hint {
  color: rgba(255, 255, 255, 0.45);
}
</style>
