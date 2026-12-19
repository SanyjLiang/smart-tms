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
import { useDictOptions } from '@/composables/useDictOptions'
import type { DictItem } from '@/apis/common/type'
import type { EntityRecord } from '@/composables/useSelectOptions'

/** 字典选择属性模型 */
export interface DictSelectProps {
  /** 绑定值 */
  modelValue?: any
  /** 字典编码 */
  code?: string
  /** 直接给定的字典项，传入后不再请求后端（离线调试/前端常量字典） */
  items?: DictItem[]
  /** 使用字典项的哪个字段作为值，默认 id */
  itemValueKey?: 'id' | 'code'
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

const props = withDefaults(defineProps<DictSelectProps>(), {
  itemValueKey: 'id',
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

/** 字典选项，编码变化时自动重查 */
const { options } = useDictOptions({
  code: () => props.code,
  items: () => props.items,
  valueKey: 'id',
  immediate: true
})

/** 统一把值映射成配置的字段（id 或 code），保证提交给后端的是业务契约字段 */
const normalizedOptions = computed(() =>
  options.value.map((option) => ({
    value:
      props.itemValueKey === 'code'
        ? ((option.raw as DictItem | undefined)?.code ?? option.value)
        : option.value,
    label: option.label,
    raw: option.raw
  }))
)

/** 对外暴露的选项（模板使用） */
const optionsRef = computed(() => normalizedOptions.value)

/** 值更新 */
function handleUpdate(value: any) {
  emit('update:modelValue', value)
}

/** 值变化，回传字典项对象 */
function handleChange(value: any, rows: EntityRecord | EntityRecord[] | null) {
  emit('change', value, rows)
}

defineExpose({ getOptions: () => optionsRef.value })
</script>
