<template>
  <el-dialog
    :model-value="modelValue"
    :title="file?.name || '文件预览'"
    width="min(900px, 92vw)"
    destroy-on-close
    @update:model-value="emit('update:modelValue', $event)"
  >
    <div v-if="file" class="preview">
      <el-image
        v-if="isImage"
        :src="file.url"
        :preview-src-list="[file.url]"
        fit="contain"
        class="image"
      />
      <iframe v-else-if="isPdf" :src="file.url" class="pdf" title="PDF 文件预览" />
      <el-empty v-else description="该文件类型暂不支持在线预览">
        <template #extra><el-button type="primary" @click="download">下载文件</el-button></template>
      </el-empty>
      <div v-if="isImage || isPdf" class="footer">
        <span>{{ file.name }} · {{ formatSize(file.size) }}</span>
        <el-button link type="primary" @click="download">下载</el-button>
      </div>
    </div>
    <el-empty v-else description="暂无文件" />
  </el-dialog>
</template>

<script setup lang="ts">
import { computed } from 'vue'
import { ElMessage } from 'element-plus'
import type { PreviewFile } from './type'

const props = defineProps<{ modelValue: boolean; file?: PreviewFile | null }>()
const emit = defineEmits<{
  (e: 'update:modelValue', value: boolean): void
  (e: 'download', file: PreviewFile): void
}>()

const ext = computed(() => {
  const path = (props.file?.name || props.file?.url || '').split('?')[0] ?? ''
  return path.split('.').pop()?.toLowerCase()
})
const isImage = computed(
  () =>
    !!props.file?.type?.startsWith('image/') ||
    ['png', 'jpg', 'jpeg', 'gif', 'webp', 'bmp', 'svg'].includes(ext.value || '')
)
const isPdf = computed(() => props.file?.type === 'application/pdf' || ext.value === 'pdf')

function formatSize(size?: number) {
  if (size == null) return '-'
  if (size < 1024) return `${size} B`
  if (size < 1024 * 1024) return `${(size / 1024).toFixed(1)} KB`
  return `${(size / 1024 / 1024).toFixed(1)} MB`
}
function download() {
  if (!props.file?.url) return ElMessage.warning('文件地址不存在')
  const link = document.createElement('a')
  link.href = props.file.url
  link.download = props.file.name
  link.target = '_blank'
  link.rel = 'noopener noreferrer'
  document.body.appendChild(link)
  link.click()
  link.remove()
  emit('download', props.file)
}
</script>

<style scoped>
.preview {
  min-height: 180px;
}
.image {
  display: block;
  width: 100%;
  max-height: 65vh;
}
.pdf {
  display: block;
  width: 100%;
  height: 65vh;
  border: 0;
}
.footer {
  display: flex;
  align-items: center;
  justify-content: space-between;
  gap: 12px;
  margin-top: 12px;
  color: var(--el-text-color-secondary);
  font-size: 13px;
}
</style>
