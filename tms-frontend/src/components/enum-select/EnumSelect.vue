<template>
  <entity-select
    :model-value="modelValue"
    :options="normalizedOptions"
    value-key="value"
    label-key="label"
    :multiple="multiple"
    :clearable="clearable"
    :disabled="disabled"
    :filterable="filterable"
    :placeholder="placeholder || '请选择'"
    :width="width"
    @update:model-value="handleUpdate"
    @change="handleChange"
  />
</template>

<script setup lang="ts">
import { computed } from 'vue'
import EntitySelect from '@/components/entity-select/EntitySelect.vue'
import type { EntityRecord } from '@/composables/useSelectOptions'

/** 枚举选项：数组或 { 值: 文本 } 对象 */
export type EnumOptions =
  | Array<{ value: string | number; label: string; disabled?: boolean }>
  | Record<string, string>

/** 枚举选择属性模型 */
export interface EnumSelectProps {
  /** 绑定值 */
  modelValue?: any
  /** 枚举选项 */
  options?: EnumOptions
  /** 是否多选 */
  multiple?: boolean
  /** 是否可清空，默认 true */
  clearable?: boolean
  /** 是否禁用 */
  disabled?: boolean
  /** 占位文本 */
  placeholder?: string
  /** 组件宽度，默认 100% */
  width?: string
  /** 是否可本地筛选 */
  filterable?: boolean
}

const props = withDefaults(defineProps<EnumSelectProps>(), {
  multiple: false,
  clearable: true,
  disabled: false,
  width: '100%',
  filterable: true
})

const emit = defineEmits<{
  (event: 'update:modelValue', value: any): void
  (event: 'change', value: any, rows: EntityRecord | EntityRecord[] | null): void
}>()

/** 统一选项结构：对象枚举按 key 排序后转成数组，保持声明顺序 */
const normalizedOptions = computed(() => {
  const source = props.options
  if (!source) return []
  if (Array.isArray(source)) {
    return source.map((item) => ({ value: item.value, label: item.label, disabled: item.disabled, raw: item }))
  }
  return Object.keys(source).map((key) => ({
    value: key,
    label: source[key] as string,
    raw: { value: key, label: source[key] }
  }))
})

/** 值更新 */
function handleUpdate(value: any) {
  emit('update:modelValue', value)
}

/** 值变化，回传选项对象 */
function handleChange(value: any, rows: EntityRecord | EntityRecord[] | null) {
  emit('change', value, rows)
}

defineExpose({ getOptions: () => normalizedOptions.value })
</script>
