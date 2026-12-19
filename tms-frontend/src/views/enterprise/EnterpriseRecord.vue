<template>
  <el-descriptions border :column="2">
    <el-descriptions-item v-for="item in fields" :key="item.key" :label="item.label"
      :span="['textarea', 'lines'].includes(item.type ?? '') ? 2 : 1">
      <el-space v-if="downloadable(item.key).length" wrap>
        <el-button v-for="file in downloadable(item.key)" :key="file.key" link type="primary" @click="openFile(file.key)">
          {{ file.name }}
        </el-button>
      </el-space>
      <span v-else class="record-value">{{ displayValue(item, record[item.key]) }}</span>
    </el-descriptions-item>
  </el-descriptions>
</template>

<script setup lang="ts">
import { ElMessage } from 'element-plus'
import { enterpriseMock, enterpriseRequest } from '@/apis/enterprise'
import type { EnterpriseRow } from '@/apis/enterprise'
import type { Field } from './definitions'
import { displayValue } from './format'

const props = defineProps<{ record: EnterpriseRow; fields: Field[] }>()
const fileFields = ['attachment', 'feedbackAttachment', 'appFile', 'imgKey', 'enterpriseLogo', 'businessLicense']

function downloadable(field: string) {
  const value = props.record[field]
  if (!fileFields.includes(field) || value == null || value === '') return []
  return (Array.isArray(value) ? value : [value]).flatMap((entry) => {
    const key = typeof entry === 'string' ? entry : entry?.fileKey
    if (!key) return []
    return [{ key: String(key), name: entry?.fileName ?? String(key).slice(String(key).lastIndexOf('/') + 1) }]
  })
}

function hasHttpProtocol(url: string) {
  const value = url.toLowerCase()
  return value.startsWith('https://') || value.startsWith('http://')
}

async function openFile(key: string) {
  try {
    const url = hasHttpProtocol(key) ? key
      : enterpriseMock ? undefined : await enterpriseRequest<string>('get', '/file/query-url', undefined, { fileKey: key })
    if (!url || !hasHttpProtocol(url)) throw new Error('当前文件没有可访问的下载地址')
    const link = document.createElement('a')
    link.href = url
    link.target = '_blank'
    link.rel = 'noopener noreferrer'
    link.click()
  } catch (cause) {
    ElMessage.error(cause instanceof Error ? cause.message : '文件地址查询失败')
  }
}
</script>

<style scoped>
.record-value { white-space: pre-wrap; overflow-wrap: anywhere; }
</style>
