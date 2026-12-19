<template>
  <el-dialog
    :model-value="modelValue"
    :title="title"
    width="min(720px, 92vw)"
    :close-on-click-modal="!loading"
    :close-on-press-escape="!loading"
    @update:model-value="changeVisible"
    @closed="reset"
  >
    <div class="import">
      <div class="toolbar">
        <div>
          <strong>上传 Excel 文件</strong>
          <div class="tip">支持 .xlsx、.xls；请使用当前业务模块提供的导入模板。</div>
        </div>
        <el-button v-if="templateUrl" link type="primary" @click="downloadTemplate"
          >下载导入模板</el-button
        >
      </div>
      <el-upload
        ref="uploadRef"
        drag
        :auto-upload="false"
        :limit="1"
        :accept="accept"
        :disabled="loading"
        :on-change="fileChanged"
        :on-exceed="exceeded"
        :on-remove="fileRemoved"
      >
        <el-icon class="el-icon--upload"><UploadFilled /></el-icon>
        <div class="el-upload__text">将文件拖到此处，或 <em>点击选择</em></div>
        <template #tip
          ><div class="el-upload__tip">{{ accept }}，单次仅支持一个文件</div></template
        >
      </el-upload>
      <el-progress v-if="loading" :percentage="progress" />
      <el-alert
        v-if="result"
        :title="result.message || (result.success ? '导入完成' : '导入失败')"
        :type="result.success ? 'success' : 'error'"
        :closable="false"
        show-icon
        class="result"
      />
      <template v-if="result?.errors?.length">
        <div class="error-title">错误明细（{{ result.errors.length }} 条）</div>
        <el-table :data="result.errors" border max-height="280" size="small">
          <el-table-column prop="row" label="Excel 行号" width="110" />
          <el-table-column prop="reason" label="错误原因" min-width="220" show-overflow-tooltip />
          <el-table-column label="原始数据" min-width="180">
            <template #default="{ row }">
              <el-popover v-if="row.raw" placement="top" width="360" trigger="click">
                <pre class="raw">{{ JSON.stringify(row.raw, null, 2) }}</pre>
                <template #reference><el-button link type="primary">查看</el-button></template>
              </el-popover>
              <span v-else>-</span>
            </template>
          </el-table-column>
        </el-table>
      </template>
    </div>
    <template #footer>
      <el-button :disabled="loading" @click="changeVisible(false)">关闭</el-button>
      <el-button type="primary" :loading="loading" :disabled="!selectedFile" @click="submit"
        >开始导入</el-button
      >
    </template>
  </el-dialog>
</template>

<script setup lang="ts">
import { ref } from 'vue'
import { ElMessage } from 'element-plus'
import { UploadFilled } from '@element-plus/icons-vue'
import type { UploadFile, UploadInstance } from 'element-plus'
import type { ImportResult } from './type'

const props = withDefaults(
  defineProps<{
    modelValue: boolean
    importFn: (file: File, onProgress?: (percent: number) => void) => Promise<ImportResult>
    title?: string
    accept?: string
    templateUrl?: string
    templateName?: string
  }>(),
  {
    title: 'Excel 导入',
    accept: '.xlsx,.xls',
    templateName: '导入模板.xlsx'
  }
)

const emit = defineEmits<{
  (e: 'update:modelValue', value: boolean): void
  (e: 'success', result: ImportResult): void
  (e: 'error', error: unknown): void
}>()

const uploadRef = ref<UploadInstance>()
const selectedFile = ref<File>()
const loading = ref(false)
const progress = ref(0)
const result = ref<ImportResult>()

function changeVisible(value: boolean) {
  if (!loading.value) emit('update:modelValue', value)
}
function fileChanged(file: UploadFile) {
  selectedFile.value = file.raw
  result.value = undefined
}
function fileRemoved() {
  selectedFile.value = undefined
}
function exceeded() {
  ElMessage.warning('每次只能选择一个 Excel 文件')
}
function downloadTemplate() {
  if (!props.templateUrl) return
  const link = document.createElement('a')
  link.href = props.templateUrl
  link.download = props.templateName
  link.target = '_blank'
  link.rel = 'noopener noreferrer'
  document.body.appendChild(link)
  link.click()
  link.remove()
}
async function submit() {
  if (!selectedFile.value || loading.value) return
  const ext = selectedFile.value.name.split('.').pop()?.toLowerCase()
  if (!['xlsx', 'xls'].includes(ext || '')) return ElMessage.warning('请选择 .xlsx 或 .xls 文件')
  loading.value = true
  progress.value = 0
  result.value = undefined
  try {
    const response = await props.importFn(selectedFile.value, (value) => {
      progress.value = Math.max(0, Math.min(99, Math.round(value)))
    })
    result.value = response
    progress.value = 100
    if (response.success) {
      ElMessage.success(response.message || '导入成功')
      emit('success', response)
    } else {
      ElMessage.warning(response.message || '导入完成，请检查错误明细')
    }
  } catch (error: any) {
    emit('error', error)
    ElMessage.error(error?.message || '导入失败')
  } finally {
    loading.value = false
  }
}
function reset() {
  selectedFile.value = undefined
  result.value = undefined
  progress.value = 0
  uploadRef.value?.clearFiles()
}
</script>

<style scoped>
.toolbar {
  display: flex;
  justify-content: space-between;
  gap: 16px;
  margin-bottom: 18px;
}
.tip {
  margin-top: 6px;
  color: var(--el-text-color-secondary);
  font-size: 12px;
}
.result {
  margin-top: 16px;
}
.error-title {
  margin: 18px 0 10px;
  font-weight: 600;
}
.raw {
  max-height: 260px;
  overflow: auto;
  white-space: pre-wrap;
  word-break: break-all;
  font-size: 12px;
}
</style>
