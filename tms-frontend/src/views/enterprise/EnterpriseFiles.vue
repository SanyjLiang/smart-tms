<template>
  <div class="files">
    <el-input v-if="simpleInput" :model-value="inputText" :aria-label="label"
      :type="multiple ? 'textarea' : 'text'" :rows="2" :placeholder="multiple ? '每行填写一个文件标识' : '文件标识或链接'"
      @update:model-value="updateInput" />
    <ul v-if="!simpleInput && files.length" class="file-list">
      <li v-for="(item, index) in files" :key="item.fileKey">
        {{ item.fileName || item.fileKey }}
        <el-button link type="danger" :aria-label="'移除 ' + item.fileName" @click="remove(index)">移除</el-button>
      </li>
    </ul>
    <FileUpload :upload-fn="upload" :accept="accept" :limit="multiple ? 10 : 1" :max-size="folder === 19 ? 300 : 10"
      :multiple="multiple" :require-url="encoding === 'objects'" list-type="text" @success="append" @remove="discard" />
  </div>
</template>

<script setup lang="ts">
import { computed } from 'vue'
import FileUpload from '@/components/file-upload/FileUpload.vue'
import type { FileItem } from '@/components/file-upload/type'
import { enterpriseMock, parseEnterpriseResponse, enterpriseFilePath } from '@/apis/enterprise'
import { useHttp } from '@/plugins/http'

interface UploadedFile {
  fileName: string
  fileKey: string
  fileUrl?: string
}
const props = withDefaults(defineProps<{
  label: string
  folder: number
  multiple?: boolean
  encoding?: 'key' | 'keys' | 'objects'
  accept?: string
}>(), { multiple: false, encoding: 'key', accept: '' })
const value = defineModel<any>()
const simpleInput = computed(() => props.encoding !== 'objects')
const files = computed<UploadedFile[]>(() => {
  const entries = Array.isArray(value.value) ? value.value : value.value ? [value.value] : []
  return entries.map((entry) => typeof entry === 'string' ? { fileName: entry.slice(entry.lastIndexOf('/') + 1), fileKey: entry } : entry)
})
const inputText = computed(() => files.value.map((file) => file.fileKey).join('\n'))

function updateInput(text: string) {
  value.value = props.multiple ? text.split('\n') : text
}

async function upload(file: File): Promise<FileItem> {
  if (enterpriseMock) return { name: file.name, id: 'local/' + encodeURIComponent(file.name), url: URL.createObjectURL(file), size: file.size }
  const response = await useHttp().postWithFile<UploadedFile>(enterpriseFilePath + '/upload', { file }, {
    params: { folderType: props.folder }, transformResponse: [parseEnterpriseResponse], additionalSuccessCodes: [0, 200]
  })
  if (![0, 200, 10000].includes(response.code) || !response.data?.fileKey)
    throw new Error(response.message || '文件上传失败')
  return { id: response.data.fileKey, url: response.data.fileUrl ?? '', name: response.data.fileName ?? file.name, size: file.size }
}

function store(entries: UploadedFile[]) {
  value.value = props.encoding === 'objects' ? entries
    : props.encoding === 'keys' ? entries.map((item) => item.fileKey)
    : entries[0]?.fileKey ?? ''
}

function append(file: FileItem) {
  const entry = { fileKey: file.id, fileName: file.name, fileUrl: enterpriseMock ? undefined : file.url || undefined }
  if (enterpriseMock) URL.revokeObjectURL(file.url)
  store(props.multiple ? [...files.value.filter((item) => item.fileKey !== file.id), entry] : [entry])
}
function discard(file: FileItem) {
  store(files.value.filter((item) => item.fileKey !== file.id))
}
function remove(index: number) {
  store(files.value.filter((_, i) => i !== index))
}
</script>

<style scoped>
.files { display: grid; gap: 8px; width: 100%; }
.file-list { margin: 0; padding-left: 18px; }
</style>
