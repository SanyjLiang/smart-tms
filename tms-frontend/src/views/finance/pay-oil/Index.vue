<template>
  <section class="pay-oil">
    <ListPage
      ref="listRef"
      table-id="finance-oil-recharge"
      row-key="rechargeApplyId"
      title="应付油卡"
      :user-id="user.user?.id"
      :fields="fields"
      :columns="columns"
      :tabs="AUDIT_TABS"
      :defaults="defaults"
      :load="load"
      selectable
    >
      <template #actions="{ selected }">
        <el-button
          type="success"
          plain
          :disabled="!(selected as RechargeApply[]).some((row) => row.auditStatus === AUDIT_STATUS.WAIT)"
          @click="openAudit((selected as RechargeApply[]).find((row) => row.auditStatus === AUDIT_STATUS.WAIT)!, true)"
        >
          审核通过
        </el-button>
        <el-button
          type="danger"
          plain
          :disabled="!(selected as RechargeApply[]).some((row) => row.auditStatus === AUDIT_STATUS.WAIT)"
          @click="openAudit((selected as RechargeApply[]).find((row) => row.auditStatus === AUDIT_STATUS.WAIT)!, false)"
        >
          驳回
        </el-button>
        <el-text type="info" size="small">
          油卡充值由司机端提交，审核通过后执行充值；充值接口对齐 platform `/waybill/oil-card-recharge`
        </el-text>
      </template>
      <template #summary="{ rows }">
        <div class="oil-summary">
          <el-text type="info">本页申请充值合计：</el-text>
          <b>{{ formatMoney(sumBy(rows as RechargeApply[], 'amount')) }}</b>
          <el-text type="info">已充值金额：</el-text>
          <b>
            {{
              formatMoney(
                (rows as RechargeApply[])
                  .filter((row) => row.rechargeFlag === RECHARGE_FLAG.YES)
                  .reduce((total, row) => total + row.amount, 0)
              )
            }}
          </b>
        </div>
      </template>
      <template #cell="{ row, column }">
        <StatusTag
          v-if="column.prop === 'auditStatus'"
          :value="row.auditStatus"
          :options="AUDIT_OPTIONS"
        />
        <StatusTag
          v-else-if="column.prop === 'rechargeFlag'"
          :value="row.rechargeFlag"
          :options="RECHARGE_OPTIONS"
        />
        <span v-else-if="column.prop === 'amount'">{{ formatMoney(row.amount) }}</span>
        <span v-else-if="column.prop === 'waybillNumber'">{{ row.waybillNumber || '—' }}</span>
        <span v-else-if="column.prop === '__ops__'" class="row-actions">
          <el-button link type="primary" @click="openDetail(row as RechargeApply)">查看</el-button>
          <el-button
            v-if="row.auditStatus === AUDIT_STATUS.WAIT"
            link
            type="success"
            @click="openAudit(row as RechargeApply, true)"
          >
            通过
          </el-button>
          <el-button
            v-if="row.auditStatus === AUDIT_STATUS.WAIT"
            link
            type="danger"
            @click="openAudit(row as RechargeApply, false)"
          >
            驳回
          </el-button>
          <el-button
            v-if="row.auditStatus === AUDIT_STATUS.PASS && row.rechargeFlag === RECHARGE_FLAG.NO"
            link
            type="warning"
            @click="openRecharge(row as RechargeApply)"
          >
            充值
          </el-button>
        </span>
        <template v-else>{{ row[column.prop] ?? '—' }}</template>
      </template>
    </ListPage>

    <MyFormDialog ref="auditDialogRef" v-bind="auditDialogProps" @confirm="submitAudit" />
    <MyFormDialog ref="rechargeDialogRef" v-bind="rechargeDialogProps" @confirm="submitRecharge" />

    <el-drawer v-model="detailVisible" title="油卡充值申请详情" size="520px">
      <el-descriptions v-if="current" :column="1" border>
        <el-descriptions-item label="充值单号">{{ current.rechargeApplyNo }}</el-descriptions-item>
        <el-descriptions-item label="运单号">{{ current.waybillNumber || '—' }}</el-descriptions-item>
        <el-descriptions-item label="油卡号">{{ current.oilCardNo }}</el-descriptions-item>
        <el-descriptions-item label="司机 / 车辆">
          {{ current.driverName }} / {{ current.vehicleNumber }}
        </el-descriptions-item>
        <el-descriptions-item label="申请金额">{{ formatMoney(current.amount) }} 元</el-descriptions-item>
        <el-descriptions-item label="审核状态">
          <StatusTag :value="current.auditStatus" :options="AUDIT_OPTIONS" />
        </el-descriptions-item>
        <el-descriptions-item label="审核备注">{{ current.auditRemark || '—' }}</el-descriptions-item>
        <el-descriptions-item label="充值状态">
          <StatusTag :value="current.rechargeFlag" :options="RECHARGE_OPTIONS" />
        </el-descriptions-item>
        <el-descriptions-item label="充值时间">{{ current.rechargeTime || '—' }}</el-descriptions-item>
        <el-descriptions-item label="充值凭证">{{ current.rechargeAttachment || '—' }}</el-descriptions-item>
        <el-descriptions-item label="备注">{{ current.remark || '—' }}</el-descriptions-item>
        <el-descriptions-item label="申请时间">{{ current.createTime }}</el-descriptions-item>
      </el-descriptions>
      <template #footer>
        <el-button @click="detailVisible = false">关闭</el-button>
        <el-button
          v-if="current && current.auditStatus === AUDIT_STATUS.PASS && current.rechargeFlag === RECHARGE_FLAG.NO"
          type="primary"
          @click="openRecharge(current)"
        >
          充值
        </el-button>
      </template>
    </el-drawer>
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
import { formatMoney, sumBy } from '@/utils/money'
import { FINANCE_API_ENABLED, submitOilCardRecharge } from '@/apis/finance/api'
import {
  AUDIT_OPTIONS,
  AUDIT_STATUS,
  AUDIT_TABS,
  RECHARGE_FLAG,
  RECHARGE_OPTIONS
} from '@/apis/finance/constants'
import {
  listRechargeApplies,
  rechargeOilCard,
  reviewRechargeApply
} from '@/apis/finance/store'
import type { RechargeApply } from '@/apis/finance/type'
import { loadSelectionOptions, oilCardOptions } from '@/apis/selection/options'

/**
 * 应付油卡：油卡充值申请审核 + 充值
 * 联调接口：`POST /waybill/oil-card-recharge`（platform），开启 VITE_FINANCE_API 后走真实接口。
 */

const user = useUserStore()
const listRef = ref<{ refresh: () => Promise<void> }>()
const auditDialogRef = ref<{ open: (data?: Record<string, any>) => Promise<void>; done: () => void }>()
const rechargeDialogRef = ref<{ open: (data?: Record<string, any>) => Promise<void>; done: () => void }>()
const current = ref<RechargeApply>()
const detailVisible = ref(false)
const auditId = ref('')
const rechargeId = ref('')

const fields: MyFormItemAttr[] = [
  {
    type: 'input',
    prop: 'keyword',
    label: '关键字',
    fprops: { placeholder: '充值单号 / 油卡号 / 司机 / 车牌', clearable: true }
  },
  {
    type: 'select',
    prop: 'rechargeFlag',
    label: '充值状态',
    fprops: { placeholder: '全部', clearable: true, options: RECHARGE_OPTIONS, style: 'width:140px' }
  },
  {
    type: 'select',
    prop: 'oilCardNo',
    label: '油卡',
    fprops: { placeholder: '全部油卡', clearable: true, filterable: true, options: oilCardOptions, style: 'width:170px' }
  },
  {
    type: 'date',
    prop: 'dateRange',
    label: '申请时间',
    fprops: {
      type: 'daterange',
      'value-format': 'YYYY-MM-DD',
      'start-placeholder': '开始日期',
      'end-placeholder': '结束日期',
      style: 'width:260px'
    }
  }
]

const defaults = () => ({ keyword: '', rechargeFlag: '', oilCardNo: '', dateRange: [] })

onMounted(() => {
  void loadSelectionOptions()
})

const columns: ListColumn[] = [
  { prop: 'rechargeApplyNo', label: '充值单号', 'min-width': 180, fixed: 'left' },
  { prop: 'waybillNumber', label: '运单号', 'min-width': 170 },
  { prop: 'oilCardNo', label: '油卡号', 'min-width': 140 },
  { prop: 'driverName', label: '司机', width: '100' },
  { prop: 'vehicleNumber', label: '车牌号', width: '120' },
  { prop: 'amount', label: '申请金额', width: '110', align: 'right' },
  { prop: 'auditStatus', label: '审核状态', width: '110' },
  { prop: 'rechargeFlag', label: '充值状态', width: '110' },
  { prop: 'createTime', label: '申请时间', 'min-width': 170 },
  { prop: '__ops__', label: '操作', width: '190', fixed: 'right' }
]

const load = (query: ListQuery<Record<string, unknown>>) =>
  listRechargeApplies({
    filters: query.filters,
    status: query.status,
    pageIndex: query.pageIndex,
    pageSize: query.pageSize
  }) as Promise<{ rows: RechargeApply[]; total: number }>

const auditDialogProps = reactive<MyFormDialogProps<Record<string, any>>>({
  title: '油卡充值审核',
  width: '520px',
  columns: 1,
  submitText: '确认',
  data: {},
  formattr: { 'label-width': '96px' },
  formitemdata: [],
  rules: {}
})

const rechargeDialogProps = reactive<MyFormDialogProps<Record<string, any>>>({
  title: '油卡充值',
  width: '520px',
  columns: 1,
  submitText: '确认充值',
  data: {},
  formattr: { 'label-width': '96px' },
  formitemdata: [],
  rules: {}
})

const auditFormItems: MyFormItemAttr[] = [
  { type: 'textarea', prop: 'auditRemark', label: '审核备注', fprops: { rows: 3, maxlength: 200, 'show-word-limit': true, placeholder: '驳回时请填写原因' } }
]

const rechargeFormItems: MyFormItemAttr[] = [
  { type: 'number', prop: 'amount', label: '充值金额', required: true, fprops: { min: 0.01, precision: 2, step: 100 } },
  { type: 'input', prop: 'rechargeAttachment', label: '充值凭证', required: true, fprops: { placeholder: '上传接口就绪前先填写凭证文件名' } },
  { type: 'textarea', prop: 'remark', label: '备注', fprops: { rows: 2, maxlength: 200 } }
]

const rechargeRules = {
  amount: [{ required: true, message: '请输入充值金额', trigger: 'blur' }],
  rechargeAttachment: [{ required: true, message: '请填写充值凭证', trigger: 'blur' }]
}

const auditPass = ref(true)

function openAudit(row: RechargeApply, pass: boolean) {
  auditId.value = row.rechargeApplyId
  auditPass.value = pass
  auditDialogProps.title = pass ? '审核通过' : '审核驳回'
  auditDialogProps.formitemdata = auditFormItems
  auditDialogProps.submitText = pass ? '确认通过' : '确认驳回'
  auditDialogProps.danger = !pass
  auditDialogRef.value?.open({ auditRemark: pass ? '同意充值' : '' })
}

async function submitAudit(data: Record<string, any>) {
  const remark = String(data.auditRemark ?? '').trim()
  if (!auditPass.value && !remark) {
    ElMessage.error('驳回时请填写审核备注')
    return
  }
  auditDialogProps.loading = true
  try {
    await reviewRechargeApply(auditId.value, auditPass.value, remark)
    ElMessage.success(auditPass.value ? '审核通过' : '已驳回')
    auditDialogRef.value?.done()
    detailVisible.value = false
    await listRef.value?.refresh()
  } catch (error) {
    ElMessage.error(error instanceof Error ? error.message : '审核失败')
  } finally {
    auditDialogProps.loading = false
  }
}

function openRecharge(row: RechargeApply) {
  rechargeId.value = row.rechargeApplyId
  rechargeDialogProps.title = `油卡充值 - ${row.oilCardNo}`
  rechargeDialogProps.formitemdata = rechargeFormItems
  rechargeDialogProps.rules = rechargeRules
  rechargeDialogRef.value?.open({
    amount: row.amount,
    rechargeAttachment: row.rechargeAttachment || '',
    remark: row.remark || ''
  })
}

async function submitRecharge(data: Record<string, any>) {
  rechargeDialogProps.loading = true
  try {
    if (FINANCE_API_ENABLED) {
      const row = (await listRechargeApplies({ filters: {}, pageIndex: 1, pageSize: 1000 })).rows.find(
        (item) => item.rechargeApplyId === rechargeId.value
      )
      await submitOilCardRecharge({
        waybillNumber: row?.waybillNumber,
        oilCardId: row?.oilCardId || row?.oilCardNo || '',
        amount: String(data.amount),
        attachment: String(data.rechargeAttachment),
        remark: String(data.remark ?? '')
      })
    }
    await rechargeOilCard(rechargeId.value, {
      amount: Number(data.amount),
      rechargeAttachment: String(data.rechargeAttachment),
      remark: String(data.remark ?? '')
    })
    ElMessage.success('充值成功')
    rechargeDialogRef.value?.done()
    detailVisible.value = false
    await listRef.value?.refresh()
  } catch (error) {
    ElMessage.error(error instanceof Error ? error.message : '充值失败')
  } finally {
    rechargeDialogProps.loading = false
  }
}

function openDetail(row: RechargeApply) {
  current.value = row
  detailVisible.value = true
}
</script>

<style scoped>
.pay-oil {
  display: grid;
  gap: 8px;
  min-width: 0;
}
.row-actions {
  display: inline-flex;
  gap: 4px;
}
.oil-summary {
  display: flex;
  align-items: center;
  gap: 8px;
  padding: 6px 12px;
  font-size: 13px;
}
</style>
