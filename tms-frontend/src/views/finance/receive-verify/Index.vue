<template>
  <section class="receive-verify">
    <ListPage
      ref="listRef"
      table-id="finance-receive-verify"
      row-key="receiveOrderId"
      title="应收核销"
      :user-id="user.user?.id"
      :fields="fields"
      :columns="columns"
      :tabs="tabs"
      :defaults="defaults"
      :load="load"
    >
      <template #actions>
        <el-text type="info" size="small">核销需先完成「应收核算」；核销金额累计达到应收总额后自动置为已核销</el-text>
      </template>
      <template #summary="{ rows }">
        <div class="verify-summary">
          <el-text type="info">应收合计：</el-text>
          <b>{{ formatMoney(sumBy(rows as ReceiveOrder[], 'totalAmount')) }}</b>
          <el-text type="info">已销金额：</el-text>
          <b>{{ formatMoney(sumBy(rows as ReceiveOrder[], 'verifiedAmount')) }}</b>
          <el-text type="info">未销金额：</el-text>
          <b>{{ formatMoney((rows as ReceiveOrder[]).reduce((total, row) => total + row.totalAmount - (row.verifiedAmount ?? 0), 0)) }}</b>
        </div>
      </template>
      <template #cell="{ row, column }">
        <StatusTag
          v-if="column.prop === 'verificationFlag'"
          :value="row.verificationFlag"
          :options="VERIFY_OPTIONS"
        />
        <StatusTag
          v-else-if="column.prop === 'invoiceStatus'"
          :value="row.invoiceStatus"
          :options="INVOICE_STATUS_OPTIONS"
        />
        <span v-else-if="column.prop === 'totalAmount' || column.prop === 'verifiedAmount'">
          {{ formatMoney(row[column.prop]) }}
        </span>
        <span v-else-if="column.prop === 'unpaidAmount'">
          {{ formatMoney(row.totalAmount - (row.verifiedAmount ?? 0)) }}
        </span>
        <span v-else-if="column.prop === 'businessDate'">{{ String(row.businessDate).slice(0, 7) }}</span>
        <span v-else-if="column.prop === '__ops__'" class="row-actions">
          <el-button
            v-if="row.verificationFlag !== VERIFY_STATUS.YES"
            link
            type="primary"
            :disabled="row.checkStatus !== CHECK_STATUS.CHECKED"
            @click="openVerify(row as ReceiveOrder)"
          >
            核销
          </el-button>
          <el-text v-else type="info" size="small">已核销</el-text>
        </span>
        <template v-else>{{ row[column.prop] ?? '—' }}</template>
      </template>
    </ListPage>

    <MyFormDialog ref="dialogRef" v-bind="dialogProps" @confirm="submitVerify" />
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
import { formatMoney, sumBy } from '@/utils/money'
import { todayText } from '@/utils/period'
import {
  CHECK_STATUS,
  INVOICE_STATUS_OPTIONS,
  VERIFY_OPTIONS,
  VERIFY_STATUS
} from '@/apis/finance/constants'
import { listReceiveOrders, writeOffReceiveOrder } from '@/apis/finance/store'
import type { ReceiveOrder } from '@/apis/finance/type'
import { loadSelectionOptions, shipperOptions } from '@/apis/selection/options'

/**
 * 应收核销：对已核算的收款单登记核销流水（收款账户 / 金额 / 流水号）。
 */

const user = useUserStore()
const listRef = ref<{ refresh: () => Promise<void> }>()
const dialogRef = ref<{ open: (data?: Record<string, any>) => Promise<void>; done: () => void }>()
const verifyingId = ref('')

const tabs: StatusOption[] = [{ value: 'all', label: '全部' }, ...VERIFY_OPTIONS]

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
  { prop: 'accountPeriodDate', label: '账期', width: '110' },
  { prop: 'shipperName', label: '货主', 'min-width': 170 },
  { prop: 'businessDate', label: '业务月份', width: '110' },
  { prop: 'totalAmount', label: '应收总额', width: '120', align: 'right' },
  { prop: 'verifiedAmount', label: '已销金额', width: '120', align: 'right' },
  { prop: 'unpaidAmount', label: '未销金额', width: '120', align: 'right' },
  { prop: 'invoiceStatus', label: '开票状态', width: '110' },
  { prop: 'verificationFlag', label: '核销状态', width: '110' },
  { prop: 'verificationTime', label: '核销时间', 'min-width': 170 },
  { prop: '__ops__', label: '操作', width: '110', fixed: 'right' }
]

const load = (query: ListQuery<Record<string, unknown>>) =>
  listReceiveOrders(
    {
      filters: query.filters,
      status: query.status,
      pageIndex: query.pageIndex,
      pageSize: query.pageSize
    },
    'verify'
  ) as Promise<{ rows: ReceiveOrder[]; total: number }>

const dialogProps = reactive<MyFormDialogProps<Record<string, any>>>({
  title: '确认核销',
  width: '560px',
  columns: 1,
  submitText: '确认核销',
  data: {},
  formattr: { 'label-width': '100px' },
  formitemdata: [],
  rules: {}
})

const formItems: MyFormItemAttr[] = [
  { type: 'input', prop: 'bankName', label: '收款银行', required: true, fprops: { placeholder: '如：中国银行成都分行' } },
  { type: 'input', prop: 'accountName', label: '账户名称', required: true, fprops: { placeholder: '账户名' } },
  { type: 'input', prop: 'accountNumber', label: '收款账号', required: true, fprops: { placeholder: '银行账号' } },
  {
    type: 'number',
    prop: 'amount',
    label: '核销金额',
    required: true,
    fprops: { min: 0.01, precision: 2, step: 100 }
  },
  {
    type: 'date',
    prop: 'verificationTime',
    label: '核销日期',
    required: true,
    fprops: { type: 'date', 'value-format': 'YYYY-MM-DD', placeholder: '选择核销日期' }
  },
  { type: 'input', prop: 'sequenceCode', label: '流水单号', required: true, fprops: { placeholder: '银行流水号' } },
  { type: 'textarea', prop: 'remark', label: '备注', fprops: { rows: 2, maxlength: 200 } }
]

const rules = {
  bankName: [{ required: true, message: '请输入收款银行', trigger: 'blur' }],
  accountName: [{ required: true, message: '请输入账户名称', trigger: 'blur' }],
  accountNumber: [{ required: true, message: '请输入收款账号', trigger: 'blur' }],
  amount: [{ required: true, message: '请输入核销金额', trigger: 'blur' }],
  verificationTime: [{ required: true, message: '请选择核销日期', trigger: 'change' }],
  sequenceCode: [{ required: true, message: '请输入流水单号', trigger: 'blur' }]
}

function openVerify(row: ReceiveOrder) {
  verifyingId.value = row.receiveOrderId
  const remaining = Math.max(0.01, Number((row.totalAmount - (row.verifiedAmount ?? 0)).toFixed(2)))
  dialogProps.title = `确认核销 - ${row.receiveOrderNumber}`
  dialogProps.formitemdata = formItems
  dialogProps.rules = rules
  dialogRef.value?.open({
    bankName: '中国银行成都分行',
    accountName: '成都锦程物流有限公司',
    accountNumber: '',
    amount: remaining,
    verificationTime: todayText(),
    sequenceCode: '',
    remark: ''
  })
}

async function submitVerify(data: Record<string, any>) {
  dialogProps.loading = true
  try {
    await writeOffReceiveOrder(verifyingId.value, {
      amount: Number(data.amount),
      bankName: String(data.bankName),
      accountName: String(data.accountName),
      accountNumber: String(data.accountNumber),
      verificationTime: String(data.verificationTime),
      sequenceCode: String(data.sequenceCode),
      remark: String(data.remark ?? '')
    })
    ElMessage.success('核销成功')
    dialogRef.value?.done()
    await listRef.value?.refresh()
  } catch (error) {
    ElMessage.error(error instanceof Error ? error.message : '核销失败')
  } finally {
    dialogProps.loading = false
  }
}
</script>

<style scoped>
.receive-verify {
  display: grid;
  gap: 8px;
  min-width: 0;
}
.row-actions {
  display: inline-flex;
  gap: 4px;
}
.verify-summary {
  display: flex;
  align-items: center;
  gap: 8px;
  padding: 6px 12px;
  font-size: 13px;
}
</style>
