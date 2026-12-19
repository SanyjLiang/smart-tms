<template>
  <ListPage
    ref="listRef"
    table-id="finance-cost-subject"
    row-key="categoryId"
    title="费用科目"
    :user-id="user.user?.id"
    :fields="fields"
    :columns="columns"
    :tabs="COST_TYPE_TABS"
    :defaults="defaults"
    :load="load"
    selectable
  >
    <template #actions="{ selected }">
      <el-button type="primary" :icon="Plus" @click="openCreate">新增科目</el-button>
      <el-button
        type="danger"
        plain
        :disabled="!(selected as CostCategory[]).length"
        @click="removeRows((selected as CostCategory[]).map((row) => row.categoryId))"
      >
        删除
      </el-button>
      <el-text type="info" size="small">费用科目用于司机端费用上报与在途费用归类</el-text>
    </template>
    <template #cell="{ row, column }">
      <StatusTag v-if="column.prop === 'costType'" :value="row.costType" :options="COST_TYPE_OPTIONS" />
      <el-tag v-else-if="column.prop === 'payMode'" effect="plain">{{ payModeText(row.payMode) }}</el-tag>
      <span v-else-if="column.prop === '__ops__'" class="row-actions">
        <el-button link type="primary" @click="openEdit(row as CostCategory)">编辑</el-button>
        <el-button link type="danger" @click="removeRows([String(row.categoryId)])">删除</el-button>
      </span>
      <template v-else>{{ row[column.prop] ?? '—' }}</template>
    </template>
  </ListPage>

  <MyFormDialog ref="dialogRef" v-bind="formDialogProps" @confirm="onSubmit" />
</template>

<script setup lang="ts">
import { reactive, ref } from 'vue'
import { ElMessage, ElMessageBox } from 'element-plus'
import { Plus } from '@element-plus/icons-vue'
import ListPage from '@/components/listpage/ListPage.vue'
import StatusTag from '@/components/listpage/StatusTag.vue'
import MyFormDialog from '@/components/mydialog/MyFormDialog.vue'
import type { ListColumn, ListQuery } from '@/components/listpage/type'
import type { MyFormDialogProps } from '@/components/mydialog/type'
import type { MyFormItemAttr } from '@/components/myform/type'
import { useUserStore } from '@/stores/user'
import {
  COST_TYPE,
  COST_TYPE_OPTIONS,
  COST_TYPE_TABS,
  PAY_MODE,
  PAY_MODE_OPTIONS,
  payModeText
} from '@/apis/finance/constants'
import { listCategories, removeCategories, saveCategory } from '@/apis/finance/store'
import type { CostCategory } from '@/apis/finance/type'

/**
 * 费用科目（自有车费用分类，对应 t_car_cost_category）
 * 科目决定司机端上报时的「费用项」与支付方式（现金 / 油卡 / ETC 卡）。
 */

const user = useUserStore()
const listRef = ref<{ refresh: () => Promise<void> }>()
const editingId = ref('')

const fields: MyFormItemAttr[] = [
  {
    type: 'input',
    prop: 'keyword',
    label: '科目名称',
    fprops: { placeholder: '请输入科目名称 / 科目ID', clearable: true }
  },
  {
    type: 'select',
    prop: 'payMode',
    label: '支付方式',
    fprops: { placeholder: '全部支付方式', clearable: true, options: PAY_MODE_OPTIONS, style: 'width:150px' }
  }
]

const defaults = () => ({ keyword: '', payMode: '' })

const columns: ListColumn[] = [
  { prop: 'categoryName', label: '科目名称', 'min-width': 220, fixed: 'left' },
  { prop: 'costType', label: '费用类型', width: '110' },
  { prop: 'payMode', label: '支付方式', width: '110' },
  { prop: 'sort', label: '排序', width: '90' },
  { prop: 'createTime', label: '创建时间', 'min-width': 170 },
  { prop: '__ops__', label: '操作', width: '130', fixed: 'right' }
]

const load = (query: ListQuery<Record<string, unknown>>) =>
  listCategories({
    filters: query.filters,
    status: query.status,
    pageIndex: query.pageIndex,
    pageSize: query.pageSize
  }) as Promise<{ rows: CostCategory[]; total: number }>

const formDialogProps = reactive<MyFormDialogProps<Record<string, any>>>({
  title: '新增费用科目',
  width: '560px',
  columns: 1,
  submitText: '保存',
  data: {},
  formattr: { 'label-width': '96px' },
  formitemdata: [],
  rules: {}
})

const formItems: MyFormItemAttr[] = [
  {
    type: 'input',
    prop: 'categoryName',
    label: '科目名称',
    required: true,
    fprops: { placeholder: '如：停车费 / 柴油加油费', maxlength: 50 }
  },
  {
    type: 'select',
    prop: 'costType',
    label: '费用类型',
    required: true,
    fprops: { options: COST_TYPE_OPTIONS, placeholder: '请选择费用类型' }
  },
  {
    type: 'select',
    prop: 'payMode',
    label: '支付方式',
    required: true,
    fprops: { options: PAY_MODE_OPTIONS, placeholder: '请选择支付方式' }
  },
  { type: 'number', prop: 'sort', label: '排序', fprops: { min: 0, max: 9999, precision: 0 } }
]

const rules = {
  categoryName: [{ required: true, message: '请输入科目名称', trigger: 'blur' }],
  costType: [{ required: true, message: '请选择费用类型', trigger: 'change' }],
  payMode: [{ required: true, message: '请选择支付方式', trigger: 'change' }]
}

const dialogRef = ref<{ open: (data?: Record<string, any>) => Promise<void>; done: () => void }>()
function openDialog(data: Record<string, any>) {
  formDialogProps.formitemdata = formItems
  formDialogProps.rules = rules
  dialogRef.value?.open(data)
}

function openCreate() {
  editingId.value = ''
  formDialogProps.title = '新增费用科目'
  openDialog({ categoryName: '', costType: COST_TYPE.CASH, payMode: PAY_MODE.CASH, sort: 10 })
}

function openEdit(row: CostCategory) {
  editingId.value = row.categoryId
  formDialogProps.title = '编辑费用科目'
  openDialog({ ...row })
}

async function onSubmit(data: Record<string, any>) {
  formDialogProps.loading = true
  try {
    await saveCategory(data, editingId.value || undefined)
    ElMessage.success(editingId.value ? '修改成功' : '新增成功')
    dialogRef.value?.done()
    await listRef.value?.refresh()
  } catch (error) {
    ElMessage.error(error instanceof Error ? error.message : '保存失败')
  } finally {
    formDialogProps.loading = false
  }
}

async function removeRows(ids: string[]) {
  if (!ids.length) return
  try {
    await ElMessageBox.confirm(`确认删除选中的 ${ids.length} 个费用科目？`, '提示', {
      confirmButtonText: '确认删除',
      cancelButtonText: '取消',
      type: 'warning'
    })
  } catch {
    return
  }
  await removeCategories(ids)
  ElMessage.success('删除成功')
  await listRef.value?.refresh()
}
</script>

<style scoped>
.row-actions {
  display: inline-flex;
  gap: 4px;
}
</style>
