<template>
  <el-select
    v-model="innerValue"
    :style="{ width: width || '100%' }"
    :size="size"
    :multiple="multiple"
    :filterable="filterable"
    :remote="remote"
    :remote-method="handleRemoteSearch"
    :loading="loading"
    :clearable="clearable"
    :disabled="disabled"
    :placeholder="placeholder || (multiple ? '请选择' : '请选择')"
    :collapse-tags="multiple"
    :collapse-tags-tooltip="multiple"
    @change="handleChange"
  >
    <el-option
      v-for="option in displayOptions"
      :key="String(option.value)"
      :value="option.value"
      :label="option.label"
      :disabled="option.disabled"
    />
    <!-- 数据源为空时给出明确提示，避免误以为组件不可用 -->
    <template #empty>
      <el-empty :image-size="60" :description="loading ? '加载中…' : '暂无可选数据'" />
    </template>
  </el-select>
</template>

<script setup lang="ts">
import { computed, onMounted, watch } from 'vue'
import {
  normalizeOptions,
  useSelectOptions,
  type SelectOption
} from '@/composables/useSelectOptions'
import type { EntitySelectEmits, EntitySelectProps } from './type'

/** 组件属性 */
const props = withDefaults(defineProps<EntitySelectProps>(), {
  valueKey: 'id',
  labelKey: 'name',
  multiple: false,
  remote: false,
  searchKey: 'keyword',
  clearable: true,
  disabled: false,
  filterable: false,
  defaultFirst: false,
  debounce: 300,
  size: 'default'
})

/** 组件事件 */
const emit = defineEmits<EntitySelectEmits>()

/** 是否启用筛选：远程搜索、配置了数据源、或显式开启本地筛选 */
const filterable = computed(() => props.remote || Boolean(props.loadOptions) || props.filterable)

/** 选项加载逻辑 */
const { options, loading, load, remember, ensure } = useSelectOptions({
  valueKey: props.valueKey,
  labelKey: props.labelKey,
  loadOptions: props.loadOptions,
  params: () => props.params,
  remote: props.remote,
  searchKey: props.searchKey
})

/** 静态选项（未配置 loadOptions 时使用） */
const staticOptions = computed<SelectOption[]>(() =>
  normalizeOptions(props.options, props.valueKey, props.labelKey)
)

/** 展示用选项：动态与静态二选一 */
const displayOptions = computed<SelectOption[]>(() =>
  props.loadOptions ? options.value : staticOptions.value
)

/** 双向绑定值，清空时统一成 null / [] */
const innerValue = computed<any>({
  get: () => props.modelValue ?? (props.multiple ? [] : undefined),
  set: (value) => emit('update:modelValue', value)
})

/** 远程搜索计时器 */
let searchTimer: ReturnType<typeof setTimeout> | undefined

/**
 * 远程搜索（带防抖）
 * @param keyword 输入关键字
 */
function handleRemoteSearch(keyword: string) {
  if (!props.remote) return
  if (searchTimer) clearTimeout(searchTimer)
  searchTimer = setTimeout(() => {
    load(keyword)
  }, props.debounce)
}

/**
 * 值变化：记录已选项，并回传选中对象
 * @param value 新值
 */
function handleChange(value: any) {
  const values = Array.isArray(value) ? value : [value]
  const rows = displayOptions.value.filter((item) => values.includes(item.value))
  remember(
    values,
    rows.map((item) => item.raw ?? {})
  )
  emit('update:modelValue', value)
  if (props.multiple) {
    emit(
      'change',
      value,
      rows.map((item) => item.raw ?? item)
    )
  } else {
    emit('change', value, rows[0]?.raw ?? null)
  }
}

/** 初始化加载 + 回显补全 */
onMounted(async () => {
  if (props.loadOptions && !props.remote) {
    const list = await load()
    emit('loaded', list ?? [])
  }
  // 静态选项场景同样需要保证已选值可见
  ensure(props.modelValue)
  // 默认选中首项，由调用方明确开启
  if (props.defaultFirst && !props.modelValue && displayOptions.value.length > 0) {
    const first = displayOptions.value[0]
    if (!first) return
    emit('update:modelValue', props.multiple ? [first.value] : first.value)
  }
})

/** 值变化时补全回显（编辑页拿到的只有 ID 时尤为重要） */
watch(
  () => props.modelValue,
  (value) => ensure(value),
  { deep: true }
)
</script>
