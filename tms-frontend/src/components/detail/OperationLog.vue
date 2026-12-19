<template>
  <MyTable
    v-if="records.length"
    :tabdatacolumns="logColumns"
    :tabdata="logData"
    :istabpage="false"
    :tabattr="{ border: true }"
  />
  <el-empty v-else description="暂无操作记录" />
</template>

<script setup lang="ts">
import { computed } from 'vue'
import MyTable from '@/components/mytable/MyTable.vue'
import { createPageDTO, type MyTableColumn } from '@/components/mytable/type'
import type { OperationLogRecord } from './type'

const props = withDefaults(defineProps<{ records?: readonly OperationLogRecord[] }>(), {
  records: () => []
})

const logColumns: MyTableColumn[] = [
  { label: '操作时间', prop: 'operationtime', 'min-width': 180 },
  { label: '操作人', prop: 'operationperson', 'min-width': 120 },
  { label: '操作内容', prop: 'operation', 'min-width': 120 },
  { label: '备注', prop: 'remark', 'min-width': 200, 'show-overflow-tooltip': true }
]

const logData = computed(() => {
  // 固定格式的时间字符串可直接比较，复制数组后排序，保留父页面的数据顺序。
  const rows = [...props.records].sort((a, b) => b.operationtime.localeCompare(a.operationtime))
  return createPageDTO<OperationLogRecord>({ total: rows.length, rows })
})
</script>
