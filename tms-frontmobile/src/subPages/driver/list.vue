<script lang="ts" setup>
import type { DriverProfile } from '@/api/mobile/drivers'
import { driverAuditStatus, fetchDrivers } from '@/api/mobile/drivers'
import { getAuditStatus } from '@/constants/mobile'

definePage({ name: 'driver', style: { navigationStyle: 'custom', navigationBarTitleText: '司机档案', enablePullDownRefresh: true } })

const router = useRouter()
const keyword = ref('')
const status = ref('')
const tabs = [
  { value: '', label: '全部' },
  { value: '1', label: '待审核' },
  { value: '2', label: '审核通过' },
  { value: '3', label: '审核驳回' },
]
const { rows, count, loading, state, error, search, retry, initialized, refresh } = useMobileListPage<DriverProfile>({
  fetcher: query => fetchDrivers(query, keyword.value.trim(), status.value ? Number(status.value) : undefined),
  keyOf: row => row.driverId,
  pullDownRefresh: true,
})

onShow(() => {
  if (initialized.value)
    void refresh()
})

function open(row: DriverProfile) {
  router.push({ name: 'certificate-detail', params: { kind: 'driver', id: row.driverId, status: driverAuditStatus(row.auditStatus) } })
}
</script>

<template>
  <mobile-list-page :count="count" :loading="loading" :state="state" :error="error" empty-tip="暂无司机档案" fab @retry="retry" @fab="router.push({ name: 'driver-form' })">
    <template #header>
      <mobile-search-bar v-model="keyword" variant="navbar" back placeholder="搜索司机姓名 / 手机号" @search="search" />
      <status-filter-tabs v-model="status" variant="underline" :options="tabs" @change="search" />
    </template>
    <record-card
      v-for="row in rows"
      :key="row.driverId"
      :title="row.driverName"
      :status="getAuditStatus(driverAuditStatus(row.auditStatus))"
      :fields="[{ label: '手机号', value: row.telephone.replace(/^(\d{3})\d{4}(\d{4})$/, '$1****$2') }, { label: '准驾车型', value: row.vehicleClass }, { label: '绑定车辆', value: row.vehicleNames }]"
      :actions="[{ key: 'detail', label: row.auditStatus === 1 ? '证件审核' : '档案详情' }]"
      clickable
      @click="open(row)"
      @action="open(row)"
    />
  </mobile-list-page>
</template>
