<template>
  <!-- 弹窗模式 -->
  <my-dialog
    v-if="!inline"
    ref="dialogRef"
    v-bind="dialogProps"
    @closed="handleClosed"
  >
    <template #header>
      <div class="recipient-dialog-header">
        <span class="recipient-dialog-title">{{ title }}</span>
        <el-tag size="small" type="info">已选 {{ selected.length }} 项</el-tag>
      </div>
    </template>

    <template #default>
      <recipient-panel
        :employee-tree="employeeTreeData"
        :department-tree="departmentTreeData"
        :selected="selected"
        :loading="combinedLoading"
        :show-search="showSearch"
        :disabled="disabled"
        :height="height"
        :employee-tab-text="employeeTabText"
        :department-tab-text="departmentTabText"
        :selected-title="selectedTitle"
        :empty-text="emptyText"
        :field-names="fieldNames"
        :data-type-map="dataTypeMap"
        @add="handleAdd"
        @remove="handleRemove"
        @clear="handleClear"
      />
    </template>

    <template #footer>
      <section class="recipient-dialog-footer">
        <span class="recipient-footer-tip">已选 {{ selected.length }} 项</span>
        <el-button :disabled="disabled || selected.length === 0" @click="handleClear">
          {{ clearText }}
        </el-button>
        <el-button @click="handleCancel">{{ cancelText }}</el-button>
        <el-button type="primary" :disabled="disabled" @click="handleConfirm">
          {{ confirmText }}
        </el-button>
      </section>
    </template>
  </my-dialog>

  <!-- 内联模式 -->
  <section v-else class="recipient-picker-inline">
    <header class="recipient-inline-header">
      <span class="recipient-inline-title">{{ title }}</span>
      <el-tag size="small" type="info">已选 {{ selected.length }} 项</el-tag>
    </header>

    <recipient-panel
      :employee-tree="employeeTreeData"
      :department-tree="departmentTreeData"
      :selected="selected"
      :loading="combinedLoading"
      :show-search="showSearch"
      :disabled="disabled"
      :height="height"
      :employee-tab-text="employeeTabText"
      :department-tab-text="departmentTabText"
      :selected-title="selectedTitle"
      :empty-text="emptyText"
      :field-names="fieldNames"
      :data-type-map="dataTypeMap"
      @add="handleAdd"
      @remove="handleRemove"
      @clear="handleClear"
    />

    <footer class="recipient-inline-footer">
      <el-button :disabled="disabled || selected.length === 0" @click="handleClear">
        {{ clearText }}
      </el-button>
      <el-button type="primary" :disabled="disabled" @click="handleConfirm">
        {{ confirmText }}
      </el-button>
    </footer>
  </section>
</template>

<script setup lang="ts">
import { computed, nextTick, onMounted, ref, watch } from 'vue'
import { ElMessage } from 'element-plus'
import MyDialog from '@/components/mydialog/MyDialog.vue'
import type { MyDialogProps } from '@/components/mydialog/type'
import RecipientPanel from './RecipientPanel.vue'
import { isAvailableKey, toKey } from '../shared'
import type {
  RecipientEmployee,
  RecipientItem,
  RecipientPickerProps,
  RecipientTreeNode,
  RecipientType
} from './type'

/**
 * 组件属性
 */
const props = withDefaults(defineProps<RecipientPickerProps>(), {
  modelValue: () => [],
  title: '选择接收范围',
  width: '900px',
  inline: false,
  height: 420,
  showSearch: true,
  disabled: false,
  loading: false,
  departmentTree: () => [],
  employeeList: () => [],
  employeeTree: () => [],
  loadDepartmentTree: undefined,
  loadEmployees: undefined,
  dataTypeMap: () => ({ employee: 1, department: 2 }),
  fieldNames: () => ({
    departmentId: 'departmentId',
    departmentLabel: 'name',
    departmentChildren: 'children',
    employeeId: 'employeeId',
    employeeLabel: 'actualName',
    employeeDepartmentId: 'departmentId'
  }),
  employeeTabText: '选择员工',
  departmentTabText: '选择部门',
  selectedTitle: '已选范围',
  confirmText: '确定',
  cancelText: '取消',
  clearText: '清空',
  emptyText: '暂无数据',
  immediate: true,
  closeOnConfirm: true
})

/**
 * 组件事件
 */
const emit = defineEmits<{
  /** 已选接收范围变化 */
  (event: 'update:modelValue', items: RecipientItem[]): void
  /** 草稿选择变化 */
  (event: 'change', items: RecipientItem[]): void
  /** 确认选择 */
  (event: 'confirm', items: RecipientItem[]): void
  /** 取消选择 */
  (event: 'cancel'): void
  /** 弹窗打开 */
  (event: 'open'): void
  /** 弹窗关闭 */
  (event: 'close'): void
}>()

// 弹窗实例
const dialogRef = ref()
// 当前草稿已选
const selected = ref<RecipientItem[]>([])
// 当前草稿是否被修改
const dirty = ref(false)
// 异步加载的部门
const loadedDepartments = ref<RecipientTreeNode[]>([])
// 异步加载的员工
const loadedEmployees = ref<RecipientEmployee[]>([])
// 数据加载中
const dataLoading = ref(false)
// 是否已经加载过数据
const loadedOnce = ref(false)

// 字段名
const departmentIdKey = computed(() => props.fieldNames.departmentId || 'departmentId')
const departmentLabelKey = computed(() => props.fieldNames.departmentLabel || 'name')
const departmentChildrenKey = computed(
  () => props.fieldNames.departmentChildren || 'children'
)
const employeeIdKey = computed(() => props.fieldNames.employeeId || 'employeeId')
const employeeLabelKey = computed(() => props.fieldNames.employeeLabel || 'actualName')
const employeeDepartmentIdKey = computed(
  () => props.fieldNames.employeeDepartmentId || 'departmentId'
)

// 弹窗属性
const dialogProps = computed<MyDialogProps<Record<string, never>>>(() => ({
  data: {},
  title: props.title,
  width: props.width,
  'close-on-click-modal': false,
  draggable: true
}))

// 部门数据源
const departmentSource = computed(() =>
  props.departmentTree.length > 0 ? props.departmentTree : loadedDepartments.value
)
// 员工数据源
const employeeSource = computed(() =>
  props.employeeList.length > 0 ? props.employeeList : loadedEmployees.value
)
// 部门页签树
const departmentTreeData = computed(() => normalizeDepartmentTree(departmentSource.value))
// 员工页签树
const employeeTreeData = computed(() =>
  props.employeeTree.length > 0
    ? normalizeEmployeeTree(props.employeeTree)
    : buildEmployeeTree(departmentSource.value, employeeSource.value)
)
// 合并加载状态
const combinedLoading = computed(() => props.loading || dataLoading.value)

/**
 * 判断节点是否员工节点
 * @param node 树节点
 * @returns 是否员工
 */
function isEmployeeNode(node: RecipientTreeNode): boolean {
  if (node.__recipientType === 'employee') {
    return true
  }
  if (node.__recipientType === 'department') {
    return false
  }
  if (node.dataType === props.dataTypeMap.employee) {
    return true
  }
  if (node.dataType === props.dataTypeMap.department) {
    return false
  }
  const hasEmployeeKey = isAvailableKey(node[employeeIdKey.value])
  const hasDepartmentKey = isAvailableKey(node[departmentIdKey.value])
  if (hasEmployeeKey && !hasDepartmentKey) {
    return true
  }
  if (hasEmployeeKey && hasDepartmentKey) {
    return (
      node[employeeLabelKey.value] != null && node[departmentLabelKey.value] == null
    )
  }
  return false
}

/**
 * 规范化部门树
 * @param nodes 部门树
 * @returns 规范化后的部门树
 */
function normalizeDepartmentTree(nodes: RecipientTreeNode[]): RecipientTreeNode[] {
  return (nodes || [])
    .filter((node) => !isEmployeeNode(node))
    .map((node) => {
      const id = node[departmentIdKey.value]
      const children = Array.isArray(node[departmentChildrenKey.value])
        ? (node[departmentChildrenKey.value] as RecipientTreeNode[])
        : []
      return {
        ...node,
        __recipientType: 'department',
        __recipientId: id,
        __label: node[departmentLabelKey.value],
        __nodeKey: `department_${toKey(id)}`,
        [departmentChildrenKey.value]: normalizeDepartmentTree(children)
      }
    })
}

/**
 * 规范化员工树
 * @param nodes 员工树
 * @returns 规范化后的员工树
 */
function normalizeEmployeeTree(nodes: RecipientTreeNode[]): RecipientTreeNode[] {
  return (nodes || []).map((node) => {
    const employee = isEmployeeNode(node)
    const id = employee ? node[employeeIdKey.value] : node[departmentIdKey.value]
    const label = employee ? node[employeeLabelKey.value] : node[departmentLabelKey.value]
    const children = employee
      ? []
      : Array.isArray(node[departmentChildrenKey.value])
        ? (node[departmentChildrenKey.value] as RecipientTreeNode[])
        : []
    return {
      ...node,
      __recipientType: employee ? 'employee' : 'department',
      __recipientId: id,
      __label: label,
      __nodeKey: `${employee ? 'employee' : 'department'}_${toKey(id)}`,
      [departmentChildrenKey.value]: normalizeEmployeeTree(children)
    }
  })
}

/**
 * 用部门和员工数据构建员工树
 * @param departments 部门树
 * @param employees 员工列表
 * @returns 员工树
 */
function buildEmployeeTree(
  departments: RecipientTreeNode[],
  employees: RecipientEmployee[]
): RecipientTreeNode[] {
  const employeeMap = new Map<string, RecipientEmployee[]>()
  ;(employees || []).forEach((employee) => {
    const departmentId = toKey(employee[employeeDepartmentIdKey.value])
    if (!employeeMap.has(departmentId)) {
      employeeMap.set(departmentId, [])
    }
    employeeMap.get(departmentId)?.push(employee)
  })

  const usedEmployeeKeys = new Set<string>()
  const createEmployeeNode = (employee: RecipientEmployee): RecipientTreeNode => {
    const id = employee[employeeIdKey.value]
    usedEmployeeKeys.add(toKey(id))
    return {
      ...employee,
      __recipientType: 'employee',
      __recipientId: id,
      __label: employee[employeeLabelKey.value],
      __nodeKey: `employee_${toKey(id)}`,
      [departmentChildrenKey.value]: []
    }
  }

  const createDepartmentNode = (department: RecipientTreeNode): RecipientTreeNode => {
    const id = department[departmentIdKey.value]
    const rawChildren = Array.isArray(department[departmentChildrenKey.value])
      ? (department[departmentChildrenKey.value] as RecipientTreeNode[])
      : []
    const childDepartments = rawChildren
      .filter((child) => !isEmployeeNode(child))
      .map(createDepartmentNode)
    const childEmployees = (employeeMap.get(toKey(id)) || []).map(createEmployeeNode)
    return {
      ...department,
      __recipientType: 'department',
      __recipientId: id,
      __label: department[departmentLabelKey.value],
      __nodeKey: `department_${toKey(id)}`,
      [departmentChildrenKey.value]: [...childDepartments, ...childEmployees]
    }
  }

  const roots = (departments || []).map(createDepartmentNode)
  const orphans = (employees || [])
    .filter((employee) => !usedEmployeeKeys.has(toKey(employee[employeeIdKey.value])))
    .map(createEmployeeNode)
  return [...roots, ...orphans]
}

/**
 * 复制已选项，避免直接修改父组件数据
 * @param items 已选项
 * @returns 复制后的已选项
 */
function cloneRecipients(items: RecipientItem[]): RecipientItem[] {
  return (items || []).map((item) => ({ ...item }))
}

/**
 * 加载数据
 * @param force 是否强制重新加载
 */
async function loadData(force = false) {
  if (dataLoading.value) {
    return
  }
  if (!force && loadedOnce.value) {
    return
  }

  const needDepartment =
    props.departmentTree.length === 0 && typeof props.loadDepartmentTree === 'function'
  const needEmployee =
    props.employeeList.length === 0 &&
    props.employeeTree.length === 0 &&
    typeof props.loadEmployees === 'function'

  if (!needDepartment && !needEmployee) {
    loadedOnce.value = true
    return
  }

  dataLoading.value = true
  try {
    const tasks: Promise<void>[] = []
    if (needDepartment && props.loadDepartmentTree) {
      tasks.push(
        props.loadDepartmentTree().then((data) => {
          loadedDepartments.value = data || []
        })
      )
    }
    if (needEmployee && props.loadEmployees) {
      tasks.push(
        props.loadEmployees().then((data) => {
          loadedEmployees.value = data || []
        })
      )
    }
    await Promise.all(tasks)
    loadedOnce.value = true
  } catch (error) {
    ElMessage.error(error instanceof Error ? error.message : '接收范围数据加载失败')
  } finally {
    dataLoading.value = false
  }
}

/**
 * 添加节点
 * @param node 树节点
 * @param type 节点类型
 */
function handleAdd(node: RecipientTreeNode, type: RecipientType) {
  if (props.disabled) {
    return
  }
  const dataId = type === 'employee' ? node[employeeIdKey.value] : node[departmentIdKey.value]
  const dataName =
    type === 'employee' ? node[employeeLabelKey.value] : node[departmentLabelKey.value]
  if (!isAvailableKey(dataId)) {
    return
  }
  const dataType =
    type === 'employee' ? props.dataTypeMap.employee : props.dataTypeMap.department
  const exists = selected.value.some(
    (item) => item.dataType === dataType && toKey(item.dataId) === toKey(dataId)
  )
  if (exists) {
    return
  }
  selected.value = [
    ...selected.value,
    {
      dataId,
      dataName: String(dataName ?? ''),
      dataType
    }
  ]
  dirty.value = true
  emit('change', cloneRecipients(selected.value))
}

/**
 * 移除已选项
 * @param index 下标
 */
function handleRemove(index: number) {
  if (props.disabled) {
    return
  }
  const next = [...selected.value]
  next.splice(index, 1)
  selected.value = next
  dirty.value = true
  emit('change', cloneRecipients(selected.value))
}

/**
 * 清空已选项
 */
function handleClear() {
  if (props.disabled) {
    return
  }
  selected.value = []
  dirty.value = true
  emit('change', [])
}

/**
 * 取消
 */
function handleCancel() {
  selected.value = cloneRecipients(props.modelValue)
  dirty.value = false
  emit('cancel')
  closeDialog()
}

/**
 * 确认
 */
function handleConfirm() {
  const result = cloneRecipients(selected.value)
  dirty.value = false
  emit('update:modelValue', result)
  emit('confirm', result)
  if (!props.inline && props.closeOnConfirm) {
    closeDialog()
  }
}

/**
 * 弹窗关闭完成
 */
function handleClosed() {
  dirty.value = false
  emit('close')
}

/**
 * 打开弹窗
 * @param selectedItems 初始已选项
 */
function openDialog(selectedItems?: RecipientItem[]) {
  selected.value = cloneRecipients(selectedItems ?? props.modelValue)
  dirty.value = false
  void loadData()
  nextTick(() => {
    dialogRef.value?.openDialog()
  })
  emit('open')
}

/**
 * 关闭弹窗
 */
function closeDialog() {
  dialogRef.value?.closeDialog()
}

/**
 * 重新加载数据
 */
async function reload() {
  loadedOnce.value = false
  loadedDepartments.value = []
  loadedEmployees.value = []
  await loadData(true)
}

// 外部已选值变化时，如果当前没有未确认的草稿，则同步
watch(
  () => props.modelValue,
  (value) => {
    if (!dirty.value) {
      selected.value = cloneRecipients(value || [])
    }
  },
  { deep: true }
)

// 内联模式初始化
onMounted(() => {
  selected.value = cloneRecipients(props.modelValue)
  if (props.inline && props.immediate) {
    void loadData()
  }
})

/**
 * 暴露方法
 */
defineExpose({
  openDialog,
  closeDialog,
  getSelected() {
    return cloneRecipients(selected.value)
  },
  setSelected(items: RecipientItem[]) {
    selected.value = cloneRecipients(items)
    dirty.value = true
    emit('change', cloneRecipients(selected.value))
  },
  clear() {
    handleClear()
  },
  reload
})

defineOptions({ name: 'RecipientPicker' })
</script>

<style scoped>
.recipient-dialog-header,
.recipient-inline-header {
  display: flex;
  flex-direction: row;
  align-items: center;
  gap: 10px;
}

.recipient-dialog-title,
.recipient-inline-title {
  font-size: 16px;
  font-weight: 600;
  color: var(--el-text-color-primary);
}

.recipient-dialog-footer,
.recipient-inline-footer {
  display: flex;
  flex-direction: row;
  align-items: center;
  justify-content: flex-end;
  gap: 8px;
}

.recipient-footer-tip {
  margin-right: auto;
  font-size: 13px;
  color: var(--el-text-color-secondary);
}

.recipient-picker-inline {
  width: 100%;
}

.recipient-inline-header {
  margin-bottom: 10px;
}

.recipient-inline-footer {
  margin-top: 12px;
}
</style>
