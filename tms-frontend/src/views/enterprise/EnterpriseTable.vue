<template>
  <section class="enterprise-table">
    <form class="filters" v-if="module.filters?.length" @submit.prevent="search">
      <div v-for="item in module.filters" :key="item.key" class="filter">
        <EnterpriseField v-model="draft[item.key]" :field="item">
          <el-select v-if="item.key === 'noticeTypeId'" v-model="draft.noticeTypeId" clearable filterable :placeholder="item.label" :aria-label="item.label">
            <el-option v-for="row in noticeTypes" :key="String(row.noticeTypeId)" :value="row.noticeTypeId" :label="row.noticeTypeName" />
          </el-select>
        </EnterpriseField>
      </div>
      <el-button type="primary" native-type="submit">查询</el-button>
      <el-button @click="reset">重置</el-button>
    </form>
    <el-alert v-if="error" type="error" :closable="false" :title="error">
      <el-button link type="primary" @click="load">重试</el-button>
    </el-alert>
    <el-space v-if="batchEnabled" wrap>
      <el-button v-if="kind === 'approvals'" type="primary" :disabled="batchDisabled"
        @click="emit('batch-review', 'audit', [...selected])">批量审核</el-button>
      <template v-else>
        <el-button type="primary" :disabled="batchDisabled" @click="emit('batch-review', 'approve', [...selected])">批量通过</el-button>
        <el-button type="danger" plain :disabled="batchDisabled" @click="emit('batch-review', 'reject', [...selected])">批量驳回</el-button>
      </template>
      <el-text size="small">本页已选 {{ selected.length }} 条</el-text>
    </el-space>
    <el-table ref="table" v-loading="loading" :data="rows" :row-key="module.id" border
      empty-text="暂无记录" style="width: 100%" @selection-change="selected = $event">
      <el-table-column v-if="batchEnabled" type="selection" :selectable="canSelect" width="48" />
      <el-table-column v-for="item in module.columns" :key="item.key" :label="item.label" :min-width="item.key === 'title' ? 190 : 115">
        <template #default="{ row }">
          <span class="cell" :title="displayValue(item, row[item.key])">{{ displayValue(item, row[item.key]) }}</span>
        </template>
      </el-table-column>
      <el-table-column label="操作" fixed="right" :width="module.edit ? 190 : 130">
        <template #default="{ row }">
          <el-button type="primary" link @click="emit('view', row, { ...applied })">查看</el-button>
          <el-button v-if="module.edit" type="primary" link :disabled="busy" @click="emit('edit', row)">编辑</el-button>
          <el-dropdown v-if="actions(row).length || module.remove" :disabled="busy" trigger="click" @command="handle($event, row)">
            <el-button type="primary" link class="more">更多</el-button>
            <template #dropdown><el-dropdown-menu>
              <el-dropdown-item v-for="[key, label] in actions(row)" :key="key" :command="key">{{ label }}</el-dropdown-item>
              <el-dropdown-item v-if="module.remove" command="delete" divided>删除</el-dropdown-item>
            </el-dropdown-menu></template>
          </el-dropdown>
        </template>
      </el-table-column>
    </el-table>
    <el-pagination v-model:current-page="page" v-model:page-size="size" background
      :page-sizes="[10, 20, 50]" :total="total" layout="total, sizes, prev, pager, next" />
  </section>
</template>

<script setup lang="ts">
import { computed, ref, watch } from 'vue'
import type { TableInstance } from 'element-plus'
import type { EnterpriseRow } from '@/apis/enterprise'
import EnterpriseField from './EnterpriseField.vue'
import { displayValue } from './format'
import { enterpriseModules, type Module, type ModuleKey } from './definitions'
import { listModule } from './service'
import { isPendingApproval, isPendingExpense } from './review'

const props = withDefaults(defineProps<{
  kind: ModuleKey
  context?: EnterpriseRow
  noticeTypes?: EnterpriseRow[]
  busy?: boolean
}>(), { context: () => ({}), noticeTypes: () => [], busy: false })
const emit = defineEmits<{
  view: [row: EnterpriseRow, filters: EnterpriseRow]
  edit: [row: EnterpriseRow]
  remove: [row: EnterpriseRow]
  action: [action: string, row: EnterpriseRow]
  'batch-review': [action: 'audit' | 'approve' | 'reject', rows: EnterpriseRow[]]
}>()
const module = computed<Module>(() => enterpriseModules[props.kind])
const initial = () => Object.fromEntries((module.value.filters ?? []).map((item) => [item.key, item.initial]))
const draft = ref<EnterpriseRow>(initial())
const applied = ref<EnterpriseRow>(initial())
const rows = ref<EnterpriseRow[]>([])
const loading = ref(false)
const error = ref('')
const page = ref(1)
const size = ref(10)
const total = ref(0)
const table = ref<TableInstance>()
const selected = ref<EnterpriseRow[]>([])
const batchEnabled = computed(() => props.kind === 'expenses'
  || (props.kind === 'approvals' && Number(applied.value.queryType ?? 1) === 1))
const batchDisabled = computed(() => loading.value || props.busy || !selected.value.length)
let version = 0

function canSelect(row: EnterpriseRow) {
  if (loading.value || props.busy) return false
  return props.kind === 'expenses' ? isPendingExpense(row) : row.id != null && isPendingApproval(row.auditStatus)
}

function search() {
  page.value = 1
  applied.value = { ...draft.value }
}

function reset() {
  draft.value = initial()
  search()
}

async function load() {
  const ticket = ++version
  selected.value = []
  table.value?.clearSelection()
  loading.value = true
  error.value = ''
  try {
    const result = await listModule(props.kind, { ...applied.value, ...props.context }, page.value, size.value)
    if (ticket !== version) return
    const lastPage = Math.max(1, Math.ceil(result.total / size.value))
    if (page.value > lastPage) page.value = lastPage
    else {
      rows.value = result.rows
      total.value = result.total
    }
  } catch (cause) {
    if (ticket !== version) return
    rows.value = []
    total.value = 0
    error.value = cause instanceof Error ? cause.message : '列表加载失败'
  } finally {
    if (ticket === version) loading.value = false
  }
}

function actions(row: EnterpriseRow): string[][] {
  switch (props.kind) {
    case 'organization': return [['permission', '员工权限'], ['employeeToggle', row.disabledFlag ? '启用' : '禁用'], ['reset', '重置密码']]
    case 'roles': return [['permission', '功能权限'], ['roleScope', '数据范围'], ['roleEmployees', '角色员工']]
    case 'banners': return [['bannerToggle', row.enableFlag ? '禁用' : '启用']]
    case 'enterprises': return [['enterpriseToggle', row.disabledFlag ? '启用' : '禁用']]
    case 'dictionaries': return [['dictionary', '字典项']]
    case 'expenses': return isPendingExpense(row)
      ? [['approve', '审核通过'], ['reject', '审核拒绝']] : []
    default: return []
  }
}

function handle(command: string, row: EnterpriseRow) {
  if (command === 'delete') emit('remove', row)
  else emit('action', command, row)
}

watch(() => props.context, () => { page.value = 1 }, { flush: 'sync', deep: true })
watch([page, size, applied, () => props.context], load, { immediate: true, deep: true })
defineExpose({ load })
</script>

<style scoped>
.enterprise-table { min-width: 0; display: grid; gap: 12px; }
.filters { display: flex; flex-wrap: wrap; gap: 8px; align-items: center; }
.filter { width: 185px; max-width: 100%; }
.filter :deep(.el-date-editor), .filter :deep(.el-input-number) { width: 100%; }
.filters .el-button + .el-button { margin-left: 0; }
.cell { white-space: nowrap; overflow: hidden; text-overflow: ellipsis; display: block; }
.more { margin-left: 10px; }
.el-pagination { flex-wrap: wrap; }
</style>
