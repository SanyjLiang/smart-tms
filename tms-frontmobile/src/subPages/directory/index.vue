<script setup lang="ts">
import type { BackendPage } from '@/api/business/http'
import type { Fleet } from '@/api/mobile/fleet'
import { onShow } from '@dcloudio/uni-app'
import { callApi, unwrap } from '@/api/business/http'
import { commonGet } from '@/api/core/endpoint-probe'
import { exactIntegerResponse } from '@/api/core/exact-json'
import { bankList } from '@/api/mobile/bank'
import { deleteFleet, listFleets } from '@/api/mobile/fleet'

definePage({ name: 'directory', style: { navigationStyle: 'custom', navigationBarTitleText: '资料查询' } })

const user = useUserStore()
const { isDriver } = useRole()
const keyword = ref('')
interface Entry extends Fleet {
  id?: string
  name?: string
  fleetId?: string
  fleetName?: string
  accountName?: string
  bankName?: string
  bankType?: string
  bankId?: string
  bankCardId?: string
  accountNo?: string
  bankNo?: string
  branchName?: string
}

function mask(value?: string) {
  return value?.replace(/\d[\d -]{5,}\d/g, n => `**** ${n.slice(-4)}`)
}

const router = useRouter()
const fallback = ref(false)
const busy = ref(false)
function open(row: Entry, mode: string) {
  const id = String(row.fleetId || row.teamId || row.id || '')
  if (!id && mode !== 'add')
    return
  router.push({ name: mode === 'driver' || mode === 'vehicle' ? 'fleet-members' : 'fleet', params: { id, mode } })
}
const { rows, count, loading, state, error, retry, search } = useMobileListPage<Entry>({
  immediate: false,
  keyOf: row => String(row.fleetId ?? row.teamId ?? row.bankId ?? row.id ?? row.name),
  fetcher: query => callApi(
    () => ({ rows: [], total: 0 }),
    async () => {
      const bank = isDriver.value
      if (!bank) {
        try {
          const page = await listFleets(query.pageIndex, query.pageSize, keyword.value.trim())
          fallback.value = false
          return { rows: page.rows, total: Number(page.total) }
        }
        catch (e) {
          if (query.pageIndex > 1)
            throw e
          fallback.value = true
        }
      }
      if (bank && !user.userInfo.id)
        throw new Error('缺少司机信息，请重新登录')
      if (bank) {
        try {
          const cards = await bankList()
          const items = cards.map(card => ({ bankId: card.bankCardId, bankCardId: card.bankCardId, bankName: card.bankName, branchName: card.branchName, accountNo: card.bankAccount?.slice(-4), accountName: card.accountName }))
          return { rows: items, total: items.length }
        }
        catch {
          // C5 未部署时保留原 C8 银行名称查询，不用选择项编号更新卡片。
        }
      }
      const response = await commonGet<Array<Entry | string> | BackendPage<Entry>>(
        bank ? 'bankCards' : 'fleetNames',
        bank ? { driverId: user.userInfo.id } : { ...query, keyword: keyword.value.trim() || undefined },
        exactIntegerResponse,
      )
      const data = unwrap(response)
      if (Array.isArray(data)) {
        const rows = data.map(item => typeof item === 'string' ? { name: item } : item)
        return { rows, total: rows.length }
      }
      return { rows: data?.rows ?? [], total: Number(data?.total ?? 0) }
    },
  ),
})
function remove(row: Entry) {
  const id = String(row.fleetId || row.teamId || row.id || '')
  if (!id || busy.value)
    return
  uni.showModal({ title: '确认删除吗？', content: row.fleetName, success: async (result) => {
    if (!result.confirm || busy.value)
      return
    busy.value = true
    try {
      await deleteFleet(id)
      await search()
    }
    catch (e) { uni.showToast({ title: e instanceof Error ? e.message : '删除失败', icon: 'none' }) }
    finally {
      busy.value = false
    }
  } })
}
onShow(() => {
  void search()
})
function back() {
  if (getCurrentPages().length > 1)
    uni.navigateBack()
  else
    uni.switchTab({ url: '/pages/home/index' })
}
</script>

<template>
  <mobile-list-page :count="count" :loading="loading" :state="state" :error="error" :empty-tip="isDriver ? '暂无银行卡' : '暂无车队'" @retry="retry">
    <template #header>
      <view v-if="isDriver" class="nav">
        <view class="back i-carbon:chevron-left" @click="back" />
        银行卡
      </view>
      <mobile-search-bar v-else v-model="keyword" variant="navbar" back placeholder="请输入车队名称" @search="search" />
    </template>
    <view v-if="isDriver" class="heading">
      我的银行卡 <text class="bank-action" @click="router.push({ name: 'bank-edit' })">
        ＋ 添加
      </text>
    </view>
    <view v-else-if="fallback" class="hint" @click="search">
      车队管理服务不可用，当前仅显示名称 · 重试
    </view>
    <view v-for="(row, index) in rows" :key="row.id || row.fleetId || row.teamId || row.bankId || index" class="entry">
      <template v-if="isDriver">
        <view class="title">
          {{ mask(row.bankName || row.bankType || row.name) || '银行卡' }}
        </view>
        <view v-if="row.accountName">
          开户名：{{ row.accountName }}
        </view>
        <view v-if="row.branchName">
          支行名称：{{ row.branchName }}
        </view>
        <view v-if="row.accountNo || row.bankNo">
          银行账号：**** {{ String(row.accountNo || row.bankNo).slice(-4) }}
        </view>
        <view v-if="row.bankCardId" class="ops" @click="router.push({ name: 'bank-edit', params: { id: String(row.bankCardId) } })">
          编辑
        </view>
      </template>
      <view v-else @click="!fallback && open(row, 'detail')">
        <view class="title">
          {{ row.fleetName || row.name || '未命名车队' }}
        </view>
        <template v-if="!fallback">
          <view>车队长：{{ row.captainName || '--' }} {{ row.captainPhone }}</view>
          <view>负责人：{{ row.managerName || '--' }}</view>
          <view>创建日期：{{ row.createTime || '--' }}</view>
          <view v-if="row.fleetId || row.teamId || row.id" class="ops" @click.stop>
            <text @click="open(row, 'edit')">
              编辑
            </text><text @click="remove(row)">
              删除
            </text>
            <text @click="open(row, 'vehicle')">
              管理车辆
            </text><text @click="open(row, 'driver')">
              管理司机
            </text>
          </view>
        </template>
      </view>
    </view>
  </mobile-list-page>
  <view v-if="!isDriver && !fallback" class="add" @click="open({}, 'add')">
    ＋ 新建
  </view>
</template>

<style scoped>
.bank-action{float:right;color:#2d7aff;font-size:15px}
.heading{margin:16px;font-size:17px;font-weight:600}
.hint{margin:12px;color:#646a73;font-size:13px;text-align:center}
.ops{margin-top:10px;padding-top:10px;border-top:1px solid #eee;display:flex;gap:16px;justify-content:flex-end;flex-wrap:wrap;color:#2d7aff}
.ops text:nth-child(2){color:#e54d42}
.add{position:fixed;right:16px;bottom:calc(24px + env(safe-area-inset-bottom));padding:12px 22px;border-radius:24px;background:#2d7aff;color:white;box-shadow:0 4px 12px #2d7aff40}

.nav { background:#2d7aff; color:white; text-align:center; line-height:46px; position:relative; }
.back { position:absolute; top:12px; left:12px; font-size:22px; }
.entry { margin:12px; border-radius:10px; padding:16px; background:white; color:#646a73; font-size:14px; line-height:1.9; }
.title { font-size:16px; font-weight:600; color:#1f2329; }
</style>
