<template>
  <el-select
    :model-value="modelValue"
    :placeholder="placeholder"
    :clearable="clearable"
    :disabled="disabled"
    :multiple="multiple"
    filterable
    class="cost-item-select"
    @update:model-value="updateValue"
    @visible-change="loadOptions"
  >
    <el-option
      v-for="item in visibleOptions"
      :key="item.value"
      :label="item.label"
      :value="multiple ? item.value : item.value"
    >
      <span>{{ item.label }}</span>
      <span class="cost-item-select__meta">{{ typeText(item.type) }}</span>
    </el-option>
  </el-select>
</template>

<script setup lang="ts">
import { computed, ref } from 'vue'
import {
  getCostItemOptions,
  getCostTypeOptions,
  loadCostItemOptions,
  type CostItemOption
} from '@/views/business/configs/options'

const props = withDefaults(
  defineProps<{
    modelValue?: string | number | Array<string | number> | null
    type?: number
    placeholder?: string
    clearable?: boolean
    disabled?: boolean
    multiple?: boolean
    fallbackLabel?: string
  }>(),
  {
    modelValue: undefined,
    type: undefined,
    placeholder: '请选择费用项目',
    clearable: true,
    disabled: false,
    multiple: false,
    fallbackLabel: ''
  }
)

const emit = defineEmits<{
  'update:modelValue': [value: string | number | Array<string | number> | null]
  change: [value: string | number | Array<string | number> | null, option?: CostItemOption]
}>()

const options = ref<CostItemOption[]>([])

const visibleOptions = computed(() => {
  const filtered = props.type
    ? options.value.filter((item) => Number(item.type) === props.type)
    : options.value
  if (
    props.fallbackLabel &&
    props.modelValue != null &&
    !Array.isArray(props.modelValue) &&
    !filtered.some((item) => String(item.value) === String(props.modelValue))
  ) {
    return [
      { label: props.fallbackLabel, value: String(props.modelValue), type: props.type },
      ...filtered
    ]
  }
  return filtered
})

function loadOptions(visible?: boolean) {
  if (visible === false) return
  // 真实模式下先拉一次接口（内部有缓存），拉完再取同步缓存渲染
  void loadCostItemOptions().then(() => {
    options.value = getCostItemOptions()
  })
  options.value = getCostItemOptions()
}

function updateValue(value: string | number | Array<string | number> | null) {
  emit('update:modelValue', value)
  const option = Array.isArray(value)
    ? undefined
    : options.value.find((item) => String(item.value) === String(value))
  emit('change', value, option)
}

function typeText(value?: number) {
  return getCostTypeOptions().find((item) => Number(item.value) === Number(value))?.label ?? ''
}

loadOptions()

defineExpose({ refresh: loadOptions })
</script>

<style scoped>
.cost-item-select {
  width: 100%;
}
.cost-item-select__meta {
  float: right;
  margin-left: 16px;
  color: var(--el-text-color-secondary);
  font-size: 12px;
}
</style>
