<template>
  <el-cascader
    :model-value="regionCodes"
    :options="options"
    :props="cascaderProps"
    placeholder="请选择省、市、区"
    clearable
    @update:model-value="updateRegionCodes"
    @expand-change="clearPreviousBranch"
  />
</template>

<script setup lang="ts">
import type { RegionCodePath, RegionOption } from './type'

defineProps<{ options: RegionOption[] }>()
const regionCodes = defineModel<RegionCodePath | null>({ required: true })
const cascaderProps = { emitPath: true, checkStrictly: false }

function updateRegionCodes(value: unknown) {
  if (Array.isArray(value) && value.length === 3) {
    const [provinceCode, cityCode, districtCode] = value
    if (
      typeof provinceCode === 'string' &&
      typeof cityCode === 'string' &&
      typeof districtCode === 'string'
    ) {
      regionCodes.value = [provinceCode, cityCode, districtCode]
      return
    }
  }
  regionCodes.value = null
}

function clearPreviousBranch(expandedPath: unknown) {
  const previousPath = regionCodes.value
  if (
    previousPath &&
    Array.isArray(expandedPath) &&
    expandedPath.some((code, index) => code !== previousPath[index])
  ) {
    regionCodes.value = null
  }
}
</script>
