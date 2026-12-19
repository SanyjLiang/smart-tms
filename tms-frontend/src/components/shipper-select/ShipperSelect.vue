<template>
  <!--
    货主下拉选择器（订单表单/订单查询共用）
    用法：
    <ShipperSelect v-model="form.shipperId" :fallback-option="shipperOption" @change="onShipperChange" />
  -->
  <el-select
    :model-value="modelValue ?? undefined"
    :style="{ width }"
    :placeholder="placeholder"
    :disabled="disabled"
    :clearable="clearable"
    filterable
    remote
    reserve-keyword
    :remote-method="handleSearch"
    :loading="loading"
    @update:model-value="handleUpdate"
    @change="handleChange"
  >
    <el-option
      v-for="item in optionList"
      :key="item.shipperId"
      :label="formatLabel(item)"
      :value="item.shipperId"
    />
  </el-select>
</template>

<script setup lang="ts">
import { computed, onBeforeUnmount, onMounted, ref } from 'vue'
import { ElMessage } from 'element-plus'
import { getShipperOptions } from '@/apis/shipper'
import type { ShipperOptionVO } from '@/apis/shipper/type'

const props = withDefaults(
  defineProps<{
    /** 当前选中的货主 ID */
    modelValue?: number | null
    /** 占位提示 */
    placeholder?: string
    /** 是否禁用 */
    disabled?: boolean
    /** 是否可清空 */
    clearable?: boolean
    /** 组件宽度 */
    width?: string
    /**
     * 编辑回显用：当前货主不在下拉前 N 条时，用于显示名称。
     * 订单详情返回 shipperId + shipperName/shortName 时传入。
     */
    fallbackOption?: ShipperOptionVO | null
  }>(),
  {
    modelValue: null,
    placeholder: '请选择货主',
    disabled: false,
    clearable: true,
    width: '240px',
    fallbackOption: null
  }
)

const emit = defineEmits<{
  (event: 'update:modelValue', value: number | null): void
  (event: 'change', value: number | null, option: ShipperOptionVO | null): void
}>()

const loading = ref(false)
const options = ref<ShipperOptionVO[]>([])
let searchTimer: number | undefined
let optionSeq = 0

/**
 * 合并远程选项和编辑回显项
 */
const optionList = computed<ShipperOptionVO[]>(() => {
  const list = [...options.value]
  const fallback = props.fallbackOption
  if (
    fallback &&
    props.modelValue !== null &&
    props.modelValue !== undefined &&
    !list.some((item) => item.shipperId === props.modelValue)
  ) {
    list.unshift(fallback)
  }
  return list
})

/**
 * 选项显示文本：优先简称（全称）
 */
function formatLabel(item: ShipperOptionVO): string {
  const shortName = item.shortName?.trim()
  return shortName ? `${shortName}（${item.shipperName}）` : item.shipperName
}

/**
 * 远程搜索货主
 */
async function loadOptions(keyword = '') {
  const seq = ++optionSeq
  loading.value = true
  try {
    const list = await getShipperOptions({
      keyword: keyword.trim() || undefined,
      limit: 20
    })
    if (seq === optionSeq) {
      options.value = list
    }
  } catch (error) {
    if (seq === optionSeq) {
      options.value = []
      const message = error instanceof Error ? error.message : '获取货主下拉列表失败'
      ElMessage.error(message)
    }
  } finally {
    if (seq === optionSeq) {
      loading.value = false
    }
  }
}

/**
 * 输入关键字，简单防抖
 */
function handleSearch(keyword: string) {
  if (searchTimer) {
    window.clearTimeout(searchTimer)
  }
  searchTimer = window.setTimeout(() => {
    loadOptions(keyword)
  }, 250)
}

/**
 * 更新 v-model
 */
function handleUpdate(value?: number | null) {
  emit('update:modelValue', value ?? null)
}

/**
 * 选中货主后回传完整选项，方便订单表单带出地区、税点等
 */
function handleChange(value?: number | null) {
  const shipperId = value ?? null
  const option =
    shipperId === null
      ? null
      : (optionList.value.find((item) => item.shipperId === shipperId) ?? null)
  emit('change', shipperId, option)
}

/**
 * 刷新下拉数据，供新建货主后调用
 */
async function refresh() {
  await loadOptions('')
}

onMounted(() => {
  loadOptions('')
})

onBeforeUnmount(() => {
  if (searchTimer) {
    window.clearTimeout(searchTimer)
  }
})

defineExpose({ refresh })
</script>
