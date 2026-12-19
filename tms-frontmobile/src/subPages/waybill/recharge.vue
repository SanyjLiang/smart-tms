<script lang="ts" setup>
import type { OilCard, WaybillCostItem, WaybillDetail, WaybillFee } from '@/api/business/types'
import type { WaybillDriverInfo } from '@/api/business/waybill'
import { onLoad } from '@dcloudio/uni-app'
import { computed, reactive, ref } from 'vue'
import { USE_MOCK } from '@/api/business/http'
import { fetchOilCardsByVehicle } from '@/api/business/oilcard'
import { PAY_STATUS, WAYBILL_STATUS } from '@/api/business/types'
import { fetchWaybillDetail, fetchWaybillDriverInfo, fetchWaybillFee, rechargeOilCard } from '@/api/business/waybill'
import { withSilentRequest } from '@/api/core/request-context'
import { useGlobalDialog } from '@/composables/useGlobalDialog'
import { useGlobalToast } from '@/composables/useGlobalToast'
import { isOilRecharged, markOilRecharged } from '@/composables/useOilRecharge'
import { markWaybillChanged } from '@/composables/useWaybillChanges'

/**
 * 油卡充值（严格对齐原型 waybill-recharge.html）。
 *
 * 结构：渐变导航栏「油卡充值」→ 基本信息卡（结算类型 / 结算对象 / 联系电话 /
 * 充值油卡* / 备注）→ 油卡应付明细卡（每项一张：费用名称 / 应付金额 / 费用类型）→ 吸底「提交」。
 *
 * 口径（原型 + C8 `OilCardRechargeDTO`）：
 * - 油卡充值从应付结算里剥离为独立流程，这里只展示应付明细里的「油卡」费用项；
 * - 必选充值油卡（选项来自 `GET /app/common/data-selection/query-oil-card?driverId=`）后弹确认框；
 * - 提交成功后本地记一笔已充值（`useOilRecharge`），列表卡片不再显示「油卡充值」。
 */
definePage({
  name: 'waybill-recharge',
  type: 'page',
  style: {
    // 原型 waybill-recharge.html 用自绘渐变导航栏（46px、#2d7aff→#1e6ef0、返回箭头 + 居中标题）
    navigationStyle: 'custom',
    titleNView: false,
    navigationBarTitleText: '油卡充值',
  },
})

const router = useRouter()
const toast = useGlobalToast()
const dialog = useGlobalDialog()

const waybillId = ref('')
const waybillNumber = ref('')
const detail = ref<WaybillDetail>()
const fee = ref<WaybillFee>()
/** 结算对象（司机）信息：详情缺失时由列表兜底补齐 */
const driver = reactive({ driverId: '', driverName: '', driverTelephone: '' })
const loading = ref(true)
const submitting = ref(false)
const error = ref('')

const cards = ref<OilCard[]>([])
const cardVisible = ref(false)
const oilCardId = ref('')
const remark = ref('')

/** 只取应付明细里的油卡费用项（原型 oilList） */
const oilItems = computed<WaybillCostItem[]>(() =>
  (fee.value?.payableCostList ?? []).filter(item => (item.costItemName ?? '').includes('油卡')),
)

const remarkCount = computed(() => `${remark.value.length}/140`)

const selectedCard = computed(() => cards.value.find(card => card.oilCardId === oilCardId.value))

const selectedCardText = computed(() => {
  const card = selectedCard.value
  if (!card)
    return ''
  return card.displayName ? `${card.oilCardNo}(${card.displayName})` : card.oilCardNo
})

/** 不可提交的原因（空串表示可提交） */
const ineligibleTip = computed(() => {
  const current = detail.value
  if (!current)
    return ''
  if (current.waybillStatus === WAYBILL_STATUS.CANCEL)
    return '运单已作废，不可提交油卡充值'
  if (current.waybillStatus !== WAYBILL_STATUS.COMPLETE)
    return '运单未运输完成，不可提交油卡充值'
  if (current.payStatus != null && current.payStatus !== PAY_STATUS.NO_APPLY)
    return '该运单已提交应付结算，不可再提交油卡充值'
  if (isOilRecharged(waybillId.value))
    return '该运单已提交过油卡充值'
  return ''
})

const canSubmit = computed(() => !ineligibleTip.value)

function displayMoney(value?: number) {
  return Number(value) || 0
}

/** 导航栏返回：有历史就回退，直接打开时回运单列表 */
function goBack() {
  if (getCurrentPages().length > 1)
    uni.navigateBack()
  else
    uni.switchTab({ url: '/pages/waybill/index' })
}

async function load() {
  if (!waybillId.value) {
    loading.value = false
    toast.error({ msg: '缺少运单参数，无法提交油卡充值', duration: 1800 })
    return
  }
  loading.value = true
  error.value = ''
  try {
    const [detailData, feeData] = await Promise.all([
      fetchWaybillDetail(waybillId.value),
      fetchWaybillFee(waybillId.value),
    ])
    detail.value = detailData
    fee.value = feeData
    if (!waybillNumber.value)
      waybillNumber.value = detailData.waybillNumber || feeData.waybillNumber || ''

    // 司机信息（结算对象 / 联系电话 / 油卡归属）：详情缺字段时按列表兜底
    let info: WaybillDriverInfo = {
      driverId: detailData.driverId,
      driverName: detailData.driverName,
      driverTelephone: detailData.driverTelephone,
    }
    if (!info.driverId && !info.driverName && !info.driverTelephone)
      info = await fetchWaybillDriverInfo(waybillId.value, waybillNumber.value)
    driver.driverId = info.driverId || ''
    driver.driverName = info.driverName || ''
    driver.driverTelephone = info.driverTelephone || ''

    // 充值油卡：司机名下的油卡（失败不影响页面；mock 没有司机 ID 也返回油卡列表）
    if (driver.driverId || USE_MOCK) {
      try {
        cards.value = await withSilentRequest(() => fetchOilCardsByVehicle(undefined, { driverId: driver.driverId || undefined }))
      }
      catch {
        cards.value = []
      }
    }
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
  void load()
})

/* ==================== 充值油卡（底部抽屉，原型 TmsDrawer） ==================== */

function openCardPicker() {
  if (submitting.value)
    return
  if (!cards.value.length) {
    toast.info({ msg: '该司机暂无可选油卡', duration: 1600 })
    return
  }
  cardVisible.value = true
}

function pickCard(card: OilCard) {
  oilCardId.value = card.oilCardId
  cardVisible.value = false
}

function cardText(card: OilCard) {
  return card.displayName ? `${card.oilCardNo}(${card.displayName})` : card.oilCardNo
}

/* ==================== 提交 ==================== */

function submit() {
  if (submitting.value)
    return
  if (!canSubmit.value) {
    toast.info({ msg: ineligibleTip.value, duration: 1800 })
    return
  }
  if (!oilCardId.value) {
    toast.error({ msg: '请选择充值油卡', duration: 1800 })
    return
  }
  dialog.confirm({
    msg: '确认提交油卡充值吗？',
    success: ({ action }) => {
      if (action === 'confirm')
        void doSubmit()
    },
  })
}

async function doSubmit() {
  if (submitting.value)
    return
  submitting.value = true
  try {
    await rechargeOilCard({
      waybillId: waybillId.value,
      oilCardId: oilCardId.value,
      remark: remark.value.trim() || undefined,
    })
    markOilRecharged(waybillId.value)
    markWaybillChanged(waybillId.value)
    toast.success({ msg: '已提交油卡充值', duration: 1400 })
    setTimeout(() => router.back(), 900)
  }
  catch (err) {
    toast.error({ msg: err instanceof Error ? err.message : '提交油卡充值失败', duration: 2000 })
  }
  finally {
    submitting.value = false
  }
}
</script>

<template>
  <view class="recharge-page">
    <!-- 自绘渐变导航栏（原型 .nav-bar） -->
    <view class="page-nav">
      <view class="page-nav__btn" @click="goBack">
        <view class="page-nav__back" />
      </view>
      <text class="page-nav__title">
        油卡充值
      </text>
      <view class="page-nav__btn" />
    </view>

    <view class="content">
      <view v-if="loading && !fee" class="recharge-loading">
        <wd-loading />
      </view>

      <view v-else-if="error && !fee" class="recharge-empty">
        {{ error }}
        <view class="recharge-empty__btn" @click="load">
          重新加载
        </view>
      </view>

      <template v-else>
        <!-- 基本信息 -->
        <view class="card">
          <view class="sec-title">
            基本信息
          </view>

          <view class="f-row">
            <text class="f-row__label">
              结算类型
            </text>
            <text class="f-row__value">
              油卡
            </text>
          </view>

          <view class="f-row">
            <text class="f-row__label">
              结算对象
            </text>
            <text class="f-row__value">
              {{ driver.driverName || '--' }}
            </text>
          </view>

          <view class="f-row">
            <text class="f-row__label">
              联系电话
            </text>
            <text class="f-row__value">
              {{ driver.driverTelephone || '--' }}
            </text>
          </view>

          <view class="f-row f-row--select" @click="openCardPicker">
            <text class="f-row__label f-row__label--req">
              充值油卡
            </text>
            <text class="f-row__value" :class="{ 'is-placeholder': !selectedCardText }">
              {{ selectedCardText || '请选择充值油卡' }}
            </text>
            <view class="f-row__arrow" />
          </view>

          <view class="f-row f-row--area">
            <text class="f-row__label f-row__label--area">
              备注
            </text>
            <view class="ta-wrap">
              <textarea
                v-model="remark"
                class="ta-wrap__input"
                :maxlength="140"
                placeholder="请输入备注"
              />
              <text class="ta-wrap__counter">
                {{ remarkCount }}
              </text>
            </view>
          </view>
        </view>

        <!-- 油卡应付明细（每项一张卡，与原型 payCards 一致） -->
        <view v-for="(item, index) in oilItems" :key="item.costItemId || index" class="card">
          <view class="sec-title">
            {{ waybillNumber || fee?.waybillNumber || '--' }}
          </view>
          <view class="f-row">
            <text class="f-row__label">
              费用名称
            </text>
            <text class="f-row__value f-row__value--strong">
              {{ item.costItemName || '--' }}
            </text>
          </view>
          <view class="f-row">
            <text class="f-row__label">
              应付金额
            </text>
            <text class="f-row__value f-row__value--strong">
              {{ displayMoney(item.costAmount) }}
            </text>
          </view>
          <view class="f-row">
            <text class="f-row__label">
              费用类型
            </text>
            <text class="f-row__value f-row__value--strong">
              应付
            </text>
          </view>
        </view>

        <view v-if="!oilItems.length" class="card">
          <view class="sec-title">
            {{ waybillNumber || fee?.waybillNumber || '--' }}
          </view>
          <view class="recharge-empty-row">
            暂无油卡应付明细
          </view>
        </view>

        <view v-if="ineligibleTip" class="recharge-tip">
          {{ ineligibleTip }}
        </view>
      </template>
    </view>

    <!-- 吸底提交（原型 .foot） -->
    <view class="foot">
      <view class="foot__btn" :class="{ 'is-disabled': submitting || !canSubmit }" @click="submit">
        {{ submitting ? '提交中…' : '提交' }}
      </view>
    </view>

    <!-- 充值油卡底部抽屉（原型 TmsDrawer：请选择） -->
    <wd-popup v-model="cardVisible" position="bottom" round safe-area-inset-bottom>
      <view class="sheet">
        <view class="sheet__title">
          请选择
        </view>
        <view class="sheet__list">
          <view
            v-for="card in cards"
            :key="card.oilCardId"
            class="sheet__item"
            :class="{ 'is-active': oilCardId === card.oilCardId }"
            @click="pickCard(card)"
          >
            {{ cardText(card) }}
          </view>
        </view>
        <view class="sheet__cancel" @click="cardVisible = false">
          取消
        </view>
      </view>
    </wd-popup>
  </view>
</template>

<style scoped>
.recharge-page {
  min-height: 100vh;
  padding-bottom: calc(84px + env(safe-area-inset-bottom));
  background: #f5f6f8;
}

/* 自绘导航栏（原型 .nav-bar：渐变 46px，44×44 返回键，17px 居中标题） */
.page-nav {
  position: sticky;
  top: 0;
  z-index: 10;
  display: flex;
  align-items: center;
  box-sizing: content-box;
  height: 46px;
  padding: var(--status-bar-height, 0px) 6px 0;
  color: #fff;
  background: linear-gradient(135deg, #2d7aff, #1e6ef0);
}

.page-nav__btn {
  display: flex;
  flex-shrink: 0;
  align-items: center;
  justify-content: center;
  width: 44px;
  height: 44px;
}

.page-nav__btn:active {
  opacity: 0.75;
}

.page-nav__back {
  display: block;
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

.content {
  padding-bottom: 10px;
}

.recharge-loading {
  padding-top: 120px;
  text-align: center;
}

.recharge-empty {
  padding-top: 110px;
  font-size: 14px;
  color: #999;
  text-align: center;
}

.recharge-empty__btn {
  display: inline-block;
  padding: 6px 18px;
  margin-top: 12px;
  font-size: 14px;
  color: #2d7aff;
  border: 1px solid #2d7aff;
  border-radius: 16px;
}

/* 原型 .card */
.card {
  padding: 2px 16px 14px;
  margin: 10px 12px;
  background: #fff;
  border-radius: 10px;
}

/* 原型 .sec-title：4×16 蓝条 + 17px 标题 */
.sec-title {
  display: flex;
  align-items: center;
  height: 52px;
  font-size: 17px;
  font-weight: 600;
  color: #222;
}

.sec-title::before {
  width: 4px;
  height: 16px;
  margin-right: 10px;
  content: '';
  background: #2d7aff;
  border-radius: 2px;
}

/* 原型 .f-row */
.f-row {
  display: flex;
  align-items: center;
  min-height: 52px;
  border-bottom: 1px solid #f0f0f0;
}

.f-row:last-child {
  border-bottom: none;
}

.f-row--select:active {
  background: #f7f9fc;
}

/* 原型 .lab：宽 92、15px 600、必填 `*` 绝对定位在左侧 */
.f-row__label {
  position: relative;
  flex-shrink: 0;
  width: 92px;
  font-size: 15px;
  font-weight: 600;
  color: #333;
}

.f-row__label--req::before {
  position: absolute;
  top: 0;
  left: -10px;
  color: #f56c6c;
  content: '*';
}

/* 原型 .val */
.f-row__value {
  flex: 1;
  min-width: 0;
  overflow: hidden;
  font-size: 15px;
  color: #333;
  white-space: nowrap;
  text-overflow: ellipsis;
}

.f-row__value--strong {
  font-weight: 600;
}

.f-row__value.is-placeholder {
  color: #bbb;
}

/* 原型 .arrow */
.f-row__arrow {
  flex-shrink: 0;
  width: 8px;
  height: 8px;
  margin-left: 8px;
  border-top: 1.6px solid #ccc;
  border-right: 1.6px solid #ccc;
  transform: rotate(45deg);
}

/* 原型 .f-row.area */
.f-row--area {
  align-items: flex-start;
  padding: 12px 0;
}

.f-row__label--area {
  padding-top: 8px;
}

/* 原型 .ta-wrap */
.ta-wrap {
  position: relative;
  flex: 1;
  border: 1px solid #eee;
  border-radius: 6px;
}

.ta-wrap__input {
  box-sizing: border-box;
  width: 100%;
  min-height: 66px;
  padding: 10px 10px 22px;
  font-size: 14px;
  line-height: 1.5;
  color: #333;
  background: transparent;
  border: none;
  border-radius: 6px;
  outline: none;
  resize: none;
}

.ta-wrap__counter {
  position: absolute;
  right: 10px;
  bottom: 6px;
  font-size: 12px;
  color: #bbb;
}

.recharge-empty-row {
  padding: 16px 0;
  font-size: 14px;
  color: #999;
  text-align: center;
}

.recharge-tip {
  padding: 8px 14px;
  margin-bottom: 10px;
  font-size: 13px;
  color: #e6a23c;
  text-align: center;
}

/* 原型 .foot：吸底，单个整宽主按钮 */
.foot {
  position: fixed;
  right: 0;
  bottom: 0;
  left: 0;
  z-index: 10;
  display: flex;
  gap: 12px;
  padding: 10px 14px calc(10px + env(safe-area-inset-bottom));
  background: #fff;
  border-top: 1px solid #eee;
}

.foot__btn {
  flex: 1;
  height: 46px;
  font-size: 16px;
  line-height: 46px;
  color: #fff;
  text-align: center;
  background: #2d7aff;
  border: 1px solid transparent;
  border-radius: 6px;
}

.foot__btn:active {
  background: #1e6ef0;
}

.foot__btn.is-disabled {
  opacity: 0.6;
}

/* 底部抽屉 */
.sheet {
  padding: 16px 16px calc(12px + env(safe-area-inset-bottom));
}

.sheet__title {
  margin-bottom: 10px;
  font-size: 16px;
  font-weight: 600;
  color: #222;
  text-align: center;
}

.sheet__list {
  max-height: 50vh;
  overflow-y: auto;
}

.sheet__item {
  padding: 13px 8px;
  font-size: 15px;
  color: #333;
  text-align: center;
  border-bottom: 1px solid #f0f0f0;
}

.sheet__item.is-active {
  font-weight: 600;
  color: #2d7aff;
}

.sheet__cancel {
  padding: 13px 0 4px;
  font-size: 15px;
  color: #666;
  text-align: center;
}

.dark .recharge-page {
  background: var(--wot-dark-background, #121212);
}

.dark .card {
  background: var(--wot-dark-background2, #1a1a1a);
}

.dark .sec-title,
.dark .f-row__label,
.dark .f-row__value,
.dark .ta-wrap__input {
  color: rgba(255, 255, 255, 0.88);
}

.dark .f-row {
  border-bottom-color: rgba(255, 255, 255, 0.08);
}

.dark .ta-wrap {
  border-color: rgba(255, 255, 255, 0.14);
}

.dark .foot {
  background: #1c1c1e;
  border-top-color: rgba(255, 255, 255, 0.08);
}

.dark .sheet__title,
.dark .sheet__item {
  color: rgba(255, 255, 255, 0.88);
}

.dark .sheet__item {
  border-bottom-color: rgba(255, 255, 255, 0.08);
}
</style>
