<template>
  <section class="file-page">
    <el-alert type="info" :closable="false" show-icon>
      <template #title>
        统一文件中心维护 t_file 记录：上传后的附件在这里统一查看、下载与清理；合同、运单等业务附件也登记在此。
      </template>
    </el-alert>

    <ListPage
      ref="listRef"
      table-id="system-file"
      row-key="fileId"
      title="文件管理"
      :user-id="user.user?.id"
      :fields="fields"
      :columns="columns"
      :defaults="defaults"
      :load="load"
      selectable
    >
      <template #metrics>
        <div class="file-metrics">
          <div class="metric">
            <el-text type="info">文件总数</el-text>
            <b>{{ stats.total }}</b>
          </div>
          <div class="metric">
            <el-text type="info">占用空间</el-text>
            <b>{{ formatFileSize(stats.totalSize) }}</b>
          </div>
          <div class="metric">
            <el-text type="info">图片</el-text>
            <b>{{ stats.image }}</b>
          </div>
          <div class="metric">
            <el-text type="info">货主相关</el-text>
            <b>{{ stats.folderShipper }}</b>
          </div>
        </div>
      </template>
      <template #actions="{ selected }">
        <el-button type="primary" @click="openUpload">上传文件</el-button>
        <el-button
          type="danger"
          plain
          :disabled="!(selected as FileRow[]).length"
          @click="removeRows((selected as FileRow[]).map((row) => row.fileId))"
        >
          删除所选
        </el-button>
        <el-text type="info" size="small">删除仅移除文件中心记录，不影响已归档业务附件</el-text>
      </template>
      <template #cell="{ row, column }">
        <el-tag v-if="column.prop === 'folderType'" effect="plain" :type="row.folderType === 2 ? 'warning' : 'info'">
          {{ folderTypeText(row.folderType) }}
        </el-tag>
        <el-tag v-else-if="column.prop === 'fileType'" effect="plain">{{ row.fileType }}</el-tag>
        <span v-else-if="column.prop === 'fileSize'">{{ formatFileSize(row.fileSize) }}</span>
        <span v-else-if="column.prop === 'fileKey'" class="code">{{ row.fileKey }}</span>
        <span v-else-if="column.prop === '__ops__'" class="row-actions">
          <el-button link type="primary" :disabled="!row.url" @click="openPreview(row as FileRow)">预览</el-button>
          <DownloadAction :file="toAttachment(row as FileRow)" />
          <el-button link type="primary" @click="openEdit(row as FileRow)">编辑</el-button>
          <el-button link type="danger" @click="removeRows([row.fileId])">删除</el-button>
        </span>
        <template v-else>{{ row[column.prop] ?? '—' }}</template>
      </template>
    </ListPage>

    <el-dialog v-model="uploadVisible" title="上传文件" width="620px" destroy-on-close>
      <el-form label-width="90px">
        <el-form-item label="所属文件夹">
          <el-select v-model="uploadForm.folderType" style="width: 220px">
            <el-option v-for="item in FOLDER_TYPE_OPTIONS" :key="item.value" :label="item.label" :value="item.value" />
          </el-select>
        </el-form-item>
        <el-form-item label="备注">
          <el-input v-model="uploadForm.remark" maxlength="100" placeholder="选填，方便后续检索" />
        </el-form-item>
        <el-form-item label="选择文件">
          <FileUpload
            v-model="uploadFiles"
            :upload-fn="uploadLocally"
            :limit="10"
            :max-size="50"
            multiple
            list-type="text"
            tip="支持图片、PDF、Office 文档与压缩包，单个文件不超过 50MB"
          />
        </el-form-item>
      </el-form>
      <template #footer>
        <el-button @click="uploadVisible = false">取消</el-button>
        <el-button type="primary" :loading="saving" @click="submitUpload">登记到文件中心</el-button>
      </template>
    </el-dialog>

    <MyFormDialog ref="dialogRef" v-bind="dialogProps" @confirm="submitEdit" />
    <FilePreview v-model="previewVisible" :file="previewFile" />
  </section>
</template>

<script setup lang="ts">
import { onBeforeUnmount, reactive, ref } from 'vue'
import { ElMessage, ElMessageBox } from 'element-plus'
import ListPage from '@/components/listpage/ListPage.vue'
import MyFormDialog from '@/components/mydialog/MyFormDialog.vue'
import FileUpload from '@/components/file-upload/FileUpload.vue'
import FilePreview from '@/components/file-preview/FilePreview.vue'
import DownloadAction from '@/components/download-action/DownloadAction.vue'
import type { ListColumn, ListQuery } from '@/components/listpage/type'
import type { MyFormDialogProps } from '@/components/mydialog/type'
import type { MyFormItemAttr } from '@/components/myform/type'
import type { FileItem } from '@/components/file-upload/type'
import { useUserStore } from '@/stores/user'
import {
  FILE_TYPE_OPTIONS,
  FOLDER_TYPE_OPTIONS,
  createFile,
  fileStats,
  formatFileSize,
  folderTypeText,
  listFilesPage,
  removeFiles,
  resetFileData,
  updateFile,
  type FileQuery,
  type FileRow,
  type FolderType
} from '@/apis/system/file-store'

/**
 * 系统设置 - 文件管理
 *
 * 上传后的文件统一登记到文件中心（t_file），支持按文件夹 / 类别 / 时间检索，
 * 预览、下载、重命名与批量删除。
 */

const user = useUserStore()
const listRef = ref<{ refresh: () => Promise<void> }>()
const dialogRef = ref<{ open: (data?: Record<string, string | number | boolean>) => Promise<void>; done: () => void }>()

const stats = ref(fileStats())
const uploadVisible = ref(false)
const saving = ref(false)
const uploadFiles = ref<FileItem[]>([])
const uploadForm = reactive<{ folderType: FolderType; remark: string }>({ folderType: 1, remark: '' })
const previewVisible = ref(false)
const previewFile = ref<FileItem>()
const editingId = ref<number>()
const localUrls = new Set<string>()

const fields: MyFormItemAttr[] = [
  {
    type: 'input',
    prop: 'keyword',
    label: '关键字',
    fprops: { placeholder: '文件名 / 存储键 / 上传人', clearable: true }
  },
  {
    type: 'select',
    prop: 'folderType',
    label: '文件夹',
    fprops: { placeholder: '全部', clearable: true, options: FOLDER_TYPE_OPTIONS, style: 'width:130px' }
  },
  {
    type: 'select',
    prop: 'fileType',
    label: '类别',
    fprops: { placeholder: '全部', clearable: true, options: FILE_TYPE_OPTIONS, style: 'width:120px' }
  },
  {
    type: 'date',
    prop: 'dateRange',
    label: '上传时间',
    fprops: {
      type: 'daterange',
      'value-format': 'YYYY-MM-DD',
      'start-placeholder': '开始日期',
      'end-placeholder': '结束日期',
      style: 'width:260px'
    }
  }
]

const defaults = (): FileQuery => ({ keyword: '', folderType: 'all', fileType: '', dateRange: [] })

const columns: ListColumn[] = [
  { prop: 'fileName', label: '文件名', 'min-width': 150, fixed: 'left' },
  { prop: 'folderType', label: '文件夹', width: '96' },
  { prop: 'fileType', label: '类别', width: '84' },
  { prop: 'fileSize', label: '大小', width: '92', align: 'right' },
  { prop: 'fileKey', label: '存储键', 'min-width': 100 },
  { prop: 'creatorName', label: '上传人', width: '88' },
  { prop: 'remark', label: '备注', 'min-width': 95 },
  { prop: 'createTime', label: '上传时间', 'min-width': 125 },
  { prop: '__ops__', label: '操作', width: '190', fixed: 'right' }
]

const load = (query: ListQuery<FileQuery>) =>
  listFilesPage(
    {
      keyword: String(query.filters.keyword ?? ''),
      folderType: query.filters.folderType as FolderType | 'all',
      fileType: String(query.filters.fileType ?? ''),
      dateRange: query.filters.dateRange as string[]
    },
    query.pageIndex,
    query.pageSize
  )

function toAttachment(row: FileRow): FileItem {
  return { id: String(row.fileId), name: row.fileName, url: row.url, size: row.fileSize }
}

/** 本地"上传"：真实项目里换成对象存储直传接口 */
async function uploadLocally(file: File, onProgress?: (percent: number) => void): Promise<FileItem> {
  onProgress?.(40)
  await new Promise<void>((resolve) => window.setTimeout(resolve, 200))
  const url = URL.createObjectURL(file)
  localUrls.add(url)
  onProgress?.(100)
  return { id: `local-${Date.now()}-${file.size}`, name: file.name, url, type: file.type, size: file.size }
}

function openUpload() {
  uploadForm.folderType = 1
  uploadForm.remark = ''
  uploadFiles.value = []
  uploadVisible.value = true
}

async function submitUpload() {
  const items = uploadFiles.value.filter((item) => item.url)
  if (!items.length) {
    ElMessage.warning('请先选择文件')
    return
  }
  saving.value = true
  try {
    for (const item of items) {
      createFile({
        fileName: item.name,
        fileSize: item.size ?? 0,
        folderType: uploadForm.folderType,
        url: item.url,
        remark: uploadForm.remark
      })
    }
    ElMessage.success(`已登记 ${items.length} 个文件`)
    uploadVisible.value = false
    await refresh()
  } catch (error) {
    ElMessage.error(error instanceof Error ? error.message : '上传失败')
  } finally {
    saving.value = false
  }
}

function openPreview(row: FileRow) {
  previewFile.value = toAttachment(row)
  previewVisible.value = true
}

const dialogProps = reactive<MyFormDialogProps<Record<string, any>>>({
  title: '编辑文件',
  width: '520px',
  columns: 1,
  submitText: '保存',
  data: {},
  formattr: { 'label-width': '90px' },
  formitemdata: [],
  rules: {}
})

const formItems: MyFormItemAttr[] = [
  { type: 'input', prop: 'fileName', label: '文件名', required: true, fprops: { maxlength: 100 } },
  {
    type: 'select',
    prop: 'folderType',
    label: '文件夹',
    required: true,
    fprops: { options: FOLDER_TYPE_OPTIONS, style: 'width:100%' }
  },
  { type: 'textarea', prop: 'remark', label: '备注', fprops: { rows: 2, maxlength: 100 } }
]

function openEdit(row: FileRow) {
  editingId.value = row.fileId
  dialogProps.title = `编辑文件 - ${row.fileName}`
  dialogProps.formitemdata = formItems
  dialogProps.rules = {
    fileName: [{ required: true, message: '请输入文件名', trigger: 'blur' }]
  }
  dialogRef.value?.open({ fileName: row.fileName, folderType: row.folderType, remark: row.remark })
}

async function submitEdit(data: Record<string, any>) {
  if (!editingId.value) return
  dialogProps.loading = true
  try {
    updateFile(editingId.value, {
      fileName: String(data.fileName),
      folderType: Number(data.folderType) as FolderType,
      remark: String(data.remark ?? '')
    })
    ElMessage.success('保存成功')
    dialogRef.value?.done()
    await refresh()
  } catch (error) {
    ElMessage.error(error instanceof Error ? error.message : '保存失败')
  } finally {
    dialogProps.loading = false
  }
}

async function removeRows(fileIds: number[]) {
  if (!fileIds.length) return
  try {
    await ElMessageBox.confirm(`确认从文件中心删除选中的 ${fileIds.length} 个文件？`, '提示', {
      confirmButtonText: '确认删除',
      cancelButtonText: '取消',
      type: 'warning'
    })
  } catch {
    return
  }
  try {
    removeFiles(fileIds)
    ElMessage.success('删除成功')
    await refresh()
  } catch (error) {
    ElMessage.error(error instanceof Error ? error.message : '删除失败')
  }
}

async function refresh() {
  stats.value = fileStats()
  await listRef.value?.refresh()
}

/** 恢复示例数据（演示用） */
async function resetSeed() {
  resetFileData()
  ElMessage.success('已恢复示例文件数据')
  await refresh()
}

defineExpose({ resetSeed })

onBeforeUnmount(() => {
  localUrls.forEach((url) => URL.revokeObjectURL(url))
  localUrls.clear()
})
</script>

<style scoped>
.file-page {
  display: grid;
  gap: 12px;
  min-width: 0;
}
.file-metrics {
  display: flex;
  gap: 24px;
  padding: 4px 8px;
}
.metric {
  display: flex;
  align-items: baseline;
  gap: 6px;
}
.metric b {
  font-size: 16px;
}
.code {
  font-family: ui-monospace, SFMono-Regular, Menlo, monospace;
  color: var(--el-text-color-secondary);
}
.row-actions {
  display: inline-flex;
  gap: 6px;
  align-items: center;
}
</style>
