<script lang="ts" setup>
import type { WaybillCostItem, WaybillDetail, WaybillFee } from '@/api/business/types'
import { onLoad, onShow } from '@dcloudio/uni-app'
import { computed, reactive, ref } from 'vue'
import { PAY_STATUS } from '@/api/business/types'
import { fetchWaybillDetail, fetchWaybillFee, saveWaybillFee } from '@/api/business/waybill'
import { useGlobalToast } from '@/composables/useGlobalToast'
import { markWaybillChanged } from '@/composables/useWaybillChanges'

/**
 * 运单费用（严格对齐原型 waybill-expense.html）。
 *
 * 结构：自绘蓝色导航栏 → 运单信息条（运单号 / 货主 / 车辆）→
 * 「运单-应收明细」「运单-应付明细」两张表（费用名称 | 金额 | 费用类型），
 * 区块头带「费用修改」（取消 / 保存）与折叠箭头，底部合计。
 *
 * 交互（原型同款）：
 * - 点「费用修改」金额列切输入框，同一时刻只能编辑一个区块；取消还原、保存后提交并刷新合计；
 * - 点区块头折叠/展开，收起时隐藏明细、合计与操作按钮；
 * - 运单已支付（已提交应付结算）后只读，头部显示「已提交结算，不可修改」。
 *
 * 接口：`GET /app/platform/waybill/query-cost`、`POST /app/platform/waybill/modify-cost`。
 */
definePage({
  name: 'waybill-expense',
  type: 'page',
  style: {
    // 原型 waybill-expense.html 用自绘蓝色导航栏（46px、#2d7aff、返回箭头 + 居中标题）
    navigationStyle: 'custom',
    titleNView: false,
    navigationBarTitleText: '运单费用',
  },
})

type FeeSectionKey = 'receive' | 'pay'

interface FeeSection {
  key: FeeSectionKey
  title: string
  amountLabel: string
  typeLabel: string
  list: WaybillCostItem[]
  open: boolean
}

const toast = useGlobalToast()

const waybillId = ref('')
const waybillNumber = ref('')
const fee = ref<WaybillFee>()
const detail = ref<WaybillDetail>()
const loading = ref(false)
const saving = ref(false)
const error = ref('')

/** 折叠态（默认两块都展开，与原型一致） */
const opened = reactive<Record<FeeSectionKey, boolean>>({ receive: true, pay: true })
/** 编辑态（每块独立） */
const editing = reactive<Record<FeeSectionKey, boolean>>({ receive: false, pay: false })
/** 进入编辑时的快照，用于「取消」还原 */
const snapshot = reactive<Record<FeeSectionKey, number[] | null>>({ receive: null, pay: null })
/** 编辑中的金额输入值，键为 `${区块}:${下标}` */
const inputs = reactive<Record<string, string>>({})

/** 已支付（已提交应付结算）后费用只读，与原型 readonly 判定一致 */
const readOnly = computed(() => detail.value?.payStatus === PAY_STATUS.PAID)

const info = computed(() => ({
  waybillNumber: fee.value?.waybillNumber || waybillNumber.value || detail.value?.waybillNumber,
  shipper: detail.value?.shipperName || detail.value?.shortName || fee.value?.shortName || fee.value?.shipperId,
  vehicle: detail.value?.vehicleNumber || fee.value?.vehicleNumber,
}))

const sections = computed<FeeSection[]>(() => [
  {
    key: 'receive',
    title: '运单-应收明细',
    amountLabel: '金额',
    typeLabel: '应收',
    list: fee.value?.receiveCostList ?? [],
    open: opened.receive,
  },
  {
    key: 'pay',
    title: '运单-应付明细',
    amountLabel: '应付金额',
    typeLabel: '应付',
    list: fee.value?.payableCostList ?? [],
    open: opened.pay,
  },
])

function inputKey(section: FeeSectionKey, index: number) {
  return `${section}:${index}`
}

function displayAmount(value?: number) {
  return Number(value) || 0
}

function sectionTotal(sec: FeeSection) {
  return sec.list.reduce((total, item) => total + (Number(item.costAmount) || 0), 0)
}

/** 导航栏返回：有历史就回退，直接打开时回运单列表 */
function goBack() {
  if (getCurrentPages().length > 1)
    uni.navigateBack()
  else
    uni.switchTab({ url: '/pages/waybill/index' })
}

async function load() {
  if (!waybillId.value)
    return
  loading.value = true
  error.value = ''
  try {
    const [feeData, detailData] = await Promise.all([
      fetchWaybillFee(waybillId.value),
      // 详情只用来补齐 货主/车辆 与 payStatus；失败不影响费用展示
      fetchWaybillDetail(waybillId.value).catch(() => undefined),
    ])
    fee.value = feeData
    detail.value = detailData
    if (!waybillNumber.value)
      waybillNumber.value = feeData.waybillNumber ?? ''
  }
  catch (err) {
    error.value = err instanceof Error ? err.message : '费用加载失败'
    toast.error({ msg: error.value, duration: 1800 })
  }
  finally {
    loading.value = false
  }
}

onLoad((options) => {
  waybillId.value = String(options?.waybillId ?? '')
  waybillNumber.value = String(options?.waybillNumber ?? '')
})

onShow(() => {
  void load()
})

/* ==================== 折叠 ==================== */

function toggleSection(key: FeeSectionKey) {
  opened[key] = !opened[key]
}

/* ==================== 费用修改 ==================== */

function startEdit(key: FeeSectionKey) {
  if (readOnly.value)
    return
  if (editing.receive || editing.pay) {
    toast.info({ msg: '请先完成当前修改', duration: 1600 })
    return
  }
  const sec = sections.value.find(item => item.key === key)
  if (!sec?.list.length) {
    toast.info({ msg: '暂无可修改的费用项', duration: 1600 })
    return
  }
  snapshot[key] = sec.list.map(item => Number(item.costAmount) || 0)
  sec.list.forEach((item, index) => {
    inputs[inputKey(key, index)] = String(Number(item.costAmount) || 0)
  })
  editing[key] = true
}

function cancelEdit(key: FeeSectionKey) {
  editing[key] = false
  snapshot[key] = null
}

/** 金额输入清洗：只留数字与一个小数点（原型 sanitizeNumber） */
function onAmountInput(section: FeeSectionKey, index: number, event: any) {
  let value = String(event?.detail?.value ?? '').replace(/[^\d.]/g, '')
  const dot = value.indexOf('.')
  if (dot >= 0)
    value = `${value.slice(0, dot + 1)}${value.slice(dot + 1).replace(/\./g, '')}`
  inputs[inputKey(section, index)] = value
}

async function saveSection(key: FeeSectionKey) {
  if (saving.value)
    return
  const sec = sections.value.find(item => item.key === key)
  if (!sec)
    return
  const amounts: number[] = []
  for (let index = 0; index < sec.list.length; index++) {
    const text = String(inputs[inputKey(key, index)] ?? '').trim()
    const amount = text === '' ? 0 : Number(text)
    if (!Number.isFinite(amount) || amount < 0) {
      toast.error({ msg: `请输入正确的金额（${sec.list[index].costItemName || '费用项'}）`, duration: 1800 })
      return
    }
    amounts.push(amount)
  }

  if (key === 'pay') {
    // C8 `WaybillCostUpdateDTO.costItemList`：按 waybillCostId 定位
    const costItemList = sec.list
      .map((item, index) => ({
        waybillCostId: item.waybillCostId || item.costItemId,
        costAmount: amounts[index],
      }))
      .filter(entry => !!entry.waybillCostId)
    if (!costItemList.length) {
      toast.error({ msg: '费用记录缺少编号，无法保存', duration: 1800 })
      return
    }
    saving.value = true
    try {
      await saveWaybillFee({ waybillId: waybillId.value, costItemList })
      editing[key] = false
      snapshot[key] = null
      markWaybillChanged(waybillId.value)
      toast.success({ msg: '费用已修改', duration: 1600 })
      await load()
    }
    catch (err) {
      toast.error({ msg: err instanceof Error ? err.message : '费用保存失败', duration: 1800 })
    }
    finally {
      saving.value = false
    }
    return
  }

  // C8 `WaybillCostUpdateDTO.receiveCostItemList`：按 waybillReceiveCostId 定位
  const receiveCostItemList = sec.list
    .map((item, index) => ({
      waybillReceiveCostId: item.waybillReceiveCostId || item.costItemId,
      costAmount: amounts[index],
    }))
    .filter(entry => !!entry.waybillReceiveCostId)
  if (!receiveCostItemList.length) {
    toast.error({ msg: '费用记录缺少编号，无法保存', duration: 1800 })
    return
  }
  saving.value = true
  try {
    await saveWaybillFee({ waybillId: waybillId.value, receiveCostItemList })
    editing[key] = false
    snapshot[key] = null
    markWaybillChanged(waybillId.value)
    toast.success({ msg: '费用已修改', duration: 1600 })
    await load()
  }
  catch (err) {
    toast.error({ msg: err instanceof Error ? err.message : '费用保存失败', duration: 1800 })
  }
  finally {
    saving.value = false
  }
}
</script>

<template>
  <view class="expense-page">
    <!-- 自绘导航栏（原型 .nav-bar：46px #2d7aff、返回箭头 + 居中标题） -->
    <view class="page-nav">
      <view class="page-nav__btn" @click="goBack">
        <view class="page-nav__back" />
      </view>
      <text class="page-nav__title">
        运单费用
      </text>
      <view class="page-nav__btn" />
    </view>

    <!-- 运单信息条（原型 .info-bar） -->
    <view class="info-bar">
      <text>运单号：</text>
      <text class="info-bar__strong">
        {{ info.waybillNumber || '—' }}
      </text>
      <template v-if="info.shipper">
        <text class="info-bar__item">
          货主：
        </text>
        <text class="info-bar__strong">
          {{ info.shipper }}
        </text>
      </template>
      <template v-if="info.vehicle">
        <text class="info-bar__item">
          车辆：
        </text>
        <text class="info-bar__strong">
          {{ info.vehicle }}
        </text>
      </template>
    </view>

    <view class="content">
      <view v-if="loading && !fee" class="expense-loading">
        <wd-loading />
      </view>

      <template v-else-if="fee">
        <view v-for="sec in sections" :key="sec.key" class="sec-card">
          <view class="sec-head" @click="toggleSection(sec.key)">
            <text class="sec-title">
              {{ sec.title }}
            </text>
            <view class="sec-actions" @click.stop>
              <template v-if="sec.open">
                <text v-if="readOnly" class="link-btn link-btn--muted">
                  已提交结算，不可修改
                </text>
                <template v-else-if="editing[sec.key]">
                  <text class="link-btn link-btn--muted" @click="cancelEdit(sec.key)">
                    取消
                  </text>
                  <text class="link-btn" @click="saveSection(sec.key)">
                    {{ saving ? '保存中…' : '保存' }}
                  </text>
                </template>
                <text v-else class="link-btn" @click="startEdit(sec.key)">
                  费用修改
                </text>
              </template>
              <view class="sec-arrow" :class="{ 'sec-arrow--open': sec.open }" />
            </view>
          </view>

          <template v-if="sec.open">
            <view class="fee-table">
              <view class="fee-row fee-row--head">
                <text class="fee-cell fee-cell--name">
                  费用名称
                </text>
                <text class="fee-cell fee-cell--amount">
                  {{ sec.amountLabel }}
                </text>
                <text class="fee-cell fee-cell--type">
                  费用类型
                </text>
              </view>

              <view
                v-for="(item, index) in sec.list"
                :key="item.costItemId || index"
                class="fee-row"
              >
                <text class="fee-cell fee-cell--name">
                  {{ item.costItemName || '--' }}
                </text>
                <view class="fee-cell fee-cell--amount">
                  <input
                    v-if="editing[sec.key]"
                    class="fee-input"
                    :value="inputs[inputKey(sec.key, index)]"
                    inputmode="decimal"
                    @input="onAmountInput(sec.key, index, $event)"
                  >
                  <text v-else>
                    {{ displayAmount(item.costAmount) }}
                  </text>
                </view>
                <text class="fee-cell fee-cell--type">
                  {{ sec.typeLabel }}
                </text>
              </view>

              <view v-if="!sec.list.length" class="fee-row fee-row--empty">
                <text class="fee-empty">
                  暂无{{ sec.typeLabel }}明细
                </text>
              </view>
            </view>

            <view class="fee-total">
              <text>合计</text>
              <text class="fee-total__value">
                {{ sectionTotal(sec) }}
              </text>
            </view>
          </template>
        </view>
      </template>

      <view v-else class="expense-empty">
        {{ error || '未找到费用信息' }}
      </view>
    </view>
  </view>
</template>

<style scoped>
.expense-page {
  display: flex;
  flex-direction: column;
  min-height: 100vh;
  background: #f7f7f7;
}

/* 自绘导航栏（原型 .nav-bar：46px #2d7aff、返回箭头 + 居中标题，右留 28 抵消返回键宽） */
.page-nav {
  position: sticky;
  top: 0;
  z-index: 10;
  display: flex;
  flex-shrink: 0;
  align-items: center;
  box-sizing: content-box;
  height: 46px;
  padding: var(--status-bar-height, 0px) 10px 0;
  color: #fff;
  background: #2d7aff;
}

.page-nav__btn {
  display: flex;
  flex-shrink: 0;
  align-items: center;
  justify-content: center;
  width: 28px;
  height: 28px;
}

.page-nav__btn:active {
  opacity: 0.75;
}

.page-nav__back {
  width: 11px;
  height: 11px;
  border-left: 2px solid #fff;
  border-bottom: 2px solid #fff;
  border-radius: 1px;
  transform: rotate(45deg);
}

.page-nav__title {
  flex: 1;
  overflow: hidden;
  font-size: 17px;
  font-weight: 600;
  text-align: center;
  white-space: nowrap;
  text-overflow: ellipsis;
}

/* 运单信息条（原型 .info-bar） */
.info-bar {
  flex-shrink: 0;
  padding: 10px 14px;
  font-size: 13px;
  line-height: 1.7;
  color: #555;
  background: #fff;
  border-bottom: 1px solid #eef0f4;
}

.info-bar__strong {
  font-weight: 600;
  color: #222;
}

/* 原型用全角空格分隔「运单号 / 货主 / 车辆」，这里改用外边距，避免模板里出现不规则空白 */
.info-bar__item {
  margin-left: 10px;
}

/* 原型 .content：padding 12px */
.content {
  flex: 1;
  padding: 12px;
}

.expense-loading {
  padding-top: 120px;
  text-align: center;
}

.expense-empty {
  padding-top: 110px;
  font-size: 14px;
  color: #999;
  text-align: center;
}

/* 原型 .sec-card */
.sec-card {
  margin-bottom: 14px;
  overflow: hidden;
  background: #fff;
  border-radius: 10px;
}

/* 原型 .sec-head */
.sec-head {
  display: flex;
  align-items: center;
  justify-content: space-between;
  padding: 13px 14px;
  background: linear-gradient(180deg, #eaf2ff, #f5f9ff);
}

.sec-head:active {
  opacity: 0.9;
}

.sec-title {
  font-size: 16px;
  font-weight: 700;
  color: #222;
}

.sec-actions {
  display: flex;
  align-items: center;
  gap: 16px;
}

.link-btn {
  font-size: 15px;
  color: #2d7aff;
  white-space: nowrap;
}

.link-btn--muted {
  color: #999;
}

/* 折叠/展开箭头：收起朝右，展开朝下 */
.sec-arrow {
  flex-shrink: 0;
  width: 8px;
  height: 8px;
  border-top: 1.6px solid #bbb;
  border-right: 1.6px solid #bbb;
  transform: rotate(45deg);
  transition: transform 0.2s;
}

.sec-arrow--open {
  transform: rotate(135deg);
}

/* 原型 .fee-table */
.fee-table {
  width: 100%;
}

.fee-row {
  display: flex;
  align-items: center;
  border-bottom: 1px solid #f5f5f5;
}

.fee-row:last-child {
  border-bottom: none;
}

.fee-row--head {
  border-bottom-color: #f0f0f0;
}

.fee-cell {
  box-sizing: border-box;
  padding: 13px 14px;
  font-size: 14px;
  color: #222;
  text-align: left;
  word-break: break-all;
}

.fee-row--head .fee-cell {
  font-weight: 700;
  color: #8a8f99;
}

.fee-cell--name {
  width: 40%;
}

.fee-cell--amount {
  width: 30%;
}

.fee-cell--type {
  width: 30%;
  color: #666;
}

/* 原型 .fee-amount input */
.fee-input {
  box-sizing: border-box;
  width: 100%;
  max-width: 110px;
  padding: 5px 8px;
  font-size: 14px;
  color: #222;
  background: #f7faff;
  border: 1px solid #d5e3ff;
  border-radius: 4px;
  outline: none;
}

.fee-row--empty {
  justify-content: center;
}

.fee-empty {
  padding: 16px 14px;
  font-size: 14px;
  color: #999;
}

/* 原型 .fee-total */
.fee-total {
  display: flex;
  align-items: center;
  justify-content: space-between;
  padding: 12px 14px;
  font-size: 14px;
  color: #666;
  background: #fafbfc;
  border-top: 1px solid #f0f0f0;
}

.fee-total__value {
  font-size: 16px;
  font-weight: 700;
  color: #f5222d;
}

.dark .expense-page {
  background: var(--wot-dark-background, #121212);
}

.dark .info-bar,
.dark .sec-card {
  background: var(--wot-dark-background2, #1a1a1a);
}

.dark .info-bar__strong,
.dark .sec-title,
.dark .fee-cell {
  color: rgba(255, 255, 255, 0.88);
}

.dark .sec-head {
  background: rgba(45, 122, 255, 0.12);
}

.dark .fee-total {
  background: rgba(255, 255, 255, 0.04);
}

.dark .fee-row {
  border-bottom-color: rgba(255, 255, 255, 0.08);
}

.dark .fee-input {
  color: #fff;
  background: rgba(255, 255, 255, 0.06);
  border-color: rgba(45, 122, 255, 0.4);
}
</style>
