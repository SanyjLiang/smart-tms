<template>
  <section class="pay-cash">
    <ListPage
      ref="listRef"
      table-id="finance-pay-order"
      row-key="payOrderId"
      title="应付现金"
      :user-id="user.user?.id"
      :fields="fields"
      :columns="columns"
      :tabs="PAY_STATUS_TABS"
      :defaults="defaults"
      :load="load"
      selectable
    >
      <template #actions="{ selected }">
        <el-button
          type="primary"
          :disabled="(selected as PayOrder[]).filter((row) => row.payStatus === PAY_STATUS.NO_PAY).length !== 1"
          @click="openPay((selected as PayOrder[]).find((row) => row.payStatus === PAY_STATUS.NO_PAY)!)"
        >
          付款
        </el-button>
        <el-button
          type="danger"
          plain
          :disabled="!(selected as PayOrder[]).length"
          @click="cancelRows((selected as PayOrder[]).map((row) => row.payOrderId))"
        >
          作废
        </el-button>
        <el-text type="info" size="small">付款后回写运单结算状态；已付款单据不可作废</el-text>
      </template>
      <template #summary="{ rows }">
        <div class="pay-summary">
          <el-text type="info">本页应付合计：</el-text>
          <b>{{ formatMoney(sumBy(rows as PayOrder[], 'payableTotalAmount')) }}</b>
          <el-text type="info">已付合计：</el-text>
          <b>{{ formatMoney(sumBy(rows as PayOrder[], 'paidTotalAmount')) }}</b>
          <el-text type="info">待付合计：</el-text>
          <b>
            {{
              formatMoney(
                (rows as PayOrder[])
                  .filter((row) => row.payStatus !== PAY_STATUS.PAID && row.payStatus !== PAY_STATUS.CANCEL)
                  .reduce((total, row) => total + row.payableTotalAmount - row.paidTotalAmount, 0)
              )
            }}
          </b>
        </div>
      </template>
      <template #cell="{ row, column }">
        <el-tag v-if="column.prop === 'payOrderType'" effect="plain">{{ payOrderTypeText(row.payOrderType) }}</el-tag>
        <StatusTag
          v-else-if="column.prop === 'payStatus'"
          :value="row.payStatus"
          :options="PAY_STATUS_OPTIONS"
        />
        <span v-else-if="column.prop === 'payableTotalAmount' || column.prop === 'paidTotalAmount'">
          {{ formatMoney(row[column.prop]) }}
        </span>
        <span v-else-if="column.prop === 'waybillNumber'">{{ row.waybillNumber || '—' }}</span>
        <span v-else-if="column.prop === '__ops__'" class="row-actions">
          <el-button link type="primary" @click="openDetail(row as PayOrder)">查看</el-button>
          <el-button
            v-if="row.payStatus === PAY_STATUS.NO_PAY"
            link
            type="success"
            @click="openPay(row as PayOrder)"
          >
            付款
          </el-button>
          <el-button
            v-if="row.payStatus !== PAY_STATUS.PAID && row.payStatus !== PAY_STATUS.CANCEL"
            link
            type="danger"
            @click="cancelRows([String(row.payOrderId)])"
          >
            作废
          </el-button>
        </span>
        <template v-else>{{ row[column.prop] ?? '—' }}</template>
      </template>
    </ListPage>

    <MyFormDialog ref="dialogRef" v-bind="dialogProps" @confirm="submitPay" />

    <el-drawer v-model="detailVisible" title="付款单详情" size="520px">
      <el-descriptions v-if="current" :column="1" border>
        <el-descriptions-item label="付款单号">{{ current.payOrderNumber }}</el-descriptions-item>
        <el-descriptions-item label="运单号">{{ current.waybillNumber || '—' }}</el-descriptions-item>
        <el-descriptions-item label="货主">{{ current.shipperName }}</el-descriptions-item>
        <el-descriptions-item label="司机 / 车辆">
          {{ current.driverName }} / {{ current.vehicleNumber }}
        </el-descriptions-item>
        <el-descriptions-item label="付款方式">{{ payOrderTypeText(current.payOrderType) }}</el-descriptions-item>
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
import { onMounted, reactive, ref } from 'vue'
import { ElMessage, ElMessageBox } from 'element-plus'
import ListPage from '@/components/listpage/ListPage.vue'
import StatusTag from '@/components/listpage/StatusTag.vue'
import MyFormDialog from '@/components/mydialog/MyFormDialog.vue'
import type { ListColumn, ListQuery } from '@/components/listpage/type'
import type { MyFormDialogProps } from '@/components/mydialog/type'
import type { MyFormItemAttr } from '@/components/myform/type'
import { useUserStore } from '@/stores/user'
import { formatMoney, sumBy } from '@/utils/money'
import {
  PAY_ORDER_TYPE_OPTIONS,
  PAY_STATUS,
  PAY_STATUS_OPTIONS,
  PAY_STATUS_TABS,
  payOrderTypeText
} from '@/apis/finance/constants'
import { cancelPayOrder, listPayOrders, payPayOrder } from '@/apis/finance/store'
import type { PayOrder } from '@/apis/finance/type'
import { driverOptions, loadSelectionOptions, shipperOptions } from '@/apis/selection/options'
import { nowText } from '@/utils/local-store'

/**
 * 应付现金（t_pay_order）
 * 数据来源：费用审核通过后的现金类单据 + 提交核算生成的应付单。
 */

const user = useUserStore()
const listRef = ref<{ refresh: () => Promise<void> }>()
const dialogRef = ref<{ open: (data?: Record<string, any>) => Promise<void>; done: () => void }>()
const current = ref<PayOrder>()
const detailVisible = ref(false)
const payingId = ref('')

const fields: MyFormItemAttr[] = [
  {
    type: 'input',
    prop: 'keyword',
    label: '关键字',
    fprops: { placeholder: '付款单号 / 运单号 / 司机 / 车牌 / 货主', clearable: true }
  },
  {
    type: 'select',
    prop: 'payOrderType',
    label: '付款方式',
    fprops: { placeholder: '全部', clearable: true, options: PAY_ORDER_TYPE_OPTIONS, style: 'width:140px' }
  },
  {
    type: 'select',
    prop: 'driverName',
    label: '司机',
    fprops: { placeholder: '全部司机', clearable: true, filterable: true, options: driverOptions, style: 'width:140px' }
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

const defaults = () => ({ keyword: '', payOrderType: '', driverName: '', shipperName: '', dateRange: [] })

onMounted(() => {
  void loadSelectionOptions()
})

const columns: ListColumn[] = [
  { prop: 'payOrderNumber', label: '付款单号', 'min-width': 180, fixed: 'left' },
  { prop: 'waybillNumber', label: '运单号', 'min-width': 170 },
  { prop: 'shipperName', label: '货主', 'min-width': 160 },
  { prop: 'driverName', label: '司机', width: '100' },
  { prop: 'vehicleNumber', label: '车牌号', width: '120' },
  { prop: 'payOrderType', label: '付款方式', width: '110' },
  { prop: 'payableTotalAmount', label: '应付金额', width: '120', align: 'right' },
  { prop: 'paidTotalAmount', label: '已付金额', width: '120', align: 'right' },
  { prop: 'payStatus', label: '付款状态', width: '110' },
  { prop: 'createTime', label: '创建时间', 'min-width': 170 },
  { prop: '__ops__', label: '操作', width: '150', fixed: 'right' }
]

const load = (query: ListQuery<Record<string, unknown>>) =>
  listPayOrders({
    filters: query.filters,
    status: query.status,
    pageIndex: query.pageIndex,
    pageSize: query.pageSize
  }) as Promise<{ rows: PayOrder[]; total: number }>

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

function openPay(row: PayOrder) {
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
    await listRef.value?.refresh()
  } catch (error) {
    ElMessage.error(error instanceof Error ? error.message : '付款失败')
  } finally {
    dialogProps.loading = false
  }
}

async function cancelRows(ids: string[]) {
  if (!ids.length) return
  try {
    await ElMessageBox.confirm(`确认作废选中的 ${ids.length} 张付款单？`, '提示', {
      confirmButtonText: '确认作废',
      cancelButtonText: '取消',
      type: 'warning'
    })
  } catch {
    return
  }
  try {
    for (const id of ids) await cancelPayOrder(id)
    ElMessage.success('作废成功')
    await listRef.value?.refresh()
  } catch (error) {
    ElMessage.error(error instanceof Error ? error.message : '作废失败')
  }
}

function openDetail(row: PayOrder) {
  current.value = row
  detailVisible.value = true
}
</script>

<style scoped>
.pay-cash {
  display: grid;
  gap: 8px;
  min-width: 0;
}
.row-actions {
  display: inline-flex;
  gap: 4px;
}
.pay-summary {
  display: flex;
  align-items: center;
  gap: 8px;
  padding: 6px 12px;
  font-size: 13px;
}
</style>
