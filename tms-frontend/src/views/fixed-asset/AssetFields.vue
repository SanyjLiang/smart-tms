<template>
  <div class="asset-fields">
    <el-form-item
      v-for="field in fields"
      :key="field.key"
      :label="field.label"
      :required="field.required"
      :class="{ 'asset-fields__wide': field.kind === 'textarea' || field.kind === 'files' }"
    >
      <AssetSelect
        v-if="field.source || field.options"
        :label="field.label"
        :model-value="model[field.key] as AssetId | AssetId[] | undefined"
        :source="field.source"
        :options="field.options"
        :display="display(field)"
        :multiple="field.multiple"
        :department="field.key === 'userId' ? (model.departmentId as AssetId) : undefined"
        :exclude="field.key === 'parentId' ? excludedCategory : undefined"
        @update:model-value="update(field.key, $event)"
      />
      <el-date-picker
        v-else-if="field.kind === 'date' || field.kind === 'datetime' || field.kind === 'month'"
        :aria-label="field.label"
        :placeholder="`选择${field.label}`"
        :type="field.kind"
        :model-value="model[field.key] as string | undefined"
        :value-format="dateFormat(field.kind)"
        @update:model-value="update(field.key, $event)"
      />
      <el-input-number
        v-else-if="field.kind === 'number'"
        :aria-label="field.label"
        :model-value="model[field.key] as number | undefined"
        :min="0"
        :max="field.max"
        :precision="field.precision"
        @update:model-value="update(field.key, $event)"
      />
      <el-switch
        v-else-if="field.kind === 'switch'"
        :aria-label="field.label"
        :model-value="Boolean(model[field.key])"
        @update:model-value="update(field.key, $event)"
      />
      <div v-else-if="field.kind === 'files'" class="asset-fields__attachments">
        <input
          type="file"
          multiple
          :accept="field.accept"
          :aria-label="field.label"
          :disabled="disabled"
          @change="selectFiles(field.key, $event)"
        />
        <span v-if="fileNames(field.key)">{{ fileNames(field.key) }}</span>
      </div>
      <el-input
        v-else
        :aria-label="field.label"
        :model-value="model[field.key] as string | undefined"
        :type="field.kind === 'textarea' ? 'textarea' : 'text'"
        :maxlength="field.max"
        @update:model-value="update(field.key, $event)"
      />
    </el-form-item>
  </div>
</template>

<script setup lang="ts">
import type { AssetId, AssetOption, AssetRecord } from '@/apis/fixed-asset'
import AssetSelect from './AssetSelect.vue'
import { savedAttachments } from './asset-format'
import type { AssetField } from './modules'

const props = defineProps<{
  fields: AssetField[]
  original?: AssetRecord
  excludedCategory?: AssetId
  disabled?: boolean
}>()
const model = defineModel<AssetRecord>({ required: true })

function dateFormat(kind: 'date' | 'datetime' | 'month') {
  if (kind === 'datetime') return 'YYYY-MM-DD HH:mm:ss'
  return kind === 'month' ? 'YYYY-MM-[01]' : 'YYYY-MM-DD'
}

function update(key: string, value: unknown) {
  const next = { ...model.value, [key]: value }
  if (key === 'departmentId' && model.value.departmentId !== value) next.userId = undefined
  model.value = next
}

function display(field: AssetField): AssetOption[] {
  const value = model.value[field.key]
  if (value === undefined || value === null || Array.isArray(value)) return []
  const raw = props.original?.[field.key]
  const key = field.key === 'parentId' ? 'parentName' : field.key.replace(/Id$/, 'Name')
  const label = Array.isArray(raw) ? raw[0]?.valueName : props.original?.[key]
  const matches = Array.isArray(raw) ? raw[0]?.valueCode === value : raw === value
  return matches && typeof label === 'string' ? [{ value: value as AssetId, label }] : []
}

function selectFiles(key: string, event: Event) {
  const input = event.target as HTMLInputElement
  if (!input.files?.length) return
  // The selected files replace the original set on save.
  update(key, Array.from(input.files))
}

function fileNames(key: string) {
  return savedAttachments(model.value[key])
    .map(({ fileName }) => fileName)
    .join('、')
}
</script>

<style scoped>
.asset-fields {
  display: grid;
  grid-template-columns: repeat(auto-fit, minmax(min(290px, 100%), 1fr));
  gap: 0 16px;
}
.asset-fields__wide {
  grid-column: 1 / -1;
}
.asset-fields :deep(.el-select) {
  width: 100%;
}
.asset-fields__attachments {
  display: grid;
  gap: 6px;
}
</style>
