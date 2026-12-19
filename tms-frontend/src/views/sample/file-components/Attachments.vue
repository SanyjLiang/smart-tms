<template>
  <section class="sample-section">
    <h2>文件上传、预览与下载</h2>
    <el-card shadow="never" header="上传附件">
      <FileUpload
        v-model="attachments"
        :upload-fn="uploadLocally"
        accept="image/*,.pdf,.txt"
        :max-size="5"
        multiple
        list-type="text"
        tip="文件仅在当前演示页保留。点击文件名可预览。"
        @preview="openPreview"
        @remove="removeAttachment"
      />
      <el-table :data="attachments" empty-text="暂无已上传附件" class="attachment-table">
        <el-table-column prop="id" label="文件 ID" min-width="145" />
        <el-table-column prop="name" label="文件名" min-width="180" />
        <el-table-column label="操作" width="145">
          <template #default="{ $index }">
            <el-button link type="primary" @click="openPreview(attachments[$index])"
              >预览</el-button
            >
            <DownloadAction :file="attachments[$index]" />
          </template>
        </el-table-column>
      </el-table>
    </el-card>
    <el-card shadow="never" header="预览已有附件">
      <el-table :data="examples">
        <el-table-column prop="name" label="文件名" min-width="180" />
        <el-table-column prop="type" label="文件类型" min-width="160" />
        <el-table-column label="操作" width="145">
          <template #default="{ $index }">
            <el-button link type="primary" @click="openPreview(examples[$index])">预览</el-button>
            <DownloadAction :file="examples[$index]" />
          </template>
        </el-table-column>
      </el-table>
    </el-card>
    <FilePreview v-model="previewVisible" :file="previewFile" />
  </section>
</template>

<script setup lang="ts">
import { onBeforeUnmount, ref } from 'vue'
import FileUpload from '@/components/file-upload/FileUpload.vue'
import DownloadAction from '@/components/download-action/DownloadAction.vue'
import FilePreview from '@/components/file-preview/FilePreview.vue'
import type { FileItem } from '@/components/file-upload/type'
import samplePdf from './attachment-sample.pdf?url'

const attachments = ref<FileItem[]>([])
const previewFile = ref<FileItem>()
const previewVisible = ref(false)
const localUrls = new Set<string>()
let nextFileId = 1
let disposed = false

function createLocalUrl(blob: Blob) {
  const url = URL.createObjectURL(blob)
  localUrls.add(url)
  return url
}

const examples: FileItem[] = [
  { id: 'sample-image', name: '站点标志.jpg', url: '/logo.jpg', type: 'image/jpeg' },
  { id: 'sample-pdf', name: '附件示例.pdf', url: samplePdf, type: 'application/pdf' },
  {
    id: 'sample-text',
    name: '附件说明.txt',
    url: createLocalUrl(new Blob(['零壹 TMS 附件演示\n'], { type: 'text/plain;charset=utf-8' })),
    type: 'text/plain'
  }
]

async function uploadLocally(
  file: File,
  onProgress?: (percent: number) => void
): Promise<FileItem> {
  onProgress?.(35)
  await new Promise<void>((resolve) => window.setTimeout(resolve, 350))
  if (disposed) throw new Error('演示页已关闭')
  return {
    id: `sample-file-${nextFileId++}`,
    name: file.name,
    url: createLocalUrl(file),
    type: file.type,
    size: file.size
  }
}

function openPreview(file?: FileItem) {
  if (!file) return
  previewFile.value = file
  previewVisible.value = true
}

function removeAttachment(file: FileItem) {
  if (localUrls.delete(file.url)) URL.revokeObjectURL(file.url)
}

onBeforeUnmount(() => {
  disposed = true
  localUrls.forEach((url) => URL.revokeObjectURL(url))
})
</script>

<style scoped>
.sample-section {
  display: grid;
  gap: 16px;
}
.sample-section h2 {
  margin: 0;
}
.attachment-table {
  margin-top: 16px;
}
</style>
