<!-- src/pages/trailer/index.vue -->
<script lang="ts" setup>
import type { RecordAction, RecordField, TrailerRow } from '@/types/mobile'
import { onShow } from '@dcloudio/uni-app'
import { ref } from 'vue'
import { deleteTrailerById, fetchTrailerPage } from '@/api/mobile/vehicle'
// 批注：审核状态字典在 constants，显式引入
import { getAuditStatus } from '@/constants/mobile'
import { maskPlate } from '@/utils/format'

definePage({
  name: 'trailer',
  style: {
    navigationStyle: 'custom',
    navigationBarTitleText: '挂车管理',
    enablePullDownRefresh: true,
  },
})

const toast = useGlobalToast()
const dialog = useGlobalDialog()
const router = useRouter()
const { isStaff } = useRole()
const keyword = ref('')

const { rows, count, loading, state, error, search, retry, remove, initialized, refresh } = useMobileListPage<TrailerRow>({
  fetcher: query => fetchTrailerPage(query),
  params: () => ({ keyword: keyword.value || undefined }),
  keyOf: row => row.id,
  pageSize: 10,
  pullDownRefresh: true,
})

function buildFields(row: TrailerRow): RecordField[] {
  return [
    { label: '类型', value: row.trailerType },
    { label: '所属人', value: row.ownerName },
  ]
}

function buildActions(row: TrailerRow): RecordAction[] {
  return [
    { key: 'certificate', label: row.auditStatus === 'pending' ? '证件审核' : '证件详情', visible: isStaff.value },
    { key: 'edit', label: '编辑' },
    { key: 'delete', label: '删除', type: 'danger' },
  ]
}

async function handleDelete(row: TrailerRow) {
  dialog.confirm({
    title: '删除挂车',
    msg: `确定删除挂车 ${row.plateNo} 吗？`,
    success: async () => {
      try {
        await deleteTrailerById(row.id)
        await remove(item => item.id === row.id)
        toast.success('删除成功')
      }
      catch {
        // handleAlovaError 已 toast
      }
    },
  })
}

function handleAction(row: TrailerRow, key: string) {
  if (key === 'delete') {
    void handleDelete(row)
    return
  }
  if (key === 'certificate') {
    router.push({ name: 'certificate-detail', params: { kind: 'trailer', id: row.id, status: row.auditStatus || '' } })
    return
  }
  router.push({ name: 'trailer-form', params: { id: row.id } })
}

function handleCreate() {
  router.push({ name: 'trailer-form' })
}

onShow(() => {
  if (initialized.value)
    void refresh()
})
</script>

<template>
  <view class="trailer-page">
    <mobile-list-page
      :count="count"
      :loading="loading"
      :state="state"
      :error="error"
      empty-tip="暂无挂车"
      empty-desc="点击右下角按钮添加第一辆挂车"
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
          @search="() => search()"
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
  </view>
</template>

<style scoped>
.trailer-page { min-height: 100vh; }
</style>
