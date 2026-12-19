<template>
  <el-button :type="type" :link="link" :disabled="!file?.url" @click="download">
    <slot>下载</slot>
  </el-button>
</template>

<script setup lang="ts">
import { ElMessage } from 'element-plus'
import type { DownloadFile } from './type'

const props = withDefaults(
  defineProps<{
    file?: DownloadFile
    type?: 'primary' | 'success' | 'warning' | 'danger' | 'info'
    link?: boolean
  }>(),
  { type: 'primary', link: true }
)

const emit = defineEmits<{ (e: 'success', file: DownloadFile): void }>()

function download() {
  if (!props.file?.url) return
  try {
    const link = document.createElement('a')
    link.href = props.file.url
    link.download = props.file.name
    link.target = '_blank'
    link.rel = 'noopener noreferrer'
    document.body.appendChild(link)
    link.click()
    link.remove()
    emit('success', props.file)
  } catch (error: any) {
    ElMessage.error(error?.message || '下载失败')
  }
}
</script>
