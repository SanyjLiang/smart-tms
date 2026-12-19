<template>
  <el-button
    :type="type"
    :plain="plain"
    :disabled="disabled || loading"
    :loading="loading"
    @click="exportFile"
    ><slot>导出</slot></el-button
  >
</template>

<script setup lang="ts">
import { ref } from 'vue'
import { ElMessage } from 'element-plus'
import type { ExportFunction, ExportResponse } from './type'

const props = withDefaults(
  defineProps<{
    exportFn: ExportFunction
    params?: Record<string, any>
    filename?: string
    type?: 'primary' | 'success' | 'warning' | 'danger' | 'info' | 'default'
    plain?: boolean
    disabled?: boolean
  }>(),
  {
    filename: '导出数据.xlsx',
    type: 'default',
    plain: false,
    disabled: false
  }
)
const emit = defineEmits<{
  (e: 'success', filename: string): void
  (e: 'error', error: unknown): void
}>()
const loading = ref(false)

function saveBlob(blob: Blob, filename: string) {
  const url = URL.createObjectURL(blob)
  const link = document.createElement('a')
  link.href = url
  link.download = filename
  document.body.appendChild(link)
  link.click()
  link.remove()
  window.setTimeout(() => URL.revokeObjectURL(url), 1000)
}
async function exportFile() {
  if (loading.value || props.disabled) return
  loading.value = true
  try {
    const response = (await props.exportFn(props.params)) as ExportResponse | null | undefined
    const blob = response instanceof Blob ? response : response?.blob
    const filename =
      response instanceof Blob ? props.filename : response?.filename || props.filename
    if (!(blob instanceof Blob)) throw new Error('导出接口未返回有效文件')
    saveBlob(blob, filename)
    emit('success', filename)
    ElMessage.success('导出任务已完成')
  } catch (error: any) {
    emit('error', error)
    ElMessage.error(error?.message || '导出失败')
  } finally {
    loading.value = false
  }
}
</script>
