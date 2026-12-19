<template>
  <section class="receive-check">
    <ListPage
      ref="listRef"
      table-id="finance-receive-check"
      row-key="receiveOrderId"
      title="应收核算"
      :user-id="user.user?.id"
      :fields="fields"
      :columns="columns"
      :tabs="tabs"
      :defaults="defaults"
      :load="load"
    >
      <template #actions>
        <el-text type="info" size="small">核算完成后进入「申请开票」与「应收核销」，核算金额需与货主对账一致</el-text>
      </template>
      <template #cell="{ row, column }">
        <StatusTag
          v-if="column.prop === 'checkStatus'"
          :value="row.checkStatus"
          :options="CHECK_STATUS_OPTIONS"
        />
        <span v-else-if="column.prop === 'totalAmount' || column.prop === 'checkAmount'">
          {{ formatMoney(row[column.prop]) }}
        </span>
        <span v-else-if="column.prop === 'businessDate'">{{ String(row.businessDate).slice(0, 7) }}</span>
        <span v-else-if="column.prop === '__ops__'" class="row-actions">
          <template v-if="row.checkStatus === CHECK_STATUS.WAIT">
            <el-button link type="primary" @click="openCheck(row as ReceiveOrder)">确认核算</el-button>
            <el-button link type="danger" @click="cancel(row as ReceiveOrder)">作废</el-button>
          </template>
          <el-text v-else type="info" size="small">{{ row.checkStatus === CHECK_STATUS.CHECKED ? '已核算' : '已作废' }}</el-text>
        </span>
        <template v-else>{{ row[column.prop] ?? '—' }}</template>
      </template>
    </ListPage>

    <MyFormDialog ref="dialogRef" v-bind="dialogProps" @confirm="submitCheck" />
  </section>
</template>

<script setup lang="ts">
import { onMounted, reactive, ref } from 'vue'
import { ElMessage, ElMessageBox } from 'element-plus'
import ListPage from '@/components/listpage/ListPage.vue'
import StatusTag from '@/components/listpage/StatusTag.vue'
import MyFormDialog from '@/components/mydialog/MyFormDialog.vue'
import type { ListColumn, ListQuery, StatusOption } from '@/components/listpage/type'
import type { MyFormDialogProps } from '@/components/mydialog/type'
import type { MyFormItemAttr } from '@/components/myform/type'
import { useUserStore } from '@/stores/user'
import { formatMoney } from '@/utils/money'
import { todayText } from '@/utils/period'
import { CHECK_STATUS, CHECK_STATUS_OPTIONS } from '@/apis/finance/constants'
import { cancelReceiveOrder, checkReceiveOrder, listReceiveOrders } from '@/apis/finance/store'
import type { ReceiveOrder } from '@/apis/finance/type'
import { loadSelectionOptions, shipperOptions } from '@/apis/selection/options'

/**
 * 应收核算（对账）：核算待对账的收款单，核算后进入开票与核销流程。
 */

const user = useUserStore()
const listRef = ref<{ refresh: () => Promise<void> }>()
const dialogRef = ref<{ open: (data?: Record<string, any>) => Promise<void>; done: () => void }>()
const checkingId = ref('')

const tabs: StatusOption[] = [{ value: 'all', label: '全部' }, ...CHECK_STATUS_OPTIONS]

const fields: MyFormItemAttr[] = [
  {
    type: 'input',
    prop: 'keyword',
    label: '关键字',
    fprops: { placeholder: '收款单号 / 货主', clearable: true }
  },
  {
    type: 'select',
    prop: 'shipperName',
    label: '货主',
    fprops: { placeholder: '全部货主', clearable: true, filterable: true, options: shipperOptions, style: 'width:180px' }
  },
  {
    type: 'date',
    prop: 'dateRange',
    label: '创建时间',
    fprops: {
      type: 'daterange',
      'value-format': 'YYYY-MM-DD',
      'start-placeholder': '开始日期',
      'end-placeholder': '结束日期',
      style: 'width:260px'
    }
  }
]

const defaults = () => ({ keyword: '', shipperName: '', dateRange: [] as string[] })

onMounted(() => {
  void loadSelectionOptions()
})

const columns: ListColumn[] = [
  { prop: 'receiveOrderNumber', label: '收款单号', 'min-width': 180, fixed: 'left' },
  { prop: 'shipperName', label: '货主', 'min-width': 170 },
  { prop: 'businessDate', label: '业务月份', width: '110' },
  { prop: 'totalAmount', label: '应收总额', width: '120', align: 'right' },
  { prop: 'checkStatus', label: '核算状态', width: '110' },
  { prop: 'checkAmount', label: '核算金额', width: '120', align: 'right' },
  { prop: 'taxPoint', label: '税点(%)', width: '90', align: 'right' },
  { prop: 'remark', label: '备注', 'min-width': 160 },
  { prop: 'createTime', label: '创建时间', 'min-width': 170 },
  { prop: '__ops__', label: '操作', width: '150', fixed: 'right' }
]

const load = (query: ListQuery<Record<string, unknown>>) =>
  listReceiveOrders(
    {
      filters: query.filters,
      status: query.status,
      pageIndex: query.pageIndex,
      pageSize: query.pageSize
    },
    'check'
  ) as Promise<{ rows: ReceiveOrder[]; total: number }>

const dialogProps = reactive<MyFormDialogProps<Record<string, any>>>({
  title: '确认核算',
  width: '520px',
  columns: 1,
  submitText: '确认核算',
  data: {},
  formattr: { 'label-width': '100px' },
  formitemdata: [],
  rules: {}
})

const formItems: MyFormItemAttr[] = [
  {
    type: 'date',
    prop: 'checkDate',
    label: '核算日期',
    required: true,
    fprops: { type: 'date', 'value-format': 'YYYY-MM-DD', placeholder: '选择核算日期' }
  },
  {
    type: 'number',
    prop: 'checkAmount',
    label: '核算金额',
    required: true,
    fprops: { min: 0.01, precision: 2, step: 100 }
  },
  { type: 'input', prop: 'checkAttachment', label: '核算凭证', fprops: { placeholder: '凭证文件名 / 附件ID' } },
  { type: 'textarea', prop: 'checkRemark', label: '备注', fprops: { rows: 2, maxlength: 200 } }
]

const rules = {
  checkDate: [{ required: true, message: '请选择核算日期', trigger: 'change' }],
  checkAmount: [{ required: true, message: '请输入核算金额', trigger: 'blur' }]
}

function openCheck(row: ReceiveOrder) {
  checkingId.value = row.receiveOrderId
  dialogProps.title = `确认核算 - ${row.receiveOrderNumber}`
  dialogProps.formitemdata = formItems
  dialogProps.rules = rules
  dialogRef.value?.open({
    checkDate: todayText(),
    checkAmount: row.totalAmount,
    checkAttachment: '',
    checkRemark: ''
  })
}

async function submitCheck(data: Record<string, any>) {
  dialogProps.loading = true
  try {
    await checkReceiveOrder(checkingId.value, {
      checkAmount: Number(data.checkAmount),
      checkRemark: String(data.checkRemark ?? ''),
      checkAttachment: String(data.checkAttachment ?? '')
    })
    ElMessage.success('已确认核算')
    dialogRef.value?.done()
    await listRef.value?.refresh()
  } catch (error) {
    ElMessage.error(error instanceof Error ? error.message : '核算失败')
  } finally {
    dialogProps.loading = false
  }
}

async function cancel(row: ReceiveOrder) {
  try {
    const result = await ElMessageBox.prompt('请输入作废备注', '作废收款单', {
      confirmButtonText: '确认作废',
      cancelButtonText: '取消',
      inputType: 'textarea',
      inputPlaceholder: '作废原因（选填）'
    })
    await cancelReceiveOrder(row.receiveOrderId, result.value ?? '')
    ElMessage.success('作废成功')
    await listRef.value?.refresh()
  } catch (error) {
    if (error instanceof Error) ElMessage.error(error.message)
  }
}
</script>

<style scoped>
.receive-check {
  display: grid;
  gap: 8px;
  min-width: 0;
}
.row-actions {
  display: inline-flex;
  gap: 4px;
}
</style>
