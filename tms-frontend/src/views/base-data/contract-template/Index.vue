<template>
  <section class="contract-template-page">
    <el-alert type="info" :closable="false" show-icon>
      <template #title>
        合同模板维护 t_contract_template：合同管理中选择模板后按变量生成正文；停用的模板不再出现在合同表单里。
      </template>
    </el-alert>

    <ListPage
      ref="listRef"
      table-id="base-data-contract-template"
      row-key="templateId"
      title="合同模板"
      :user-id="user.user?.id"
      :fields="fields"
      :columns="columns"
      :defaults="defaults"
      :load="load"
      selectable
    >
      <template #metrics>
        <div class="template-metrics">
          <div class="metric">
            <el-text type="info">模板总数</el-text>
            <b>{{ stats.total }}</b>
          </div>
          <div class="metric">
            <el-text type="info">启用</el-text>
            <b>{{ stats.enabled }}</b>
          </div>
          <div class="metric">
            <el-text type="info">停用</el-text>
            <b>{{ stats.disabled }}</b>
          </div>
          <div class="metric">
            <el-text type="info">累计使用</el-text>
            <b>{{ stats.usedCount }}</b>
          </div>
        </div>
      </template>
      <template #actions="{ selected }">
        <el-button type="primary" @click="openCreate">新增模板</el-button>
        <el-button
          type="danger"
          plain
          :disabled="!(selected as ContractTemplateRow[]).length"
          @click="removeRows((selected as ContractTemplateRow[]).map((row) => row.templateId))"
        >
          删除所选
        </el-button>
        <el-text type="info" size="small">支持在正文中插入 {{ placeholderSample }} 占位符，签订合同时自动替换</el-text>
      </template>
      <template #cell="{ row, column }">
        <span v-if="column.prop === 'templateNo'" class="code">{{ row.templateNo }}</span>
        <el-tag v-else-if="column.prop === 'applyScope'" effect="plain">{{ contractScopeText(row.applyScope) }}</el-tag>
        <el-switch
          v-else-if="column.prop === 'disableFlag'"
          :model-value="row.disableFlag === 0"
          size="small"
          @change="toggleRow(row as ContractTemplateRow)"
        />
        <span v-else-if="column.prop === 'variables'">{{ variablesOf(row.content).length }} 个</span>
        <span v-else-if="column.prop === '__ops__'" class="row-actions">
          <el-button link type="primary" @click="openEdit(row as ContractTemplateRow)">编辑</el-button>
          <el-button link type="primary" @click="openPreview(row as ContractTemplateRow)">预览</el-button>
          <el-button link type="primary" @click="duplicateRow(row as ContractTemplateRow)">复制</el-button>
          <el-button link type="danger" @click="removeRows([row.templateId])">删除</el-button>
        </span>
        <template v-else>{{ row[column.prop] ?? '—' }}</template>
      </template>
    </ListPage>

    <el-dialog v-model="editVisible" :title="editingId ? '编辑模板' : '新增模板'" width="860px" destroy-on-close>
      <div class="editor">
        <el-form label-width="90px" class="editor-form">
          <el-form-item label="模板名称" required>
            <el-input v-model="form.templateName" maxlength="100" placeholder="如：货主运输合同（标准版）" />
          </el-form-item>
          <el-form-item label="适用范围">
            <el-select v-model="form.applyScope" style="width: 220px">
              <el-option v-for="item in CONTRACT_SCOPE_OPTIONS" :key="item.value" :label="item.label" :value="item.value" />
            </el-select>
          </el-form-item>
          <el-form-item label="启用状态">
            <el-switch v-model="form.enabled" active-text="启用" inactive-text="停用" />
          </el-form-item>
          <el-form-item label="模板正文" required>
            <el-input v-model="form.content" type="textarea" :rows="16" resize="vertical" placeholder="支持 {{partyA}} 这类变量占位符" />
          </el-form-item>
          <el-form-item label="插入变量">
            <div class="chips">
              <el-button
                v-for="item in TEMPLATE_VARIABLES"
                :key="item.value"
                size="small"
                plain
                @click="insertVariable(item.value)"
              >
                {{ item.label }}
              </el-button>
            </div>
          </el-form-item>
          <el-form-item label="备注">
            <el-input v-model="form.remark" maxlength="100" placeholder="选填" />
          </el-form-item>
        </el-form>

        <div class="preview-pane">
          <div class="preview-title">预览（示例值）</div>
          <pre class="preview-body">{{ renderedPreview }}</pre>
        </div>
      </div>
      <template #footer>
        <el-button @click="editVisible = false">取消</el-button>
        <el-button type="primary" :loading="saving" @click="submit">保存模板</el-button>
      </template>
    </el-dialog>

    <el-dialog v-model="previewVisible" :title="`模板预览 - ${previewRow?.templateName ?? ''}`" width="720px">
      <el-descriptions :column="2" border size="small" class="preview-meta">
        <el-descriptions-item label="模板编号">{{ previewRow?.templateNo }}</el-descriptions-item>
        <el-descriptions-item label="适用范围">{{ previewRow ? contractScopeText(previewRow.applyScope) : '—' }}</el-descriptions-item>
        <el-descriptions-item label="使用次数">{{ previewRow?.usedCount ?? 0 }}</el-descriptions-item>
        <el-descriptions-item label="更新时间">{{ previewRow?.updateTime }}</el-descriptions-item>
      </el-descriptions>
      <pre class="preview-body large">{{ previewContent }}</pre>
      <template #footer>
        <el-button type="primary" @click="previewVisible = false">关闭</el-button>
      </template>
    </el-dialog>
  </section>
</template>

<script setup lang="ts">
import { computed, reactive, ref } from 'vue'
import { ElMessage, ElMessageBox } from 'element-plus'
import ListPage from '@/components/listpage/ListPage.vue'
import type { ListColumn, ListQuery } from '@/components/listpage/type'
import type { MyFormItemAttr } from '@/components/myform/type'
import { useUserStore } from '@/stores/user'
import {
  CONTRACT_SCOPE_OPTIONS,
  TEMPLATE_VARIABLES,
  contractScopeText,
  contractTemplateStats,
  duplicateContractTemplate,
  listContractTemplatesPage,
  removeContractTemplates,
  renderContractTemplate,
  resetContractTemplateData,
  saveContractTemplate,
  toggleContractTemplate,
  variablesOf,
  type ContractScope,
  type ContractTemplateQuery,
  type ContractTemplateRow
} from '@/apis/system/contract-template-store'

/**
 * 业务资料 - 合同模板
 *
 * 合同管理里选择模板后按 {{变量}} 渲染正文；这里维护模板正文、适用范围与启停状态。
 */

const placeholderSample = '{{变量}}'
const user = useUserStore()
const listRef = ref<{ refresh: () => Promise<void> }>()
const stats = ref(contractTemplateStats())

const editVisible = ref(false)
const previewVisible = ref(false)
const saving = ref(false)
const editingId = ref<string>()
const previewRow = ref<ContractTemplateRow>()

const SAMPLE_VALUES: Record<string, string> = {
  contractNo: 'HT2026120001',
  partyA: '零壹物流有限公司',
  partyB: '成都锦程物流有限公司',
  signDate: '2026-12-10',
  plateNumber: '川GS1022',
  driverName: '张无忌',
  shipperName: '成都锦程物流',
  freightAmount: '12,800.00',
  loadingPlace: '成都青白江物流园',
  unloadingPlace: '重庆寸滩港',
  settleMode: '月结 30 天'
}

const form = reactive({
  templateName: '',
  applyScope: 'shipper' as ContractScope,
  enabled: true,
  content: '',
  remark: ''
})

const fields: MyFormItemAttr[] = [
  {
    type: 'input',
    prop: 'keyword',
    label: '关键字',
    fprops: { placeholder: '模板名称 / 编号 / 正文', clearable: true }
  },
  {
    type: 'select',
    prop: 'applyScope',
    label: '适用范围',
    fprops: { placeholder: '全部', clearable: true, options: CONTRACT_SCOPE_OPTIONS, style: 'width:150px' }
  },
  {
    type: 'select',
    prop: 'disableFlag',
    label: '状态',
    fprops: {
      placeholder: '全部',
      clearable: true,
      options: [
        { value: 0, label: '启用' },
        { value: 1, label: '停用' }
      ],
      style: 'width:120px'
    }
  },
  {
    type: 'date',
    prop: 'dateRange',
    label: '更新时间',
    fprops: {
      type: 'daterange',
      'value-format': 'YYYY-MM-DD',
      'start-placeholder': '开始日期',
      'end-placeholder': '结束日期',
      style: 'width:260px'
    }
  }
]

const defaults = (): ContractTemplateQuery => ({ keyword: '', applyScope: 'all', disableFlag: 'all', dateRange: [] })

const columns: ListColumn[] = [
  { prop: 'templateNo', label: '模板编号', width: '110', fixed: 'left' },
  { prop: 'templateName', label: '模板名称', 'min-width': 170 },
  { prop: 'applyScope', label: '适用范围', width: '104' },
  { prop: 'disableFlag', label: '启用', width: '80' },
  { prop: 'variables', label: '变量', width: '76' },
  { prop: 'usedCount', label: '使用次数', width: '90', align: 'right' },
  { prop: 'remark', label: '备注', 'min-width': 130 },
  { prop: 'updateTime', label: '更新时间', 'min-width': 145 },
  { prop: '__ops__', label: '操作', width: '200', fixed: 'right' }
]

const load = (query: ListQuery<ContractTemplateQuery>) =>
  listContractTemplatesPage(
    {
      keyword: String(query.filters.keyword ?? ''),
      applyScope: (query.filters.applyScope as ContractScope | 'all') ?? 'all',
      disableFlag: query.filters.disableFlag as 0 | 1 | 'all',
      dateRange: query.filters.dateRange as string[]
    },
    query.pageIndex,
    query.pageSize
  )

const renderedPreview = computed(() =>
  renderContractTemplate(form.content || '（正文为空）', SAMPLE_VALUES)
)

const previewContent = computed(() =>
  previewRow.value ? renderContractTemplate(previewRow.value.content, SAMPLE_VALUES) : ''
)

function openCreate() {
  editingId.value = undefined
  form.templateName = ''
  form.applyScope = 'shipper'
  form.enabled = true
  form.content = ''
  form.remark = ''
  editVisible.value = true
}

function openEdit(row: ContractTemplateRow) {
  editingId.value = row.templateId
  form.templateName = row.templateName
  form.applyScope = row.applyScope
  form.enabled = row.disableFlag === 0
  form.content = row.content
  form.remark = row.remark
  editVisible.value = true
}

function openPreview(row: ContractTemplateRow) {
  previewRow.value = row
  previewVisible.value = true
}

function insertVariable(value: string) {
  form.content = `${form.content}{{${value}}}`
}

async function submit() {
  saving.value = true
  try {
    saveContractTemplate(
      {
        templateName: form.templateName,
        applyScope: form.applyScope,
        disableFlag: form.enabled ? 0 : 1,
        content: form.content,
        remark: form.remark
      },
      editingId.value
    )
    ElMessage.success('保存成功')
    editVisible.value = false
    await refresh()
  } catch (error) {
    ElMessage.error(error instanceof Error ? error.message : '保存失败')
  } finally {
    saving.value = false
  }
}

async function toggleRow(row: ContractTemplateRow) {
  try {
    const next = await toggleContractTemplate(row.templateId)
    ElMessage.success(next.disableFlag === 0 ? '已启用' : '已停用')
    await refresh()
  } catch (error) {
    ElMessage.error(error instanceof Error ? error.message : '操作失败')
  }
}

async function duplicateRow(row: ContractTemplateRow) {
  try {
    await duplicateContractTemplate(row.templateId)
    ElMessage.success('已复制，新模板默认停用')
    await refresh()
  } catch (error) {
    ElMessage.error(error instanceof Error ? error.message : '复制失败')
  }
}

async function removeRows(templateIds: string[]) {
  if (!templateIds.length) return
  try {
    await ElMessageBox.confirm(`确认删除选中的 ${templateIds.length} 个合同模板？`, '提示', {
      confirmButtonText: '确认删除',
      cancelButtonText: '取消',
      type: 'warning'
    })
  } catch {
    return
  }
  try {
    removeContractTemplates(templateIds)
    ElMessage.success('删除成功')
    await refresh()
  } catch (error) {
    ElMessage.error(error instanceof Error ? error.message : '删除失败')
  }
}

async function refresh() {
  stats.value = contractTemplateStats()
  await listRef.value?.refresh()
}

/** 恢复示例数据（演示用） */
async function resetSeed() {
  resetContractTemplateData()
  ElMessage.success('已恢复示例合同模板')
  await refresh()
}

defineExpose({ resetSeed })
</script>

<style scoped>
.contract-template-page {
  display: grid;
  gap: 12px;
  min-width: 0;
}
.template-metrics {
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
}
.editor {
  display: grid;
  grid-template-columns: minmax(0, 1fr) 300px;
  gap: 16px;
  align-items: start;
}
.chips {
  display: flex;
  flex-wrap: wrap;
  gap: 6px;
}
.preview-pane {
  border: 1px solid var(--el-border-color-lighter);
  border-radius: 6px;
  padding: 8px 12px;
  background: var(--el-fill-color-lighter);
  max-height: 520px;
  overflow: auto;
}
.preview-title {
  font-size: 13px;
  color: var(--el-text-color-secondary);
  margin-bottom: 8px;
}
.preview-body {
  margin: 0;
  font-family: inherit;
  font-size: 12px;
  line-height: 1.7;
  white-space: pre-wrap;
  word-break: break-word;
}
.preview-body.large {
  max-height: 460px;
  overflow: auto;
  font-size: 13px;
  padding: 8px;
  border: 1px solid var(--el-border-color-lighter);
  border-radius: 4px;
}
.preview-meta {
  margin-bottom: 12px;
}
</style>
