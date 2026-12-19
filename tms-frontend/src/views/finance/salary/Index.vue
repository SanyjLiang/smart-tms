<template>
  <section class="salary">
    <ListPage
      ref="listRef"
      table-id="finance-salary"
      row-key="salaryId"
      title="工资填报"
      :user-id="user.user?.id"
      :fields="fields"
      :columns="columns"
      :tabs="tabs"
      :defaults="defaults"
      :load="load"
      selectable
    >
      <template #actions>
        <el-button type="primary" :icon="Plus" @click="openCreate">新增填报</el-button>
        <el-text type="info" size="small">工资按运单填报；合计 = 基本工资 + 提成工资 + 补助，确认后不可修改</el-text>
      </template>
      <template #summary="{ rows }">
        <div class="salary-summary">
          <el-text type="info">本页工资合计：</el-text>
          <b>{{ formatMoney(sumBy(rows as SalaryRow[], 'salaryTotal')) }} 元</b>
          <el-text type="info">出勤天数合计：</el-text>
          <b>{{ sumBy(rows as SalaryRow[], 'attendanceDays') }} 天</b>
        </div>
      </template>
      <template #cell="{ row, column }">
        <StatusTag
          v-if="column.prop === 'confirmFlag'"
          :value="row.confirmFlag"
          :options="SALARY_CONFIRM_OPTIONS"
        />
        <span v-else-if="['basicSalary', 'commissionSalary', 'allowance', 'salaryTotal'].includes(String(column.prop))">
          {{ formatMoney(row[column.prop]) }}
        </span>
        <span v-else-if="['highSpeedMileage', 'lowSpeedMileage', 'gpsMileage', 'oilConsumption'].includes(String(column.prop))">
          {{ formatNumber(row[column.prop]) }}
        </span>
        <span v-else-if="column.prop === '__ops__'" class="row-actions">
          <el-button
            link
            type="primary"
            :disabled="row.confirmFlag === SALARY_CONFIRM.YES"
            @click="openEdit(row as SalaryRow)"
          >
            编辑
          </el-button>
          <el-button
            v-if="row.confirmFlag === SALARY_CONFIRM.NO"
            link
            type="success"
            @click="confirm(row as SalaryRow)"
          >
            确认
          </el-button>
        </span>
        <template v-else>{{ row[column.prop] ?? '—' }}</template>
      </template>
    </ListPage>

    <MyFormDialog ref="dialogRef" v-bind="dialogProps" @confirm="onSubmit" />
  </section>
</template>

<script setup lang="ts">
import { onMounted, reactive, ref } from 'vue'
import { ElMessage, ElMessageBox } from 'element-plus'
import { Plus } from '@element-plus/icons-vue'
import ListPage from '@/components/listpage/ListPage.vue'
import StatusTag from '@/components/listpage/StatusTag.vue'
import MyFormDialog from '@/components/mydialog/MyFormDialog.vue'
import type { ListColumn, ListQuery, StatusOption } from '@/components/listpage/type'
import type { MyFormDialogProps } from '@/components/mydialog/type'
import type { MyFormItemAttr } from '@/components/myform/type'
import { useUserStore } from '@/stores/user'
import { formatMoney, formatNumber, sumBy } from '@/utils/money'
import { currentMonthText } from '@/utils/period'
import {
  SALARY_CONFIRM,
  SALARY_CONFIRM_OPTIONS,
  WAYBILL_OPTIONS
} from '@/apis/finance/constants'
import { confirmSalary, listSalaries, saveSalary } from '@/apis/finance/store'
import type { SalaryRow } from '@/apis/finance/type'
import { driverOptions, loadSelectionOptions, vehicleOptions } from '@/apis/selection/options'

/**
 * 工资填报（t_car_cost_basic_info 工资板块）
 * 按运单填报高速/低速/GPS 里程、用油量、出勤天数与三项工资；确认后不可再改。
 */

const user = useUserStore()
const listRef = ref<{ refresh: () => Promise<void> }>()
const dialogRef = ref<{ open: (data?: Record<string, any>) => Promise<void>; done: () => void }>()
const editingId = ref('')

const tabs: StatusOption[] = [{ value: 'all', label: '全部' }, ...SALARY_CONFIRM_OPTIONS]

const fields: MyFormItemAttr[] = [
  {
    type: 'date',
    prop: 'month',
    label: '工资月份',
    fprops: { type: 'month', 'value-format': 'YYYY-MM', placeholder: '选择月份', style: 'width:150px' }
  },
  {
    type: 'input',
    prop: 'keyword',
    label: '运单 / 司机 / 车辆',
    fprops: { placeholder: '运单号 / 司机姓名 / 车牌号', clearable: true }
  }
]

const defaults = () => ({ month: currentMonthText(), keyword: '' })

onMounted(() => {
  void loadSelectionOptions()
})

const columns: ListColumn[] = [
  { prop: 'month', label: '月份', width: '100', fixed: 'left' },
  { prop: 'waybillNumber', label: '运单号', 'min-width': 170 },
  { prop: 'driverName', label: '司机', width: '100' },
  { prop: 'vehicleNumber', label: '车牌号', width: '120' },
  { prop: 'highSpeedMileage', label: '高速里程', width: '110', align: 'right' },
  { prop: 'lowSpeedMileage', label: '低速里程', width: '110', align: 'right' },
  { prop: 'gpsMileage', label: 'GPS里程', width: '110', align: 'right' },
  { prop: 'oilConsumption', label: '用油量(L)', width: '110', align: 'right' },
  { prop: 'attendanceDays', label: '出勤天数', width: '100', align: 'right' },
  { prop: 'basicSalary', label: '基本工资', width: '110', align: 'right' },
  { prop: 'commissionSalary', label: '提成工资', width: '110', align: 'right' },
  { prop: 'allowance', label: '补助', width: '100', align: 'right' },
  { prop: 'salaryTotal', label: '合计', width: '120', align: 'right' },
  { prop: 'confirmFlag', label: '确认状态', width: '110' },
  { prop: '__ops__', label: '操作', width: '120', fixed: 'right' }
]

const load = (query: ListQuery<Record<string, unknown>>) =>
  listSalaries({
    filters: query.filters,
    status: query.status,
    pageIndex: query.pageIndex,
    pageSize: query.pageSize
  }) as Promise<{ rows: SalaryRow[]; total: number }>

const dialogProps = reactive<MyFormDialogProps<Record<string, any>>>({
  title: '工资填报',
  width: '680px',
  columns: 2,
  submitText: '保存',
  data: {},
  formattr: { 'label-width': '96px' },
  formitemdata: [],
  rules: {}
})

const formItems: MyFormItemAttr[] = [
  {
    type: 'select',
    prop: 'waybillNumber',
    label: '运单号',
    required: true,
    span: 2,
    fprops: { options: WAYBILL_OPTIONS, placeholder: '请选择运单', filterable: true }
  },
  {
    type: 'date',
    prop: 'month',
    label: '工资月份',
    required: true,
    fprops: { type: 'month', 'value-format': 'YYYY-MM', placeholder: '选择月份' }
  },
  { type: 'select', prop: 'driverName', label: '司机', fprops: { options: driverOptions, filterable: true } },
  { type: 'select', prop: 'vehicleNumber', label: '车牌号', fprops: { options: vehicleOptions, filterable: true } },
  { type: 'number', prop: 'highSpeedMileage', label: '高速里程', fprops: { min: 0, precision: 2 } },
  { type: 'number', prop: 'lowSpeedMileage', label: '低速里程', fprops: { min: 0, precision: 2 } },
  { type: 'number', prop: 'gpsMileage', label: 'GPS里程', fprops: { min: 0, precision: 2 } },
  { type: 'number', prop: 'oilConsumption', label: '用油量(L)', fprops: { min: 0, precision: 2 } },
  { type: 'number', prop: 'attendanceDays', label: '出勤天数', fprops: { min: 0, max: 31, precision: 0 } },
  { type: 'number', prop: 'basicSalary', label: '基本工资', required: true, fprops: { min: 0, precision: 2, step: 100 } },
  { type: 'number', prop: 'commissionSalary', label: '提成工资', fprops: { min: 0, precision: 2, step: 100 } },
  { type: 'number', prop: 'allowance', label: '补助', fprops: { min: 0, precision: 2, step: 50 } },
  { type: 'textarea', prop: 'remark', label: '备注', span: 2, fprops: { rows: 2, maxlength: 200 } }
]

const rules = {
  waybillNumber: [{ required: true, message: '请选择运单', trigger: 'change' }],
  month: [{ required: true, message: '请选择工资月份', trigger: 'change' }],
  basicSalary: [{ required: true, message: '请输入基本工资', trigger: 'blur' }]
}

function openCreate() {
  editingId.value = ''
  dialogProps.title = '新增工资填报'
  dialogProps.formitemdata = formItems
  dialogProps.rules = rules
  dialogRef.value?.open({
    waybillNumber: '',
    month: currentMonthText(),
    driverName: '',
    vehicleNumber: '',
    highSpeedMileage: 0,
    lowSpeedMileage: 0,
    gpsMileage: 0,
    oilConsumption: 0,
    attendanceDays: 26,
    basicSalary: 0,
    commissionSalary: 0,
    allowance: 0,
    remark: ''
  })
}

function openEdit(row: SalaryRow) {
  editingId.value = row.salaryId
  dialogProps.title = `编辑工资 - ${row.waybillNumber}`
  dialogProps.formitemdata = formItems
  dialogProps.rules = rules
  dialogRef.value?.open({ ...row })
}

async function onSubmit(data: Record<string, any>) {
  dialogProps.loading = true
  try {
    await saveSalary(data, editingId.value || undefined)
    ElMessage.success(editingId.value ? '修改成功' : '填报成功')
    dialogRef.value?.done()
    await listRef.value?.refresh()
  } catch (error) {
    ElMessage.error(error instanceof Error ? error.message : '保存失败')
  } finally {
    dialogProps.loading = false
  }
}

async function confirm(row: SalaryRow) {
  try {
    await ElMessageBox.confirm(
      `确认后运单「${row.waybillNumber}」的工资将不可修改，确定继续？`,
      '确认工资',
      { confirmButtonText: '确认', cancelButtonText: '取消', type: 'warning' }
    )
  } catch {
    return
  }
  try {
    await confirmSalary(row.salaryId)
    ElMessage.success('已确认')
    await listRef.value?.refresh()
  } catch (error) {
    ElMessage.error(error instanceof Error ? error.message : '确认失败')
  }
}
</script>

<style scoped>
.salary {
  display: grid;
  gap: 8px;
  min-width: 0;
}
.row-actions {
  display: inline-flex;
  gap: 4px;
}
.salary-summary {
  display: flex;
  align-items: center;
  gap: 8px;
  padding: 6px 12px;
  font-size: 13px;
}
</style>
