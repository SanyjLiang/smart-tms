<script lang="ts" setup>
import type { VoucherType, WaybillDetail, WaybillVoucher } from '@/api/business/types'
import { onLoad, onShow } from '@dcloudio/uni-app'
import { computed, ref } from 'vue'
import { VOUCHER_TYPE_LABEL } from '@/api/business/dict'
import { VOUCHER_TYPE, WAYBILL_STATUS } from '@/api/business/types'
import { fetchWaybillDetail } from '@/api/business/waybill'
import { formatDateTime } from '@/utils/format'

/**
 * 装卸货记录（严格对齐原型 driver/waybill/waybill-loadunload.html）。
 *
 * 信息条 → 截单提示（非运输中）→ 「装卸货记录」卡（共 n 次 + 每条记录 + 编辑胶囊）
 * → 底部固定「新增装卸货」（截单后整栏隐藏）。
 *
 * 接口口径：`GET /waybill/query-one` 的 `goodsHandleRecordList` 只有数量（评审 P0-4），
 * 所以摘要用 `voucherNumber / sceneNumber / poundListNumber`；编辑要带记录 ID（评审 P0-3）。
 */
definePage({
  name: 'waybill-loadunload',
  type: 'page',
  style: {
    // 原型 waybill-loadunload.html 用自绘蓝色导航栏（46px、#2d7aff、返回箭头 + 居中标题）
    navigationStyle: 'custom',
    titleNView: false,
    navigationBarTitleText: '装卸货记录',
  },
})

const router = useRouter()

const waybillId = ref('')
const detail = ref<WaybillDetail>()
const loading = ref(false)

const editable = computed(() => detail.value?.waybillStatus === WAYBILL_STATUS.TRANSPORT)

const vouchers = computed(() => {
  const list = detail.value?.voucherVOList ?? []
  const order = [VOUCHER_TYPE.LOAD, VOUCHER_TYPE.UNLOAD, VOUCHER_TYPE.LOAD_CONTAINER, VOUCHER_TYPE.UNLOAD_CONTAINER]
  return [...list].sort((a, b) => order.indexOf(a.type) - order.indexOf(b.type))
})

const addressLine = computed(() => {
  const paths = detail.value?.pathList ?? []
  const placing = paths.find(item => item.type === 2)
  const unloading = paths.find(item => item.type === 3)
  const join = (path?: typeof placing) => (path ? [path.provinceName, path.cityName, path.address].filter(Boolean).join('') : '--')
  return `${join(placing)} → ${join(unloading)}`
})

async function load() {
  if (!waybillId.value)
    return
  loading.value = true
  try {
    detail.value = await fetchWaybillDetail(waybillId.value)
  }
  finally {
    loading.value = false
  }
}

onLoad((options) => {
  waybillId.value = String(options?.waybillId ?? '')
})

onShow(() => {
  void load()
})

/**
 * 新增时的默认类型：按最近一条记录取反（原型 nextLuType 规则：装完卸、卸完装）。
 *
 * 进凭证页后仍可切换类型，切换会按新类型加载已有记录，所以这里只是给个合理默认值。
 */
function nextVoucherType(): VoucherType {
  const latest = [...vouchers.value]
    .sort((a, b) => String(a.handleTime ?? a.createTime ?? '').localeCompare(String(b.handleTime ?? b.createTime ?? '')))
    .pop()
  if (!latest)
    return VOUCHER_TYPE.LOAD
  return latest.type === VOUCHER_TYPE.UNLOAD ? VOUCHER_TYPE.LOAD : VOUCHER_TYPE.UNLOAD
}

/** 导航栏返回：有历史就回退，直接打开时回运单列表 */
function goBack() {
  if (getCurrentPages().length > 1)
    uni.navigateBack()
  else
    uni.switchTab({ url: '/pages/waybill/index' })
}

/**
 * 新增 / 编辑装卸货。
 *
 * @param voucher 传入记录=编辑（带记录 ID 精确定位）；不传=新增，类型按最近记录取反
 */
function goVoucher(voucher?: WaybillVoucher) {
  router.push({
    name: 'waybill-voucher',
    // 批注：@wot-ui/router 按 name 跳转只认 params（会拼成 URL query），写 query 会被丢掉
    params: {
      waybillId: waybillId.value,
      waybillNumber: detail.value?.waybillNumber ?? '',
      type: String(voucher?.type ?? nextVoucherType()),
      waybillPathId: voucher?.waybillPathId ?? '',
      waybillVoucherId: voucher?.waybillVoucherId ?? '',
      from: 'loadunload',
    },
  })
}

function summary(voucher: WaybillVoucher) {
  const parts: string[] = []
  if (voucher.poundListQuantity != null)
    parts.push(`磅重 ${Number(voucher.poundListQuantity).toFixed(2)}`)
  parts.push(`凭证 ${voucher.attachment.length || voucher.voucherNumber || 0} 张`)
  parts.push(`人车合影 ${voucher.sceneAttachment.length || voucher.sceneNumber || 0} 张`)
  parts.push(`磅单 ${voucher.poundListAttachment.length || voucher.poundListNumber || 0} 张`)
  return parts.join(' · ')
}

function tagStyle(type: number) {
  const isLoad = type === VOUCHER_TYPE.LOAD || type === VOUCHER_TYPE.LOAD_CONTAINER
  return isLoad
    ? { color: '#2d7aff', background: '#eef4ff' }
    : { color: '#ff8f1f', background: '#fff4e8' }
}
</script>

<template>
  <view class="loadunload">
    <!-- 自绘导航栏（原型 .nav-bar：46px #2d7aff + 返回箭头 + 居中标题） -->
    <view class="page-nav">
      <view class="page-nav__btn" @click="goBack">
        <view class="page-nav__back" />
      </view>
      <text class="page-nav__title">
        装卸货记录
      </text>
      <view class="page-nav__btn" />
    </view>
    <!-- 直接打开本页（没带运单参数）时给明确提示，避免白屏让人以为页面坏了 -->
    <view v-if="!waybillId" class="loadunload__missing">
      <text class="loadunload__missing-text">
        缺少运单参数，无法查看装卸货记录
      </text>
      <text class="loadunload__missing-tip">
        请从「运单列表 → 装卸货」或「运单详情 → 装货/卸货」进入
      </text>
      <view class="loadunload__missing-btn" @click="router.back()">
        返回
      </view>
    </view>

    <view v-else-if="loading && !detail" class="loadunload__loading">
      <wd-loading />
    </view>

    <template v-else-if="detail">
      <view class="loadunload__info">
        <view class="loadunload__info-line">
          <text class="loadunload__info-item">
            运单号：<text class="loadunload__strong">
              {{ detail.waybillNumber }}
            </text>
          </text>
          <text class="loadunload__info-item">
            车辆：<text class="loadunload__strong">
              {{ detail.vehicleNumber || '--' }}
            </text>
          </text>
          <text class="loadunload__info-item">
            司机：<text class="loadunload__strong">
              {{ detail.driverName || '--' }}
            </text>
          </text>
        </view>
        <view class="loadunload__info-line">
          {{ addressLine }}
        </view>
      </view>

      <view v-if="!editable" class="loadunload__cutoff">
        该运单已截单，不可再装卸货
      </view>

      <view class="loadunload__card">
        <view class="loadunload__card-head">
          <text class="loadunload__card-title">
            装卸货记录
          </text>
          <text class="loadunload__card-count">
            共 {{ vouchers.length }} 次
          </text>
        </view>

        <view v-for="voucher in vouchers" :key="voucher.type" class="loadunload__item">
          <!-- 原型三栏：左列装/卸标签、中间时间 + 摘要、右侧编辑胶囊 -->
          <text class="loadunload__tag" :style="tagStyle(voucher.type)">
            {{ VOUCHER_TYPE_LABEL[voucher.type] }}
          </text>
          <view class="loadunload__item-main">
            <text class="loadunload__time">
              {{ formatDateTime(voucher.createTime) }}
            </text>
            <text class="loadunload__summary">
              {{ summary(voucher) }}
            </text>
          </view>
          <view v-if="editable" class="loadunload__edit" @click="goVoucher(voucher)">
            编辑
          </view>
        </view>

        <view v-if="!vouchers.length" class="loadunload__empty">
          暂无装卸货记录
          <text v-if="editable" class="loadunload__empty-tip">
            点击下方「新增装卸货」上传凭证
          </text>
        </view>
      </view>
    </template>

    <!-- 有运单参数但没取到数据（接口失败 / 运单不存在）时的兜底，同样不留白屏 -->
    <view v-else-if="!loading" class="loadunload__missing">
      <text class="loadunload__missing-text">
        未取到运单信息
      </text>
      <text class="loadunload__missing-tip">
        运单可能已作废，或接口异常，请返回重试
      </text>
      <view class="loadunload__missing-btn" @click="router.back()">
        返回
      </view>
    </view>

    <view v-if="editable" class="loadunload__foot">
      <view class="loadunload__btn" @click="goVoucher()">
        新增装卸货
      </view>
    </view>
  </view>
</template>

<style scoped>
.loadunload {
  min-height: 100vh;
  padding-bottom: calc(76px + env(safe-area-inset-bottom));
  background: #f7f7f7;
}

/* 自绘导航栏（原型 .nav-bar：46px #2d7aff、返回箭头 + 居中标题，右留 28 抵消返回键宽） */
.page-nav {
  position: sticky;
  top: 0;
  z-index: 10;
  display: flex;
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

.loadunload__loading {
  padding-top: 120px;
  text-align: center;
}

/* 缺参数 / 取不到数据时的整页提示 */
.loadunload__missing {
  display: flex;
  flex-direction: column;
  align-items: center;
  gap: 10px;
  padding-top: 120px;
}

.loadunload__missing-text {
  font-size: 15px;
  color: #666;
}

.loadunload__missing-tip {
  padding: 0 32px;
  font-size: 12px;
  line-height: 1.6;
  color: #aaa;
  text-align: center;
}

.loadunload__missing-btn {
  padding: 8px 24px;
  margin-top: 6px;
  font-size: 14px;
  color: #2d7aff;
  border: 1px solid #2d7aff;
  border-radius: 18px;
}

.loadunload__info {
  padding: 10px 14px;
  font-size: 13px;
  line-height: 1.7;
  color: #555;
  background: #f6f9ff;
  border-bottom: 1px solid #eef2f9;
}

.loadunload__strong {
  font-weight: 600;
  color: #222;
}

.loadunload__info-item {
  margin-right: 14px;
}

.loadunload__cutoff {
  margin: 12px 12px 0;
  padding: 10px 12px;
  font-size: 13px;
  color: #e6a23c;
  background: #fff7e8;
  border: 1px solid #ffe0b2;
  border-radius: 8px;
}

.loadunload__card {
  margin: 12px 12px 0;
  background: #fff;
  border-radius: 10px;
}

.loadunload__card-head {
  display: flex;
  align-items: center;
  justify-content: space-between;
  padding: 14px;
}

.loadunload__card-title {
  font-size: 16px;
  font-weight: 700;
  color: #222;
}

.loadunload__card-count {
  font-size: 12px;
  color: #999;
}

.loadunload__item {
  display: flex;
  align-items: flex-start;
  gap: 10px;
  padding: 14px;
  border-bottom: 1px solid #f0f0f0;
}

.loadunload__item:last-child {
  border-bottom: none;
}

.loadunload__item-main {
  flex: 1;
  min-width: 0;
}

.loadunload__tag {
  flex-shrink: 0;
  padding: 2px 8px;
  font-size: 12px;
  line-height: 1.6;
  border-radius: 4px;
}

.loadunload__time {
  font-size: 15px;
  font-weight: 600;
  color: #222;
  word-break: break-all;
}

.loadunload__summary {
  display: block;
  margin-top: 3px;
  font-size: 12.5px;
  line-height: 1.6;
  color: #999;
}

.loadunload__edit {
  flex-shrink: 0;
  align-self: center;
  height: 28px;
  padding: 0 12px;
  font-size: 13px;
  line-height: 28px;
  color: #2d7aff;
  background: #fff;
  border: 1px solid #2d7aff;
  border-radius: 14px;
}

.loadunload__edit:active {
  background: #f0f6ff;
}

.loadunload__empty {
  display: flex;
  flex-direction: column;
  align-items: center;
  gap: 4px;
  padding: 28px 14px;
  font-size: 13.5px;
  color: #bbb;
  text-align: center;
}

.loadunload__empty-tip {
  font-size: 13.5px;
  color: #bbb;
}

.loadunload__foot {
  position: fixed;
  right: 0;
  bottom: 0;
  left: 0;
  padding: 10px 12px calc(10px + env(safe-area-inset-bottom));
  background: #fff;
  border-top: 1px solid #f0f0f0;
}

.loadunload__btn {
  height: 46px;
  font-size: 16px;
  font-weight: 500;
  line-height: 46px;
  color: #fff;
  text-align: center;
  background: #2d7aff;
  border-radius: 6px;
  box-shadow: 0 4px 12px rgba(45, 122, 255, 0.25);
}

.loadunload__btn:active {
  background: #1e6ef5;
}

.dark .loadunload {
  background: var(--wot-dark-background, #121212);
}

.dark .loadunload__card {
  background: var(--wot-dark-background2, #1a1a1a);
}

.dark .loadunload__card-title,
.dark .loadunload__time {
  color: rgba(255, 255, 255, 0.9);
}

.dark .loadunload__item {
  border-bottom-color: rgba(255, 255, 255, 0.08);
}
</style>
