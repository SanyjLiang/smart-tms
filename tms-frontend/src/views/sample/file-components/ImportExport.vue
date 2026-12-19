<template>
  <section class="sample-section">
    <h2>Excel 导入导出</h2>
    <p>下载模板后导入可更新下方表格。导入错误示例可查看行号和原因；导出只包含当前筛选结果。</p>
    <el-card shadow="never">
      <div class="sample-toolbar">
        <el-button type="primary" @click="importVisible = true">导入 Excel</el-button>
        <DownloadAction :file="invalidWorkbook">下载错误示例</DownloadAction>
        <ExportAction
          :export-fn="exportRows"
          :params="{ inStock }"
          :disabled="visibleRows.length === 0"
        >
          导出当前数据
        </ExportAction>
        <el-checkbox v-model="inStock">仅显示有库存</el-checkbox>
      </div>
      <el-table :data="visibleRows" border empty-text="当前筛选无数据">
        <el-table-column prop="编号" label="编号" min-width="120" />
        <el-table-column prop="物料" label="物料" min-width="140" />
        <el-table-column prop="数量" label="数量" width="100" />
      </el-table>
    </el-card>
    <ImportDialog
      v-model="importVisible"
      :import-fn="importRows"
      :template-url="templateUrl"
      template-name="物料导入模板.xlsx"
    />
  </section>
</template>

<script setup lang="ts">
import { computed, onBeforeUnmount, ref } from 'vue'
import * as XLSX from 'xlsx'
import DownloadAction from '@/components/download-action/DownloadAction.vue'
import ExportAction from '@/components/export-action/ExportAction.vue'
import ImportDialog from '@/components/import-dialog/ImportDialog.vue'
import type { ImportError, ImportResult } from '@/components/import-dialog/type'

interface InventoryRow {
  编号: string
  物料: string
  数量: number
}

const fields = ['编号', '物料', '数量']
const initialRows: InventoryRow[] = [
  { 编号: 'WL-001', 物料: '装卸封签', 数量: 24 },
  { 编号: 'WL-002', 物料: '标识标签', 数量: 0 }
]
const rows = ref(initialRows)
const inStock = ref(false)
const importVisible = ref(false)
const visibleRows = computed(() => rows.value.filter((row) => !inStock.value || row.数量 > 0))

function workbookBlob(data: InventoryRow[]) {
  const workbook = XLSX.utils.book_new()
  XLSX.utils.book_append_sheet(workbook, XLSX.utils.json_to_sheet(data, { header: fields }), '物料')
  return new Blob([XLSX.write(workbook, { type: 'array', bookType: 'xlsx' })], {
    type: 'application/vnd.openxmlformats-officedocument.spreadsheetml.sheet'
  })
}

const templateUrl = URL.createObjectURL(
  workbookBlob([{ 编号: 'WL-003', 物料: '防水文件袋', 数量: 12 }])
)
const invalidWorkbook = {
  name: '物料导入错误示例.xlsx',
  url: URL.createObjectURL(
    workbookBlob([
      { 编号: 'WL-004', 物料: '', 数量: 3 },
      { 编号: 'WL-005', 物料: '货物标签', 数量: -1 }
    ])
  )
}

async function importRows(
  file: File,
  onProgress?: (percent: number) => void
): Promise<ImportResult> {
  onProgress?.(25)
  const workbook = XLSX.read(await file.arrayBuffer(), { cellDates: true })
  const sheet = workbook.Sheets[workbook.SheetNames[0] ?? '']
  if (!sheet) return { success: false, message: '文件中没有工作表' }

  const firstRow = XLSX.utils.decode_range(sheet['!ref'] ?? 'A1').s.r + 1
  const rawRows = XLSX.utils.sheet_to_json<unknown[]>(sheet, {
    header: 1,
    defval: '',
    blankrows: true
  })
  const [header, ...data] = rawRows
  if (!header || fields.some((name, index) => header[index] !== name)) {
    return { success: false, message: '表头应为「编号、物料、数量」，请使用导入模板' }
  }
  if (!data.length) return { success: false, message: '模板中没有可导入的记录' }

  const imported: InventoryRow[] = []
  const errors: ImportError[] = []
  data.forEach(([rawCode, rawName, rawQuantity], index) => {
    if (rawCode === '' && rawName === '' && rawQuantity === '') return
    const code = String(rawCode ?? '').trim()
    const name = String(rawName ?? '').trim()
    const quantity =
      typeof rawQuantity === 'number' || (typeof rawQuantity === 'string' && rawQuantity.trim())
        ? Number(rawQuantity)
        : NaN
    const row = firstRow + index + 1
    const raw = { 编号: rawCode, 物料: rawName, 数量: rawQuantity }
    if (!code || !name) {
      errors.push({ row, reason: '编号和物料不能为空', raw })
    } else if (!Number.isSafeInteger(quantity) || quantity < 0) {
      errors.push({ row, reason: '数量必须是非负整数', raw })
    } else {
      imported.push({ 编号: code, 物料: name, 数量: quantity })
    }
  })
  onProgress?.(90)
  if (errors.length) return { success: false, message: '导入校验失败，请查看错误明细', errors }
  if (!imported.length) return { success: false, message: '模板中没有可导入的记录' }
  rows.value = imported
  return { success: true, message: `成功导入 ${imported.length} 条记录` }
}

async function exportRows(params?: Record<string, unknown>) {
  const data = params?.inStock ? rows.value.filter((row) => row.数量 > 0) : rows.value
  return { blob: workbookBlob(data), filename: '物料清单.xlsx' }
}

onBeforeUnmount(() => {
  URL.revokeObjectURL(templateUrl)
  URL.revokeObjectURL(invalidWorkbook.url)
})
</script>

<style scoped>
.sample-section {
  display: grid;
  gap: 12px;
}
.sample-section h2,
.sample-section p {
  margin: 0;
}
.sample-section p {
  color: var(--el-text-color-secondary);
}
.sample-toolbar {
  display: flex;
  flex-wrap: wrap;
  align-items: center;
  gap: 10px;
  margin-bottom: 12px;
}
.sample-toolbar .el-button + .el-button {
  margin-left: 0;
}
</style>
