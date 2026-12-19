<script setup lang="ts">
import type { CarCostTabulation, ModuleType } from '@/api/business/types'
import { onShow } from '@dcloudio/uni-app'
import { auditStatusMeta, MODULE_TYPE_LABEL } from '@/api/business/dict'
import { fetchCarCostTabulations } from '@/api/business/expense'
import { formatAmount } from '@/utils/format'

definePage({ name: 'expense-records', style: { navigationBarTitleText: '费用列表', navigationStyle: 'custom' } })

const { isStaff } = useRole()
const types = Object.entries(MODULE_TYPE_LABEL).map(([key, label]) => ({ value: Number(key) as ModuleType, label }))
const statuses = ['待审核', '审核通过', '审核驳回']
const typeIndex = ref(0)
const statusIndex = ref(0)
const keyword = ref('')
const router = useRouter()
function openDetail(row: CarCostTabulation) {
  router.push({ name: 'approval-inway', params: { tabulationId: row.tabulationId, moduleType: String(row.moduleType), moduleId: row.moduleId || '', source: 'records' } })
}

const { rows, loading, loadingMore, error, search, retry } = useMobileListPage<CarCostTabulation>({
  immediate: false,
  pageSize: 20,
  keyOf: row => row.tabulationId,
  fetcher: async ({ pageIndex, pageSize }) => {
    const page = await fetchCarCostTabulations({ pageNum: pageIndex, pageSize, moduleType: isStaff.value ? types[typeIndex.value].value : undefined, auditStatus: isStaff.value ? (statusIndex.value + 1) as 1 | 2 | 3 : undefined, keywords: keyword.value.trim() || undefined })
    return { rows: page.list, total: page.total }
  },
})
onShow(() => {
  void search()
})
</script>

<template>
  <mobile-search-bar v-model="keyword" variant="navbar" back placeholder="请输入搜索关键词" @search="() => search()" />
  <view v-if="isStaff" class="filters">
    <picker :range="types" range-key="label" :value="typeIndex" @change="typeIndex = Number($event.detail.value); search()">
      {{ types[typeIndex].label }} ▾
    </picker>
    <picker :range="statuses" :value="statusIndex" @change="statusIndex = Number($event.detail.value); search()">
      {{ statuses[statusIndex] }} ▾
    </picker>
  </view>
  <view v-for="row in rows" :key="row.tabulationId" class="expense" @click="openDetail(row)">
    <view class="head">
      {{ row.categoryName || MODULE_TYPE_LABEL[row.moduleType] }}
      <wd-tag :type="auditStatusMeta(row.auditStatus).type">
        {{ auditStatusMeta(row.auditStatus).label }}
      </wd-tag>
    </view>
    <view>运单号：{{ row.waybillNumber || '未关联运单' }}</view>
    <view>车辆：{{ row.vehicleNumber || '—' }}</view>
    <view v-if="isStaff">
      司机：{{ row.driverName || '—' }}
    </view>
    <view>创建时间：{{ row.createTime || '—' }}</view>
    <view class="foot">
      <text>￥{{ formatAmount(row.amount) }}</text><text class="action">
        {{ isStaff && row.auditStatus === 1 ? '审核' : '查看详情' }}
      </text>
    </view>
  </view>
  <wd-cell v-if="error" :title="error" value="重试" is-link @click="retry" />
  <wd-cell v-else-if="loading || loadingMore" title="正在加载…" />
  <wd-cell v-else-if="!rows.length" title="暂无费用记录" />
</template>

<style scoped>
.foot{display:flex;justify-content:space-between;border-top:1px solid #eee;padding-top:10px;margin-top:10px;font-size:16px;font-weight:600;color:#f5222d}
.action{font-size:14px;color:#2d7aff;border:1px solid #2d7aff;border-radius:18px;padding:0 16px;font-weight:400}

.filters { display:flex; justify-content:space-around; background:white; padding:12px; color:#2d7aff; font-size:14px; }
.expense { margin:12px; padding:14px; background:white; border-radius:10px; color:#646a73; font-size:14px; line-height:1.9; overflow-wrap:anywhere; }
.head { display:flex; align-items:center; justify-content:space-between; margin-bottom:8px; font-weight:600; color:#1f2329; font-size:16px; }
</style>
