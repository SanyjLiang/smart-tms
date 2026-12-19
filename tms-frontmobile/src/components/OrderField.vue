<script lang="ts" setup generic="T extends string | number | undefined">
import { formatDate } from '@/utils/format'

const props = withDefaults(defineProps<{
  label: string
  mode?: 'input' | 'select' | 'date' | 'datetime'
  columns?: { label: string, value: string | number }[]
  type?: 'text' | 'digit'
  placeholder?: string
  clearable?: boolean
}>(), { mode: 'input', type: 'text', placeholder: '请输入' })
const model = defineModel<T>({ required: true })
const picker = ref<{ open: () => void }>()
const showPicker = computed(() => props.mode !== 'input')
const selected = computed(() => props.mode === 'select'
  ? props.columns?.find(option => option.value === model.value)?.label
  : model.value ? formatDate(Number(model.value), props.mode === 'datetime') : undefined,
)
</script>

<template>
  <wd-cell v-if="showPicker" :title="label" :value="selected || '请选择'" is-link @click="picker?.open()" />
  <wd-cell v-else :title="label">
    <wd-input
      :model-value="model ?? ''"
      :type="type"
      :placeholder="placeholder"
      :clearable="clearable"
      align-right
      @update:model-value="model = $event as T"
    />
  </wd-cell>
  <wd-select-picker
    v-if="mode === 'select'"
    ref="picker"
    :z-index="110"
    :model-value="model ?? ''"
    :columns="columns"
    :title="label"
    type="radio"
    @update:model-value="model = $event as T"
  />
  <wd-datetime-picker
    v-else-if="mode === 'date' || mode === 'datetime'"
    ref="picker"
    :z-index="110"
    :model-value="Number(model) || Date.now()"
    :type="mode"
    :title="label"
    @update:model-value="model = Number($event) as T"
  />
</template>
