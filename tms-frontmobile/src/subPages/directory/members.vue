<script setup lang="ts">
import type { Member } from '@/api/mobile/fleet'
import { onLoad } from '@dcloudio/uni-app'
import { fetchDrivers } from '@/api/mobile/drivers'
import { bindMembers, listMembers, removeMember } from '@/api/mobile/fleet'
import { fetchVehiclePage } from '@/api/mobile/vehicle'

definePage({ name: 'fleet-members', style: { navigationBarTitleText: '车辆管理', navigationBarBackgroundColor: '#2d7aff', navigationBarTextStyle: 'white' } })
const id = ref('')
const driver = ref(false)
const picking = ref(false)
const keyword = ref('')
const selected = ref<string[]>([])
const busy = ref(false)
const toast = useGlobalToast()
const label = computed(() => driver.value ? '司机' : '车辆')
function key(row: Member) {
  return String((driver.value ? row.driverId : row.vehicleId) || '')
}
const { rows, search, loading, error, finished } = useMobileListPage<Member>({
  immediate: false,
  keyOf: key,
  fetcher: async (query) => {
    if (!id.value)
      throw new Error('缺少车队编号')
    if (!picking.value) {
      const page = await listMembers(id.value, driver.value, query.pageIndex, query.pageSize)
      return { rows: page.rows, total: Number(page.total) }
    }
    if (driver.value)
      return fetchDrivers(query, keyword.value.trim())
    const page = await fetchVehiclePage({ ...query, keyword: keyword.value.trim() })
    return { rows: page.rows.map(item => ({ vehicleId: item.id, vehicleNumber: item.plateNo, driverName: item.driverName })), total: page.total }
  },
})
function switchMode(value: boolean) {
  if (busy.value)
    return
  picking.value = value
  selected.value = []
  keyword.value = ''
  rows.value = []
  uni.setNavigationBarTitle({ title: value ? `选择${label.value}` : `${label.value}管理` })
  void search()
}
onLoad((opts) => {
  id.value = String(opts?.id || '')
  driver.value = opts?.mode === 'driver'
  switchMode(false)
})
function toggle(row: Member) {
  const code = key(row)
  if (!code || busy.value)
    return
  selected.value = selected.value.includes(code) ? selected.value.filter(item => item !== code) : [...selected.value, code]
}
async function update(row?: Member) {
  if (busy.value || !id.value || (!row && !selected.value.length))
    return
  busy.value = true
  try {
    if (row)
      await removeMember(id.value, driver.value, row)
    else await bindMembers(id.value, driver.value, selected.value)
    toast.success(row ? '已移除' : '已添加')
  }
  catch (e) {
    toast.error(e instanceof Error ? e.message : '操作失败')
    return
  }
  finally {
    busy.value = false
  }
  switchMode(false)
}
function confirmRemove(row: Member) {
  uni.showModal({ title: '确认移除吗？', content: row.vehicleNumber || row.vehicleCard || row.driverName, success: (r) => {
    if (r.confirm)
      void update(row)
  } })
}
</script>

<template>
  <view class="wrap">
    <view class="bar">
      <text>{{ label }}管理</text><text class="link" @click="switchMode(!picking)">
        {{ picking ? '取消' : '添加' }}
      </text>
    </view>
    <mobile-search-bar v-if="picking" v-model="keyword" placeholder="请输入搜索关键词" @search="search" />
    <view v-for="row in rows" :key="key(row)" class="card" @click="picking && toggle(row)">
      <view>
        {{ driver ? row.driverName : row.vehicleNumber || row.vehicleCard }}<view class="sub">
          {{ driver ? row.telephone : row.driverName }}
        </view>
      </view>
      <text v-if="picking" class="link">
        {{ selected.includes(key(row)) ? '已选' : '选择' }}
      </text>
      <text v-else class="remove" @click="confirmRemove(row)">
        移除
      </text>
    </view>
    <view v-if="error" class="empty" @click="search">
      {{ error }} · 重试
    </view>
    <view v-else-if="!rows.length && !loading" class="empty">
      {{ picking ? `未找到匹配${label}` : `暂无${label}，点击右上角「添加」选择` }}
    </view>
    <view v-else class="empty">
      {{ loading ? '加载中…' : finished ? '--我是有底线的--' : '' }}
    </view>
    <view v-if="picking" class="footer">
      <text>已选 {{ selected.length }} {{ driver ? '人' : '辆' }}</text><text class="link" @click="selected = []">
        清空
      </text><button type="primary" :disabled="busy || !selected.length" @click="update()">
        确定
      </button>
    </view>
  </view>
</template>

<style scoped>
.wrap{padding-bottom:100px;font-size:15px;color:#252933}
.bar,.card,.footer{background:white;padding:16px;display:flex;justify-content:space-between;align-items:center}
.card{margin:12px;border-radius:10px;font-weight:600}
.sub,.empty{font-size:13px;color:#8a8f99;margin-top:6px;font-weight:400}
.empty{text-align:center;padding:26px}
.link{color:#2d7aff}
.remove{color:#f5222d;font-size:14px}
.footer{position:fixed;bottom:0;left:0;right:0;padding-bottom:calc(12px + env(safe-area-inset-bottom))}
.footer button{margin:0;background:#2d7aff;font-size:16px;padding:0 32px}
</style>
