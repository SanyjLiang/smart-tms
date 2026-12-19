<template>
  <section class="list-page" :aria-label="title">
    <section v-show="filtersVisible" class="list-page__filters">
      <slot name="filters" :draft="draft" :search="submit" :reset="resetAll">
        <MySearch
          v-if="fields?.length"
          :model="draft"
          :items="fields"
          :formattr="formattr"
          actions-inline
          @model-change="changeField"
          @do-search="submit"
          @reset="resetAll"
        />
      </slot>
    </section>
    <slot name="metrics" :rows="page.rows" :total="page.total" />
    <slot name="tabs" :status="status" :change="changeStatus">
      <StatusTabs
        v-if="tabs?.length"
        :model-value="status"
        :options="tabs"
        @change="changeStatus"
      />
    </slot>
    <ListToolbar @refresh="refresh" @scroll="scrollTable">
      <slot name="actions" :selected="selected" :refresh="refresh" />
      <el-button v-if="collapsibleFilters" type="primary" @click="toggleFilters">
        {{ filtersOpen ? '收起查询' : '显示查询' }}
      </el-button>
      <template #settings>
        <TableColumnSettings :entries="entries" @toggle="toggle" @move="move" @restore="restore" />
      </template>
    </ListToolbar>
    <el-alert v-if="error" type="error" :closable="false" show-icon>
      <template #title
        >{{ error }} <el-button link type="primary" @click="refresh">重试</el-button></template
      >
    </el-alert>
    <MyTable
      ref="table"
      v-loading="loading"
      :tabdata="page"
      :tabdatacolumns="visible"
      :istabpage="paginated"
      :hide-single-page="false"
      :istabmultiple="selectable"
      :reserve-selection="selectable"
      :tabattr="{ 'row-key': rowKey }"
      @row-click="(row) => emit('row-click', row)"
      @page-change="paginate"
      @selection-change="selectionChanged"
    >
      <template #columnheader="{ column }">
        {{ column.label }}
        <TableHeaderFilter
          v-if="filterFor(column.prop)"
          :key="resetVersion"
          :filter="filterFor(column.prop)!"
          :label="column.label"
          :model-value="headers[column.prop]"
          @change="(value) => changeHeader(column.prop, value)"
        />
      </template>
      <template #customercell="{ column, row, index }">
        <slot name="cell" :column="column" :row="row" :index="index">{{
          row[column.prop] ?? '—'
        }}</slot>
      </template>
      <template #empty
        ><slot name="empty">{{ error ? '数据未加载' : '暂无符合条件的数据' }}</slot></template
      >
      <template #footer><slot name="summary" :rows="page.rows" :total="page.total" /></template>
    </MyTable>
  </section>
</template>
<script setup lang="ts" generic="R extends Record<string, any>, Q extends Record<string, unknown>">
import { computed, onMounted, ref, shallowRef, watch } from 'vue'
import MyTable from '../mytable/MyTable.vue'
import MySearch from '../mysearch/MySearch.vue'
import type { MyFormAttr, MyFormItemAttr } from '../myform/type'
import { useTablePage } from '@/composables/useTablePage'
import { useTableColumns } from '@/composables/useTableColumns'
import ListToolbar from './ListToolbar.vue'
import TableColumnSettings from './TableColumnSettings.vue'
import TableHeaderFilter from './TableHeaderFilter.vue'
import StatusTabs from './StatusTabs.vue'
import type { ListColumn, LoadList, StatusOption, StatusValue, HeaderValue } from './type'

const props = withDefaults(
  defineProps<{
    tableId: string
    userId?: string
    title: string
    rowKey: string
    columns: ListColumn[]
    defaults: () => Q
    load: LoadList<Q, R>
    fields?: MyFormItemAttr[]
    formattr?: MyFormAttr
    tabs?: StatusOption[]
    paginated?: boolean
    selectable?: boolean
    /** 每页条数，默认 15（与原型一致） */
    pageSize?: number
    /** 是否把搜索表单折叠起来，由工具栏的“显示查询/收起查询”按钮控制 */
    collapsibleFilters?: boolean
  }>(),
  { paginated: true, selectable: false, collapsibleFilters: false, pageSize: 15 }
)
const emit = defineEmits<{
  'selection-change': [rows: R[]]
  'row-click': [row: R]
}>()
const {
  draft,
  headers,
  status,
  page,
  loading,
  error,
  search,
  reset,
  refresh: reload,
  paginate,
  setHeader,
  retainHeaders,
  setStatus
} = useTablePage<Q, R>(
  props.defaults,
  (query) => props.load(query),
  props.paginated,
  props.pageSize,
  props.tabs?.[0]?.value
)
const { entries, visible, toggle, move, restore } = useTableColumns(
  () => props.columns,
  () => props.tableId,
  () => props.userId
)
const filterMap = computed(() => new Map(props.columns.map((col) => [col.prop, col.filter])))
const filterFor = (prop: string) => filterMap.value.get(prop)
const selected = shallowRef<R[]>([])
const table = ref<{ clearSelection: () => void; scrollBy: (delta: number) => void }>()
const resetVersion = ref(0)
/** 折叠式搜索表单的展开状态，默认收起 */
const filtersOpen = ref(false)
const filtersVisible = computed(() => !props.collapsibleFilters || filtersOpen.value)
function toggleFilters() {
  filtersOpen.value = !filtersOpen.value
}
function selectionChanged(rows: R[]) {
  selected.value = rows
  emit('selection-change', rows)
}
function clear() {
  table.value?.clearSelection()
}
function refresh() {
  clear()
  return reload()
}
/** 左右滚动表格（对应工具栏两侧的小箭头） */
function scrollTable(direction: -1 | 1) {
  table.value?.scrollBy(direction * 420)
}
function changeField(key: string, value: unknown) {
  ;(draft.value as Record<string, unknown>)[key] = value
}
function submit() {
  clear()
  return search()
}
function resetAll() {
  clear()
  resetVersion.value++
  return reset()
}
function changeStatus(value: StatusValue) {
  if (value !== status.value) {
    clear()
    return setStatus(value)
  }
}
function changeHeader(key: string, value: HeaderValue | undefined) {
  const request = setHeader(key, value)
  if (request) clear()
  return request
}
watch(
  () => visible.value.filter((column) => column.filter).map((column) => column.prop),
  (keys) => {
    if (retainHeaders(keys)) clear()
  }
)
onMounted(reload)
defineExpose({ refresh, reset: resetAll, clearSelection: clear })
</script>
<style scoped>
.list-page {
  display: grid;
  /* 单列固定为容器宽度，宽表格只能在自己的区域内滚动，不能把页面撑开 */
  grid-template-columns: minmax(0, 1fr);
  gap: 8px;
  min-width: 0;
}
.list-page__filters {
  min-width: 0;
}

/* 表格容器必须是可收缩的网格项，否则宽表会把整页撑开、查询区被挤出屏幕 */
.list-page :deep(.table-container) {
  min-width: 0;
  max-width: 100%;
}
.list-page :deep(.el-tabs__header) {
  margin: 0;
  padding: 0 12px;
  background: var(--el-bg-color);
}
</style>
