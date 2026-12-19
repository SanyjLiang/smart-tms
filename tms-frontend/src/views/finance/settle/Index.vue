<template>
  <section class="settle">
    <el-alert v-if="pendingCount" type="warning" :closable="false" show-icon>
      <template #title>还有 {{ pendingCount }} 个运输完成的运单未提交财务核算！</template>
    </el-alert>
    <ListPage
      ref="listRef"
      table-id="finance-waybill-settle"
      row-key="waybillId"
      title="提交核算"
      :user-id="user.user?.id"
      :fields="fields"
      :columns="columns"
      :tabs="SETTLE_STATUS_TABS"
      :defaults="defaults"
      :load="load"
    >
      <template #actions>
        <el-text type="info" size="small">提交核算后生成待付款的应付现金单，可在「财务应付 → 应付现金」继续付款</el-text>
      </template>
      <template #cell="{ row, column }">
        <StatusTag
          v-if="column.prop === 'settleStatus'"
          :value="row.settleStatus"
          :options="SETTLE_STATUS_OPTIONS"
        />
        <span v-else-if="column.prop === 'payableAmount' || column.prop === 'paidAmount'">
          {{ formatMoney(row[column.prop]) }}
        </span>
        <span v-else-if="column.prop === '__ops__'" class="row-actions">
          <el-button
            v-if="row.settleStatus === SETTLE_STATUS.UNSUBMITTED"
            link
            type="primary"
            @click="openSettle(row as WaybillSettleRow)"
          >
            提交核算
          </el-button>
          <el-text v-else type="info" size="small">{{ settleStatusText(row.settleStatus) }}</el-text>
        </span>
        <template v-else>{{ row[column.prop] ?? '—' }}</template>
      </template>
    </ListPage>

    <MyFormDialog ref="dialogRef" v-bind="dialogProps" @confirm="submit" />
  </section>
</template>

<script setup lang="ts">
import { onMounted, reactive, ref } from 'vue'
import { ElMessage } from 'element-plus'
import ListPage from '@/components/listpage/ListPage.vue'
import StatusTag from '@/components/listpage/StatusTag.vue'
import MyFormDialog from '@/components/mydialog/MyFormDialog.vue'
import type { ListColumn, ListQuery } from '@/components/listpage/type'
import type { MyFormDialogProps } from '@/components/mydialog/type'
import type { MyFormItemAttr } from '@/components/myform/type'
import { useUserStore } from '@/stores/user'
import { formatMoney } from '@/utils/money'
import { currentMonthRange } from '@/utils/period'
import { FINANCE_API_ENABLED, submitPayableSettle } from '@/apis/finance/api'
import {
  PAY_ORDER_TYPE,
  PAY_ORDER_TYPE_OPTIONS,
  SETTLE_STATUS,
  SETTLE_STATUS_OPTIONS,
  SETTLE_STATUS_TABS,
  settleStatusText
} from '@/apis/finance/constants'
import { listSettleWaybills, settleWaybill } from '@/apis/finance/store'
import type { WaybillSettleRow } from '@/apis/finance/type'
import { driverOptions, loadSelectionOptions, shipperOptions } from '@/apis/selection/options'

/**
 * 提交核算：运输完成的运单提交应付核算，生成应付现金单。
 * 联调接口：`POST /waybill/payable-settle`（platform），开启 VITE_FINANCE_API 后走真实接口。
 */

const user = useUserStore()
const listRef = ref<{ refresh: () => Promise<void> }>()
const dialogRef = ref<{ open: (data?: Record<string, any>) => Promise<void>; done: () => void }>()
const pendingCount = ref(0)
const settlingId = ref('')

const fields: MyFormItemAttr[] = [
  {
    type: 'input',
    prop: 'keyword',
    label: '关键字',
    fprops: { placeholder: '运单号 / 货主 / 司机 / 车牌', clearable: true }
  },
  {
    type: 'select',
    prop: 'shipperName',
    label: '货主',
    fprops: { placeholder: '全部货主', clearable: true, filterable: true, options: shipperOptions, style: 'width:180px' }
  },
  {
    type: 'select',
    prop: 'driverName',
    label: '司机',
    fprops: { placeholder: '全部司机', clearable: true, filterable: true, options: driverOptions, style: 'width:140px' }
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

const defaults = () => ({ keyword: '', shipperName: '', driverName: '', dateRange: currentMonthRange() as string[] })

onMounted(() => {
  void loadSelectionOptions()
})

const columns: ListColumn[] = [
  { prop: 'waybillNumber', label: '运单号', 'min-width': 180, fixed: 'left' },
  { prop: 'shipperName', label: '货主', 'min-width': 160 },
  { prop: 'driverName', label: '司机', width: '100' },
  { prop: 'vehicleNumber', label: '车牌号', width: '120' },
  { prop: 'payableAmount', label: '应付金额', width: '120', align: 'right' },
  { prop: 'paidAmount', label: '已付金额', width: '120', align: 'right' },
  { prop: 'settleStatus', label: '核算状态', width: '110' },
  { prop: 'settleTime', label: '提交时间', 'min-width': 170 },
  { prop: 'createTime', label: '创建时间', 'min-width': 170 },
  { prop: '__ops__', label: '操作', width: '130', fixed: 'right' }
]

const load = (query: ListQuery<Record<string, unknown>>) =>
  listSettleWaybills({
    filters: query.filters,
    status: query.status,
    pageIndex: query.pageIndex,
    pageSize: query.pageSize
  }) as Promise<{ rows: WaybillSettleRow[]; total: number }>

async function loadPendingCount() {
  const result = await listSettleWaybills({ filters: {}, status: SETTLE_STATUS.UNSUBMITTED, pageIndex: 1, pageSize: 999 })
  pendingCount.value = result.total
}

onMounted(loadPendingCount)

const dialogProps = reactive<MyFormDialogProps<Record<string, any>>>({
  title: '提交核算',
  width: '520px',
  columns: 1,
  submitText: '确认提交',
  data: {},
  formattr: { 'label-width': '100px' },
  formitemdata: [],
  rules: {}
})

const formItems: MyFormItemAttr[] = [
  {
    type: 'select',
    prop: 'payOrderType',
    label: '付款方式',
    required: true,
    fprops: { options: PAY_ORDER_TYPE_OPTIONS, placeholder: '请选择付款方式' }
  },
  {
    type: 'input',
    prop: 'bankName',
    label: '收款银行',
    hidden: (model) => Number(model.payOrderType) !== PAY_ORDER_TYPE.CASH,
    fprops: { placeholder: '如：中国工商银行成都分行' }
  },
  {
    type: 'input',
    prop: 'oilCardId',
    label: '油卡',
    hidden: (model) => Number(model.payOrderType) !== PAY_ORDER_TYPE.OIL_CARD,
    fprops: { placeholder: '油卡号 / 油卡ID' }
  },
  { type: 'textarea', prop: 'remark', label: '备注', fprops: { rows: 2, maxlength: 200 } }
]

const rules = {
  payOrderType: [{ required: true, message: '请选择付款方式', trigger: 'change' }]
}

function openSettle(row: WaybillSettleRow) {
  settlingId.value = row.waybillId
  dialogProps.title = `提交核算 - ${row.waybillNumber}`
  dialogProps.formitemdata = formItems
  dialogProps.rules = rules
  dialogRef.value?.open({
    payOrderType: PAY_ORDER_TYPE.CASH,
    bankName: '',
    oilCardId: '',
    remark: ''
  })
}

async function submit(data: Record<string, any>) {
  dialogProps.loading = true
  try {
    const row = (await listSettleWaybills({ filters: {}, pageIndex: 1, pageSize: 999 })).rows.find(
      (item) => item.waybillId === settlingId.value
    )
    if (!row) throw new Error('运单不存在')
    if (FINANCE_API_ENABLED) {
      await submitPayableSettle({
        payOrderType: Number(data.payOrderType),
        waybillNumber: row.waybillNumber,
        bankId: data.bankName ? String(data.bankName) : undefined,
        oilCardId: data.oilCardId ? String(data.oilCardId) : undefined,
        remark: data.remark ? String(data.remark) : undefined
      })
    }
    await settleWaybill(row.waybillId, {
      payOrderType: Number(data.payOrderType),
      bankName: String(data.bankName ?? ''),
      oilCardId: String(data.oilCardId ?? ''),
      remark: String(data.remark ?? '')
    })
    ElMessage.success('提交核算成功，已生成应付现金单')
    dialogRef.value?.done()
    await listRef.value?.refresh()
    await loadPendingCount()
  } catch (error) {
    ElMessage.error(error instanceof Error ? error.message : '提交核算失败')
  } finally {
    dialogProps.loading = false
  }
}
</script>

<style scoped>
.settle {
  display: grid;
  gap: 8px;
  min-width: 0;
}
.row-actions {
  display: inline-flex;
  gap: 4px;
}
</style>
