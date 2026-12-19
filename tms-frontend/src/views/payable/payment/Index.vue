<template>
  <section class="payment-page">
    <el-alert type="info" :closable="false" show-icon>
      <template #title>
        「本模块公用接口」是后端付款接口分组（金额、账户、银行流水等），前端以付款记录页面承载：可查询付款流水、对
        待付款单据直接付款。
      </template>
    </el-alert>

    <ListPage
      ref="listRef"
      table-id="payable-payment"
      row-key="paymentId"
      title="付款记录"
      :user-id="user.user?.id"
      :fields="fields"
      :columns="columns"
      :tabs="PAY_STATUS_TABS"
      :defaults="defaults"
      :load="load"
      selectable
    >
      <template #metrics>
        <div class="payment-metrics">
          <div class="metric">
            <el-text type="info">待付款单据</el-text>
            <b>{{ stats.waitingCount }}</b>
            <el-text type="info">（{{ formatMoney(stats.waitingAmount) }} 元）</el-text>
          </div>
          <div class="metric">
            <el-text type="info">付款中</el-text>
            <b>{{ stats.payingCount }}</b>
          </div>
          <div class="metric">
            <el-text type="info">已付款</el-text>
            <b>{{ stats.paidCount }}</b>
            <el-text type="info">（{{ formatMoney(stats.paidAmount) }} 元）</el-text>
          </div>
        </div>
      </template>
      <template #actions="{ selected }">
        <el-button
          type="primary"
          :disabled="(selected as PaymentRecord[]).filter((row) => row.payStatus === PAY_STATUS.NO_PAY).length !== 1"
          @click="openPay((selected as PaymentRecord[]).find((row) => row.payStatus === PAY_STATUS.NO_PAY)!)"
        >
          付款
        </el-button>
        <el-text type="info" size="small">付款后回写应付单与运单结算状态；付款流水以付款时间倒序</el-text>
      </template>
      <template #summary="{ rows }">
        <div class="payment-summary">
          <el-text type="info">本页已付合计：</el-text>
          <b>{{ formatMoney(sumBy(rows as PaymentRecord[], 'paidTotalAmount')) }}</b>
          <el-text type="info">应付合计：</el-text>
          <b>{{ formatMoney(sumBy(rows as PaymentRecord[], 'payableTotalAmount')) }}</b>
        </div>
      </template>
      <template #cell="{ row, column }">
        <StatusTag v-if="column.prop === 'payStatus'" :value="row.payStatus" :options="PAY_STATUS_OPTIONS" />
        <span v-else-if="column.prop === 'payableTotalAmount' || column.prop === 'paidTotalAmount'">
          {{ formatMoney(row[column.prop]) }}
        </span>
        <span v-else-if="column.prop === 'payTime'">{{ row.payTime || '—' }}</span>
        <span v-else-if="column.prop === '__ops__'" class="row-actions">
          <el-button link type="primary" @click="openDetail(row as PaymentRecord)">查看</el-button>
          <el-button
            v-if="row.payStatus === PAY_STATUS.NO_PAY"
            link
            type="success"
            @click="openPay(row as PaymentRecord)"
          >
            付款
          </el-button>
        </span>
        <template v-else>{{ row[column.prop] ?? '—' }}</template>
      </template>
    </ListPage>

    <MyFormDialog ref="dialogRef" v-bind="dialogProps" @confirm="submitPay" />

    <el-drawer v-model="detailVisible" title="付款流水详情" size="520px">
      <el-descriptions v-if="current" :column="1" border>
        <el-descriptions-item label="付款单号">{{ current.payOrderNumber }}</el-descriptions-item>
        <el-descriptions-item label="运单号">{{ current.waybillNumber || '—' }}</el-descriptions-item>
        <el-descriptions-item label="货主">{{ current.shipperName }}</el-descriptions-item>
        <el-descriptions-item label="司机 / 车辆">{{ current.driverName }} / {{ current.vehicleNumber }}</el-descriptions-item>
        <el-descriptions-item label="应付金额">{{ formatMoney(current.payableTotalAmount) }} 元</el-descriptions-item>
        <el-descriptions-item label="已付金额">{{ formatMoney(current.paidTotalAmount) }} 元</el-descriptions-item>
        <el-descriptions-item label="付款状态">
          <StatusTag :value="current.payStatus" :options="PAY_STATUS_OPTIONS" />
        </el-descriptions-item>
        <el-descriptions-item label="付款时间">{{ current.payTime || '—' }}</el-descriptions-item>
        <el-descriptions-item label="付款银行">{{ current.payBankName || '—' }}</el-descriptions-item>
        <el-descriptions-item label="付款账户">{{ current.payAccountName || '—' }}</el-descriptions-item>
        <el-descriptions-item label="银行账号">{{ current.payBankAccount || '—' }}</el-descriptions-item>
        <el-descriptions-item label="备注">{{ current.remark || '—' }}</el-descriptions-item>
        <el-descriptions-item label="创建时间">{{ current.createTime }}</el-descriptions-item>
      </el-descriptions>
      <template #footer>
        <el-button @click="detailVisible = false">关闭</el-button>
        <el-button
          v-if="current && current.payStatus === PAY_STATUS.NO_PAY"
          type="primary"
          @click="openPay(current)"
        >
          付款
        </el-button>
      </template>
    </el-drawer>
  </section>
</template>

<script setup lang="ts">
import { reactive, ref } from 'vue'
import { ElMessage } from 'element-plus'
import ListPage from '@/components/listpage/ListPage.vue'
import StatusTag from '@/components/listpage/StatusTag.vue'
import MyFormDialog from '@/components/mydialog/MyFormDialog.vue'
import type { ListColumn, ListQuery } from '@/components/listpage/type'
import type { MyFormDialogProps } from '@/components/mydialog/type'
import type { MyFormItemAttr } from '@/components/myform/type'
import { useUserStore } from '@/stores/user'
import { formatMoney, sumBy } from '@/utils/money'
import { nowText } from '@/utils/local-store'
import { PAY_STATUS, PAY_STATUS_OPTIONS, PAY_STATUS_TABS } from '@/apis/finance/constants'
import { listPaymentRecords, payPayOrder, paymentStats } from '@/apis/finance/store'
import type { PaymentRecord } from '@/apis/finance/store'

/**
 * 财务应付 - 付款记录（后端 /payable/payment 公用接口）
 *
 * 与「应付现金」的区别：应付现金维护应付单本身，这里看的是付款流水与付款动作，
 * 同一张应付单付款后会出现在这里并回写应付单状态。
 */

const user = useUserStore()
const listRef = ref<{ refresh: () => Promise<void> }>()
const dialogRef = ref<{ open: (data?: Record<string, string | number | boolean>) => Promise<void>; done: () => void }>()
const current = ref<PaymentRecord>()
const detailVisible = ref(false)
const stats = ref(paymentStats())
const payingId = ref('')

const fields: MyFormItemAttr[] = [
  {
    type: 'input',
    prop: 'keyword',
    label: '关键字',
    fprops: { placeholder: '付款单号 / 运单号 / 司机 / 车牌 / 货主', clearable: true }
  },
  {
    type: 'input',
    prop: 'payBankName',
    label: '付款银行',
    fprops: { placeholder: '银行名称', clearable: true }
  },
  {
    type: 'date',
    prop: 'dateRange',
    label: '付款时间',
    fprops: {
      type: 'daterange',
      'value-format': 'YYYY-MM-DD',
      'start-placeholder': '开始日期',
      'end-placeholder': '结束日期',
      style: 'width:260px'
    }
  }
]

const defaults = () => ({ keyword: '', payBankName: '', dateRange: [] as string[] })

const columns: ListColumn[] = [
  { prop: 'payOrderNumber', label: '付款单号', width: '140', fixed: 'left' },
  { prop: 'payStatus', label: '付款状态', width: '100' },
  { prop: 'waybillNumber', label: '运单号', width: '140' },
  { prop: 'shipperName', label: '货主', 'min-width': 120 },
  { prop: 'vehicleNumber', label: '车牌号', width: '100' },
  { prop: 'payableTotalAmount', label: '应付金额', width: '105', align: 'right' },
  { prop: 'paidTotalAmount', label: '已付金额', width: '105', align: 'right' },
  { prop: 'payTime', label: '付款时间', 'min-width': 140 },
  { prop: '__ops__', label: '操作', width: '115', fixed: 'right' }
]

const load = (query: ListQuery<Record<string, unknown>>) =>
  listPaymentRecords({
    filters: query.filters,
    status: query.status,
    pageIndex: query.pageIndex,
    pageSize: query.pageSize
  }) as Promise<{ rows: PaymentRecord[]; total: number }>

const dialogProps = reactive<MyFormDialogProps<Record<string, any>>>({
  title: '付款',
  width: '560px',
  columns: 1,
  submitText: '确认付款',
  data: {},
  formattr: { 'label-width': '100px' },
  formitemdata: [],
  rules: {}
})

const payFormItems: MyFormItemAttr[] = [
  { type: 'input', prop: 'payBankName', label: '付款银行', required: true, fprops: { placeholder: '如：中国工商银行成都分行' } },
  { type: 'input', prop: 'payAccountName', label: '付款账户名', required: true, fprops: { placeholder: '收款人姓名' } },
  { type: 'input', prop: 'payBankAccount', label: '付款账号', required: true, fprops: { placeholder: '银行卡号' } },
  {
    type: 'date',
    prop: 'payTime',
    label: '付款时间',
    required: true,
    fprops: { type: 'datetime', 'value-format': 'YYYY-MM-DD HH:mm:ss', placeholder: '选择付款时间' }
  },
  { type: 'textarea', prop: 'remark', label: '备注', fprops: { rows: 2, maxlength: 200 } }
]

const payRules = {
  payBankName: [{ required: true, message: '请输入付款银行', trigger: 'blur' }],
  payAccountName: [{ required: true, message: '请输入付款账户名', trigger: 'blur' }],
  payBankAccount: [{ required: true, message: '请输入付款账号', trigger: 'blur' }],
  payTime: [{ required: true, message: '请选择付款时间', trigger: 'change' }]
}

function openPay(row: PaymentRecord) {
  payingId.value = row.payOrderId
  dialogProps.title = `付款 - ${row.payOrderNumber}`
  dialogProps.formitemdata = payFormItems
  dialogProps.rules = payRules
  dialogRef.value?.open({
    payBankName: row.payBankName || '中国工商银行成都分行',
    payAccountName: row.payAccountName || row.driverName,
    payBankAccount: row.payBankAccount || '',
    payTime: row.payTime || nowText(),
    remark: row.remark || ''
  })
}

async function submitPay(data: Record<string, any>) {
  dialogProps.loading = true
  try {
    await payPayOrder(payingId.value, {
      payBankName: String(data.payBankName),
      payAccountName: String(data.payAccountName),
      payBankAccount: String(data.payBankAccount),
      payTime: String(data.payTime),
      remark: String(data.remark ?? '')
    })
    ElMessage.success('付款成功')
    dialogRef.value?.done()
    detailVisible.value = false
    await refresh()
  } catch (error) {
    ElMessage.error(error instanceof Error ? error.message : '付款失败')
  } finally {
    dialogProps.loading = false
  }
}

function openDetail(row: PaymentRecord) {
  current.value = row
  detailVisible.value = true
}

async function refresh() {
  stats.value = paymentStats()
  await listRef.value?.refresh()
}
</script>

<style scoped>
.payment-page {
  display: grid;
  gap: 8px;
  min-width: 0;
}
.payment-metrics {
  display: flex;
  gap: 24px;
  padding: 4px 8px;
}
.metric {
  display: flex;
  align-items: baseline;
  gap: 6px;
}
.metric b {
  font-size: 16px;
}
.payment-summary {
  display: flex;
  align-items: center;
  gap: 8px;
  padding: 6px 12px;
  font-size: 13px;
}
.row-actions {
  display: inline-flex;
  gap: 8px;
}
</style>
