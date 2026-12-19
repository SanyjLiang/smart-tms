<template>
  <ReportPage
    table-id="report-customer-receive"
    row-key="receiveOrderNumber"
    title="客户应收"
    :user-id="user.user?.id"
    :fields="fields"
    :columns="columns"
    :defaults="defaults"
    :load="load"
    :export-fn="exportData"
    export-name="客户应收.xlsx"
    description="查询待收款订单的应收、回款与余额，按账期和是否待核销筛选。"
  >
    <template #summary="{ rows }">
      <div class="report-summary">
        <span>应收合计 <b>{{ formatMoney(sumBy(rows as WaitReceiveOrderRow[], 'totalAmount')) }}</b></span>
        <span>已回款 <b>{{ formatMoney(sumBy(rows as WaitReceiveOrderRow[], 'verificationAmount')) }}</b></span>
        <span>应收余额 <b>{{ formatMoney(sumBy(rows as WaitReceiveOrderRow[], 'waitReceiveAmount')) }}</b></span>
      </div>
    </template>
    <template #cell="{ row, column }">
      <span v-if="moneyProps.includes(String(column.prop))">{{
        formatMoney(row[column.prop])
      }}</span>
      <span v-else-if="column.prop === 'overdueDays'">
        <el-tag v-if="Number(row.overdueDays) > 0" type="danger" effect="plain" size="small">
          逾期 {{ row.overdueDays }} 天
        </el-tag>
        <span v-else>未逾期</span>
      </span>
      <template v-else>{{ row[column.prop] ?? '—' }}</template>
    </template>
  </ReportPage>
</template>

<script setup lang="ts">
import ReportPage from './components/ReportPage.vue'
import type { ListColumn, ListQuery } from '@/components/listpage/type'
import type { MyFormItemAttr } from '@/components/myform/type'
import type { WaitReceiveOrderQuery, WaitReceiveOrderRow } from '@/apis/report/type'
import { exportWaitReceiveOrders, listWaitReceiveOrders } from '@/apis/report'
import { useUserStore } from '@/stores/user'
import { formatMoney, sumBy } from '@/utils/money'
import { currentMonthRange } from '@/utils/period'
import { dateOnly } from './shared'

/** 客户应收：待收款订单列表。 */

const user = useUserStore()
const moneyProps = ['totalAmount', 'verificationAmount', 'waitReceiveAmount']

const fields: MyFormItemAttr[] = [
  {
    type: 'input',
    prop: 'keyWords',
    label: '关键字',
    fprops: { placeholder: '货主 / 收款单号', clearable: true }
  },
  {
    type: 'date',
    prop: 'dateRange',
    label: '账期',
    fprops: {
      type: 'daterange',
      'value-format': 'YYYY-MM-DD',
      'start-placeholder': '开始日期',
      'end-placeholder': '结束日期',
      style: 'width:260px'
    }
  },
  {
    type: 'select',
    prop: 'existWaitVerificationFlag',
    label: '待核销',
    fprops: {
      placeholder: '全部',
      clearable: true,
      options: [
        { value: 'true', label: '存在待核销' },
        { value: 'false', label: '无待核销' }
      ],
      style: 'width:140px'
    }
  }
]

const columns: ListColumn[] = [
  { prop: 'receiveOrderNumber', label: '收款单号', width: '190', fixed: 'left' },
  { prop: 'consignor', label: '货主名称', 'min-width': 200 },
  { prop: 'managerName', label: '负责人', width: '100' },
  { prop: 'accountPeriodDate', label: '账期', width: '120' },
  { prop: 'overdueDays', label: '逾期天数', width: '130' },
  { prop: 'totalAmount', label: '应收合计', width: '120', align: 'right' },
  { prop: 'verificationAmount', label: '已回款', width: '120', align: 'right' },
  { prop: 'waitReceiveAmount', label: '应收余额', width: '120', align: 'right' }
]

const defaults = () => ({
  keyWords: '',
  dateRange: currentMonthRange() as string[],
  existWaitVerificationFlag: ''
})

let lastFilter: Omit<WaitReceiveOrderQuery, 'pageIndex' | 'pageSize'> = {}

const load = async (
  query: ListQuery<{ keyWords: string; dateRange: string[]; existWaitVerificationFlag: string }>
) => {
  const range = query.filters.dateRange ?? []
  const flag = query.filters.existWaitVerificationFlag
  lastFilter = {
    keyWords: String(query.filters.keyWords ?? '').trim() || undefined,
    startDate: dateOnly(range[0]),
    endDate: dateOnly(range[1]),
    existWaitVerificationFlag: flag === '' ? undefined : flag === 'true'
  }
  return listWaitReceiveOrders({
    ...lastFilter,
    pageIndex: query.pageIndex,
    pageSize: query.pageSize
  }) as Promise<{ rows: WaitReceiveOrderRow[]; total: number }>
}

const exportData = () => exportWaitReceiveOrders(lastFilter)
</script>

<style scoped>
.report-summary {
  display: flex;
  align-items: center;
  gap: 16px;
  flex-wrap: wrap;
  padding: 6px 12px;
  font-size: 13px;
}
.report-summary b {
  color: var(--el-color-primary);
}
</style>
