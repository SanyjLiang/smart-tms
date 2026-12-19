<template>
  <el-input
    v-if="filter.type === 'text'"
    v-model="text"
    clearable
    size="small"
    :aria-label="label + '表头筛选'"
    placeholder="输入后回车"
    @keyup.enter="apply"
    @clear="$emit('change', '')"
  />
  <el-select
    v-else-if="filter.type === 'select'"
    :model-value="typeof modelValue === 'object' ? undefined : modelValue"
    clearable
    size="small"
    placeholder="全部"
    :aria-label="label + '表头筛选'"
    @change="$emit('change', $event)"
  >
    <el-option
      v-for="opt in filter.options"
      :key="opt.value"
      :value="opt.value"
      :label="opt.label"
    />
  </el-select>
  <el-select
    v-else-if="filter.type === 'multi-select'"
    :model-value="arrayValue"
    multiple
    collapse-tags
    collapse-tags-tooltip
    clearable
    size="small"
    placeholder="全部"
    :aria-label="label + '表头筛选'"
    @change="$emit('change', $event)"
  >
    <el-option
      v-for="opt in filter.options"
      :key="opt.value"
      :value="opt.value"
      :label="opt.label"
    />
  </el-select>
  <EntitySelect
    v-else-if="filter.type === 'entity'"
    :model-value="modelValue"
    :multiple="filter.multiple"
    :load-options="filter.loadOptions"
    :placeholder="filter.placeholder || '全部'"
    size="small"
    clearable
    :aria-label="label + '表头筛选'"
    @update:model-value="$emit('change', $event)"
  />
  <el-date-picker
    v-else-if="filter.type === 'month'"
    :model-value="textValue"
    type="month"
    size="small"
    value-format="YYYY-MM"
    placeholder="选择月份"
    :aria-label="label + '表头筛选'"
    @change="$emit('change', $event ?? '')"
  />
  <el-date-picker
    v-else-if="filter.type === 'daterange'"
    :model-value="dateValue"
    type="daterange"
    size="small"
    value-format="YYYY-MM-DD"
    start-placeholder="开始"
    end-placeholder="结束"
    :aria-label="label + '表头筛选'"
    @change="$emit('change', $event ?? '')"
  />
  <form v-else class="bounds" @submit.prevent="applyRange">
    <input
      v-model="min"
      type="number"
      step="any"
      :max="max === '' ? undefined : max"
      placeholder="最小值"
      :aria-label="label + '最小值'"
    />
    <span>至</span>
    <input
      v-model="max"
      type="number"
      step="any"
      :min="min === '' ? undefined : min"
      placeholder="最大值"
      :aria-label="label + '最大值'"
    />
    <button type="submit">筛选</button>
  </form>
</template>
<script setup lang="ts">
import { computed, ref, watch } from 'vue'
import EntitySelect from '@/components/entity-select/EntitySelect.vue'
import type { ListColumn, HeaderValue } from './type'
const props = defineProps<{
  filter: NonNullable<ListColumn['filter']>
  label: string
  modelValue?: HeaderValue
}>()
const emit = defineEmits<{ change: [value: HeaderValue | undefined] }>()
const text = ref(''),
  min = ref<number | string>(''),
  max = ref<number | string>('')
/** 日期区间值：只认 [起, 止] 数组 */
const dateValue = computed<any>(() =>
  Array.isArray(props.modelValue) ? props.modelValue : undefined
)
/** 多选值 */
const arrayValue = computed<any[]>(() =>
  Array.isArray(props.modelValue) ? [...props.modelValue] : []
)
/** 单月值 */
const textValue = computed(() =>
  typeof props.modelValue === 'string' ? props.modelValue : undefined
)
watch(
  () => props.modelValue,
  (value) => {
    const bounds = typeof value === 'object' && !Array.isArray(value) ? value : undefined
    text.value = typeof value === 'object' ? '' : String(value ?? '')
    min.value = bounds?.min ?? ''
    max.value = bounds?.max ?? ''
  },
  { immediate: true }
)
function apply() {
  emit('change', text.value.trim())
}
function applyRange() {
  const low = min.value === '' ? undefined : Number(min.value)
  const high = max.value === '' ? undefined : Number(max.value)
  if (low !== undefined && high !== undefined && low > high) return
  emit('change', low === undefined && high === undefined ? undefined : { min: low, max: high })
}
</script>
<style scoped>
.bounds {
  display: flex;
  align-items: center;
  gap: 4px;
}
.bounds input {
  width: 0;
  min-width: 0;
  flex: 1;
  padding: 3px;
  border: 1px solid var(--el-border-color);
  border-radius: 3px;
}
.bounds button {
  color: var(--el-color-primary);
  background: transparent;
  border: 0;
  cursor: pointer;
  white-space: nowrap;
}
</style>
