<script lang="ts" setup>
import type { VoucherType } from '@/api/business/types'
import { onLoad, onShow } from '@dcloudio/uni-app'
import { computed, ref } from 'vue'
import { VOUCHER_TYPE, WAYBILL_STATUS } from '@/api/business/types'
import { updateLeadSeal } from '@/api/business/waybill'
import { useGlobalToast } from '@/composables/useGlobalToast'
import { markWaybillChanged } from '@/composables/useWaybillChanges'
import { useWaybillDetail } from '@/composables/useWaybillDetail'

/**
 * 运单详情（严格对齐原型 driver/waybill/waybill-detail.html）。
 *
 * 区块顺序：基本信息 → 货物信息 → 线路信息 → 装卸货记录。
 * 非「运输中」整页只读：铅封号点击提示「该运单不可修改」，装卸货记录隐藏装货/卸货入口。
 *
 * 接口：`GET /waybill/query-one?waybillId=`；
 * 铅封号修改走 `PUT /waybill/modify-lead-seal`（body 用运单号 + 新铅封号）。
 */
definePage({
  name: 'waybill-detail',
  type: 'page',
  style: {
    // 原型 waybill-detail.html 用自绘的渐变导航栏（46px、#2d7aff→#1e6ef0、
    // 左返回箭头 + 居中标题），所以关掉系统导航栏自己画。
    navigationStyle: 'custom',
    titleNView: false,
    navigationBarTitleText: '运单详情',
  },
})

const router = useRouter()
const toast = useGlobalToast()

const waybillId = ref('')
const { detail, loading, error, load } = useWaybillDetail(waybillId)

const editable = computed(() => detail.value?.waybillStatus === WAYBILL_STATUS.TRANSPORT)

const sealVisible = ref(false)
const sealValue = ref('')
const sealSaving = ref(false)

onLoad((options) => {
  waybillId.value = String(options?.waybillId ?? options?.id ?? '')
})

onShow(() => {
  // 没带 waybillId 也走一次 load：useWaybillDetail 会把 error 置成「缺少运单参数」，
  // 页面据此给提示，而不是停在「未找到该运单」这种含糊文案
  void load()
})

/** 导航栏返回：能回退就回退，直接进详情页（无历史）时回运单列表 */
function goBack() {
  if (getCurrentPages().length > 1)
    uni.navigateBack()
  else
    uni.switchTab({ url: '/pages/waybill/index' })
}

function openSealSheet() {
  sealValue.value = detail.value?.leadSealNumber ?? ''
  sealVisible.value = true
}

/** 铅封号更新：`PUT /waybill/modify-lead-seal`（运单号定位，仅运输中可改） */
async function saveSeal() {
  if (sealSaving.value)
    return
  const value = sealValue.value.trim()
  if (!value) {
    toast.error({ msg: '请输入铅封号', duration: 1600 })
    return
  }
  const waybillNumber = detail.value?.waybillNumber
  if (!waybillNumber) {
    toast.error({ msg: '缺少运单号，无法更新铅封号', duration: 1600 })
    return
  }
  sealSaving.value = true
  try {
    await updateLeadSeal(waybillNumber, value, waybillId.value, detail.value?.leadSealNumber)
    if (detail.value)
      detail.value.leadSealNumber = value
    sealVisible.value = false
    // 批注：铅封号变了也属于「本单有变化」，打标记让列表返回时原地刷新
    markWaybillChanged(waybillId.value)
    toast.success({ msg: '铅封号已更新', duration: 1600 })
  }
  catch (err) {
    toast.error({ msg: err instanceof Error ? err.message : '铅封号更新失败', duration: 1800 })
  }
  finally {
    sealSaving.value = false
  }
}

/**
 * 装卸货记录卡片右上角的「上传」入口（原型 waybill-detail.html 的单个 .up-btn）。
 *
 * 原型规则 nextLuType()：按已有记录里**最新一条**的类型取反——
 * 没有任何记录时默认「装货」；最新一条是装货则下一次默认卸货，反之亦然。
 */
const isLoadType = (type: VoucherType) => type === VOUCHER_TYPE.LOAD || type === VOUCHER_TYPE.LOAD_CONTAINER

function nextLuType(): VoucherType {
  const records = detail.value?.voucherVOList ?? []
  if (!records.length)
    return VOUCHER_TYPE.LOAD
  // 按时间挑最新一条（没有时间的排最前，原型就是这么处理的）
  const latest = [...records].sort((a, b) =>
    String(a.handleTime || a.createTime || '').localeCompare(String(b.handleTime || b.createTime || '')),
  ).pop()
  return latest && isLoadType(latest.type) ? VOUCHER_TYPE.UNLOAD : VOUCHER_TYPE.LOAD
}

/** 点「上传」：带上取反后的默认类型进凭证页 */
function openVoucher() {
  if (!editable.value) {
    toast.info({ msg: '仅运输中的运单可编辑装卸货', duration: 1600 })
    return
  }
  goVoucher({ type: nextLuType() })
}

/**
 * 进凭证页。
 *
 * @param voucher 目标类型 + 可选的记录 ID
 * @param voucher.type 装货 / 卸货；只有类型时由凭证页按类型查已有记录
 * @param voucher.waybillPathId 记录查询口径 ID
 * @param voucher.waybillVoucherId 记录修改口径 ID（评审 P0-3/P0-4）
 */
function goVoucher(voucher: { type: VoucherType, waybillPathId?: string, waybillVoucherId?: string }) {
  router.push({
    name: 'waybill-voucher',
    // 批注：@wot-ui/router 按 name 跳转只认 params（会拼成 URL query），写 query 会被丢掉
    params: {
      waybillId: waybillId.value,
      waybillNumber: detail.value?.waybillNumber ?? '',
      type: String(voucher.type),
      waybillPathId: voucher.waybillPathId ?? '',
      waybillVoucherId: voucher.waybillVoucherId ?? '',
      from: 'detail',
    },
  })
}

/* 批注：原型 waybill-detail.html 详情页是只读页（无底部动作栏），
 * 接单 / 完成 / 应付结算 / 油卡充值 / 费用 / 作废 等操作入口都在运单列表卡片上。 */
</script>

<template>
  <view class="waybill-detail">
    <!-- 自绘导航栏（原型 .nav-bar：46px 渐变蓝 + 返回箭头 + 居中标题） -->
    <view class="page-nav">
      <view class="page-nav__btn" @click="goBack">
        <view class="page-nav__back" />
      </view>
      <text class="page-nav__title">
        运单详情
      </text>
      <view class="page-nav__btn" />
    </view>
    <view v-if="loading && !detail" class="waybill-detail__loading">
      <wd-loading />
    </view>

    <view v-else-if="error && !detail" class="waybill-detail__error">
      <text class="waybill-detail__error-text">
        {{ error }}
      </text>
      <view class="waybill-detail__error-actions">
        <view v-if="waybillId" class="waybill-detail__retry" @click="load">
          重新加载
        </view>
        <view class="waybill-detail__retry" @click="router.back()">
          返回
        </view>
      </view>
    </view>

    <template v-else-if="detail">
      <waybill-base-info :data="detail" :editable="editable" @edit-seal="openSealSheet" />
      <waybill-cargo-table :items="detail.goodsList" />
      <waybill-route-info :paths="detail.pathList" />
      <waybill-load-record
        :vouchers="detail.voucherVOList"
        :waybill-id="waybillId"
        :editable="editable"
        @upload="openVoucher"
      />
    </template>

    <view v-else class="waybill-detail__empty">
      未找到该运单
    </view>

    <!-- 铅封号弹层（圆角 16，底部「更新」50px/圆角 25） -->
    <wd-popup v-model="sealVisible" position="bottom" round safe-area-inset-bottom>
      <view class="seal">
        <view class="seal__head">
          <text class="seal__cancel" @click="sealVisible = false">
            取消
          </text>
          <text class="seal__title">
            铅封号
          </text>
          <text class="seal__placeholder" />
        </view>
        <view class="seal__body">
          <input v-model="sealValue" class="seal__input" placeholder="请输入铅封号">
        </view>
        <view class="seal__foot">
          <view class="seal__btn" :class="{ 'is-disabled': !sealValue.trim() || sealSaving }" @click="saveSeal">
            更新
          </view>
        </view>
      </view>
    </wd-popup>
  </view>
</template>

<style scoped>
.waybill-detail {
  min-height: 100vh;
  padding-bottom: 16px;
  background: #f5f6f8;
}

/* 自绘导航栏：严格对照原型 .nav-bar / .nav-btn / .ic-back / .nav-title */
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
  align-items: center;
  justify-content: center;
  width: 44px;
  height: 44px;
  flex-shrink: 0;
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

.waybill-detail__loading {
  padding-top: 120px;
  text-align: center;
}

.waybill-detail__error {
  display: flex;
  flex-direction: column;
  align-items: center;
  gap: 12px;
  padding-top: 120px;
}

.waybill-detail__error-text {
  font-size: 14px;
  color: #999;
}

.waybill-detail__error-actions {
  display: flex;
  gap: 12px;
}

.waybill-detail__retry {
  padding: 8px 20px;
  font-size: 14px;
  color: #2d7aff;
  border: 1px solid #2d7aff;
  border-radius: 4px;
}

.waybill-detail__empty {
  padding-top: 120px;
  font-size: 14px;
  color: #999;
  text-align: center;
}

.seal {
  padding: 0 16px;
}

.seal__head {
  display: flex;
  align-items: center;
  justify-content: space-between;
  height: 50px;
}

.seal__cancel {
  min-width: 56px;
  font-size: 15px;
  color: #999;
}

.seal__title {
  font-size: 16px;
  font-weight: 600;
  color: #222;
}

.seal__placeholder {
  min-width: 56px;
}

.seal__body {
  padding: 16px 0;
}

.seal__input {
  height: 50px;
  padding: 0 14px;
  font-size: 15px;
  color: #222;
  background: #f7f7f7;
  border-radius: 10px;
}

.seal__foot {
  padding: 6px 0 calc(16px + env(safe-area-inset-bottom));
}

.seal__btn {
  height: 50px;
  font-size: 16px;
  line-height: 50px;
  color: #fff;
  text-align: center;
  background: #2d7aff;
  border-radius: 25px;
  box-shadow: 0 6px 16px rgba(45, 122, 255, 0.3);
}

.seal__btn.is-disabled {
  background: #bcc3cd;
  box-shadow: none;
}

.dark .waybill-detail {
  background: var(--wot-dark-background, #121212);
}

.dark .seal__title,
.dark .seal__input {
  color: rgba(255, 255, 255, 0.9);
}

.dark .seal__input {
  background: rgba(255, 255, 255, 0.08);
}
</style>
