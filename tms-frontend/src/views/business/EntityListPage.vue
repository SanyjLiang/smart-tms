<template>
  <ListPage
    ref="listRef"
    :table-id="config.key + '-list'"
    :user-id="user.user?.id"
    :title="config.title"
    :row-key="config.rowKey"
    :fields="config.fields"
    :columns="columns"
    :tabs="tabs"
    :defaults="config.defaults"
    :load="load"
    selectable
    @selection-change="(rows) => (selected = rows as EntityRow[])"
  >
    <template #actions="{ selected: rows }">
      <el-button v-if="has('create')" type="primary" :icon="Plus" @click="openCreate">
        新建{{ shortTitle }}
      </el-button>
      <el-button
        v-if="has('batchAudit')"
        :disabled="!rows.length"
        :icon="Select"
        @click="openBatchAudit"
      >
        批量审核
      </el-button>
      <el-button v-if="has('assignManager')" :disabled="!rows.length" :icon="User" @click="openAssign">
        分配负责人
      </el-button>
      <el-button
        v-if="has('changeBusinessMode')"
        :disabled="rows.length !== 1"
        :icon="Switch"
        @click="openBusinessMode"
      >
        修改经营方式
      </el-button>
      <el-button
        v-if="has('batchEnable')"
        :disabled="!rows.length"
        type="primary"
        @click="batchPatch({ status: 1 }, '启用')"
      >
        批量启用
      </el-button>
      <el-button
        v-if="has('batchDisable')"
        :disabled="!rows.length"
        type="danger"
        @click="batchPatch({ status: 2 }, '禁用')"
      >
        批量禁用
      </el-button>
      <el-button type="danger" plain :disabled="!rows.length" @click="removeRows(ids(rows))">
        删除
      </el-button>
      <el-button v-if="config.quickSave" type="primary" @click="openQuick">快速新建</el-button>
      <el-button v-if="has('export')" :icon="Download" @click="doExport">导出</el-button>
    </template>

    <template #cell="{ row, column }">
      <span v-if="column.prop === '__ops__'" class="row-actions">
        <el-button link type="primary" @click="openDetail(row as EntityRow)">查看</el-button>
        <el-button link type="primary" @click="openEdit(row as EntityRow)">编辑</el-button>
        <el-button link type="danger" @click="removeRows([String(row[config.rowKey])])">
          删除
        </el-button>
      </span>
      <StatusTag
        v-else-if="cellOptions(column.prop).length"
        :value="row[column.prop]"
        :options="cellOptions(column.prop)"
      />
      <template v-else>{{ row[column.prop] ?? '—' }}</template>
    </template>
  </ListPage>

  <!-- 新增 / 编辑 -->
  <MyFormDialog ref="formDialogRef" :="formDialogProps" @confirm="onSubmit" />

  <!-- 批量操作（审核 / 分配负责人 / 修改经营方式共用） -->
  <MyFormDialog ref="batchDialogRef" :="batchDialogProps" @confirm="onBatchConfirm" />

  <!-- 快速新建 -->
  <MyFormDialog ref="quickDialogRef" :="quickDialogProps" @confirm="onQuickConfirm" />

  <el-drawer v-model="detailVisible" :title="config.title + '详情'" size="520px">
    <el-descriptions v-if="current" :column="1" border>
      <el-descriptions-item
        v-for="item in formItems"
        :key="item.prop"
        :label="item.label || item.prop"
      >
        <StatusTag
          v-if="cellOptions(item.prop).length"
          :value="current[item.prop]"
          :options="cellOptions(item.prop)"
        />
        <template v-else>{{ current[item.prop] ?? '—' }}</template>
      </el-descriptions-item>
      <el-descriptions-item label="创建时间">{{ current.createTime }}</el-descriptions-item>
    </el-descriptions>
    <template #footer>
      <el-button @click="detailVisible = false">关闭</el-button>
      <el-button v-if="current" type="primary" @click="openEdit(current)">编辑</el-button>
    </template>
  </el-drawer>
</template>

<script setup lang="ts">
import { computed, onMounted, reactive, ref } from 'vue'
import { useRoute } from 'vue-router'
import { ElMessage, ElMessageBox } from 'element-plus'
import { Download, Plus, Select, Switch, User } from '@element-plus/icons-vue'
import ListPage from '@/components/listpage/ListPage.vue'
import StatusTag from '@/components/listpage/StatusTag.vue'
import MyFormDialog from '@/components/mydialog/MyFormDialog.vue'
import type { MyFormDialogProps } from '@/components/mydialog/type'
import type { MyFormItemAttr } from '@/components/myform/type'
import type { ListColumn, ListQuery, StatusOption } from '@/components/listpage/type'
import { useUserStore } from '@/stores/user'
import { exportCsv, type ExportColumn } from '@/utils/export-csv'
import {
  AUDIT_OPTIONS,
  AUDIT_TABS,
  BUSINESS_MODE_OPTIONS,
  MANAGER_OPTIONS,
  getEntityConfig,
  loadManagerOptions
} from './entity-configs'
import type { EntityAction } from './configs/shared'

/**
 * 基础资料通用列表页
 *
 * 一个页面覆盖 configs/ 下所有「字段不同、交互一致」的模块：
 * 列表 + 表头筛选 + 状态页签 + 新增/编辑弹窗 + 详情抽屉 + 删除 + 批量操作 + 导出。
 * 页面不认识任何具体字段，全部由 `route.meta.entity` 对应的 EntityConfig 决定；
 * 工具栏按钮由 `config.actions` 控制，缺哪个能力就不渲染哪个按钮。
 */

/** 实体行（字段集合由配置决定） */
type EntityRow = Record<string, any>

const route = useRoute()
const user = useUserStore()

/** 当前实体配置（缺失时页面给出提示，避免白屏） */
const config = computed(() => {
  const entity = String(route.meta.entity)
  const found = getEntityConfig(entity)
  if (!found) throw new Error(`未找到实体配置：${entity}`)
  return found
})

/** 按钮短名：挂车管理 → 挂车 */
const shortTitle = computed(() => config.value.title.replace(/(管理|登记)$/, ''))

/** 状态页签：配置没写就默认审核状态页签 */
const tabs = computed<StatusOption[]>(() => config.value.tabs ?? AUDIT_TABS)

/** 状态选项，默认审核状态 */
const statusOptions = computed(() => config.value.statusOptions ?? AUDIT_OPTIONS)

/** 列表实例 */
const listRef = ref<{ refresh: () => Promise<void> }>()
/** 表单弹窗实例 */
const formDialogRef = ref<{ open: (data?: Record<string, any>) => Promise<void>; done: () => void }>()
const batchDialogRef = ref<{ open: (data?: Record<string, any>) => Promise<void>; done: () => void }>()
const quickDialogRef = ref<{ open: (data?: Record<string, any>) => Promise<void>; done: () => void }>()
/** 当前编辑主键 */
const editingId = ref('')
/** 详情抽屉 */
const current = ref<EntityRow>()
const detailVisible = ref(false)
/** 当前勾选行 */
const selected = ref<EntityRow[]>([])
/** 批量操作的目标主键 */
const batchIds = ref<string[]>([])
/** 最近一次列表查询条件（导出时复用，保证导出的是筛完的结果） */
let lastQuery: { filters: Record<string, unknown>; headers?: Record<string, unknown>; status?: string | number } = {
  filters: {}
}

/** 表单字段（配置可以传函数，每次求值，保证下拉选项最新） */
const formItems = computed<MyFormItemAttr[]>(() => {
  const items = config.value.formItems
  return typeof items === 'function' ? items() : items
})

/** 表格列（自动补列头筛选 + 追加操作列） */
const columns = computed<ListColumn[]>(() => [
  ...config.value.columns.map((column) => autoFilter(withManagerOptions(column))),
  { prop: '__ops__', label: '操作', width: '140', fixed: 'right' }
])

/**
 * 「负责人」列的下拉筛选要绑真实员工列表
 *
 * 配置里声明 `options: MANAGER_OPTIONS.value` 是在模块加载时求值的，那时员工还没拉回来；
 * 这里在渲染时覆盖成当前选项，员工列表一到位下拉就跟着更新。
 */
function withManagerOptions(column: ListColumn): ListColumn {
  if (column.prop !== 'managerName' || column.filter?.type !== 'select') return column
  return { ...column, filter: { type: 'select', options: MANAGER_OPTIONS.value } }
}

/**
 * 没显式声明 `filter` 的列，按字段特征自动补一个筛选器：
 * - 有枚举选项（审核状态、状态、类型…）→ 下拉筛选
 * - 时间/日期字段 → 日期区间
 * 文本和数值区间涉及业务语义，仍需在配置里显式声明，避免表头挂满输入框。
 */
function autoFilter(column: ListColumn): ListColumn {
  if (column.filter) return column
  const options = cellOptions(column.prop)
  if (options.length) return { ...column, filter: { type: 'select', options } }
  if (/(Time|Date)$/.test(column.prop)) return { ...column, filter: { type: 'daterange' } }
  return column
}

/** 表单弹窗属性 */
const formDialogProps = reactive<MyFormDialogProps<Record<string, any>>>({
  title: '新增',
  width: '680px',
  columns: 2,
  submitText: '保存',
  data: {},
  formattr: { 'label-width': '96px' },
  formitemdata: [],
  rules: {}
})

/** 批量操作弹窗属性 */
const batchDialogProps = reactive<MyFormDialogProps<Record<string, any>>>({
  title: '批量操作',
  width: '440px',
  columns: 1,
  submitText: '确定',
  data: {},
  formattr: { 'label-width': '96px' },
  formitemdata: [],
  rules: {}
})

/** 快速新建弹窗属性 */
const quickDialogProps = reactive<MyFormDialogProps<Record<string, any>>>({
  title: '快速新建',
  width: '480px',
  columns: 1,
  submitText: '保存',
  data: {},
  formattr: { 'label-width': '96px' },
  formitemdata: [],
  rules: {}
})

/** 配置是否声明了某个工具栏按钮 */
function has(action: EntityAction) {
  return (config.value.actions ?? []).includes(action)
}

/** 取选中行主键 */
function ids(rows: EntityRow[]) {
  return rows.map((row) => String(row[config.value.rowKey]))
}

/**
 * 单元格是否需要按枚举渲染
 * 优先级：配置里的 cellOptions（字段 → 选项） > 状态字段的 statusOptions
 */
function cellOptions(prop?: string): StatusOption[] {
  if (!prop) return []
  const mapped = config.value.cellOptions?.[prop]
  if (mapped) return mapped
  if (prop === config.value.statusKey) return statusOptions.value
  return []
}

/** 列表加载：把 ListPage 的查询参数转成配置约定的结构 */
const load = (query: ListQuery<Record<string, unknown>>) => {
  lastQuery = {
    filters: query.filters as Record<string, unknown>,
    headers: query.headers as Record<string, unknown>,
    status: query.status
  }
  return config.value.list({
    filters: query.filters as Record<string, unknown>,
    headers: query.headers as Record<string, unknown>,
    status: query.status,
    pageIndex: query.pageIndex,
    pageSize: query.pageSize
  }) as Promise<{ rows: EntityRow[]; total: number }>
}

/** 打开新增 */
function openCreate() {
  editingId.value = ''
  formDialogProps.title = `新增${shortTitle.value}`
  formDialogProps.formitemdata = formItems.value
  formDialogProps.rules = config.value.rules
  formDialogRef.value?.open(config.value.emptyDraft())
}

/** 打开编辑 */
function openEdit(row: EntityRow) {
  editingId.value = String(row[config.value.rowKey])
  formDialogProps.title = `编辑${shortTitle.value}`
  formDialogProps.formitemdata = formItems.value
  formDialogProps.rules = config.value.rules
  formDialogRef.value?.open({ ...row })
}

/** 打开详情 */
function openDetail(row: EntityRow) {
  current.value = { ...row }
  detailVisible.value = true
}

/** 保存 */
async function onSubmit(data: Record<string, any>) {
  formDialogProps.loading = true
  try {
    await config.value.save(data, editingId.value || undefined)
    ElMessage.success(editingId.value ? '修改成功' : '新增成功')
    formDialogRef.value?.done()
    await listRef.value?.refresh()
  } catch (error) {
    ElMessage.error(error instanceof Error ? error.message : '保存失败')
  } finally {
    formDialogProps.loading = false
  }
}

/** 按字段的 required 生成校验规则（批量弹窗、快速新建只露部分字段，不能复用整表规则） */
function rulesFor(items: MyFormItemAttr[]) {
  return Object.fromEntries(
    items
      .filter((item) => item.required)
      .map((item) => [
        item.prop,
        [{ required: true, message: `请填写${item.label || item.prop}`, trigger: 'change' }]
      ])
  )
}

/** 打开批量操作弹窗 */
function showBatch(title: string, items: MyFormItemAttr[], data: Record<string, unknown>, rows: EntityRow[]) {
  batchIds.value = ids(rows)
  batchDialogProps.title = title
  batchDialogProps.formitemdata = items
  batchDialogProps.data = data
  batchDialogProps.rules = rulesFor(items)
  batchDialogRef.value?.open({ ...data })
}

/** 批量审核 */
function openBatchAudit() {
  const waiting = selected.value.filter((row) => row.auditStatus === 1)
  if (!waiting.length) {
    ElMessage.warning('请选择待审核的数据')
    return
  }
  showBatch(
    '批量审核',
    [
      {
        type: 'select',
        prop: 'auditStatus',
        label: '审核结果',
        required: true,
        fprops: {
          options: [
            { value: 2, label: '审核通过' },
            { value: 3, label: '审核驳回' }
          ]
        }
      },
      { type: 'textarea', prop: 'auditRemark', label: '审核意见', fprops: { rows: 3 } }
    ],
    { auditStatus: 2, auditRemark: '' },
    waiting
  )
}

/** 分配负责人 */
function openAssign() {
  showBatch(
    '分配负责人',
    [
      {
        type: 'select',
        prop: 'managerId',
        label: '负责人',
        required: true,
        fprops: { options: MANAGER_OPTIONS.value, clearable: true }
      }
    ],
    { managerId: '' },
    selected.value
  )
}

/** 修改经营方式（一次只能选一条，和原型一致） */
function openBusinessMode() {
  showBatch(
    '修改经营方式',
    [
      {
        type: 'select',
        prop: 'businessMode',
        label: '经营方式',
        required: true,
        fprops: { options: BUSINESS_MODE_OPTIONS }
      }
    ],
    { businessMode: 1 },
    selected.value
  )
}

/** 批量弹窗提交 */
async function onBatchConfirm(data: Record<string, any>) {
  const patch: Record<string, unknown> = { ...data }
  if (patch.managerId) {
    patch.managerName = MANAGER_OPTIONS.value.find((item) => item.value === patch.managerId)?.label
  }
  batchDialogProps.loading = true
  try {
    await config.value.patch?.(batchIds.value, patch)
    ElMessage.success('操作成功')
    batchDialogRef.value?.done()
    await listRef.value?.refresh()
  } catch (error) {
    ElMessage.error(error instanceof Error ? error.message : '操作失败')
  } finally {
    batchDialogProps.loading = false
  }
}

/** 批量启用 / 禁用（不需要填内容，直接改） */
async function batchPatch(patch: Record<string, unknown>, label: string) {
  const targets = selected.value
  if (!targets.length) return
  try {
    await ElMessageBox.confirm(`确认${label}选中的 ${targets.length} 条数据？`, '提示', {
      confirmButtonText: '确定',
      cancelButtonText: '取消'
    })
  } catch {
    return
  }
  try {
    await config.value.patch?.(ids(targets), patch)
    ElMessage.success(`${label}成功`)
    await listRef.value?.refresh()
  } catch (error) {
    ElMessage.error(error instanceof Error ? error.message : `${label}失败`)
  }
}

/** 打开快速新建 */
function openQuick() {
  const items = config.value.quickItems ?? formItems.value
  quickDialogProps.title = `快速新建${shortTitle.value}`
  quickDialogProps.formitemdata = items
  quickDialogProps.rules = rulesFor(items)
  quickDialogRef.value?.open(config.value.emptyDraft())
}

/** 快速新建提交 */
async function onQuickConfirm(data: Record<string, any>) {
  quickDialogProps.loading = true
  try {
    await config.value.quickSave?.(data)
    ElMessage.success('新增成功')
    quickDialogRef.value?.done()
    await listRef.value?.refresh()
  } catch (error) {
    ElMessage.error(error instanceof Error ? error.message : '保存失败')
  } finally {
    quickDialogProps.loading = false
  }
}

/** 导出当前筛选结果（不是当前页，和原型一致） */
async function doExport() {
  const result = await config.value.list({ ...lastQuery, pageIndex: 1, pageSize: 10000 })
  const exportColumns: ExportColumn[] = config.value.columns.map((column) => {
    const options = cellOptions(column.prop)
    return {
      label: column.label,
      prop: column.prop,
      map: options.length
        ? (value: unknown) =>
            options.find((option) => option.value === value)?.label ?? String(value ?? '')
        : undefined
    }
  })
  exportCsv(config.value.exportName ?? config.value.title, exportColumns, result.rows)
  ElMessage.success(`已导出 ${result.total} 条`)
}

/** 删除 */
async function removeRows(targetIds: string[]) {
  if (!targetIds.length) return
  try {
    await ElMessageBox.confirm(`确认删除选中的 ${targetIds.length} 条记录？`, '提示', {
      confirmButtonText: '确认删除',
      cancelButtonText: '取消',
      type: 'warning'
    })
  } catch {
    return
  }
  /*
   * 删除失败必须在这里消化掉
   *
   * 这里是 async 事件处理器，异常没人接就会冒到 App.vue 的 ErrorBoundary，
   * 整个页面（连侧边栏、页签）都会被替换成「页面出错了」，用户看不到真正原因。
   */
  try {
    await config.value.remove(targetIds)
  } catch (error) {
    ElMessage.error(errorText(error, '删除失败'))
    return
  }
  ElMessage.success('删除成功')
  await listRef.value?.refresh()
}

/** 从接口异常里取最能说明问题的文案（业务错误报文在 error.data.message） */
function errorText(error: unknown, fallback: string): string {
  const cause = error as { data?: { message?: unknown }; message?: unknown } | undefined
  const business = cause?.data?.message
  if (typeof business === 'string' && business) return business
  if (typeof cause?.message === 'string' && cause.message) return cause.message
  return fallback
}

/** 负责人下拉要用真实员工，进页面先拉一次（失败保持空列表，不阻塞列表） */
onMounted(() => {
  void loadManagerOptions()
})
</script>

<style scoped>
.row-actions {
  display: inline-flex;
  gap: 4px;
}
</style>