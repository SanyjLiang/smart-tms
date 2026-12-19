<template>
  <section class="cost-review">
    <el-alert type="info" :closable="false" show-icon>
      <template #title>
        费用审核接收司机端（成员 7）提交的现金 / 油卡充值 / 油费 / ETC / 尿素单据。
        审核通过后：现金类自动生成「应付现金」待付款单，油卡充值类自动生成「应付油卡」待充值单。
      </template>
    </el-alert>
    <ListPage
      ref="listRef"
      table-id="finance-cost-review"
      row-key="applyId"
      title="费用审核"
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
          :disabled="!waiting(selected as CostApply[]).length"
          @click="openBatchAudit(selected as CostApply[], true)"
        >
          批量通过
        </el-button>
        <el-button
          type="danger"
          plain
          :disabled="!waiting(selected as CostApply[]).length"
          @click="openBatchAudit(selected as CostApply[], false)"
        >
          批量驳回
        </el-button>
        <el-text type="info" size="small">共 {{ waiting(selected as CostApply[]).length }} 条待审核可批量操作</el-text>
      </template>
      <template #cell="{ row, column }">
        <el-tag v-if="column.prop === 'moduleType'" effect="plain">{{ moduleTypeText(row.moduleType) }}</el-tag>
        <StatusTag
          v-else-if="column.prop === 'auditStatus'"
          :value="row.auditStatus"
          :options="AUDIT_OPTIONS"
        />
        <span v-else-if="column.prop === 'amount'">{{ formatMoney(row.amount) }}</span>
        <span v-else-if="column.prop === 'categoryName'">{{ row.categoryName || row.oilCardNo || '—' }}</span>
        <template v-else-if="column.prop === 'waybillNumber'">{{ row.waybillNumber || '暂无运单' }}</template>
        <span v-else-if="column.prop === '__ops__'" class="row-actions">
          <el-button link type="primary" @click="openDetail(row as CostApply)">查看</el-button>
          <el-button
            v-if="row.auditStatus === AUDIT_STATUS.WAIT"
            link
            type="success"
            @click="openAudit(row as CostApply, true)"
          >
            通过
          </el-button>
          <el-button
            v-if="row.auditStatus === AUDIT_STATUS.WAIT"
            link
            type="danger"
            @click="openAudit(row as CostApply, false)"
          >
            驳回
          </el-button>
        </span>
        <template v-else>{{ row[column.prop] ?? '—' }}</template>
      </template>
    </ListPage>

    <MyFormDialog ref="dialogRef" v-bind="dialogProps" @confirm="submitAudit" />

    <el-drawer v-model="detailVisible" title="费用单据详情" size="520px">
      <el-descriptions v-if="current" :column="1" border>
        <el-descriptions-item label="费用单号">{{ current.applyNo }}</el-descriptions-item>
        <el-descriptions-item label="单据类型">{{ moduleTypeText(current.moduleType) }}</el-descriptions-item>
        <el-descriptions-item label="运单号">{{ current.waybillNumber || '暂无运单' }}</el-descriptions-item>
        <el-descriptions-item label="司机 / 车辆">
          {{ current.driverName }} / {{ current.vehicleNumber }}
        </el-descriptions-item>
        <el-descriptions-item label="费用项">
          {{ current.categoryName || current.oilCardNo || '—' }}
        </el-descriptions-item>
        <el-descriptions-item label="金额">{{ formatMoney(current.amount) }} 元</el-descriptions-item>
        <el-descriptions-item label="提交人">{{ current.applyUserName }}</el-descriptions-item>
        <el-descriptions-item label="提交时间">{{ current.createTime }}</el-descriptions-item>
        <el-descriptions-item label="审核状态">
          <StatusTag :value="current.auditStatus" :options="AUDIT_OPTIONS" />
        </el-descriptions-item>
        <el-descriptions-item label="审核备注">{{ current.auditRemark || '—' }}</el-descriptions-item>
        <el-descriptions-item label="备注">{{ current.remark || '—' }}</el-descriptions-item>
      </el-descriptions>
      <template #footer>
        <el-button @click="detailVisible = false">关闭</el-button>
        <template v-if="current">
          <template v-if="current.auditStatus === AUDIT_STATUS.WAIT">
            <el-button type="danger" @click="openAudit(current, false)">驳回</el-button>
            <el-button type="success" @click="openAudit(current, true)">通过</el-button>
          </template>
        </template>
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
import { formatMoney } from '@/utils/money'
import {
  AUDIT_OPTIONS,
  AUDIT_STATUS,
  AUDIT_TABS,
  MODULE_TYPE_OPTIONS,
  moduleTypeText
} from '@/apis/finance/constants'
import { listCostApplies, reviewCostApply } from '@/apis/finance/store'
import type { CostApply } from '@/apis/finance/type'
import {
  categoryOptions,
  driverOptions,
  loadSelectionOptions,
  vehicleOptions
} from '@/apis/selection/options'

/**
 * 费用审核：接收移动端提交的费用上报 / 费用申请，审核通过后进入应付链路。
 * 联调口径见 `documents/07、页面开发/费用与财务模块/联调说明.md`。
 */

const user = useUserStore()
const listRef = ref<{ refresh: () => Promise<void> }>()
const current = ref<CostApply>()
const detailVisible = ref(false)
const auditIds = ref<string[]>([])
const dialogRef = ref<{ open: (data?: Record<string, any>) => Promise<void>; done: () => void }>()

const fields: MyFormItemAttr[] = [
  {
    type: 'input',
    prop: 'keyword',
    label: '关键字',
    fprops: { placeholder: '费用单号 / 司机 / 车牌 / 运单号', clearable: true }
  },
  {
    type: 'select',
    prop: 'moduleType',
    label: '单据类型',
    fprops: { placeholder: '全部类型', clearable: true, options: MODULE_TYPE_OPTIONS, style: 'width:150px' }
  },
  {
    type: 'select',
    prop: 'driverName',
    label: '司机',
    fprops: { placeholder: '全部司机', clearable: true, filterable: true, options: driverOptions, style: 'width:140px' }
  },
  {
    type: 'select',
    prop: 'vehicleNumber',
    label: '车辆',
    fprops: { placeholder: '全部车辆', clearable: true, filterable: true, options: vehicleOptions, style: 'width:140px' }
  },
  {
    type: 'select',
    prop: 'categoryName',
    label: '费用科目',
    fprops: { placeholder: '全部科目', clearable: true, filterable: true, options: categoryOptions, style: 'width:150px' }
  },
  {
    type: 'date',
    prop: 'dateRange',
    label: '提交时间',
    fprops: {
      type: 'daterange',
      'value-format': 'YYYY-MM-DD',
      'start-placeholder': '开始日期',
      'end-placeholder': '结束日期',
      style: 'width:260px'
    }
  }
]

const defaults = () => ({ keyword: '', moduleType: '', driverName: '', vehicleNumber: '', categoryName: '', dateRange: [] })

onMounted(() => {
  void loadSelectionOptions()
})

const columns: ListColumn[] = [
  { prop: 'applyNo', label: '费用单号', 'min-width': 180, fixed: 'left' },
  { prop: 'moduleType', label: '单据类型', width: '110' },
  { prop: 'waybillNumber', label: '运单号', 'min-width': 160 },
  { prop: 'driverName', label: '司机', width: '100' },
  { prop: 'vehicleNumber', label: '车牌号', width: '120' },
  { prop: 'categoryName', label: '费用项 / 油卡', 'min-width': 150 },
  { prop: 'amount', label: '金额(元)', width: '110', align: 'right' },
  { prop: 'applyUserName', label: '提交人', width: '100' },
  { prop: 'auditStatus', label: '审核状态', width: '110' },
  { prop: 'createTime', label: '提交时间', 'min-width': 170 },
  { prop: '__ops__', label: '操作', width: '160', fixed: 'right' }
]

const load = (query: ListQuery<Record<string, unknown>>) =>
  listCostApplies({
    filters: query.filters,
    status: query.status,
    pageIndex: query.pageIndex,
    pageSize: query.pageSize
  }) as Promise<{ rows: CostApply[]; total: number }>

function waiting(rows: CostApply[]) {
  return rows.filter((row) => row.auditStatus === AUDIT_STATUS.WAIT)
}

const dialogProps = reactive<MyFormDialogProps<Record<string, any>>>({
  title: '费用审核',
  width: '520px',
  columns: 1,
  submitText: '提交审核',
  data: {},
  formattr: { 'label-width': '96px' },
  formitemdata: [],
  rules: {}
})

const auditFormItems: MyFormItemAttr[] = [
  {
    type: 'textarea',
    prop: 'auditRemark',
    label: '审核备注',
    fprops: { rows: 3, maxlength: 200, 'show-word-limit': true, placeholder: '驳回时请填写原因' }
  }
]

function openAudit(row: CostApply, pass: boolean) {
  auditIds.value = [row.applyId]
  dialogProps.title = pass ? '审核通过' : '审核驳回'
  dialogProps.data = { auditRemark: pass ? '同意' : '' }
  dialogProps.formitemdata = auditFormItems
  dialogProps.submitText = pass ? '确认通过' : '确认驳回'
  dialogProps.danger = !pass
  dialogRef.value?.open({ auditRemark: pass ? '同意' : '' })
  auditPass.value = pass
}

function openBatchAudit(rows: CostApply[], pass: boolean) {
  const pending = waiting(rows)
  if (!pending.length) {
    ElMessage.warning('所选单据中没有待审核的记录')
    return
  }
  auditIds.value = pending.map((row) => row.applyId)
  dialogProps.title = pass ? `批量通过（${pending.length} 条）` : `批量驳回（${pending.length} 条）`
  dialogProps.data = { auditRemark: pass ? '批量审核通过' : '' }
  dialogProps.formitemdata = auditFormItems
  dialogProps.submitText = pass ? '确认通过' : '确认驳回'
  dialogProps.danger = !pass
  auditPass.value = pass
  dialogRef.value?.open({ auditRemark: pass ? '批量审核通过' : '' })
}

const auditPass = ref(true)

async function submitAudit(data: Record<string, any>) {
  const remark = String(data.auditRemark ?? '').trim()
  if (!auditPass.value && !remark) {
    ElMessage.error('驳回时请填写审核备注')
    return
  }
  dialogProps.loading = true
  try {
    const count = await reviewCostApply(auditIds.value, auditPass.value, remark)
    ElMessage.success(`已${auditPass.value ? '通过' : '驳回'} ${count} 条费用单据`)
    dialogRef.value?.done()
    detailVisible.value = false
    await listRef.value?.refresh()
  } catch (error) {
    ElMessage.error(error instanceof Error ? error.message : '审核失败')
  } finally {
    dialogProps.loading = false
  }
}

function openDetail(row: CostApply) {
  current.value = row
  detailVisible.value = true
}
</script>

<style scoped>
.cost-review {
  display: grid;
  gap: 8px;
  min-width: 0;
}
.row-actions {
  display: inline-flex;
  gap: 4px;
}
</style>
