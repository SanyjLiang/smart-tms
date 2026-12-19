<template>
  <section class="capital-flow">
    <el-alert type="info" :closable="false" show-icon>
      <template #title>
        资金流水按应收核销、应付付款记录统计；业务日期与创建日期均可筛选，汇总金额随筛选条件变化。
      </template>
    </el-alert>
    <el-alert
      v-if="mock"
      type="warning"
      :closable="false"
      show-icon
      title="当前展示本地演示数据。联调时请在 .env.development.local 设置 VITE_USE_MOCK=false。"
    />

    <MySearch
      :model="draft"
      :items="fields"
      formtitle="资金流水"
      :formattr="{ 'label-suffix': ':', 'show-count': 3 }"
      @model-change="changeField"
      @do-search="submit"
      @reset="reset"
    />

    <div class="summary-cards">
      <article>
        <span>应收已核销</span>
        <b>{{ formatMoney(summary.receiveAmount) }}</b>
      </article>
      <article>
        <span>应付已核销</span>
        <b>{{ formatMoney(summary.payAmount) }}</b>
      </article>
    </div>

    <div class="toolbar">
      <StatusTabs :model-value="status" :options="tabs" @change="changeStatus" />
      <el-button @click="refresh">刷新</el-button>
    </div>

    <el-alert v-if="error" type="error" :closable="false" show-icon>
      <template #title>{{ error }} <el-button link type="primary" @click="refresh">重试</el-button></template>
    </el-alert>

    <MyTable
      v-loading="loading"
      :tabdata="page"
      :tabdatacolumns="columns"
      :istabpage="true"
      :hide-single-page="false"
      :tabattr="{ 'row-key': 'rowKey' }"
      @page-change="paginate"
    >
      <template #customercell="{ row, column }">
        <span v-if="column.prop === 'attachments'">
          <WaybillAttachmentList :attachments="row.attachments" />
        </span>
        <span v-else-if="moneyProps.includes(String(column.prop))">{{
          formatMoney(row[column.prop])
        }}</span>
        <template v-else>{{ row[column.prop] ?? '—' }}</template>
      </template>
      <template #empty>{{ error ? '数据未加载' : '暂无符合条件的流水' }}</template>
    </MyTable>
  </section>
</template>

<script setup lang="ts">
import { computed, onMounted, reactive } from 'vue'
import MySearch from '@/components/mysearch/MySearch.vue'
import MyTable from '@/components/mytable/MyTable.vue'
import StatusTabs from '@/components/listpage/StatusTabs.vue'
import WaybillAttachmentList from '@/views/waybill/WaybillAttachmentList.vue'
import type { ListColumn, ListQuery, StatusOption, StatusValue } from '@/components/listpage/type'
import type { MyFormItemAttr } from '@/components/myform/type'
import type {
  CapitalFlowQuery,
  CapitalFlowSummary,
  PayFlowRow,
  ReceiveFlowRow
} from '@/apis/report/type'
import { getCapitalFlowSummary, listPayFlow, listReceiveFlow } from '@/apis/report'
import { useTablePage } from '@/composables/useTablePage'
import { MOCK_BUSINESS_ENABLED } from '@/mocks'
import { formatMoney } from '@/utils/money'
import { currentMonthRange } from '@/utils/period'
import { dateOnly } from './shared'

/** 资金流水：应收核销流水和应付付款流水两个页签。 */

type FlowRow = ReceiveFlowRow & PayFlowRow

const mock = MOCK_BUSINESS_ENABLED
const summary = reactive<CapitalFlowSummary>({})
const moneyProps = ['verificationAmount', 'payAmount']

const tabs: StatusOption[] = [
  { value: 'receive', label: '应收流水' },
  { value: 'pay', label: '应付流水' }
]

const receiveColumns: ListColumn[] = [
  { prop: 'verificationTime', label: '核销日期', width: '120', fixed: 'left' },
  { prop: 'shortName', label: '货主简称', width: '140' },
  { prop: 'verificationAmount', label: '核销金额', width: '120', align: 'right' },
  { prop: 'sequenceCode', label: '流水单号', width: '160' },
  { prop: 'receiveOrderNumber', label: '收款单号', width: '170' },
  { prop: 'remark', label: '备注', 'min-width': 140 },
  { prop: 'attachments', label: '核销凭证', 'min-width': 180 },
  { prop: 'createUserName', label: '创建人', width: '100' },
  { prop: 'createTime', label: '创建时间', width: '170' }
]

const payColumns: ListColumn[] = [
  { prop: 'payTime', label: '付款时间', width: '170', fixed: 'left' },
  { prop: 'payAmount', label: '付款金额', width: '120', align: 'right' },
  { prop: 'sequenceCode', label: '流水单号', width: '160' },
  { prop: 'payOrderNumber', label: '付款单号', width: '170' },
  { prop: 'remark', label: '备注', 'min-width': 160 },
  { prop: 'attachments', label: '付款凭证', 'min-width': 180 },
  { prop: 'createUserName', label: '创建人', width: '100' },
  { prop: 'createTime', label: '创建时间', width: '170' }
]

const fields: MyFormItemAttr[] = [
  {
    type: 'date',
    prop: 'businessRange',
    label: '业务日期',
    fprops: {
      type: 'daterange',
      'value-format': 'YYYY-MM-DD',
      'start-placeholder': '开始日期',
      'end-placeholder': '结束日期',
      style: 'width:260px'
    }
  },
  {
    type: 'date',
    prop: 'createRange',
    label: '创建日期',
    fprops: {
      type: 'daterange',
      'value-format': 'YYYY-MM-DD',
      'start-placeholder': '开始日期',
      'end-placeholder': '结束日期',
      style: 'width:260px'
    }
  }
]

const defaults = () => ({
  businessRange: currentMonthRange() as string[],
  createRange: [] as string[]
})

function queryParams(filters: Record<string, any>): Omit<CapitalFlowQuery, 'pageIndex' | 'pageSize'> {
  const business = filters.businessRange ?? []
  const create = filters.createRange ?? []
  return {
    businessStartDate: dateOnly(business[0]),
    businessEndDate: dateOnly(business[1]),
    createStartDate: dateOnly(create[0]),
    createEndDate: dateOnly(create[1])
  }
}

async function load(query: ListQuery<Record<string, any>>) {
  const filter = queryParams(query.filters)
  const params = { ...filter, pageIndex: query.pageIndex, pageSize: query.pageSize }
  const flow =
    status.value === 'pay'
      ? await listPayFlow(params)
      : await listReceiveFlow(params)
  getCapitalFlowSummary(filter)
    .then((data) => Object.assign(summary, data))
    .catch(() => undefined)
  return { rows: flow.rows as FlowRow[], total: flow.total }
}

const {
  draft,
  status,
  page,
  loading,
  error,
  search,
  reset,
  refresh,
  paginate,
  setStatus
} = useTablePage<Record<string, any>, FlowRow>(defaults, load, true, 10, 'receive')

const columns = computed<ListColumn[]>(() =>
  status.value === 'pay' ? payColumns : receiveColumns
)

function changeField(key: string, value: unknown) {
  ;(draft.value as Record<string, unknown>)[key] = value
}

function submit() {
  return search()
}

function changeStatus(value: StatusValue) {
  if (value !== status.value) return setStatus(value)
}

onMounted(refresh)
</script>

<style scoped>
.capital-flow {
  display: grid;
  gap: 8px;
  min-width: 0;
}
.summary-cards {
  display: grid;
  grid-template-columns: repeat(auto-fit, minmax(220px, 1fr));
  gap: 12px;
}
.summary-cards article {
  display: flex;
  align-items: baseline;
  justify-content: space-between;
  gap: 12px;
  padding: 14px 18px;
  border: 1px solid var(--el-border-color-lighter);
  border-radius: 6px;
  background: var(--el-bg-color);
}
.summary-cards span {
  color: var(--el-text-color-secondary);
  font-size: 13px;
}
.summary-cards b {
  color: var(--el-color-primary);
  font-size: 20px;
}
.toolbar {
  display: flex;
  align-items: center;
  justify-content: space-between;
  gap: 8px;
  flex-wrap: wrap;
  padding: 8px 12px;
  background: var(--el-bg-color);
}
</style>
