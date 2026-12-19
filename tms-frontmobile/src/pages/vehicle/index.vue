<!-- src/pages/vehicle/index.vue -->
<script lang="ts" setup>
import type { RecordAction, RecordField, VehicleRow } from '@/types/mobile'
import { onShow } from '@dcloudio/uni-app'
import { ref } from 'vue'
import { deleteVehicleById, fetchVehiclePage } from '@/api/mobile/vehicle'
// 批注：审核状态字典在 constants，显式引入
import { getAuditStatus } from '@/constants/mobile'
import { maskName, maskPlate } from '@/utils/format'

definePage({
  name: 'vehicle',
  style: {
    navigationStyle: 'custom',
    navigationBarTitleText: '车辆管理',
    enablePullDownRefresh: true,
  },
})

const toast = useGlobalToast()
const dialog = useGlobalDialog()
const router = useRouter()
const { isStaff } = useRole()

const keyword = ref('')
const auditStatus = ref<number>()
const filtering = ref(false)
const draftPlate = ref('')
const draftStatus = ref<number>()
const statuses = ['待审核', '审核通过', '审核驳回']

function openFilter() {
  draftPlate.value = keyword.value
  draftStatus.value = auditStatus.value
  filtering.value = true
}

const { rows, count, loading, state, error, search, retry, remove, initialized, refresh } = useMobileListPage<VehicleRow>({
  fetcher: query => fetchVehiclePage(query),
  params: () => ({ keyword: keyword.value || undefined, auditStatus: auditStatus.value }),
  keyOf: row => row.id,
  pageSize: 10,
  pullDownRefresh: true,
})

function applyFilter() {
  keyword.value = draftPlate.value.trim()
  auditStatus.value = draftStatus.value
  filtering.value = false
  search()
}

function buildFields(row: VehicleRow): RecordField[] {
  return [
    { label: '挂车', value: maskPlate(row.trailerPlateNo) },
    { label: '类型', value: row.vehicleType },
    { label: '所属人', value: row.ownerName },
    { label: '司机', value: maskName(row.driverName) },
  ]
}

function buildActions(row: VehicleRow): RecordAction[] {
  // 批注：编辑/删除是否可见由权限决定，页面算好传进去，RecordCard 不做判断
  return [
    { key: 'certificate', label: row.auditStatus === 'pending' ? '证件审核' : '证件详情', visible: isStaff.value },
    { key: 'edit', label: '编辑' },
    { key: 'delete', label: '删除', type: 'danger' },
  ]
}

async function handleDelete(row: VehicleRow) {
  // 批注：删除是高危操作，必须二次确认；确认后调接口 + 局部移除，不整页刷新
  dialog.confirm({
    title: '删除车辆',
    msg: `确定删除车辆 ${row.plateNo} 吗？`,
    success: async () => {
      try {
        await deleteVehicleById(row.id)
        await remove(item => item.id === row.id)
        toast.success('删除成功')
      }
      catch {
        // handleAlovaError 已 toast
      }
    },
  })
}

function handleAction(row: VehicleRow, key: string) {
  if (key === 'delete') {
    void handleDelete(row)
    return
  }
  if (key === 'certificate') {
    router.push({ name: 'certificate-detail', params: { kind: 'vehicle', id: row.id, status: row.auditStatus || '' } })
    return
  }
  router.push({ name: 'vehicle-form', params: { id: row.id } })
}

function handleCreate() {
  router.push({ name: 'vehicle-form' })
}

onShow(() => {
  if (initialized.value)
    void refresh()
})
</script>

<template>
  <view class="vehicle-page">
    <mobile-list-page
      :count="count"
      :loading="loading"
      :state="state"
      :error="error"
      empty-tip="暂无车辆"
      empty-desc="点击右下角按钮添加第一辆车"
      fab
      fab-bottom="calc(env(safe-area-inset-bottom) + 24px)"
      @retry="retry"
      @fab="handleCreate"
    >
      <template #header>
        <mobile-search-bar
          v-model="keyword" variant="navbar"
          back
          placeholder="搜索车牌号 / 所属人"
          show-filter
          @search="() => search()"
          @filter="openFilter"
        />
      </template>

      <record-card
        v-for="row in rows"
        :key="row.id"
        :title="maskPlate(row.plateNo)"
        :status="getAuditStatus(row.auditStatus)"
        :fields="buildFields(row)"
        :actions="buildActions(row)"
        @action="handleAction(row, $event)"
      />
    </mobile-list-page>
    <wd-popup v-model="filtering" position="left">
      <view class="drawer">
        <text>车牌号</text>
        <input v-model="draftPlate" placeholder="请输入车牌号">
        <text>审核状态</text>
        <view class="chips">
          <text v-for="(label, i) in statuses" :key="label" :class="{ active: draftStatus === i + 1 }" @click="draftStatus = i + 1">
            {{ label }}
          </text>
        </view>
        <view class="actions">
          <button @click="draftPlate = ''; draftStatus = undefined">
            重置
          </button>
          <button class="confirm" @click="applyFilter">
            确定
          </button>
        </view>
      </view>
    </wd-popup>
  </view>
</template>

<style scoped>
.vehicle-page { min-height: 100vh; }
.drawer { color:#1f2329; background:white; height:100vh; width:78vw; padding:48px 16px; box-sizing:border-box; font-size:15px; }
.drawer input,.chips text { background:#f3f6fb; padding:10px; border-radius:6px; font-size:13px; }
.drawer input { margin:12px 0 24px; }
.chips,.actions { display:flex; gap:8px; flex-wrap:wrap; margin-top:12px; }
.chips .active { background:#e7f1ff; color:#2d7aff; }
.actions { position:absolute; bottom:32px; left:16px; right:16px; }
.actions button { flex:1; font-size:15px; }
.confirm { background:#2d7aff; color:white; }
</style>
