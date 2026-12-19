<template>
  <el-dialog
    v-model="visible"
    :title="title"
    :width="width"
    :close-on-click-modal="false"
    append-to-body
    class="entity-picker"
    @closed="handleClosed"
  >
    <!-- 搜索区：直接复用 MySearch，字段配置由业务传入 -->
    <my-search
      v-if="searchItems && searchItems.length"
      :model="searchData"
      :items="searchItems"
      :formattr="{ 'show-count': 4 }"
      @model-change="handleSearchChange"
      @do-search="handleSearch"
    />

    <!-- 数据区 -->
    <section class="entity-picker__body">
      <el-table
        ref="tableRef"
        v-loading="loading"
        :data="pageData.rows"
        :row-key="rowKey"
        border
        stripe
        :highlight-current-row="!multiple"
        v-bind="tableAttr"
        @selection-change="handleSelectionChange"
        @row-click="handleRowClick"
      >
        <el-table-column v-if="multiple" type="selection" width="52" reserve-selection />
        <el-table-column
          v-for="column in columns"
          :key="column.prop"
          v-bind="column"
          show-overflow-tooltip
        />
        <template #empty>
          <el-empty :image-size="60" description="暂无数据" />
        </template>
      </el-table>

      <!-- 分页 -->
      <el-pagination
        class="entity-picker__pagination"
        layout="total, sizes, prev, pager, next"
        :page-sizes="[10, 20, 50]"
        :total="pageData.total"
        :current-page="pageData.pageIndex"
        :page-size="pageData.pageSize"
        @size-change="handleSizeChange"
        @current-change="handlePageChange"
      />
    </section>

    <template #footer>
      <div class="entity-picker__footer">
        <span class="entity-picker__count">已选 {{ selectedCount }} 项</span>
        <el-button @click="handleCancel">{{ cancelText }}</el-button>
        <el-button
          type="primary"
          :disabled="!multiple && selectedCount === 0"
          @click="handleConfirm"
        >
          {{ confirmText }}
        </el-button>
      </div>
    </template>
  </el-dialog>
</template>

<script setup lang="ts">
import { nextTick, reactive, ref, watch } from 'vue'
import type { TableInstance } from 'element-plus'
import { createPageDTO, type PageDTO } from '@/components/mytable/type'
import MySearch from '@/components/mysearch/MySearch.vue'
import { useTableSelect } from '@/composables/useTableSelect'
import type { EntityPickerEmits, EntityPickerProps } from './type'

/** 组件属性 */
const props = withDefaults(defineProps<EntityPickerProps>(), {
  multiple: true,
  rowKey: 'id',
  labelKey: 'name',
  title: '选择数据',
  width: '70vw',
  pageSize: 10,
  confirmText: '确定',
  cancelText: '取消',
  max: 0
})

/** 组件事件 */
const emit = defineEmits<EntityPickerEmits>()

/** 弹窗显示状态 */
const visible = ref(false)
/** 加载状态 */
const loading = ref(false)
/** 表格实例 */
const tableRef = ref<TableInstance>()
/** 查询条件，默认使用 defaultQuery */
const searchData = reactive<Record<string, any>>({ ...(props.defaultQuery ?? {}) })
/** 分页数据 */
const pageData = ref<PageDTO<any>>(createPageDTO({ pageSize: props.pageSize }))
/** 跨页选择逻辑 */
const { selectedRows, selectedKeys, selectedCount, select, unselect, setSelected, clear } =
  useTableSelect<any>(props.rowKey)
/** 防止表格勾选回填时触发 selection-change 造成循环 */
let syncing = false

/**
 * 查询数据
 * @param resetPage 是否回到第 1 页
 */
async function load(resetPage = false) {
  if (!props.loadData) return
  if (resetPage) pageData.value.pageIndex = 1
  loading.value = true
  try {
    const result = await props.loadData({
      ...searchData,
      pageIndex: pageData.value.pageIndex,
      pageSize: pageData.value.pageSize
    })
    pageData.value = {
      ...createPageDTO(),
      ...result,
      rows: result?.rows ?? []
    }
    await nextTick()
    syncTableSelection()
  } finally {
    loading.value = false
  }
}

/**
 * 把已选状态回填到当前页表格勾选框
 */
function syncTableSelection() {
  if (!tableRef.value) return
  syncing = true
  pageData.value.rows?.forEach((row: any) => {
    const checked = selectedKeys.value.includes(row[props.rowKey])
    tableRef.value?.toggleRowSelection(row, checked)
  })
  if (!props.multiple && selectedRows.value[0]) {
    tableRef.value.setCurrentRow(selectedRows.value[0])
  }
  syncing = false
}

/**
 * 表格勾选变化：以当前页为准合并到跨页选择池
 * @param rows 当前页选中的行
 */
function handleSelectionChange(rows: any[]) {
  if (syncing) return
  pageData.value.rows?.forEach((row: any) => {
    const checked = rows.some((item) => item[props.rowKey] === row[props.rowKey])
    if (checked) {
      // 超过上限时忽略新增勾选
      if (props.max > 0 && !selectedKeys.value.includes(row[props.rowKey]) && selectedCount.value >= props.max) {
        tableRef.value?.toggleRowSelection(row, false)
        return
      }
      select(row)
    } else {
      unselect(row)
    }
  })
}

/**
 * 行点击：单选模式下点击整行即选中
 * @param row 行数据
 */
function handleRowClick(row: any) {
  if (props.multiple) {
    tableRef.value?.toggleRowSelection(row)
    return
  }
  clear()
  select(row)
  tableRef.value?.setCurrentRow(row)
}

/** 搜索条件变化 */
function handleSearchChange(prop: string, value: any) {
  searchData[prop] = value
}

/** 执行查询 */
function handleSearch() {
  load(true)
}

/** 每页条数变化 */
function handleSizeChange(size: number) {
  pageData.value.pageSize = size
  load(true)
}

/** 页码变化 */
function handlePageChange(page: number) {
  pageData.value.pageIndex = page
  load()
}

/** 确认选择 */
function handleConfirm() {
  emit('update:modelValue', props.multiple ? selectedKeys.value : (selectedKeys.value[0] ?? null))
  emit('confirm', selectedKeys.value, selectedRows.value)
  visible.value = false
}

/** 取消选择 */
function handleCancel() {
  emit('cancel')
  visible.value = false
}

/** 关闭后清理本页勾选状态，选择池由下次 open 重新初始化 */
function handleClosed() {
  tableRef.value?.clearSelection()
}

/**
 * 打开弹窗
 * @param rows 可选的初始已选行，用于回显显示文本
 */
async function open(rows?: Record<string, any>[]) {
  const ids = Array.isArray(props.modelValue)
    ? props.modelValue
    : props.modelValue === undefined || props.modelValue === null || props.modelValue === ''
      ? []
      : [props.modelValue]
  setSelected(rows ?? props.initialRows ?? [], ids)
  visible.value = true
  await load(true)
}

/** 关闭弹窗 */
function close() {
  visible.value = false
}

/** 外部可监听值变化，重新打开时按最新值回显 */
watch(
  () => props.modelValue,
  () => {
    if (!visible.value) return
    const ids = Array.isArray(props.modelValue) ? props.modelValue : [props.modelValue]
    setSelected(selectedRows.value.length ? selectedRows.value : (props.initialRows ?? []), ids)
    syncTableSelection()
  },
  { deep: true }
)

defineExpose({ open, close, refresh: () => load() })
</script>

<style scoped>
.entity-picker__body {
  margin-top: 12px;
}

.entity-picker__pagination {
  margin-top: 12px;
  justify-content: flex-end;
}

.entity-picker__footer {
  display: flex;
  align-items: center;
  justify-content: flex-end;
  gap: 12px;
}

.entity-picker__count {
  margin-right: auto;
  color: var(--el-text-color-secondary);
  font-size: 13px;
}
</style>
