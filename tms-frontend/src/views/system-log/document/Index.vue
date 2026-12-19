<template>
  <section class="document-log-page">
    <el-alert type="info" :closable="false" show-icon>
      <template #title>
        单据日志按「业务单据」维度记录变更：谁在什么时间对哪张单据做了什么（字段改动、审核、付款、作废等），
        与「操作日志」的接口访问记录不同，可按单据号追溯整张单据的生命周期。
      </template>
    </el-alert>

    <ListPage
      ref="listRef"
      table-id="system-document-log"
      row-key="dataTracerId"
      title="单据日志"
      :user-id="user.user?.id"
      :fields="fields"
      :columns="columns"
      :defaults="defaults"
      :load="load"
      selectable
    >
      <template #metrics>
        <div class="log-metrics">
          <div class="metric">
            <el-text type="info">日志总数</el-text>
            <b>{{ stats.total }}</b>
          </div>
          <div class="metric">
            <el-text type="info">今日记录</el-text>
            <b>{{ stats.today }}</b>
          </div>
          <div class="metric">
            <el-text type="info">涉及单据</el-text>
            <b>{{ stats.documents }}</b>
          </div>
          <div class="metric">
            <el-text type="info">操作人</el-text>
            <b>{{ stats.operators }}</b>
          </div>
        </div>
      </template>
      <template #actions="{ selected }">
        <el-button :disabled="!selected.length" @click="exportSelected(selected as DocumentLogRow[])">
          导出所选
        </el-button>
        <el-text type="info" size="small">单据日志由业务操作自动产生，前端不提供手工新增</el-text>
      </template>
      <template #cell="{ row, column }">
        <el-tag v-if="column.prop === 'businessType'" effect="plain">
          {{ row.businessTypeDesc }}
        </el-tag>
        <el-tag
          v-else-if="column.prop === 'operateType'"
          :type="(DOCUMENT_OPERATE_TAG[row.operateType] as any) ?? 'info'"
          effect="light"
        >
          {{ row.operateTypeDesc }}
        </el-tag>
        <span v-else-if="column.prop === 'businessNo'" class="mono">{{ row.businessNo }}</span>
        <span v-else-if="column.prop === 'hasDiff'">
          <el-tag v-if="row.diff" type="warning" effect="plain">{{ parseDocumentDiff(row.diff).length }} 项</el-tag>
          <el-text v-else type="info">—</el-text>
        </span>
        <span v-else-if="column.prop === '__ops__'" class="row-actions">
          <el-button link type="primary" @click="openDetail(row as DocumentLogRow)">查看</el-button>
          <el-button link type="primary" @click="filterByDocument(row as DocumentLogRow)">追溯单据</el-button>
        </span>
        <template v-else>{{ row[column.prop] ?? '—' }}</template>
      </template>
    </ListPage>

    <el-drawer v-model="detailVisible" title="单据日志详情" size="620px">
      <template v-if="current">
        <el-descriptions :column="2" border>
          <el-descriptions-item label="单据号">
            <span class="mono">{{ current.businessNo }}</span>
          </el-descriptions-item>
          <el-descriptions-item label="单据类型">{{ current.businessTypeDesc }}</el-descriptions-item>
          <el-descriptions-item label="操作类型">{{ current.operateTypeDesc }}</el-descriptions-item>
          <el-descriptions-item label="操作人">{{ current.operatorName }}（{{ current.operatorTypeDesc }}）</el-descriptions-item>
          <el-descriptions-item label="操作时间">{{ current.createTime }}</el-descriptions-item>
          <el-descriptions-item label="IP">{{ current.ip || '—' }}</el-descriptions-item>
          <el-descriptions-item label="操作内容" :span="2">{{ current.operateContent }}</el-descriptions-item>
          <el-descriptions-item label="附加数据" :span="2">
            <pre class="block-pre">{{ current.extraData || '—' }}</pre>
          </el-descriptions-item>
          <el-descriptions-item label="客户端" :span="2">{{ current.userAgent || '—' }}</el-descriptions-item>
        </el-descriptions>

        <h4 class="section-title">字段变更（{{ diffFields.length }} 项）</h4>
        <el-table v-if="diffFields.length" :data="diffFields" border size="small">
          <el-table-column prop="label" label="字段" width="140" />
          <el-table-column prop="before" label="变更前" />
          <el-table-column prop="after" label="变更后" />
        </el-table>
        <el-empty v-else description="该操作为状态记录，无字段级变更" :image-size="60" />
      </template>
    </el-drawer>
  </section>
</template>

<script setup lang="ts">
import { computed, ref } from 'vue'
import { ElMessage } from 'element-plus'
import ListPage from '@/components/listpage/ListPage.vue'
import type { ListColumn, ListQuery } from '@/components/listpage/type'
import type { MyFormItemAttr } from '@/components/myform/type'
import { useUserStore } from '@/stores/user'
import {
  DOCUMENT_BUSINESS_OPTIONS,
  DOCUMENT_OPERATE_OPTIONS,
  DOCUMENT_OPERATE_TAG,
  documentLogStats,
  listDocumentLogsPage,
  parseDocumentDiff
} from '@/apis/system/document-log-store'
import type { DocumentLogRow } from '@/apis/system/document-log-store'

/**
 * 系统日志 - 单据日志（t_data_tracer）
 *
 * 数据来源：后端每次业务写操作自动落一条 t_data_tracer；本页按单据维度查询与追溯。
 * 与「操作日志」（t_operate_log：接口访问日志）区分，避免两者混用。
 */

const user = useUserStore()
const listRef = ref<{ refresh: () => Promise<void> }>()
const current = ref<DocumentLogRow>()
const detailVisible = ref(false)
const stats = ref(documentLogStats())

const fields: MyFormItemAttr[] = [
  {
    type: 'input',
    prop: 'keyword',
    label: '关键字',
    fprops: { placeholder: '单据号 / 操作内容 / 操作人', clearable: true }
  },
  {
    type: 'select',
    prop: 'businessType',
    label: '单据类型',
    fprops: { options: DOCUMENT_BUSINESS_OPTIONS, clearable: true, placeholder: '全部类型' }
  },
  {
    type: 'select',
    prop: 'operateType',
    label: '操作类型',
    fprops: { options: DOCUMENT_OPERATE_OPTIONS, clearable: true, placeholder: '全部操作' }
  },
  {
    type: 'date',
    prop: 'dateRange',
    label: '操作时间',
    fprops: {
      type: 'daterange',
      'value-format': 'YYYY-MM-DD',
      'start-placeholder': '开始日期',
      'end-placeholder': '结束日期',
      style: 'width:260px'
    }
  }
]

const defaults = () => ({
  keyword: '',
  businessType: undefined as number | undefined,
  operateType: undefined as number | undefined,
  dateRange: [] as string[]
})

const columns: ListColumn[] = [
  { prop: 'createTime', label: '操作时间', 'min-width': 150, fixed: 'left' },
  { prop: 'businessNo', label: '单据号', 'min-width': 130 },
  { prop: 'businessType', label: '单据类型', width: '100' },
  { prop: 'operateType', label: '操作类型', width: '100' },
  { prop: 'operateContent', label: '操作内容', 'min-width': 240, 'show-overflow-tooltip': true } as ListColumn,
  { prop: 'hasDiff', label: '字段变更', width: '90', align: 'center' },
  { prop: 'operatorName', label: '操作人', width: '85' },
  { prop: '__ops__', label: '操作', width: '170', fixed: 'right' }
]

const diffFields = computed(() => parseDocumentDiff(current.value?.diff))

const load = (query: ListQuery<Record<string, unknown>>) =>
  listDocumentLogsPage(
    {
      keyword: String(query.filters.keyword ?? ''),
      businessType: query.filters.businessType ? Number(query.filters.businessType) : undefined,
      operateType: query.filters.operateType ? Number(query.filters.operateType) : undefined,
      dateRange: (query.filters.dateRange as string[]) ?? []
    },
    query.pageIndex,
    query.pageSize
  )

function openDetail(row: DocumentLogRow) {
  current.value = row
  detailVisible.value = true
}

function filterByDocument(row: DocumentLogRow) {
  current.value = row
  detailVisible.value = false
  ElMessage.info(`正在按单据 ${row.businessNo} 追溯，可在关键字中搜索单据号`)
  void listRef.value?.refresh()
}

async function exportSelected(rows: DocumentLogRow[]) {
  const header = ['操作时间', '单据号', '单据类型', '操作类型', '操作内容', '操作人', 'IP']
  const content = [header.join(','), ...rows.map((row) => [row.createTime, row.businessNo, row.businessTypeDesc, row.operateTypeDesc, `"${row.operateContent.replace(/"/g, '""')}"`, row.operatorName, row.ip ?? ''].join(','))].join('\n')
  const blob = new Blob([`\ufeff${content}`], { type: 'text/csv;charset=utf-8' })
  const link = document.createElement('a')
  link.href = URL.createObjectURL(blob)
  link.download = `单据日志_${new Date().toISOString().slice(0, 10)}.csv`
  link.click()
  URL.revokeObjectURL(link.href)
  ElMessage.success(`已导出 ${rows.length} 条单据日志`)
}

async function refresh() {
  stats.value = documentLogStats()
  await listRef.value?.refresh()
}

defineExpose({ resetSeed: refresh })
</script>

<style scoped>
.document-log-page {
  display: grid;
  gap: 8px;
  min-width: 0;
}
.log-metrics {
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
.mono {
  font-family: ui-monospace, SFMono-Regular, Menlo, monospace;
  font-size: 12px;
}
.row-actions {
  display: inline-flex;
  gap: 8px;
}
.section-title {
  margin: 18px 0 8px;
  font-size: 14px;
}
.block-pre {
  margin: 0;
  max-height: 160px;
  overflow: auto;
  font-size: 12px;
  white-space: pre-wrap;
  word-break: break-all;
}
</style>
