<!-- src/pages/home/index.vue -->
<script lang="ts" setup>
import type { CarCostTabulation } from '@/api/business/types'
import type { HomeBanner } from '@/api/mobile/carousel'
import type { MobileNotice } from '@/api/mobile/notices'
import { fetchFlowTodos, fetchInwayAuditList } from '@/api/business/approval'
import { auditStatusMeta, MODULE_TYPE_LABEL } from '@/api/business/dict'
import { fetchCarCostTabulations } from '@/api/business/expense'
import { logResolvedEndpoints } from '@/api/core/endpoint-probe'
import { fetchHomeBanners } from '@/api/mobile/carousel'
import { fetchNotices } from '@/api/mobile/notices'
import { formatAmount } from '@/utils/format'
import { TMS_ENTRIES } from '@/utils/tms-entries'

definePage({
  name: 'home',
  layout: 'tabbar',
  style: {
    navigationBarTitleText: '首页',
    navigationStyle: 'custom',
    titleNView: false,
  },
})

const router = useRouter()
const { isStaff, isDriver } = useRole()
const toast = useGlobalToast()
const role = computed(() => isDriver.value ? 'driver' : 'platform')
const waybill = { title: '运单', desc: '全程可视 货物无忧', route: 'waybill' }
const featureCards = computed(() => isDriver.value
  ? [waybill, { title: '上报', desc: '即时上报 处理无忧', route: 'expense-hub' }]
  : [{ title: '订单', desc: '极速接单 高效流转', route: 'order-list' }, waybill])
const quickActions = computed(() => isDriver.value
  ? [['司机', 'profile'], ['银行卡', 'directory'], ['车辆', 'vehicle'], ['挂车', 'trailer']]
  : [['司机', 'driver'], ['车辆', 'vehicle'], ['挂车', 'trailer'], ['车队', 'directory']])
const published = ref<HomeBanner[]>([])
let requestId = 0
async function loadBanners() {
  const id = ++requestId
  const rows = await fetchHomeBanners(isDriver.value ? 2 : 1).catch(() => [])
  if (id === requestId)
    published.value = rows
}
watch(isDriver, () => {
  published.value = []
  void loadBanners()
})
function removeBrokenBanner(item: HomeBanner) {
  published.value = published.value.filter(row => row !== item)
}
const banners = computed(() => isDriver.value
  ? [['运单在手', '装卸信息 一目了然', 'waybill'], ['随手上报', '油费过路费 拍照即报', 'expense-hub'], ['平安同行', '车辆挂车 年检提醒及时', 'vehicle']]
  : [['智能调度', '订单运单 一键统筹派车', 'order-list'], ['在途可视', '运输轨迹 全程实时追踪', 'waybill'], ['费用透明', '上报审批 明细笔笔可查', 'approval-list']])

const notices = ref<MobileNotice[]>([])
const noticeError = ref('')
const fees = ref<CarCostTabulation[]>([])
const feeError = ref('')
const approvals = ref<Array<{ title: string, code: string }>>([])
const approvalError = ref('')
async function loadApprovals() {
  if (!isStaff.value)
    return []
  const [tasks, costs] = await Promise.all([fetchFlowTodos(), fetchInwayAuditList()])
  return [
    ...tasks.map(task => ({ title: task.flowTypeName, code: task.businessCode || task.waybillNumber || task.applyUserName || '' })),
    ...costs.map(cost => ({ title: cost.categoryName || MODULE_TYPE_LABEL[cost.moduleType], code: cost.waybillNumber || cost.vehicleNumber || '' })),
  ].slice(0, 3)
}

const loading = ref(false)

/** 把 Promise.allSettled 的 reject 原因收敛成一句可读的原因，别只写「加载失败」 */
function reasonText(reason: unknown, fallback: string): string {
  const message = (reason as Error)?.message?.trim()
  return message || fallback
}

const READY_ROUTES = new Set([...TMS_ENTRIES.map(item => item.router), 'waybill-transit', 'notice-detail', 'expense-records', 'profile', 'directory', 'service', 'approval-inway'])

/**
 * 批注：页签页必须用 pushTab，普通页用 push。
 * 这里统一收口，避免模板里到处写 push/pushTab 判断。
 */
function go(name: string, params?: Record<string, string>) {
  if (TMS_ENTRIES.some(item => item.router === name && item.staffOnly) && !isStaff.value)
    return
  if (!READY_ROUTES.has(name)) {
    toast.info('该功能将在后续批次开放')
    return
  }
  if (name === 'waybill') {
    void router.pushTab({ name })
    return
  }
  void router.push({ name, params })
}

async function loadSummary() {
  if (loading.value)
    return
  loading.value = true
  const [feeResult, approvalResult, noticeResult] = await Promise.allSettled([
    fetchCarCostTabulations({ pageNum: 1, pageSize: 3 }),
    loadApprovals(),
    fetchNotices({ pageIndex: 1, pageSize: 3 }, ''),
  ])
  // 批注：原来费用接口失败会被当成「空列表」，页面显示「暂无数据」，
  // 把后端 404 伪装成「没数据」。这里分开记错误，页面才能区分「空」和「错」。
  if (feeResult.status === 'fulfilled') {
    fees.value = feeResult.value.list
    feeError.value = ''
  }
  else {
    fees.value = []
    feeError.value = reasonText(feeResult.reason, '费用列表加载失败')
  }
  approvals.value = approvalResult.status === 'fulfilled' ? approvalResult.value : []
  approvalError.value = approvalResult.status === 'rejected' ? reasonText(approvalResult.reason, '审批列表加载失败') : ''
  if (noticeResult.status === 'fulfilled') {
    notices.value = noticeResult.value.rows
    noticeError.value = ''
  }
  else {
    notices.value = []
    noticeError.value = reasonText(noticeResult.reason, '公告加载失败')
  }
  loading.value = false
  // 联调辅助：把「公告/费用/下拉」实际命中的接口路径打到控制台，一眼看出落到哪个组的服务
  if (import.meta.env.DEV)
    logResolvedEndpoints()
}

onShow(() => {
  void loadBanners()
  void loadSummary()
})

/** 重试：清掉上次的错误再拉一遍 */
function reload() {
  if (loading.value)
    return
  feeError.value = ''
  noticeError.value = ''
  void loadSummary()
}
</script>

<template>
  <view class="home-page">
    <view class="greeting">
      <image :src="`/static/tms/${role}-0.svg`" />
      {{ isDriver ? '师傅您好，一路平安' : '平台运筹，一路畅通' }}
    </view>
    <swiper v-if="published.length" class="banner" :circular="published.length > 1" :autoplay="published.length > 1" :interval="4000" :indicator-dots="published.length > 1" indicator-color="#ffffff80" indicator-active-color="#fff">
      <swiper-item v-for="item in published" :key="item.picId">
        <image class="published-image" :src="item.imageUrl" :alt="item.title" mode="aspectFill" @error="removeBrokenBanner(item)" />
      </swiper-item>
    </swiper>
    <swiper v-else class="banner" circular autoplay :interval="4000" indicator-dots indicator-color="#ffffff80" indicator-active-color="#fff">
      <swiper-item v-for="([title, desc, route], i) in banners" :key="title">
        <view class="slide" :class="['blue', 'green', isDriver ? 'orange' : 'purple'][i]" @click="go(route)">
          <image class="art" :src="`/static/tms/${role}-${i + 1}.svg`" />
          <text class="headline">
            {{ title }}
          </text>
          <text>{{ desc }}</text>
        </view>
      </swiper-item>
    </swiper>
    <view class="features">
      <view v-for="(card, i) in featureCards" :key="card.route" class="feature" :class="i ? 'green' : 'blue'" @click="go(card.route)">
        <image :src="`/static/tms/${role}-${i + 4}.svg`" />
        <text class="headline">
          {{ card.title }}
        </text>
        <text class="tag">
          {{ card.desc }}
        </text>
      </view>
    </view>
    <view class="shortcuts">
      <view v-for="([label, route], i) in quickActions" :key="label" class="shortcut" @click="go(route)">
        <image :src="`/static/tms/${role}-${i + 6}.svg`" />
        {{ label }}
      </view>
    </view>

    <!-- 费用列表 -->
    <view class="section">
      <view class="section-head">
        <text class="section-title">
          {{ isStaff ? '费用列表 · 待审核现金申请' : '费用列表' }}
        </text>
        <text class="section-more" @click="go('expense-records')">
          查看更多 >
        </text>
      </view>
      <view class="section-card">
        <template v-if="fees.length">
          <view
            v-for="fee in fees"
            :key="fee.tabulationId"
            class="fee-row"
            @click="go('approval-inway', { tabulationId: fee.tabulationId, moduleId: fee.moduleId || '', moduleType: String(fee.moduleType), source: 'records' })"
          >
            <view class="fee-row__main">
              <text class="fee-row__type">
                {{ fee.categoryName || MODULE_TYPE_LABEL[fee.moduleType] }}
              </text>
              <text class="fee-row__no">
                {{ fee.waybillNumber || '未关联运单' }} · {{ auditStatusMeta(fee.auditStatus).label }}
              </text>
            </view>
            <text class="fee-row__amount">
              {{ formatAmount(fee.amount) }}
            </text>
          </view>
        </template>
        <view v-else-if="feeError" class="section-error" @click="reload">
          <text class="section-error__title">
            费用列表加载失败
          </text>
          <text class="section-error__reason">
            {{ feeError }}
          </text>
          <text class="section-error__retry">
            点击重试
          </text>
        </view>
        <view v-else class="section-empty">
          暂无数据
        </view>
      </view>
    </view>

    <!-- 待我审批：批注：司机端没有该板块（手册 4.x 无此入口） -->
    <view v-if="isStaff" class="section">
      <view class="section-head">
        <text class="section-title">
          待我审批
        </text>
        <text class="section-more" @click="go('approval-list')">
          查看更多 >
        </text>
      </view>
      <view class="section-card">
        <view v-for="(task, i) in approvals" :key="i" class="fee-row" @click="go('approval-list')">
          <view class="fee-row__main">
            <text class="fee-row__type">
              {{ task.title }}
            </text>
            <text class="fee-row__no">
              {{ task.code }}
            </text>
          </view>
          <text class="approval-action">
            去处理 ›
          </text>
        </view>
        <view v-if="approvalError" class="section-error" @click="reload">
          {{ approvalError }} · 点击重试
        </view>
        <view v-else-if="!approvals.length" class="section-empty">
          {{ loading ? '加载中…' : '暂无待办' }}
        </view>
      </view>
    </view>

    <!-- 通知公告 -->
    <view class="section">
      <view class="section-head">
        <text class="section-title">
          通知公告
        </text>
        <text class="section-more" @click="go('notice-list')">
          查看更多 >
        </text>
      </view>
      <view class="section-card">
        <view v-for="item in notices" :key="item.noticeId" class="fee-row" @click="go('notice-detail', { id: item.noticeId })">
          <view class="fee-row__main">
            <text class="fee-row__type">
              {{ item.title }}
            </text>
            <text class="fee-row__no">
              {{ item.publishTime }}
            </text>
          </view>
        </view>
        <view v-if="noticeError" class="section-error" @click="reload">
          <text class="section-error__title">
            公告加载失败
          </text>
          <text class="section-error__reason">
            {{ noticeError }}
          </text>
          <text class="section-error__retry">
            点击重试
          </text>
        </view>
        <view v-else-if="!notices.length" class="section-empty">
          暂无通知公告
        </view>
      </view>
    </view>

    <view class="assistant" @click="go('service', { mode: 'assistant' })">
      <text class="i-carbon:chat-bot" /> 智能助手
    </view>
    <!-- 加载态：批注：首页是「板块拼装」，用骨架条覆盖，不用整页 loading 遮罩 -->
    <view v-if="loading" class="home-loading">
      <wd-loading size="20px" />
      <text class="home-loading__text">
        加载中…
      </text>
    </view>
  </view>
</template>

<style scoped>
.assistant {margin:14px auto;display:flex;align-items:center;justify-content:center;gap:6px;background:white;color:#2d7aff;line-height:46px;font-size:15px;border-radius:10px}

.home-page { background:#f7f7f7; padding:0 12px 90px; color:#1f2329; }
.greeting { position:relative; background:linear-gradient(120deg,#3d8bff,#1e6ef5); color:white; padding:var(--status-bar-height, 0px) 16px 0; line-height:46px; margin:0 -12px 12px; font-size:15px; font-weight:600; }
.greeting image { position:absolute; right:0; bottom:0; width:150px; height:46px; }
.banner { height:150px; border-radius:10px; overflow:hidden; }
.published-image { width:100%; height:100%; }
.slide,.feature { position:relative; display:flex; flex-direction:column; align-items:flex-start; justify-content:center; color:#fff; font-size:13px; border-radius:10px; }
.slide { height:100%; padding-left:20px; }
.art { position:absolute; right:0; top:0; width:48%; height:150px; }
.blue { background:linear-gradient(120deg,#3d8bff,#1e6ef5); }
.green { background:linear-gradient(120deg,#4ec98f,#2faf6f); }
.purple { background:linear-gradient(120deg,#9a7dff,#6f52e8); }
.orange { background:linear-gradient(120deg,#f0a35e,#e07c52); }
.headline { font-size:22px; font-weight:700; margin-bottom:8px; }
.features,.shortcuts { display:flex; gap:10px; margin-top:12px; }
.feature { flex:1; height:108px; padding-left:14px; }
.feature image { position:absolute; right:10px; top:10px; opacity:.4; width:52px; height:52px; }
.tag { padding:3px 8px; font-size:12px; background:rgba(255,255,255,.16); border-radius:16px; }
.shortcuts { padding:18px 8px 14px; background:white; border-radius:10px; }
.shortcut { flex:1; text-align:center; font-size:14px; }
.shortcut image { display:block; width:30px; height:30px; padding:13px; box-sizing:content-box; background:#66bb9c; border-radius:50%; margin:0 auto 8px; }
.shortcut:nth-child(2) image { background:#5b9bf5; }
.shortcut:nth-child(3) image { background:#e07c52; }
.shortcut:nth-child(4) image { background:#7d7ff0; }
.section { margin-top: 16px; }

.section-head {
  display: flex;
  align-items: center;
  justify-content: space-between;
}

.section-title {
  padding: 0 4px;
  font-size: 13px;
  font-weight: 700;
  color: var(--wot-text-main);
}

.dark .section-title { color: rgba(255, 255, 255, 0.78); }

.section-more { font-size: 12px; color: var(--wot-text-auxiliary); }

.section-card {
  margin-top: 8px;
  overflow: hidden;
  background: rgba(255, 255, 255, 0.9);
  border: 1px solid var(--wot-border-light);
  border-radius: 10px;
  box-shadow: none;
}

.dark .section-card {
  background: rgba(255, 255, 255, 0.06);
  border-color: rgba(255, 255, 255, 0.14);
  box-shadow: 0 14px 30px rgba(0, 0, 0, 0.28);
}

.section-empty {
  padding: 22px 0;
  font-size: 12px;
  color: var(--wot-text-placeholder);
  text-align: center;
}

.dark .section-empty { color: rgba(255, 255, 255, 0.35); }

/* ---------------- 加载失败 ---------------- */
.section-error {
  display: flex;
  flex-direction: column;
  gap: 4px;
  align-items: center;
  padding: 18px 16px;
  text-align: center;
}

.section-error__title { font-size: 13px; color: rgba(220, 38, 38, 0.9); }

.section-error__reason {
  font-size: 11px;
  color: var(--wot-text-auxiliary);
  word-break: break-all;
}

.dark .section-error__reason { color: rgba(255, 255, 255, 0.45); }

.section-error__retry {
  margin-top: 4px;
  padding: 3px 12px;
  font-size: 12px;
  color: var(--wot-primary-6);
  background: var(--wot-primary-1);
  border-radius: 999px;
}

/* ---------------- 费用 ---------------- */
.fee-row {
  display: flex;
  align-items: center;
  justify-content: space-between;
  padding: 12px 14px;
  border-bottom: 1px solid var(--wot-border-light);
}

.dark .fee-row { border-bottom-color: rgba(255, 255, 255, 0.08); }

.fee-row:last-child { border-bottom: none; }

.fee-row__main { display: flex; flex-direction: column; gap: 2px; }

.fee-row__type { font-size: 13px; color: var(--wot-text-main); }

.dark .fee-row__type { color: rgba(255, 255, 255, 0.78); }

.fee-row__no { font-size: 11px; color: var(--wot-text-auxiliary); }

.fee-row__amount { font-size: 14px; font-weight: 600; color: var(--wot-text-main); }

.dark .fee-row__amount { color: rgba(255, 255, 255, 0.82); }

/* ---------------- 审批 ---------------- */
.home-loading { display:flex; align-items:center; justify-content:center; gap:8px; padding:16px; font-size:12px; }
.approval-action { font-size:13px; color:#2d7aff; }
.dark .home-page { background:#252938; }
.dark .shortcuts { color:#fff; background:#333746; }
@media (max-width: 360px) {
  .feature { padding-left:8px; }
  .tag { padding:3px 4px; font-size:11px; }
  .slide { padding-left:12px; }
  .slide text { position:relative; }
  .shortcut image { padding:9px; }
}
</style>
