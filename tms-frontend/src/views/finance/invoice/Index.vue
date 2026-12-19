<template>
  <section class="invoice-apply">
    <ListPage
      ref="listRef"
      table-id="finance-invoice-apply"
      row-key="receiveOrderId"
      title="申请开票"
      :user-id="user.user?.id"
      :fields="fields"
      :columns="columns"
      :tabs="tabs"
      :defaults="defaults"
      :load="load"
    >
      <template #actions>
        <el-text type="info" size="small">只有「已核算」的收款单可以申请开票；开票金额可分次申请</el-text>
      </template>
      <template #cell="{ row, column }">
        <StatusTag
          v-if="column.prop === 'invoiceStatus'"
          :value="row.invoiceStatus"
          :options="INVOICE_STATUS_OPTIONS"
        />
        <StatusTag
          v-else-if="column.prop === 'checkStatus'"
          :value="row.checkStatus"
          :options="CHECK_STATUS_OPTIONS"
        />
        <span v-else-if="column.prop === 'totalAmount' || column.prop === 'invoiceAmount'">
          {{ formatMoney(row[column.prop]) }}
        </span>
        <span v-else-if="column.prop === 'invoiceType'">
          {{ INVOICE_TYPE_OPTIONS.find((item) => item.value === row.invoiceType)?.label ?? '—' }}
        </span>
        <span v-else-if="column.prop === 'businessDate'">{{ String(row.businessDate).slice(0, 7) }}</span>
        <span v-else-if="column.prop === '__ops__'" class="row-actions">
          <el-button
            v-if="row.invoiceStatus !== INVOICE_STATUS.INVOICED && row.invoiceStatus !== INVOICE_STATUS.CANCEL"
            link
            type="primary"
            @click="openApply(row as ReceiveOrder)"
          >
            申请开票
          </el-button>
          <el-text v-else type="info" size="small">—</el-text>
        </span>
        <template v-else>{{ row[column.prop] ?? '—' }}</template>
      </template>
    </ListPage>

    <MyFormDialog ref="dialogRef" v-bind="dialogProps" @confirm="submitApply" />
  </section>
</template>

<script setup lang="ts">
import { onMounted, reactive, ref } from 'vue'
import { ElMessage } from 'element-plus'
import ListPage from '@/components/listpage/ListPage.vue'
import StatusTag from '@/components/listpage/StatusTag.vue'
import MyFormDialog from '@/components/mydialog/MyFormDialog.vue'
import type { ListColumn, ListQuery, StatusOption } from '@/components/listpage/type'
import type { MyFormDialogProps } from '@/components/mydialog/type'
import type { MyFormItemAttr } from '@/components/myform/type'
import { useUserStore } from '@/stores/user'
import { formatMoney } from '@/utils/money'
import {
  CHECK_STATUS_OPTIONS,
  INVOICE_KIND_OPTIONS,
  INVOICE_STATUS,
  INVOICE_STATUS_OPTIONS,
  INVOICE_TYPE_OPTIONS
} from '@/apis/finance/constants'
import { applyInvoice, listReceiveOrders } from '@/apis/finance/store'
import type { ReceiveOrder } from '@/apis/finance/type'
import { loadSelectionOptions, shipperOptions } from '@/apis/selection/options'

/**
 * 申请开票：已核算的收款单按开票金额申请开票，支持部分开票。
 */

const user = useUserStore()
const listRef = ref<{ refresh: () => Promise<void> }>()
const dialogRef = ref<{ open: (data?: Record<string, any>) => Promise<void>; done: () => void }>()
const applyingId = ref('')

const tabs: StatusOption[] = [{ value: 'all', label: '全部' }, ...INVOICE_STATUS_OPTIONS]

const fields: MyFormItemAttr[] = [
  {
    type: 'input',
    prop: 'keyword',
    label: '关键字',
    fprops: { placeholder: '收款单号 / 发票号 / 货主', clearable: true }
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
  { prop: 'invoiceStatus', label: '开票状态', width: '110' },
  { prop: 'invoiceAmount', label: '已开票金额', width: '120', align: 'right' },
  { prop: 'invoiceType', label: '发票类型', width: '130' },
  { prop: 'invoiceNo', label: '发票号', 'min-width': 150 },
  { prop: 'invoiceTime', label: '开票时间', 'min-width': 170 },
  { prop: '__ops__', label: '操作', width: '130', fixed: 'right' }
]

const load = (query: ListQuery<Record<string, unknown>>) =>
  listReceiveOrders(
    {
      filters: query.filters,
      status: query.status,
      pageIndex: query.pageIndex,
      pageSize: query.pageSize
    },
    'invoice'
  ) as Promise<{ rows: ReceiveOrder[]; total: number }>

const dialogProps = reactive<MyFormDialogProps<Record<string, any>>>({
  title: '申请开票',
  width: '520px',
  columns: 1,
  submitText: '确认开票',
  data: {},
  formattr: { 'label-width': '100px' },
  formitemdata: [],
  rules: {}
})

const formItems: MyFormItemAttr[] = [
  {
    type: 'select',
    prop: 'invoiceType',
    label: '发票类型',
    required: true,
    fprops: { options: INVOICE_TYPE_OPTIONS, placeholder: '请选择发票类型' }
  },
  {
    type: 'select',
    prop: 'invoiceKind',
    label: '发票种类',
    required: true,
    fprops: { options: INVOICE_KIND_OPTIONS, placeholder: '请选择发票种类' }
  },
  {
    type: 'number',
    prop: 'invoiceAmount',
    label: '开票金额',
    required: true,
    fprops: { min: 0.01, precision: 2, step: 100 }
  },
  { type: 'input', prop: 'invoiceNo', label: '发票号', required: true, fprops: { placeholder: '请输入发票号' } },
  { type: 'textarea', prop: 'remark', label: '备注', fprops: { rows: 2, maxlength: 200 } }
]

const rules = {
  invoiceType: [{ required: true, message: '请选择发票类型', trigger: 'change' }],
  invoiceKind: [{ required: true, message: '请选择发票种类', trigger: 'change' }],
  invoiceAmount: [{ required: true, message: '请输入开票金额', trigger: 'blur' }],
  invoiceNo: [{ required: true, message: '请输入发票号', trigger: 'blur' }]
}

function openApply(row: ReceiveOrder) {
  applyingId.value = row.receiveOrderId
  const remaining = Math.max(0.01, Number((row.totalAmount - (row.invoiceAmount ?? 0)).toFixed(2)))
  dialogProps.title = `申请开票 - ${row.receiveOrderNumber}`
  dialogProps.formitemdata = formItems
  dialogProps.rules = rules
  dialogRef.value?.open({
    invoiceType: row.invoiceType ?? INVOICE_TYPE_OPTIONS[0].value,
    invoiceKind: INVOICE_KIND_OPTIONS[0].value,
    invoiceAmount: remaining,
    invoiceNo: '',
    remark: ''
  })
}

async function submitApply(data: Record<string, any>) {
  dialogProps.loading = true
  try {
    await applyInvoice(applyingId.value, {
      invoiceType: Number(data.invoiceType),
      invoiceKind: Number(data.invoiceKind),
      invoiceAmount: Number(data.invoiceAmount),
      invoiceNo: String(data.invoiceNo),
      remark: String(data.remark ?? '')
    })
    ElMessage.success('已提交开票')
    dialogRef.value?.done()
    await listRef.value?.refresh()
  } catch (error) {
    ElMessage.error(error instanceof Error ? error.message : '开票申请失败')
  } finally {
    dialogProps.loading = false
  }
}
</script>

<style scoped>
.invoice-apply {
  display: grid;
  gap: 8px;
  min-width: 0;
}
.row-actions {
  display: inline-flex;
  gap: 4px;
}
</style>
