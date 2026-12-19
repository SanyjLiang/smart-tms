<template>
  <el-select
    :model-value="model"
    :aria-label="label"
    :multiple="multiple"
    :loading="loading"
    :remote="source === 'employees'"
    :remote-method="search"
    :no-data-text="failed ? '选项加载失败，请重新打开' : '暂无选项'"
    filterable
    clearable
    @visible-change="toggle"
    @update:model-value="model = $event"
  >
    <el-option v-for="item in items" :key="item.value" v-bind="item" />
  </el-select>
</template>

<script setup lang="ts">
import { computed, ref, watch } from 'vue'
import { ElMessage } from 'element-plus'
import { useUserStore } from '@/stores/user'
import {
  assetDictionary,
  categoryOptions,
  categoryTree,
  departmentOptions,
  employeeOptions,
  locationOptions,
  type AssetId,
  type AssetOption
} from '@/apis/fixed-asset'
import type { OptionSource } from './modules'

const props = defineProps<{
  label: string
  source?: OptionSource
  options?: AssetOption[]
  display?: AssetOption[]
  exclude?: AssetId
  department?: AssetId
  multiple?: boolean
}>()
const model = defineModel<AssetId | AssetId[] | undefined>()
const user = useUserStore()
const options = ref<AssetOption[]>([])
const loading = ref(false)
const failed = ref(false)
const byId = new Map<AssetId, AssetOption>()
const items = computed(() => {
  const current = Array.isArray(model.value) ? model.value : [model.value]
  const displayed = (props.display ?? []).filter(({ value }) => current.includes(value))
  const selected = current.flatMap((value) => {
    const option = value === undefined ? undefined : byId.get(value)
    return option ? [option] : []
  })
  return [
    ...new Map(
      [...displayed, ...selected, ...(props.options ?? options.value)].map((item) => [
        item.value,
        item
      ])
    ).values()
  ]
})
let sequence = 0

watch(
  () => props.department,
  () => {
    sequence++
    loading.value = false
    options.value = []
    byId.clear()
  }
)

async function load(keyword?: string) {
  const source = props.source
  if (!source) return
  const request = ++sequence
  loading.value = true
  failed.value = false
  try {
    const result = await loadOptions(source, keyword)
    if (request !== sequence) return
    options.value = result
    for (const option of result) byId.set(option.value, option)
  } catch (error) {
    if (request !== sequence) return
    failed.value = true
    options.value = []
    ElMessage.error((error as Error).message)
  } finally {
    if (request === sequence) loading.value = false
  }
}

async function loadOptions(source: OptionSource, keyword?: string) {
  if (source === 'categories') return categoryOptions(await categoryTree(), '', props.exclude)
  if (source === 'locations') return locationOptions()
  if (source === 'locationTypes') return assetDictionary('LOCATION-TYPE')
  if (source === 'sources') return assetDictionary('ASSET-SOURCE')
  if (source === 'repairCompanies') return assetDictionary('ASSET-REPAIR-COMPANY')

  const enterpriseId = user.user?.enterpriseId
  if (!enterpriseId) throw new Error('当前登录账号缺少所属企业，无法读取部门或员工')
  return source === 'departments'
    ? departmentOptions(enterpriseId)
    : employeeOptions(enterpriseId, props.department, keyword)
}

function search(keyword: string) {
  if (props.source === 'employees') void load(keyword.trim() || undefined)
}

function toggle(open: boolean) {
  if (open) void load()
}
</script>
