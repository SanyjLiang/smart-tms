<template>
  <section class="report-page">
    <el-alert v-if="description" type="info" :closable="false" show-icon>
      <template #title>{{ description }}</template>
    </el-alert>
    <el-alert
      v-if="mock"
      type="warning"
      :closable="false"
      show-icon
      title="当前展示本地演示数据。联调时请在 .env.development.local 设置 VITE_USE_MOCK=false。"
    />
    <ListPage
      ref="listRef"
      :table-id="tableId"
      :row-key="rowKey"
      :title="title"
      :user-id="userId"
      :fields="fields"
      :formattr="formattr"
      :columns="columns"
      :tabs="tabs"
      :defaults="defaults"
      :load="load"
      :paginated="paginated"
    >
      <template #actions="slotProps">
        <slot name="actions" v-bind="slotProps ?? {}" />
        <ExportAction
          v-if="exportFn"
          :export-fn="exportFn"
          :filename="exportName || `${title}.xlsx`"
        />
      </template>
      <template v-for="name in forwarded" :key="name" #[name]="slotProps">
        <slot :name="name" v-bind="slotProps ?? {}" />
      </template>
    </ListPage>
  </section>
</template>

<script setup lang="ts">
import { computed, ref, useSlots } from 'vue'
import ListPage from '@/components/listpage/ListPage.vue'
import ExportAction from '@/components/export-action/ExportAction.vue'
import { MOCK_BUSINESS_ENABLED } from '@/mocks'
import type { ListColumn, ListQuery, StatusOption } from '@/components/listpage/type'
import type { MyFormAttr, MyFormItemAttr } from '@/components/myform/type'

/**
 * 统计报表通用页面
 *
 * 统一处理说明提示、Mock 提示、查询/分页表格和导出按钮；
 * 各报表只需要提供字段、列、默认条件和 load 函数。
 */

withDefaults(
  defineProps<{
    tableId: string
    title: string
    rowKey: string
    columns: ListColumn[]
    defaults: () => Record<string, unknown>
    load: (query: ListQuery<any>) => Promise<{ rows: any[]; total: number }>
    fields?: MyFormItemAttr[]
    formattr?: MyFormAttr
    tabs?: StatusOption[]
    paginated?: boolean
    description?: string
    exportFn?: (params?: Record<string, unknown>) => Promise<{ blob: Blob; filename?: string }>
    exportName?: string
    userId?: string
  }>(),
  { paginated: true }
)

const slots = useSlots()
const listRef = ref<{ refresh: () => Promise<void> }>()
const mock = MOCK_BUSINESS_ENABLED
const forwarded = computed(() =>
  Object.keys(slots).filter((name) => name !== 'actions' && name !== 'default')
)

defineExpose({ refresh: () => listRef.value?.refresh() })
</script>

<style scoped>
.report-page {
  display: grid;
  gap: 8px;
  min-width: 0;
}
</style>
