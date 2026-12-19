<script lang="ts" setup>
import type { CarCostTabulation, FlowAuditStatus, FlowTodo } from '@/api/business/types'
import { onShow } from '@dcloudio/uni-app'
import { computed, ref } from 'vue'
import { auditInwayCost, fetchFlowTodos, fetchInwayAuditList, submitFlowAudit } from '@/api/business/approval'
import { APPROVAL_TYPES, approvalFields, auditStatusMeta, MODULE_TYPE_LABEL } from '@/api/business/dict'
import { FLOW_AUDIT_STATUS } from '@/api/business/types'
import { useGlobalToast } from '@/composables/useGlobalToast'
import { formatAmount, formatDate, formatDateTime } from '@/utils/format'

/** 流程审批与在途费用共享筛选抽屉和审核弹窗。 */
definePage({
  name: 'approval-list',
  type: 'page',
  style: {
    navigationBarTitleText: '待我审批',
  },
})

const toast = useGlobalToast()
const router = useRouter()

/** 与我相关包含当前待办、收到的抄送和我发起的流程。 */
const scope = ref<'todo' | 'all'>('todo')
const keyword = ref('')
const loading = ref(false)
const error = ref('')
const costStatus = ref<1 | 2 | 3>(1)
const costTabs = [{ value: 1 as const, label: '待审核' }, { value: 2 as const, label: '已通过' }, { value: 3 as const, label: '已驳回' }]
let requestCount = 0

const rows = ref<FlowTodo[]>([])
const inwayRows = ref<CarCostTabulation[]>([])

/** 筛选（原型：审批类型单选 + 创建日期） */
interface ApprovalFilter {
  /** 审批类型文案（与后端 flow_name 同源）；空串=不限 */
  type: string
  /** 创建日期 YYYY-MM-DD；空串=不限 */
  date: string
}
const filterApplied = ref<ApprovalFilter>({ type: '', date: '' })
const filterDraft = ref<ApprovalFilter>({ type: '', date: '' })
const drawerVisible = ref(false)
const dateVisible = ref(false)
const dateValue = ref(Date.now())

/** 在途费用（第 5 个筛选标签） */
const inwaySelected = computed(() => filterApplied.value.type === '在途费用审批')

const flowType = computed(() => {
  const hit = APPROVAL_TYPES.find(item => item.label === filterApplied.value.type)
  return hit?.flowType
})

/**
 * 关键词过滤：原型是「输入即过滤」，后端也没有关键词条件，
 * 所以这里对已加载的卡片做本地过滤（标题 + 所有字段行），不再重复请求。
 */
function matchesKeyword(row: FlowTodo): boolean {
  const text = keyword.value.trim()
  if (!text)
    return true
  const haystack = [
    row.applyUserName,
    row.flowTypeName,
    row.waybillNumber,
    row.shortName,
    row.driverName,
    row.vehicleNumber,
    row.currentTaskName,
    row.currentHandler,
    row.businessCode,
    ...(row.summary?.map(field => field.value) ?? []),
  ].filter(Boolean).join(' ')
  return haystack.includes(text)
}

const currentRows = computed(() => {
  if (inwaySelected.value)
    return []
  return rows.value.filter((row) => {
    if (!matchesKeyword(row))
      return false
    if (filterApplied.value.date && !(row.createTime ?? '').startsWith(filterApplied.value.date))
      return false
    return true
  })
})

const currentInwayRows = computed(() => {
  const text = keyword.value.trim()
  return inwayRows.value.filter((item) => {
    if (filterApplied.value.date && !(item.createTime ?? '').startsWith(filterApplied.value.date))
      return false
    const haystack = [
      item.waybillNumber,
      item.categoryName,
      item.driverName,
      item.vehicleNumber,
      MODULE_TYPE_LABEL[item.moduleType],
    ].filter(Boolean).join(' ')
    return haystack.includes(text)
  })
})

async function load() {
  const request = ++requestCount
  loading.value = true
  error.value = ''
  try {
    if (inwaySelected.value) {
      const items = await fetchInwayAuditList(costStatus.value)
      if (request === requestCount)
        inwayRows.value = items
    }
    else {
      const items = await fetchFlowTodos({ scope: scope.value, flowType: flowType.value })
      if (request === requestCount)
        rows.value = items
    }
  }
  catch (err) {
    if (request === requestCount)
      error.value = err instanceof Error ? err.message : '加载失败'
  }
  finally {
    if (request === requestCount)
      loading.value = false
  }
}

onShow(() => {
  void load()
})

function switchScope(value: 'todo' | 'all') {
  if (scope.value === value)
    return
  scope.value = value
  keyword.value = ''
  void load()
}

/* ==================== 筛选抽屉（原型：草稿 → 点「确定」才生效） ==================== */

function openDrawer() {
  filterDraft.value = { ...filterApplied.value }
  drawerVisible.value = true
}

function resetDrawer() {
  filterDraft.value = { type: '', date: '' }
}

function toggleType(label: string) {
  filterDraft.value.type = filterDraft.value.type === label ? '' : label
}

function openDate() {
  const parsed = Date.parse(filterDraft.value.date)
  dateValue.value = Number.isNaN(parsed) ? Date.now() : parsed
  dateVisible.value = true
}

function onDateConfirm(payload: { value: number | string }) {
  dateVisible.value = false
  const text = formatDate(payload?.value)
  if (text !== '--')
    filterDraft.value.date = text
}

function confirmDrawer() {
  filterApplied.value = { ...filterDraft.value }
  drawerVisible.value = false
  void load()
}

/* ==================== 卡片 ==================== */

/** 卡片状态徽标。 */
function badgeText(row: FlowTodo) {
  if (row.auditStatus === FLOW_AUDIT_STATUS.WAIT || row.auditStatus === FLOW_AUDIT_STATUS.PROCESSING)
    return '审核中'
  if (row.auditStatus === FLOW_AUDIT_STATUS.PASS)
    return '审核通过'
  if (row.auditStatus === FLOW_AUDIT_STATUS.REJECT)
    return '审核驳回'
  return ''
}

function cardTitle(row: FlowTodo) {
  return `${row.applyUserName || '未知提交人'}提交的${row.flowTypeName}`
}

function canAuditRow(row: FlowTodo) {
  return scope.value === 'todo' && row.canAudit === true
}

/* ==================== 审核弹窗 ==================== */

const auditVisible = ref(false)
const auditLoading = ref(false)
const auditRow = ref<FlowTodo>()
const auditInwayRow = ref<CarCostTabulation>()

function openAudit(row: FlowTodo) {
  auditRow.value = row
  auditInwayRow.value = undefined
  auditVisible.value = true
}

function openInwayAudit(row: CarCostTabulation) {
  auditInwayRow.value = row
  auditRow.value = undefined
  auditVisible.value = true
}

async function onAudit(payload: { auditStatus: FlowAuditStatus, auditRemark: string }) {
  if (auditLoading.value)
    return
  auditLoading.value = true
  try {
    if (auditInwayRow.value) {
      await auditInwayCost({
        tabulationId: auditInwayRow.value.tabulationId,
        auditStatus: payload.auditStatus,
        auditRemark: payload.auditRemark,
      })
      inwayRows.value = inwayRows.value.filter(item => item.tabulationId !== auditInwayRow.value?.tabulationId)
    }
    else if (auditRow.value) {
      await submitFlowAudit({
        rowKey: auditRow.value.rowKey,
        instanceId: auditRow.value.instanceId,
        auditStatus: payload.auditStatus,
        auditRemark: payload.auditRemark,
      })
      // 原型：审完即从「待我审批」移除
      rows.value = rows.value.filter(item => item.rowKey !== auditRow.value?.rowKey)
    }
    toast.success({
      msg: payload.auditStatus === FLOW_AUDIT_STATUS.PASS ? '已审核通过' : '已驳回',
      duration: 1400,
    })
    auditVisible.value = false
  }
  catch (err) {
    toast.error({ msg: err instanceof Error ? err.message : '审核失败', duration: 2400 })
  }
  finally {
    auditLoading.value = false
  }
}
</script>

<template>
  <view class="approval-list">
    <!-- 搜索 + 筛选（原型蓝色导航条里的搜索框 + 筛选按钮） -->
    <view class="approval-list__bar">
      <wd-input
        v-model="keyword"
        placeholder="请输入搜索关键词"
        clearable
        custom-class="approval-list__input"
      />
      <view class="approval-list__filter-btn" @click="openDrawer">
        <text class="approval-list__filter-text">
          筛选
        </text>
        <text v-if="filterApplied.type || filterApplied.date" class="approval-list__filter-dot" />
      </view>
    </view>

    <!-- 待我审批和与我相关的流程 -->
    <view v-if="!inwaySelected" class="approval-list__scopes">
      <view
        class="approval-list__scope"
        :class="{ 'is-active': scope === 'todo' }"
        @click="switchScope('todo')"
      >
        待我审批
      </view>
      <view
        class="approval-list__scope"
        :class="{ 'is-active': scope === 'all' }"
        @click="switchScope('all')"
      >
        与我相关
      </view>
    </view>

    <view v-else class="approval-list__scopes">
      <view
        v-for="item in costTabs"
        :key="item.value"
        class="approval-list__scope"
        :class="{ 'is-active': costStatus === item.value }"
        @click="costStatus = item.value; load()"
      >
        {{ item.label }}
      </view>
    </view>

    <view v-if="filterApplied.type || filterApplied.date" class="approval-list__active-filter">
      <text v-if="filterApplied.type" class="approval-list__chip">
        {{ filterApplied.type }}
      </text>
      <text v-if="filterApplied.date" class="approval-list__chip">
        {{ filterApplied.date }}
      </text>
    </view>

    <view v-if="loading" class="approval-list__loading">
      <wd-loading />
    </view>

    <view v-else-if="error" class="approval-list__empty" @click="load">
      {{ error }}，点击重试
    </view>

    <!-- 流程类审批卡片（运单调度 / 油卡充值 / 付款 / 收款） -->
    <view v-else-if="!inwaySelected" class="approval-list__cards">
      <view v-for="item in currentRows" :key="item.rowKey" class="ap-card">
        <view class="ap-head">
          <text class="ap-title">
            {{ cardTitle(item) }}
          </text>
          <text v-if="badgeText(item)" class="ap-badge" :class="{ pass: badgeText(item) === '审核通过', reject: badgeText(item) === '审核驳回' }">
            {{ badgeText(item) }}
          </text>
        </view>

        <view v-for="field in approvalFields(item)" :key="field.label" class="ap-row">
          {{ field.label }}：{{ field.value }}
        </view>

        <view class="ap-foot">
          <text class="ap-time">
            {{ formatDateTime(item.createTime) }}
          </text>
          <view v-if="item.instanceId" class="audit-btn" @click="router.push({ name: 'approval-detail', params: { instanceId: item.instanceId } })">
            详情
          </view>
          <view v-if="canAuditRow(item)" class="audit-btn" @click="openAudit(item)">
            审核
          </view>
        </view>
      </view>

      <view v-if="!currentRows.length" class="approval-list__empty">
        暂无符合条件的审批
      </view>
    </view>

    <!-- 在途费用审批 -->
    <view v-else class="approval-list__cards">
      <view v-for="item in currentInwayRows" :key="item.tabulationId" class="ap-card">
        <view class="ap-head">
          <text class="ap-title">
            {{ MODULE_TYPE_LABEL[item.moduleType] }}
          </text>
          <text class="ap-badge">
            {{ auditStatusMeta(item.auditStatus).label }}
          </text>
        </view>
        <view class="ap-row">
          运单号：{{ item.waybillNumber || '--' }}
        </view>
        <view class="ap-row">
          费用项：{{ item.categoryName || '--' }}
        </view>
        <view class="ap-row">
          金额：{{ formatAmount(item.amount) }}
        </view>
        <view class="ap-row">
          司机：{{ item.driverName || '--' }}（{{ item.vehicleNumber || '--' }}）
        </view>
        <view class="ap-foot">
          <text class="ap-time">
            {{ formatDateTime(item.createTime) }}
          </text>
          <view v-if="item.moduleId" class="audit-btn" @click="router.push({ name: 'approval-inway', params: { tabulationId: item.tabulationId, moduleId: item.moduleId, moduleType: String(item.moduleType) } })">
            详情
          </view>
          <view v-if="item.auditStatus === FLOW_AUDIT_STATUS.WAIT" class="audit-btn" @click="openInwayAudit(item)">
            审核
          </view>
        </view>
      </view>

      <view v-if="!currentInwayRows.length" class="approval-list__empty">
        暂无符合条件的在途费用
      </view>
    </view>

    <!-- 筛选抽屉（原型：左侧滑出，草稿累积，点「确定」才应用） -->
    <view v-if="drawerVisible" class="filter-mask" @click="drawerVisible = false" />
    <view class="filter-drawer" :class="{ 'is-open': drawerVisible }">
      <view class="fd-body">
        <view class="fd-group">
          <text class="fd-title">
            审批类型
          </text>
          <view class="fd-tags">
            <view
              v-for="type in APPROVAL_TYPES"
              :key="type.label"
              class="fd-tag"
              :class="{ active: filterDraft.type === type.label }"
              @click="toggleType(type.label)"
            >
              {{ type.label }}
            </view>
            <view
              class="fd-tag"
              :class="{ active: filterDraft.type === '在途费用审批' }"
              @click="toggleType('在途费用审批')"
            >
              在途费用审批
            </view>
          </view>
        </view>

        <view class="fd-group">
          <text class="fd-title">
            创建日期
          </text>
          <view class="fd-date" @click="openDate">
            <text :class="{ 'fd-date-ph': !filterDraft.date }">
              {{ filterDraft.date || '请选择创建日期' }}
            </text>
          </view>
        </view>
      </view>

      <view class="fd-foot">
        <view class="fd-reset" @click="resetDrawer">
          重置
        </view>
        <view class="fd-confirm" @click="confirmDrawer">
          确定
        </view>
      </view>
    </view>

    <!-- 审核弹窗（审批结果必填 + 备注 0/140，集中在 ApprovalActions） -->
    <approval-actions
      v-model:visible="auditVisible"
      mode="dialog"
      :loading="auditLoading"
      @audit="onAudit"
    />

    <wd-datetime-picker
      v-model="dateValue"
      v-model:visible="dateVisible"
      type="date"
      title="选择创建日期"
      @confirm="onDateConfirm"
    />
  </view>
</template>

<style scoped>
.approval-list {
  min-height: 100vh;
  background-color: #f5f6f8;
}

/* ===== 搜索 + 筛选 ===== */
.approval-list__bar {
  display: flex;
  align-items: center;
  gap: 10px;
  padding: 10px 12px;
  background: linear-gradient(135deg, #2d7aff, #1e6ef0);
}

.approval-list__input {
  flex: 1;
  height: 36px;
  padding: 0 12px;
  background: #fff;
  border-radius: 18px;
}

.approval-list__filter-btn {
  position: relative;
  display: flex;
  flex: none;
  align-items: center;
  justify-content: center;
  width: 44px;
  height: 36px;
}

.approval-list__filter-text {
  font-size: 14px;
  color: #fff;
}

.approval-list__filter-dot {
  position: absolute;
  top: 4px;
  right: 6px;
  width: 6px;
  height: 6px;
  background: #ffd54f;
  border-radius: 50%;
}

/* ===== 待办 / 全部 ===== */
.approval-list__scopes {
  display: flex;
  gap: 20px;
  padding: 10px 16px 0;
  background: #fff;
}

.approval-list__scope {
  padding-bottom: 8px;
  font-size: 15px;
  color: #666;
  border-bottom: 2px solid transparent;
}

.approval-list__scope.is-active {
  font-weight: 600;
  color: #2d7aff;
  border-bottom-color: #2d7aff;
}

.approval-list__active-filter {
  display: flex;
  gap: 8px;
  padding: 8px 12px 0;
}

.approval-list__chip {
  padding: 3px 10px;
  font-size: 12px;
  color: #2d7aff;
  background: #eef4ff;
  border-radius: 12px;
}

.approval-list__loading {
  padding-top: 80px;
  text-align: center;
}

.approval-list__cards {
  display: flex;
  flex-direction: column;
  padding-bottom: 24px;
}

.approval-list__empty {
  padding: 80px 0;
  font-size: 14px;
  color: #999;
  text-align: center;
}

/* ===== 审批卡片（原型 .ap-card） ===== */
.ap-card {
  padding: 0 16px 16px;
  margin: 12px 12px 0;
  background: #fff;
  border-radius: 10px;
}

.ap-head {
  display: flex;
  align-items: flex-start;
  justify-content: space-between;
  padding: 16px 0 12px;
  border-bottom: 1px solid #f0f0f0;
}

.ap-title {
  font-size: 16px;
  font-weight: 700;
  line-height: 22px;
  color: #222;
}

.ap-badge {
  flex-shrink: 0;
  margin-left: 10px;
  font-size: 13px;
  color: #2d7aff;
}

.ap-badge.pass {
  color: #2fbf71;
}

.ap-badge.reject {
  color: #f56c6c;
}

.ap-row {
  margin-top: 13px;
  font-size: 15px;
  color: #333;
  word-break: break-all;
}

.ap-foot {
  display: flex;
  align-items: center;
  justify-content: space-between;
  padding-top: 12px;
  margin-top: 14px;
  border-top: 1px solid #f0f0f0;
}

.ap-time {
  font-size: 14px;
  color: #333;
}

/* 审核按钮：与原型 btn-audit 同规格（深蓝渐变） */
.audit-btn {
  display: inline-flex;
  align-items: center;
  justify-content: center;
  min-width: 68px;
  height: 34px;
  padding: 0 16px;
  font-size: 14px;
  font-weight: 600;
  letter-spacing: 1px;
  color: #fff;
  background: linear-gradient(135deg, #2d7aff 0%, #1a4fd6 100%);
  border-radius: 8px;
  box-shadow: 0 3px 8px rgba(26, 79, 214, 0.42);
}

.audit-btn:active {
  filter: brightness(0.94);
}

/* ===== 筛选抽屉（原型 .filter-drawer） ===== */
.filter-mask {
  position: fixed;
  inset: 0;
  z-index: 40;
  background: rgba(0, 0, 0, 0.4);
}

.filter-drawer {
  position: fixed;
  top: 0;
  bottom: 0;
  left: 0;
  z-index: 50;
  display: flex;
  flex-direction: column;
  width: 84%;
  max-width: 320px;
  background: #fff;
  transform: translateX(-102%);
  transition: transform 0.28s;
}

.filter-drawer.is-open {
  transform: translateX(0);
}

.fd-body {
  flex: 1;
  padding: 18px 16px 0;
  overflow-y: auto;
}

.fd-group {
  margin-bottom: 22px;
}

.fd-title {
  display: block;
  margin-bottom: 12px;
  font-size: 16px;
  font-weight: 700;
  color: #222;
}

.fd-tags {
  display: flex;
  flex-wrap: wrap;
  gap: 10px;
}

.fd-tag {
  padding: 11px 16px;
  font-size: 14px;
  color: #333;
  background: #f2f3f5;
  border-radius: 6px;
}

.fd-tag.active {
  color: #fff;
  background: #2d7aff;
}

.fd-date {
  padding: 11px 12px;
  font-size: 14px;
  color: #333;
  border: 1px solid #e5e6eb;
  border-radius: 6px;
}

.fd-date-ph {
  color: #bbb;
}

.fd-foot {
  display: flex;
  flex-shrink: 0;
  align-items: center;
  gap: 12px;
  padding: 12px 16px calc(12px + env(safe-area-inset-bottom));
  border-top: 1px solid #f0f0f0;
}

.fd-reset {
  padding: 12px 22px;
  font-size: 15px;
  color: #333;
  background: #f2f3f5;
  border-radius: 22px;
}

.fd-confirm {
  flex: 1;
  padding: 12px 0;
  font-size: 16px;
  color: #fff;
  text-align: center;
  background: linear-gradient(135deg, #2d7aff, #1e6ef0);
  border-radius: 22px;
}

.dark .approval-list {
  background-color: var(--wot-dark-background, #121212);
}

.dark .approval-list__scopes,
.dark .ap-card,
.dark .approval-list__input {
  background-color: var(--wot-dark-background2, #1a1a1a);
}

.dark .ap-title,
.dark .ap-row,
.dark .ap-time {
  color: rgba(255, 255, 255, 0.88);
}

.dark .ap-head,
.dark .ap-foot {
  border-color: rgba(255, 255, 255, 0.08);
}

.dark .fd-title,
.dark .fd-tag,
.dark .fd-date {
  color: rgba(255, 255, 255, 0.88);
}

.dark .filter-drawer {
  background: var(--wot-dark-background2, #1a1a1a);
}
</style>
