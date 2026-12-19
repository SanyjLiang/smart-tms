<template>
  <ReportPage
    table-id="report-customer-orders"
    row-key="key"
    title="客户下单"
    :user-id="user.user?.id"
    :fields="fields"
    :columns="columns"
    :tabs="STATISTIC_TABS"
    :defaults="defaults"
    :load="load"
    :export-fn="exportData"
    export-name="客户下单统计.xlsx"
    description="按客户统计全年 12 个月的订单量或运单量，支持按客户名称筛选；底部分页合计展示筛选范围内全部客户。"
  >
    <template #summary="{ rows }">
      <div class="report-summary">
        <el-text type="info">当前页合计：</el-text>
        <b>{{ sumBy(rows as OrderMatrixRow[], 'total') }}</b>
        <template v-if="totalMonths.length">
          <el-divider direction="vertical" />
          <el-text type="info">全部客户：</el-text>
          <el-tag
            v-for="item in totalMonths"
            :key="item.month"
            size="small"
            type="info"
            effect="plain"
          >
            {{ item.month.slice(5) }}月 {{ item.count }}
          </el-tag>
          <b>全年 {{ sumBy(totalMonths, 'count') }}</b>
        </template>
      </div>
    </template>
    <template #cell="{ row, column }">
      <span v-if="String(column.prop).startsWith('month')">{{ row[column.prop] ?? 0 }}</span>
      <span v-else-if="column.prop === 'total'"><b>{{ row.total ?? 0 }}</b></span>
      <template v-else>{{ row[column.prop] ?? '—' }}</template>
    </template>
  </ReportPage>
</template>

<script setup lang="ts">
import { computed, ref } from 'vue'
import ReportPage from './components/ReportPage.vue'
import type { ListColumn, ListQuery } from '@/components/listpage/type'
import type { MyFormItemAttr } from '@/components/myform/type'
import type { CustomerOrderQuery, CustomerOrderRow, MonthlyCount } from '@/apis/report/type'
import { exportCustomerOrders, listCustomerOrders } from '@/apis/report'
import { useUserStore } from '@/stores/user'
import { sumBy } from '@/utils/money'
import {
  STATISTIC_TABS,
  currentYear,
  flattenMonthCounts,
  monthColumns,
  rowTotal,
  yearOptions
} from './shared'

/** 客户下单：12 个月订单量/运单量矩阵。 */

interface OrderMatrixRow extends CustomerOrderRow {
  key: string
  total: number
  [key: string]: unknown
}

const user = useUserStore()
const totalMonths = ref<MonthlyCount[]>([])

const fields: MyFormItemAttr[] = [
  {
    type: 'select',
    prop: 'year',
    label: '统计年份',
    fprops: { options: yearOptions(), style: 'width:140px' }
  },
  {
    type: 'input',
    prop: 'keywords',
    label: '客户名称',
    fprops: { placeholder: '客户名称关键字', clearable: true }
  }
]

const columns = computed<ListColumn[]>(() => [
  { prop: 'shortName', label: '客户', width: '180', fixed: 'left' },
  ...monthColumns(),
  { prop: 'total', label: '合计', width: '90', align: 'right', fixed: 'right' }
])

const defaults = () => ({ year: currentYear(), keywords: '' })

let lastFilter: Omit<CustomerOrderQuery, 'pageIndex' | 'pageSize'> = {
  year: currentYear(),
  statisticType: 'WAYBILL',
  keywords: ''
}

const load = async (query: ListQuery<{ year: number; keywords: string }>) => {
  const year = Number(query.filters.year) || currentYear()
  const statisticType = query.status === 'ORDER' ? 'ORDER' : 'WAYBILL'
  const keywords = String(query.filters.keywords ?? '').trim()
  lastFilter = { year, statisticType, keywords }
  const data = await listCustomerOrders({
    ...lastFilter,
    pageIndex: query.pageIndex,
    pageSize: query.pageSize
  })
  totalMonths.value = data.totalMonthList ?? []
  const rows: OrderMatrixRow[] = data.rows.map((row, index) => {
    const months = flattenMonthCounts(row.monthList)
    return {
      ...row,
      ...months,
      key: `${row.shipperId}-${index}`,
      total: rowTotal(months, 'month', 12)
    }
  })
  return { rows, total: data.total }
}

const exportData = () => exportCustomerOrders(lastFilter)
</script>

<style scoped>
.report-summary {
  display: flex;
  align-items: center;
  gap: 8px;
  flex-wrap: wrap;
  padding: 6px 12px;
  font-size: 13px;
}
</style>
