<template>
  <div class="help-reader">
    <h2>帮助文档</h2>
    <el-alert v-if="listError" :title="listError" type="error" :closable="false">
      <el-button link type="primary" @click="load">重试</el-button>
    </el-alert>
    <TreeListLayout v-else v-model="selected" :tree-data="tree" node-key="key" tree-title="帮助目录"
      :auto-select-first="false" :loading="loading" height="auto" @refresh="load">
      <DetailPanel :loading="viewing" :error="detailError" :empty="!detail" empty-text="请选择一篇帮助文档" @retry="view">
        <article v-if="detail">
          <h3>{{ detail.title }}</h3>
          <p v-if="detail.author">{{ detail.author }}</p>
          <p class="content">{{ plainText(detail.contentText ?? detail.contentHtml) }}</p>
          <EnterpriseRecord v-if="detail.attachment?.length" :record="detail" :fields="attachments" />
        </article>
      </DetailPanel>
    </TreeListLayout>
  </div>
</template>

<script setup lang="ts">
import { ref, watch } from 'vue'
import TreeListLayout from '@/components/business/tree-list-layout/TreeListLayout.vue'
import DetailPanel from '@/components/detail/DetailPanel.vue'
import { businessPage, enterpriseMock, enterpriseRequest, plainText, recordUrl, sameId } from '@/apis/enterprise'
import type { EnterpriseId, EnterpriseRow } from '@/apis/enterprise'
import EnterpriseRecord from './EnterpriseRecord.vue'
import { field } from './definitions'
import { flatTree } from './service'
import { mockList } from './mock'

const attachments = [field('attachment', '附件', { type: 'lines' })]
const tree = ref<EnterpriseRow[]>([])
const selected = ref<EnterpriseId | null>(null)
const detail = ref<EnterpriseRow>()
const loading = ref(false)
const viewing = ref(false)
const listError = ref('')
const detailError = ref('')
let ticket = 0

function normalize(rows: EnterpriseRow[]): EnterpriseRow[] {
  return rows.map((row) => ({
    ...row,
    key: row.helpDocId != null ? 'doc:' + row.helpDocId : 'catalog:' + row.helpDocCatalogId,
    name: row.title ?? row.name ?? row.helpDocCatalogName,
    children: normalize([...(row.children ?? []), ...(row.helpDocList ?? [])])
  }))
}

async function load() {
  if (loading.value) return
  loading.value = true
  listError.value = ''
  try {
    const rows = enterpriseMock ? mockList('catalogs').map((catalog) => ({
      ...catalog,
      helpDocList: mockList('help').filter((row) => sameId(row.helpDocCatalogId, catalog.helpDocCatalogId))
    })) : businessPage(await enterpriseRequest('get', '/support/helpDoc/user/queryAllHelpDocList')).rows
    tree.value = normalize(rows)
    const documents = flatTree(tree.value).filter((row) => row.helpDocId != null)
    if (!documents.some((row) => sameId(row.key, selected.value))) selected.value = documents[0]?.key ?? null
  } catch (cause) {
    listError.value = cause instanceof Error ? cause.message : '文档目录加载失败'
  } finally {
    loading.value = false
  }
}

async function view() {
  const step = ++ticket
  const row = flatTree(tree.value).find((item) => sameId(item.key, selected.value))
  detail.value = undefined
  detailError.value = ''
  viewing.value = row?.helpDocId != null
  if (!viewing.value || !row) return
  try {
    const data = enterpriseMock ? row : await enterpriseRequest<EnterpriseRow>('get', recordUrl('/support/helpDoc/user/view', row.helpDocId))
    if (step === ticket) detail.value = data
  } catch (cause) {
    if (step === ticket) detailError.value = cause instanceof Error ? cause.message : '文档加载失败'
  } finally {
    if (step === ticket) viewing.value = false
  }
}
watch(selected, view)
void load()
</script>

<style scoped>
.help-reader { padding: 18px; }
.help-reader h2 { margin: 0 0 16px; font-size: 20px; }
article { padding: 12px; }
.content { white-space: pre-wrap; line-height: 1.8; }
</style>
