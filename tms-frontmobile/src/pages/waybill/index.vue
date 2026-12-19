<script lang="ts" setup>
import type { Waybill, WaybillVoucher } from '@/api/business/types'
import { onShow } from '@dcloudio/uni-app'
import { computed, reactive, ref, watch } from 'vue'
import { WAYBILL_TABS } from '@/api/business/dict'
import { PAY_STATUS, VOUCHER_TYPE, WAYBILL_STATUS } from '@/api/business/types'
import { fetchWaybillFee, fetchWaybillList, fetchWaybillVouchers, finishWaybill, receiveWaybill, voidWaybill } from '@/api/business/waybill'
import { withSilentRequest } from '@/api/core/request-context'
import { useGlobalDialog } from '@/composables/useGlobalDialog'
import { useGlobalToast } from '@/composables/useGlobalToast'
import { useMobileListPage } from '@/composables/useMobileListPage'
import { isOilRecharged } from '@/composables/useOilRecharge'
import { useRole } from '@/composables/useRole'
import { consumeWaybillChanges } from '@/composables/useWaybillChanges'
import { formatDate, maskName, maskPhone } from '@/utils/format'
import { buildWaybillActions } from '@/utils/waybill-action'
import { waybillRouteTargets } from '@/utils/waybill-route'

/**
 * 运单列表（严格对齐原型 driver/waybill/waybill.html）。
 *
 * 结构：蓝色导航条（搜索 + 筛选抽屉）→ 7 个下划线状态页签 →
 *       运单卡片（运单号 + 状态角标 / 车辆 / 司机（仅员工端）/ 装·卸地点 / 操作按钮组）。
 *
 * 分页与刷新（`useMobileListPage`）：
 * - 首次进入（onShow 第一次）加载第 1 页；下拉刷新重查第 1 页；触底追加下一页；
 * - 到底 / 不足一页 → `state = finished`，底部显示「没有更多了」；
 * - 切页签、改关键词、确认筛选都会 `search()` 回到第 1 页；
 * - 请求带自增令牌，先发后到的旧响应直接丢弃，不会覆盖新结果。
 *
 * 与详情页/凭证页的交接（见 `@/composables/useWaybillChanges`）：
 * - 凭证页保存成功、详情页改铅封成功后只打「变更标记」，不直接改列表；
 * - 返回列表时 `onShow` 消费标记 → `refreshLoaded()` 原地刷新已加载的页，
 *   **页签/关键词/筛选/页码/滚动位置都保持**，用户还能接着看原来的运单；
 * - 页签与查询条件另存一份到本地缓存，页面被重建时也能恢复。
 *
 * 操作入口由 `@/utils/waybill-action` 按状态给出，跳转参数由 `@/utils/waybill-route` 统一产出。
 * 验收脚本：`tools/verify/list-page.test.ts`（见文件头注释的打包命令）。
 */
definePage({
  name: 'waybill',
  layout: 'tabbar',
  type: 'page',
  style: {
    navigationStyle: 'custom',
    navigationBarTitleText: '运单',
    enablePullDownRefresh: true,
  },
})

const router = useRouter()
const toast = useGlobalToast()
const dialog = useGlobalDialog()
const { isStaff, isDriver, allow } = useRole()

/* ==================== 页签 / 查询条件的持久化 ==================== */

const LIST_STATE_KEY = 'tms:waybill-list-state'

interface WaybillFilter {
  shipper: string
  vehicle: string
  date: string
}

interface WaybillListState {
  status: string
  keyword: string
  filter: WaybillFilter
}

const EMPTY_FILTER: WaybillFilter = { shipper: '', vehicle: '', date: '' }

/**
 * 批注：从详情/凭证页返回时，页面通常还是原来的实例、状态本来就在；
 * 这里再存一份本地缓存，覆盖「页面被重建（热更新、切端、被回收）」的情况，
 * 保证「恢复原页签和查询条件」在任何路径下都成立。
 */
function readListState(): Partial<WaybillListState> {
  try {
    const raw = uni.getStorageSync(LIST_STATE_KEY)
    return raw && typeof raw === 'object' ? raw as Partial<WaybillListState> : {}
  }
  catch {
    return {}
  }
}

const savedState = readListState()

const statusTabs = WAYBILL_TABS.map(tab => ({ value: tab.key, label: tab.label }))
const status = ref(
  typeof savedState.status === 'string' && WAYBILL_TABS.some(tab => tab.key === savedState.status)
    ? savedState.status
    : 'all',
)
const keyword = ref(typeof savedState.keyword === 'string' ? savedState.keyword : '')

function pickedFilter(): WaybillFilter {
  const saved = savedState.filter
  return {
    shipper: typeof saved?.shipper === 'string' ? saved.shipper : '',
    vehicle: typeof saved?.vehicle === 'string' ? saved.vehicle : '',
    date: typeof saved?.date === 'string' ? saved.date : '',
  }
}

/**
 * 批注：货主 / 车辆 / 创建日期三个条件的接口字段还没开放（后端 WaybillQueryForm 只有
 * keywords + 两套状态），这里按原型做法在已加载的数据上做客户端筛选；后端补字段后
 * 把这三个值塞进 fetchWaybillList 即可，模板不用改。
 */
const filterVisible = ref(false)
const filterDraft = ref<WaybillFilter>({ ...EMPTY_FILTER })
const filterApplied = ref<WaybillFilter>(pickedFilter())

function saveListState() {
  try {
    uni.setStorageSync(LIST_STATE_KEY, {
      status: status.value,
      keyword: keyword.value,
      filter: { ...filterApplied.value },
    } satisfies WaybillListState)
  }
  catch {
    // 本地缓存不可用时忽略：只是少了「重建后恢复」，页面内状态依然有效
  }
}

const { rows, loading, state, error, pageIndex, search, refreshLoaded, retry } = useMobileListPage<Waybill>({
  async fetcher({ pageIndex, pageSize }) {
    const tab = WAYBILL_TABS.find(item => item.key === status.value)
    /**
     * 批注：货主/车辆/创建日期三个筛选条件后端还没开放（见上方 filterApplied 的说明），
     * 只能在已加载的数据上筛。一旦有筛选，就把一页拉大（mock 共 23 条），
     * 否则「在第 2 页筛选」只会筛当前这 10 条、翻页后条件丢失。
     * 后端补字段后这里恢复成正常的 pageSize 即可。
     */
    const filtered = !!(filterApplied.value.shipper || filterApplied.value.vehicle || filterApplied.value.date)
    const result = await fetchWaybillList({
      keywords: keyword.value.trim() || undefined,
      waybillStatus: tab?.waybillStatus,
      payStatus: tab?.payStatus,
      pageNum: pageIndex,
      pageSize: filtered ? 100 : pageSize,
    })
    return { rows: result.list, total: result.total }
  },
  keyOf: row => row.waybillId,
  immediate: false,
  pullDownRefresh: true,
})

/**
 * 原型按钮规则里「运输完成且未提交应付结算」的运单要按应付明细决定是否显示「油卡充值」：
 * 应付明细含「油卡」费用项且未充值才显示。列表接口不下发费用明细，这里对这类运单
 * 前置查一次 `query-cost`（有界：只查当前可见的已完成未申请行，结果缓存、失败降级为不显示）。
 */
const oilFeeMeta = reactive<Record<string, { hasOil: boolean }>>({})
const oilFeePending = new Set<string>()

async function loadOilFeeMeta(list: Waybill[]) {
  const targets = list.filter(row =>
    row.waybillStatus === WAYBILL_STATUS.COMPLETE
    && (row.payStatus == null || row.payStatus === PAY_STATUS.NO_APPLY))
  for (const row of targets) {
    const id = row.waybillId
    if (!id || oilFeeMeta[id] || oilFeePending.has(id) || isOilRecharged(id))
      continue
    oilFeePending.add(id)
    void withSilentRequest(() => fetchWaybillFee(id))
      .then((fee) => {
        const hasOil = fee.payableCostList.some(item => (item.costItemName ?? '').includes('油卡'))
        oilFeeMeta[id] = { hasOil }
      })
      .catch(() => {
        oilFeeMeta[id] = { hasOil: false }
      })
      .finally(() => {
        oilFeePending.delete(id)
      })
  }
}

watch(rows, (list) => {
  void loadOilFeeMeta(list)
}, { immediate: true })

/**
 * 返回刷新（与凭证页/详情页约定的交接方式）：
 * - 首次显示 → 查第 1 页；
 * - 有「变更标记」（凭证页保存、详情页改铅封成功）→ `refreshLoaded()` 原地刷新已加载的页，
 *   页签/关键词/筛选/页码/滚动位置都不动；
 * - 无标记且仍停在第 1 页 → 重查第一页；已翻到第 2 页以后 → 不动，避免把用户打回顶部。
 *
 * 批注：「切页签/改搜索条件重置分页」由 handleStatusChange / handleSearch / confirmFilter
 * 各自显式 `search()`，与这里相互独立。
 */
const firstShow = ref(true)
onShow(() => {
  if (firstShow.value) {
    firstShow.value = false
    void search()
    return
  }
  if (consumeWaybillChanges().length) {
    void refreshLoaded()
    return
  }
  if (pageIndex.value <= 1)
    void search()
})

/* ==================== 搜索 / 页签 / 筛选 ==================== */

function handleSearch() {
  saveListState()
  void search()
}

function handleStatusChange() {
  saveListState()
  void search()
}

function uniq(values: Array<string | undefined>) {
  return Array.from(new Set(values.filter((value): value is string => !!value)))
}

const shipperOptions = computed(() => uniq(rows.value.map(item => item.shortName)))
const vehicleOptions = computed(() => uniq(rows.value.map(item => item.vehicleNumber)))

function matchValue(picked: string, value?: string) {
  if (!picked)
    return true
  const text = value ?? ''
  // 批注：原型 matchVal —— 互为子串即命中，兼容货主全称/简称
  return text.includes(picked) || picked.includes(text)
}

const displayRows = computed(() => rows.value.filter((row) => {
  const applied = filterApplied.value
  if (!matchValue(applied.shipper, row.shortName))
    return false
  if (!matchValue(applied.vehicle, row.vehicleNumber))
    return false
  if (applied.date && !(row.createTime ?? '').startsWith(applied.date))
    return false
  return true
}))

/** 空态文案：区分「条件筛出来是空」和「确实没有运单」 */
const hasActiveQuery = computed(() =>
  !!keyword.value.trim()
  || status.value !== 'all'
  || !!filterApplied.value.shipper
  || !!filterApplied.value.vehicle
  || !!filterApplied.value.date)

const emptyDesc = computed(() =>
  hasActiveQuery.value ? '换个页签、关键词或筛选条件试试' : '当前账号下暂无运单')

function openFilter() {
  filterDraft.value = { ...filterApplied.value }
  filterVisible.value = true
}

function resetFilter() {
  filterDraft.value = { shipper: '', vehicle: '', date: '' }
}

function confirmFilter() {
  filterApplied.value = { ...filterDraft.value }
  filterVisible.value = false
  saveListState()
  // 批注：筛选也是「搜索条件」，确定后同样要回到第 1 页（否则在第 3 页筛选只会筛当前页）。
  void search()
}

function pickShipper(event: { detail: { value: number | string } }) {
  filterDraft.value.shipper = shipperOptions.value[Number(event.detail.value)] ?? ''
}

function pickVehicle(event: { detail: { value: number | string } }) {
  filterDraft.value.vehicle = vehicleOptions.value[Number(event.detail.value)] ?? ''
}

function pickDate(event: { detail: { value: string } }) {
  filterDraft.value.date = event.detail.value
}

/* ==================== 卡片字段 / 按钮 ==================== */

function driverText(row: Waybill) {
  const name = row.driverName ?? ''
  const phone = row.driverTelephone ?? ''
  if (!name && !phone)
    return ''
  // 批注：司机看自己的运单显示全称（原型「姓名-手机号」）；员工端跨司机查看，按手册脱敏
  if (isStaff.value)
    return [name && maskName(name), phone && maskPhone(phone)].filter(Boolean).join('-')
  return [name, phone].filter(Boolean).join('-')
}

/**
 * 页面跳转。
 *
 * 批注：跳转参数统一由 `@/utils/waybill-route` 产出（`@wot-ui/router` 按 name 跳转时
 * 只有 `params` 会拼进 URL，写 `query` 会被丢掉）；「装卸货」只带运单 ID 进流程页。
 */
function openDetail(row: Waybill) {
  router.push(waybillRouteTargets(row).detail)
}

function goVoucher(row: Waybill) {
  router.push(waybillRouteTargets(row).voucher)
}

function goInway(row: Waybill) {
  router.push(waybillRouteTargets(row).transit)
}

function goExpense(row: Waybill) {
  router.push(waybillRouteTargets(row).expense)
}

function goSettle(row: Waybill) {
  router.push(waybillRouteTargets(row).settle)
}

function goRecharge(row: Waybill) {
  router.push(waybillRouteTargets(row).recharge)
}

/**
 * 列表卡片按钮：按「后端 allowedActions → 状态 → 角色 → 权限」计算。
 * 后端未下发权限码时 allow() 按角色放行，联调后自动收紧。
 */
function rowActions(row: Waybill) {
  const meta = oilFeeMeta[row.waybillId]
  return buildWaybillActions(row, {
    role: isDriver.value ? 'driver' : 'staff',
    payStatus: row.payStatus,
    departTime: row.departTime,
    allowedActions: row.allowedActions,
    hasOilCardFee: !!meta?.hasOil,
    oilRecharged: isOilRecharged(row.waybillId),
    canAccept: allow('waybill:accept'),
    canVoucher: allow('waybill:voucher'),
    canFinish: allow('waybill:finish'),
    canTransit: allow('waybill:transit'),
    canEditFee: allow('waybill:fee'),
    canSettle: allow('waybill:settle'),
    canVoid: allow('waybill:void'),
  })
}

function handleAction(row: Waybill, key: string) {
  switch (key) {
    case 'receive':
      handleReceive(row)
      break
    case 'voucher':
      goVoucher(row)
      break
    case 'finish':
      void handleFinish(row)
      break
    case 'expense':
      goExpense(row)
      break
    case 'settle':
      goSettle(row)
      break
    case 'recharge':
      goRecharge(row)
      break
    case 'void':
      openVoid(row)
      break
    default:
      goInway(row)
      break
  }
}

/** 接单：确认框 → 状态转「运输中」（原型 showConfirm('确认接单吗？')） */
function handleReceive(row: Waybill) {
  dialog.confirm({
    msg: '确认接单吗？',
    success: async () => {
      try {
        await receiveWaybill(row.waybillId)
        toast.success('接单成功')
        // 批注：接单后记录会离开「待接单」页签，原地刷新已加载的页即可补齐，不用打回第 1 页
        await refreshLoaded()
      }
      catch (err) {
        toast.error({ msg: err instanceof Error ? err.message : '接单失败' })
      }
    },
  })
}

/* ==================== 作废 ==================== */

const voidVisible = ref(false)
const voidTarget = ref<Waybill>()
const voidLoading = ref(false)

/** 打开作废弹窗；列表按钮已按角色/权限过滤，这里再兜底一次 */
function openVoid(row: Waybill) {
  if (!allow('waybill:void'))
    return
  voidTarget.value = row
  voidVisible.value = true
}

async function confirmVoid(reason: string) {
  const target = voidTarget.value
  if (!target || voidLoading.value)
    return
  voidLoading.value = true
  try {
    await voidWaybill(target.waybillNumber, reason)
    toast.success('运单已作废')
    voidVisible.value = false
    await refreshLoaded()
  }
  catch (err) {
    toast.error({ msg: err instanceof Error ? err.message : '作废失败' })
  }
  finally {
    voidLoading.value = false
  }
}

/* ==================== 完成运输 ==================== */

const finishVisible = ref(false)
const finishValue = ref(Date.now())
const finishTarget = ref<Waybill>()

/** 完成前校验：最后一次装卸货必须是卸货（原型 lastLuType(lu) !== 'unload' 时提示） */
async function handleFinish(row: Waybill) {
  let vouchers: WaybillVoucher[] = []
  try {
    vouchers = await fetchWaybillVouchers(row.waybillId)
  }
  catch {
    vouchers = []
  }
  const sorted = [...vouchers].sort((a, b) =>
    String(a.createTime ?? '').localeCompare(String(b.createTime ?? '')))
  const latest = sorted.length ? sorted[sorted.length - 1] : undefined
  if (!latest || latest.type !== VOUCHER_TYPE.UNLOAD) {
    toast.warning('请先完成装卸货')
    return
  }
  finishTarget.value = row
  finishValue.value = Date.now()
  finishVisible.value = true
}

async function confirmFinish(payload: { value: number | string }) {
  const target = finishTarget.value
  finishVisible.value = false
  if (!target)
    return
  const text = formatDate(payload?.value, true)
  try {
    await finishWaybill(target.waybillId, text === '--' ? '' : `${text}:00`)
    toast.success(`已完成运输（${text}）`)
    // 批注：完成后该单会离开「运输中」页签，原地刷新已加载的页，保持页签与浏览位置
    await refreshLoaded()
  }
  catch (err) {
    toast.error({ msg: err instanceof Error ? err.message : '完成运输失败' })
  }
}
</script>

<template>
  <view class="waybill-page">
    <mobile-list-page
      :count="displayRows.length"
      :loading="loading"
      :state="state"
      :error="error"
      empty-tip="暂无运单"
      :empty-desc="emptyDesc"
      finished-text="没有更多了"
      @retry="retry"
    >
      <template #header>
        <mobile-search-bar
          v-model="keyword"
          variant="navbar"
          show-filter
          placeholder="请输入搜索关键词"
          @search="handleSearch"
          @filter="openFilter"
        />
        <status-filter-tabs
          v-model="status"
          variant="underline"
          :options="statusTabs"
          :show-count="false"
          @change="handleStatusChange"
        />
      </template>

      <view class="waybill-list">
        <waybill-list-card
          v-for="row in displayRows"
          :key="row.waybillId"
          :waybill="row"
          :driver-text="driverText(row)"
          :show-driver="isStaff"
          :actions="rowActions(row)"
          @click="openDetail(row)"
          @action="handleAction(row, $event)"
        />
      </view>
    </mobile-list-page>

    <!-- 筛选抽屉：左侧滑出，货主 / 车辆 / 创建日期（原型 .filter-drawer） -->
    <wd-popup
      v-model="filterVisible"
      position="left"
      :z-index="20"
      custom-style="width: 84%; max-width: 320px; height: 100%;"
    >
      <view class="filter-drawer">
        <scroll-view class="filter-drawer__body" scroll-y>
          <view class="filter-field">
            <view class="filter-field__label">
              货主
            </view>
            <picker mode="selector" :range="shipperOptions" @change="pickShipper">
              <view class="filter-field__input" :class="{ 'filter-field__input--ph': !filterDraft.shipper }">
                {{ filterDraft.shipper || '请选择货主' }}
              </view>
            </picker>
          </view>

          <view class="filter-field">
            <view class="filter-field__label">
              车辆
            </view>
            <picker mode="selector" :range="vehicleOptions" @change="pickVehicle">
              <view class="filter-field__input" :class="{ 'filter-field__input--ph': !filterDraft.vehicle }">
                {{ filterDraft.vehicle || '请选择车辆' }}
              </view>
            </picker>
          </view>

          <view class="filter-field">
            <view class="filter-field__label">
              创建日期
            </view>
            <picker mode="date" :value="filterDraft.date" @change="pickDate">
              <view class="filter-field__input" :class="{ 'filter-field__input--ph': !filterDraft.date }">
                {{ filterDraft.date || '请选择创建日期' }}
              </view>
            </picker>
          </view>
        </scroll-view>

        <view class="filter-drawer__foot">
          <view class="filter-reset" @click="resetFilter">
            重置
          </view>
          <view class="filter-confirm" @click="confirmFilter">
            确定
          </view>
        </view>
      </view>
    </wd-popup>

    <!-- 完成运输：先选完成时间（原型 TmsDatepicker mode='datetime'） -->
    <wd-datetime-picker
      v-model="finishValue"
      v-model:visible="finishVisible"
      type="datetime"
      title="选择完成时间"
      @confirm="confirmFinish"
    />

    <!-- 作废：列表和详情共用同一个弹窗组件 -->
    <waybill-void-dialog
      v-model="voidVisible"
      :waybill-number="voidTarget?.waybillNumber"
      :loading="voidLoading"
      @confirm="confirmVoid"
    />
  </view>
</template>

<style scoped>
.waybill-page {
  min-height: 100vh;
  background: #f7f7f7;
}

/* 批注：搜索条与页签要顶到页面最上沿，去掉 MobileListPage 默认的 4px 内边距 */
.waybill-page :deep(.mobile-list) { padding-top: 0; }

.waybill-list { padding-top: 12px; }

/* ===== 筛选抽屉（原型 .filter-drawer） ===== */
.filter-drawer {
  display: flex;
  flex-direction: column;
  height: 100%;
  background: #fff;
}

.filter-drawer__body {
  flex: 1;
  height: 0;
  padding: 22px 16px;
}

.filter-field { margin-bottom: 24px; }

.filter-field__label {
  margin-bottom: 12px;
  font-size: 17px;
  font-weight: 700;
  color: #222;
}

.filter-field__input {
  overflow: hidden;
  padding: 13px 12px;
  font-size: 15px;
  color: #222;
  text-overflow: ellipsis;
  white-space: nowrap;
  border: 1px solid #ebedf0;
  border-radius: 6px;
}

.filter-field__input--ph { color: #bbb; }

.filter-drawer__foot {
  display: flex;
  flex-shrink: 0;
  gap: 12px;
  padding: 14px 16px;
  border-top: 1px solid #f0f0f0;
}

.filter-reset {
  width: 96px;
  height: 46px;
  font-size: 16px;
  line-height: 46px;
  color: #333;
  text-align: center;
  background: #f2f3f5;
  border-radius: 23px;
}

.filter-confirm {
  flex: 1;
  height: 46px;
  font-size: 16px;
  line-height: 46px;
  color: #fff;
  text-align: center;
  background: #2d7aff;
  border-radius: 23px;
}
</style>
