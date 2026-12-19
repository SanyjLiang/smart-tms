<template>
  <ListPage
    ref="list"
    :title="module.title"
    :table-id="module.path"
    :row-key="module.id"
    :user-id="user.user?.id"
    :columns="columns"
    :load="load"
    :defaults="defaults"
    :paginated="module.mode !== 'category'"
  >
    <template #filters="{ draft, search, reset }">
      <el-form inline class="asset-filters" @submit.prevent="search">
        <el-form-item label="关键字">
          <el-input
            v-model="draft.keywords"
            aria-label="关键字"
            placeholder="名称或编号"
            clearable
          />
        </el-form-item>
        <el-form-item v-for="field in module.filters" :key="field.key" :label="field.label">
          <AssetSelect
            v-model="draft[field.key]"
            :label="field.label"
            :source="field.source"
            :options="field.options"
          />
        </el-form-item>
        <el-form-item v-if="module.dates" label="日期范围">
          <el-date-picker
            v-model="draft.range"
            aria-label="日期范围"
            type="daterange"
            value-format="YYYY-MM-DD"
            start-placeholder="开始日期"
            end-placeholder="结束日期"
          />
        </el-form-item>
        <el-form-item>
          <el-button type="primary" native-type="submit">查询</el-button>
          <el-button @click="reset">重置</el-button>
        </el-form-item>
      </el-form>
    </template>
    <template #actions>
      <el-button v-if="module.add" type="primary" :disabled="busy" @click="openEditor()">{{
        addLabel
      }}</el-button>
      <ExportAction
        v-if="module.mode === 'report'"
        :export-fn="exportReport"
        :disabled="appliedFilters === undefined"
        filename="折旧明细表.xlsx"
      />
    </template>
    <template #cell="{ column, row }">
      <span v-if="column.prop === 'actions'" class="asset-actions">
        <el-button link type="primary" :disabled="busy" @click="openDetail(row)">详情</el-button>
        <el-button v-if="canEdit(row)" link type="primary" :disabled="busy" @click="openEditor(row)"
          >编辑</el-button
        >
        <el-button
          v-for="action in actionsFor(row)"
          :key="action.endpoint"
          link
          :type="action.danger ? 'danger' : 'primary'"
          :disabled="busy"
          @click="run(action, row)"
          >{{ action.label }}</el-button
        >
      </span>
      <el-tag
        v-else-if="['status', 'disabledFlag', 'completeFlag'].includes(column.prop)"
        effect="plain"
      >
        {{ text(column.prop, row) }}
      </el-tag>
      <template v-else>{{ text(column.prop, row) }}</template>
    </template>
  </ListPage>

  <AssetEditor
    v-if="editing"
    :module="module"
    :original="editing.original"
    @close="editing = undefined"
    @saved="saved"
  />

  <el-drawer
    :model-value="Boolean(detail)"
    :title="module.title + '详情'"
    size="min(920px, 95vw)"
    @close="detail = undefined"
  >
    <template v-if="detail">
      <el-descriptions :column="2" border>
        <el-descriptions-item
          v-for="column in detailFields"
          :key="column.key"
          :label="column.label"
        >
          <template v-if="savedAttachments(detail[column.key]).length">
            <div v-for="file in savedAttachments(detail[column.key])" :key="file.fileKey">
              <el-link
                v-if="attachmentUrl(file.fileUrl)"
                :href="attachmentUrl(file.fileUrl)"
                target="_blank"
                rel="noopener noreferrer"
                type="primary"
                >{{ file.fileName }}</el-link
              >
              <span v-else>{{ file.fileName }}</span>
            </div>
          </template>
          <template v-else>{{
            assetText(column.key, detail[column.key], column.options)
          }}</template>
        </el-descriptions-item>
      </el-descriptions>
      <AssetInventory
        v-if="module.mode === 'inventory'"
        :detail="detail"
        :reloading="reloadingDetail"
        @updated="reloadDetail"
        @finished="inventoryFinished"
      />
      <section v-else-if="detailAssets.length" class="asset-detail-items">
        <h3>{{ module.mode === 'depreciation' ? '折旧资产明细' : '资产明细' }}</h3>
        <AssetItems
          :rows="detailAssets"
          :columns="module.mode === 'depreciation' ? depreciationColumns : assetColumns"
        />
      </section>
    </template>
  </el-drawer>
</template>

<script setup lang="ts">
import { computed, ref, shallowRef } from 'vue'
import { ElMessage, ElMessageBox } from 'element-plus'
import ListPage from '@/components/listpage/ListPage.vue'
import type { ListColumn, ListQuery } from '@/components/listpage/type'
import ExportAction from '@/components/export-action/ExportAction.vue'
import { useUserStore } from '@/stores/user'
import {
  assetPath,
  categoryTree,
  queryAssetPage,
  requestAsset,
  rowId,
  type AssetId,
  type AssetRecord
} from '@/apis/fixed-asset'
import { assetColumns, depreciationColumns, type AssetModule } from './modules'
import { assetText, attachmentUrl, categoryRows, savedAttachments } from './asset-format'
import AssetSelect from './AssetSelect.vue'
import AssetEditor from './AssetEditor.vue'
import AssetItems from './AssetItems.vue'
import AssetInventory from './AssetInventory.vue'

type Filters = { keywords?: string; range?: [string, string] } & Record<
  string,
  AssetId | [string, string] | undefined
>
type Action = NonNullable<AssetModule['actions']>[number]
const { module } = defineProps<{ module: AssetModule }>()
const user = useUserStore()
const list = ref<{ refresh: () => Promise<void> }>()
const busy = ref(false)
const editing = shallowRef<{ original?: AssetRecord }>()
const detail = shallowRef<AssetRecord>()
const reloadingDetail = ref(false)
const appliedFilters = shallowRef<AssetRecord>()
let listRequest = 0
const defaults = (): Filters => ({})
const addLabel =
  module.mode === 'depreciation' ? '计提折旧' : module.mode === 'inventory' ? '新建盘点' : '新增'

const columns: ListColumn[] = [
  ...module.columns.map(({ key, label }) => ({
    prop: key,
    label,
    'min-width': key.endsWith('Time') ? 165 : 125,
    'show-overflow-tooltip': true
  })),
  { prop: 'actions', label: '操作', fixed: 'right', width: module.actions?.length ? '210' : '120' }
]
const detailFields = computed(() => {
  const result = [...module.columns]
  const known = new Set(result.map(({ key }) => key))
  for (const field of module.fields ?? []) {
    if (field.key === 'employeeIdList') continue
    const nameKey = field.key.replace(/Id$/, 'Name')
    const key = detail.value?.[nameKey] != null ? nameKey : field.key
    if (known.has(key)) continue
    result.push({ key, label: field.label, options: field.options })
    known.add(key)
  }
  return result
})
const detailAssets = computed(() =>
  Array.isArray(detail.value?.assetList) ? (detail.value.assetList as AssetRecord[]) : []
)

function text(key: string, row: AssetRecord) {
  return assetText(key, row[key], module.columns.find((column) => column.key === key)?.options)
}

async function load({ filters, pageIndex, pageSize }: ListQuery<Filters>) {
  const version = ++listRequest
  appliedFilters.value = undefined
  const keywords = filters.keywords?.trim()
  if (module.mode === 'category') {
    const nodes = categoryRows(await categoryTree())
    const rows = keywords
      ? nodes.filter((row) => String(row.categoryName).includes(keywords))
      : nodes
    return { rows, total: rows.length }
  }
  const input: AssetRecord = { keywords: keywords || undefined }
  for (const field of module.filters ?? []) {
    const value = filters[field.key]
    if (value != null && value !== '')
      input[field.key] = field.key === 'disabledFlag' ? Number(value) === 1 : value
  }
  if (filters.range?.length === 2 && module.dates) {
    const [start, end] = module.dates
    ;[input[start], input[end]] = filters.range
  }
  if (['assetId', 'locationId', 'depreciationId'].includes(module.id)) input.deletedFlag = false
  const page = await queryAssetPage(module.list, input, pageIndex, pageSize)
  if (version === listRequest) appliedFilters.value = input
  return page
}

function canEdit(row: AssetRecord) {
  return Boolean(module.update) && (module.id !== 'assetId' || [1, 5].includes(Number(row.status)))
}

function actionsFor(row: AssetRecord) {
  return (module.actions ?? []).filter(
    (action) => !action.status || action.status.includes(Number(row.status))
  )
}

async function getDetail(row: AssetRecord) {
  if (!module.detail) return row
  const fresh = await requestAsset<AssetRecord>(assetPath(module.detail, rowId(row, module.id)))
  if (!fresh) throw new Error('记录已不存在')
  return { ...row, ...fresh }
}

async function openDetail(row: AssetRecord) {
  if (busy.value) return
  busy.value = true
  try {
    detail.value = await getDetail(row)
  } catch (error) {
    ElMessage.error((error as Error).message)
  } finally {
    busy.value = false
  }
}

async function openEditor(row?: AssetRecord) {
  if (busy.value) return
  busy.value = true
  try {
    const original = row ? await getDetail(row) : undefined
    if (original && !canEdit(original)) throw new Error('当前状态不可编辑，请刷新列表')
    editing.value = { original }
  } catch (error) {
    ElMessage.error((error as Error).message)
  } finally {
    busy.value = false
  }
}

function saved() {
  editing.value = undefined
  void list.value?.refresh()
}

async function reloadDetail() {
  const current = detail.value
  if (!current) return
  reloadingDetail.value = true
  try {
    const updated = await getDetail(current)
    if (detail.value === current) detail.value = updated
  } catch (error) {
    ElMessage.error((error as Error).message)
  } finally {
    reloadingDetail.value = false
    void list.value?.refresh()
  }
}

function inventoryFinished() {
  if (detail.value) detail.value = { ...detail.value, completeFlag: true }
  void reloadDetail()
}

async function run(action: Action, row: AssetRecord) {
  if (busy.value) return
  busy.value = true
  try {
    const id = rowId(row, module.id)
    await ElMessageBox.confirm(`确定${action.label}这条${module.title}记录？`, action.label, {
      type: 'warning'
    })
    if (action.postIds) await requestAsset(action.endpoint, [id])
    else await requestAsset(assetPath(action.endpoint, id))
    ElMessage.success(`${action.label}成功`)
    void list.value?.refresh()
  } catch (error) {
    if (error !== 'cancel' && error !== 'close') ElMessage.error((error as Error).message)
  } finally {
    busy.value = false
  }
}

async function exportReport() {
  if (!appliedFilters.value) throw new Error('请先加载折旧明细')
  const { utils, write } = await import('xlsx')
  const filters = { ...appliedFilters.value }
  const records: AssetRecord[] = []
  let pageIndex = 1
  let total: number
  do {
    const page = await queryAssetPage(module.list, filters, pageIndex++, 100)
    records.push(...page.rows)
    total = page.total
    if (!page.rows.length) break
  } while (records.length < total)
  const table = [
    module.columns.map(({ label }) => label),
    ...records.map((row) =>
      module.columns.map(({ key, options }) =>
        typeof row[key] === 'number' ? (row[key] as number) : assetText(key, row[key], options)
      )
    )
  ]
  const workbook = utils.book_new()
  utils.book_append_sheet(workbook, utils.aoa_to_sheet(table), '折旧明细')
  const file = write(workbook, { bookType: 'xlsx', type: 'array' }) as ArrayBuffer
  return new Blob([file], {
    type: 'application/vnd.openxmlformats-officedocument.spreadsheetml.sheet'
  })
}
</script>

<style scoped>
.asset-filters {
  padding: 16px 16px 0;
  border: 1px solid var(--el-border-color-light);
  border-radius: 6px;
}
.asset-filters :deep(.el-input),
.asset-filters :deep(.el-select) {
  width: 174px;
}
.asset-actions {
  display: inline-flex;
  flex-wrap: wrap;
  gap: 6px 10px;
}
.asset-actions :deep(.el-button) {
  margin: 0;
}
.asset-detail-items {
  margin-top: 20px;
}
.asset-detail-items h3 {
  font-size: 15px;
}
</style>
