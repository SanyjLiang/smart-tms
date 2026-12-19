<template>
  <div v-if="files.length" class="waybill-attachments">
    <div v-for="(file, index) in files" :key="index" class="waybill-attachment">
      <template v-if="displayUrl(file)">
        <el-image
          v-if="isImage(file, displayUrl(file)!)"
          :src="displayUrl(file)!"
          :alt="attachmentName(file)"
          :preview-src-list="images"
          :initial-index="images.indexOf(displayUrl(file)!)"
          fit="cover"
          preview-teleported
        >
          <template #error><span>图片加载失败</span></template>
        </el-image>
        <a :href="displayUrl(file)!" target="_blank" rel="noopener noreferrer">
          {{ attachmentName(file) }}
        </a>
      </template>
      <span v-else :title="file.fileKey">
        {{ attachmentName(file) }}（{{ resolving(file) ? '地址加载中' : '暂无访问地址' }}）
      </span>
    </div>
  </div>
  <span v-else class="attachment-empty">暂无附件</span>
</template>

<script setup lang="ts">
import { computed, ref, watch } from 'vue'
import { attachmentName, normalizeAttachments } from '@/apis/waybill/attachments'
import { queryFileUrl } from '@/apis/waybill/files'
import type { WaybillAttachments, WaybillFile } from '@/apis/waybill/type'

const props = defineProps<{ attachments?: WaybillAttachments }>()
const files = computed(() => normalizeAttachments(props.attachments))
const resolved = ref<Record<string, string>>({})
const pending = ref<Set<string>>(new Set())

function fileKey(file: WaybillFile) {
  return String(file.fileKey ?? file.fileId ?? '')
}

function displayUrl(file: WaybillFile) {
  return file.fileUrl ?? resolved.value[fileKey(file)]
}

function resolving(file: WaybillFile) {
  return pending.value.has(fileKey(file))
}

const images = computed(() =>
  files.value.flatMap((file) => {
    const url = displayUrl(file)
    return url && isImage(file, url) ? [url] : []
  })
)

function isImage(file: WaybillFile, url: string) {
  return [file.fileName, file.fileKey, file.fileId, url].some((value) =>
    /\.(?:png|jpe?g|gif|webp|avif|bmp)(?:[?#]|$)/i.test(String(value ?? ''))
  )
}

/** 手机上传可能只保存 fileId / fileKey，这里批量换取可访问地址实现 PC 回显 */
async function resolveUrls() {
  for (const file of files.value) {
    const key = fileKey(file)
    if (file.fileUrl || !key || resolved.value[key] || pending.value.has(key)) continue
    pending.value = new Set(pending.value).add(key)
    const url = await queryFileUrl(key)
    const next = new Set(pending.value)
    next.delete(key)
    pending.value = next
    if (url) resolved.value = { ...resolved.value, [key]: url }
  }
}

watch(files, resolveUrls, { immediate: true, deep: true })
</script>

<style scoped>
.waybill-attachments {
  display: flex;
  flex-wrap: wrap;
  gap: 12px;
}
.waybill-attachment {
  display: grid;
  align-content: start;
  gap: 4px;
  max-width: 200px;
  overflow-wrap: anywhere;
}
.waybill-attachment .el-image {
  width: 92px;
  height: 68px;
  background: var(--el-fill-color-light);
}
.waybill-attachment a {
  color: var(--el-color-primary);
}
.attachment-empty {
  color: var(--el-text-color-secondary);
}
</style>
