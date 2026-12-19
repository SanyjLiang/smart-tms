<template>
  <ReportPage
    table-id="report-customer-service-cost"
    row-key="employeeName"
    title="客服成本"
    :user-id="user.user?.id"
    :fields="fields"
    :columns="columns"
    :defaults="defaults"
    :load="load"
    :export-fn="exportData"
    export-name="客服成本明细表.xlsx"
    description="按客服人员统计当月收款、应付、工资、车费、税费、费用支出和利润。"
  >
    <template #summary="{ rows }">
      <div class="report-summary">
        <span>收款金额 <b>{{ formatMoney(sumBy(rows as CustomerServiceCostRow[], 'receiveAmount')) }}</b></span>
        <span>应付金额 <b>{{ formatMoney(sumBy(rows as CustomerServiceCostRow[], 'payableAmount')) }}</b></span>
        <span>利润 <b>{{ formatMoney(sumBy(rows as CustomerServiceCostRow[], 'profitAmount')) }}</b></span>
      </div>
    </template>
    <template #cell="{ row, column }">
      <span v-if="moneyProps.includes(String(column.prop))">{{
        formatMoney(row[column.prop])
      }}</span>
      <span v-else-if="column.prop === 'profitRate'">{{ formatPercent(row.profitRate) }}</span>
      <template v-else>{{ row[column.prop] ?? '—' }}</template>
    </template>
  </ReportPage>
</template>

<script setup lang="ts">
import ReportPage from './components/ReportPage.vue'
import type { ListColumn, ListQuery } from '@/components/listpage/type'
import type { MyFormItemAttr } from '@/components/myform/type'
import type { CustomerServiceCostQuery, CustomerServiceCostRow } from '@/apis/report/type'
import { exportCustomerServiceCost, listCustomerServiceCost } from '@/apis/report'
import { useUserStore } from '@/stores/user'
import { formatMoney, formatPercent, sumBy } from '@/utils/money'
import { currentMonthText } from '@/utils/period'
import { monthFirst } from './shared'

/** 客服成本：按客服人员汇总当月成本。 */

const user = useUserStore()
const moneyProps = [
  'receiveAmount',
  'payableAmount',
  'salaryAmount',
  'carCostAmount',
  'taxAmount',
  'expenseAmount',
  'profitAmount'
]

const fields: MyFormItemAttr[] = [
  {
    type: 'date',
    prop: 'month',
    label: '查询月份',
    required: true,
    fprops: {
      type: 'month',
      'value-format': 'YYYY-MM',
      placeholder: '选择月份',
      style: 'width:160px'
    }
  }
]

const columns: ListColumn[] = [
  { prop: 'employeeName', label: '员工姓名', width: '140', fixed: 'left' },
  { prop: 'receiveAmount', label: '收款金额', width: '130', align: 'right' },
  { prop: 'payableAmount', label: '应付金额', width: '130', align: 'right' },
  { prop: 'salaryAmount', label: '工资', width: '120', align: 'right' },
  { prop: 'carCostAmount', label: '车费', width: '120', align: 'right' },
  { prop: 'taxAmount', label: '税费', width: '120', align: 'right' },
  { prop: 'expenseAmount', label: '费用支出', width: '120', align: 'right' },
  { prop: 'profitAmount', label: '利润', width: '130', align: 'right' },
  { prop: 'profitRate', label: '利润率', width: '110', align: 'right' }
]

const defaults = () => ({ month: currentMonthText() })

let lastFilter: Omit<CustomerServiceCostQuery, 'pageIndex' | 'pageSize'> = {
  date: monthFirst(currentMonthText())!
}

const load = async (query: ListQuery<{ month: string }>) => {
  lastFilter = {
    date: monthFirst(query.filters.month) ?? monthFirst(currentMonthText())!
  }
  return listCustomerServiceCost({
    ...lastFilter,
    pageIndex: query.pageIndex,
    pageSize: query.pageSize
  }) as Promise<{ rows: CustomerServiceCostRow[]; total: number }>
}

const exportData = () => exportCustomerServiceCost(lastFilter)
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
