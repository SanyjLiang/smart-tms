<template>
  <el-dialog
    :model-value="true"
    :title="(original ? '编辑' : '新建') + module.title"
    width="min(940px, 95vw)"
    :close-on-click-modal="false"
    :before-close="() => !busy && emit('close')"
  >
    <el-form label-position="top" :disabled="Boolean(busy)" @submit.prevent>
      <AssetFields
        v-model="form"
        :fields="fields"
        :original="original"
        :excluded-category="excludedCategory"
        :disabled="Boolean(busy)"
      />

      <section v-if="module.mode === 'purchase'" class="form-section">
        <div class="section-toolbar">
          <h3>采购资产</h3>
          <el-button type="primary" plain @click="addAsset">添加资产</el-button>
        </div>
        <el-collapse v-model="expandedAssets">
          <el-collapse-item
            v-for="(item, index) in purchases"
            :key="item.key"
            :name="item.key"
            :title="String(item.form.assetName || '资产 ' + (index + 1))"
          >
            <AssetFields v-model="item.form" :fields="purchaseFields" :disabled="Boolean(busy)" />
            <el-button link type="danger" @click="purchases.splice(index, 1)">移除资产</el-button>
          </el-collapse-item>
        </el-collapse>
        <el-empty v-if="!purchases.length" description="请添加采购资产" :image-size="48" />
      </section>

      <section v-if="module.assetStatuses" class="form-section">
        <div class="section-toolbar">
          <h3>关联资产（{{ selectedAssets.length }}）</h3>
          <el-button
            type="primary"
            plain
            :disabled="requiresSource && !form.fromLocationId"
            @click="picker?.open(selectedAssets)"
            >选择资产</el-button
          >
        </div>
        <AssetItems :rows="selectedAssets" :columns="selectedColumns">
          <template #actions="{ row }">
            <el-button link type="danger" @click="removeAsset(row.assetId)">移除</el-button>
          </template>
        </AssetItems>
      </section>

      <section v-if="module.mode === 'depreciation'" class="form-section">
        <div class="section-toolbar">
          <h3>折旧预览</h3>
          <el-button type="primary" plain :loading="busy === 'preview'" @click="preview"
            >计算本次折旧</el-button
          >
        </div>
        <AssetItems
          v-if="previewDate === form.depreciationDate && previewDate"
          :rows="previewRows"
          :columns="depreciationColumns"
        />
      </section>
    </el-form>
    <template #footer>
      <el-button :disabled="Boolean(busy)" @click="emit('close')">取消</el-button>
      <el-button type="primary" :loading="busy === 'save'" :disabled="Boolean(busy)" @click="save">
        {{ module.mode === 'depreciation' ? '确认计提' : '保存' }}
      </el-button>
    </template>
  </el-dialog>

  <EntityPickerModal
    v-if="module.assetStatuses"
    ref="picker"
    :model-value="selectedIds"
    :initial-rows="selectedAssets"
    :columns="pickerColumns"
    :search-items="assetSearch"
    :load-data="loadAssets"
    row-key="assetId"
    title="选择资产"
    @confirm="selectAssets"
  />
</template>

<script setup lang="ts">
import { computed, ref, watch } from 'vue'
import { ElMessage, ElMessageBox } from 'element-plus'
import EntityPickerModal from '@/components/entity-picker/EntityPickerModal.vue'
import type { MyFormItemAttr } from '@/components/myform/type'
import {
  queryAssetPage,
  requestAsset,
  rowId,
  uploadAssetAttachment,
  type AssetAttachment,
  type AssetRecord
} from '@/apis/fixed-asset'
import { assetColumns, assetFields, depreciationColumns, type AssetModule } from './modules'
import { initialFields, validatedFields } from './asset-format'
import AssetFields from './AssetFields.vue'
import AssetItems from './AssetItems.vue'

const props = defineProps<{ module: AssetModule; original?: AssetRecord }>()
const emit = defineEmits<{ close: []; saved: [] }>()
const fields = props.module.fields ?? []
const form = ref(initialFields(fields, props.original))
const excludedCategory =
  props.module.mode === 'category' && props.original
    ? rowId(props.original, props.module.id)
    : undefined
const busy = ref<'preview' | 'save'>()
const previewRows = ref<AssetRecord[]>([])
const previewDate = ref<unknown>()
const uploaded = new WeakMap<File, AssetAttachment>()
const purchaseFields = assetFields.filter(({ key }) => key !== 'sourceId')
const purchases = ref<{ key: number; form: AssetRecord }[]>([])
const expandedAssets = ref<number[]>([])
let nextAsset = 1

const picker = ref<{ open: (rows: AssetRecord[]) => void }>()
const selectedAssets = ref<AssetRecord[]>([])
const selectedIds = computed(() => selectedAssets.value.map((row) => rowId(row, 'assetId')))
const requiresSource = fields.some(({ key }) => key === 'fromLocationId')
const selectedColumns = assetColumns.filter(({ key }) =>
  ['assetNo', 'assetName', 'categoryName', 'locationName', 'userName', 'status'].includes(key)
)
const pickerColumns = selectedColumns
  .filter(({ key }) => key !== 'status')
  .map(({ key, label }) => ({
    prop: key,
    label,
    'min-width': 118
  }))
const assetSearch: MyFormItemAttr[] = [
  {
    prop: 'keywords',
    label: '资产',
    type: 'input',
    fprops: { placeholder: '资产名称或编号', clearable: true }
  }
]

if (props.module.mode === 'purchase') addAsset()
watch(
  () => form.value.fromLocationId,
  () => {
    selectedAssets.value = []
  }
)
watch(
  () => form.value.depreciationDate,
  () => {
    previewDate.value = undefined
    previewRows.value = []
  }
)

function addAsset() {
  const key = nextAsset++
  purchases.value.push({ key, form: initialFields(purchaseFields) })
  expandedAssets.value = [key]
}

function loadAssets(query: Record<string, unknown>) {
  return queryAssetPage(
    '/asset/queryPage',
    {
      keywords: String(query.keywords ?? '').trim() || undefined,
      statusList: props.module.assetStatuses,
      locationId: form.value.fromLocationId,
      deletedFlag: false
    },
    Number(query.pageIndex ?? 1),
    Number(query.pageSize ?? 10)
  )
}

function selectAssets(_ids: unknown, rows: AssetRecord[]) {
  selectedAssets.value = rows
}

function removeAsset(id: unknown) {
  selectedAssets.value = selectedAssets.value.filter((row) => row.assetId !== id)
}

function payload() {
  const data = validatedFields(fields, form.value)
  if (data.fromLocationId != null && String(data.fromLocationId) === String(data.toLocationId)) {
    throw new Error('发出位置和接收位置不能相同')
  }
  if (data.backTime && String(data.backTime) < String(data.useTime)) {
    throw new Error('预计归还日期不能早于借用日期')
  }
  if (props.module.mode === 'category') {
    data.categoryType = 1
    data.parentId ??= 0
  }
  if (props.module.mode === 'purchase') {
    if (!purchases.value.length) throw new Error('请添加至少一条采购资产')
    data.assetList = purchases.value.map((item, index) => {
      try {
        return { ...validatedFields(purchaseFields, item.form), sourceId: data.sourceId }
      } catch (error) {
        expandedAssets.value = [item.key]
        throw new Error(`资产 ${index + 1}，${(error as Error).message}`)
      }
    })
  }
  if (props.module.assetStatuses) {
    if (!selectedIds.value.length) throw new Error('请选择至少一项资产')
    data.assetIdList = selectedIds.value
  }
  if (props.original) data[props.module.id] = rowId(props.original, props.module.id)
  return data
}

async function preview() {
  if (busy.value) return
  busy.value = 'preview'
  previewDate.value = undefined
  try {
    const data = payload()
    const items = await requestAsset<AssetRecord[]>('/depreciation/asset/query', data)
    previewRows.value = items ?? []
    previewDate.value = data.depreciationDate
  } catch (error) {
    ElMessage.error((error as Error).message)
  } finally {
    busy.value = undefined
  }
}

async function save() {
  if (busy.value) return
  busy.value = 'save'
  try {
    const data = payload()
    const endpoint = props.original ? props.module.update : props.module.add
    if (!endpoint) return
    if (props.module.mode === 'depreciation') {
      if (!previewRows.value.length || previewDate.value !== data.depreciationDate) {
        throw new Error('请先计算本次折旧并确认有可计提资产')
      }
      await ElMessageBox.confirm(`确认按 ${data.depreciationDate} 计提折旧？`, '确认计提', {
        type: 'warning'
      })
    }
    for (const row of [
      data,
      ...(Array.isArray(data.assetList) ? (data.assetList as AssetRecord[]) : [])
    ]) {
      for (const key of ['attachment', 'mountingsFiles', 'invoiceFiles']) {
        const files = row[key]
        if (!Array.isArray(files)) continue
        for (const file of files) {
          if (file instanceof File && !uploaded.has(file))
            uploaded.set(file, await uploadAssetAttachment(file))
        }
        row[key] = files.map((file) => (file instanceof File ? uploaded.get(file) : file))
      }
    }
    await requestAsset(endpoint, data)
    emit('saved')
    ElMessage.success('保存成功')
  } catch (error) {
    if (error !== 'cancel' && error !== 'close') ElMessage.error((error as Error).message)
  } finally {
    busy.value = undefined
  }
}
</script>

<style scoped>
.form-section {
  margin-top: 16px;
  border-top: 1px solid var(--el-border-color-lighter);
}
.section-toolbar {
  display: flex;
  justify-content: space-between;
  align-items: center;
  gap: 12px;
  padding: 12px 0;
}
.section-toolbar h3 {
  font-size: 15px;
  margin: 0;
}
</style>
