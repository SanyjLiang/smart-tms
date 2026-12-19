<template>
  <el-table :data="rows" border max-height="340" empty-text="暂无资产明细">
    <el-table-column
      v-for="column in columns"
      :key="column.key"
      :prop="column.key"
      :label="column.label"
      min-width="125"
      show-overflow-tooltip
    >
      <template #default="{ row }">{{
        assetText(column.key, row[column.key], column.options)
      }}</template>
    </el-table-column>
    <el-table-column v-if="$slots.actions" label="操作" width="92" fixed="right">
      <template #default="{ row }"><slot name="actions" :row="row" /></template>
    </el-table-column>
  </el-table>
</template>

<script setup lang="ts">
import type { AssetRecord } from '@/apis/fixed-asset'
import { assetText } from './asset-format'
import type { AssetColumn } from './modules'

defineProps<{ rows: AssetRecord[]; columns: AssetColumn[] }>()
</script>
