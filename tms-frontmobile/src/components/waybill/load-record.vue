<script lang="ts" setup>
import type { WaybillVoucher } from '@/api/business/types'
import { computed, ref } from 'vue'
import { VOUCHER_TYPE_LABEL } from '@/api/business/dict'
import { VOUCHER_TYPE } from '@/api/business/types'
import { fileUrl } from '@/api/business/upload'
import { fetchLoadUnloadRecord } from '@/api/business/waybill'
import { useGlobalToast } from '@/composables/useGlobalToast'
import { formatDateTime } from '@/utils/format'

/**
 * 运单详情 - 装卸货记录（严格对齐原型 waybill-detail.html）。
 *
 * 右上「上传」描边按钮（仅运输中）；每条记录：装货/卸货标签 + 时间 15/600 +
 * 摘要「磅重 32.50 · 凭证 4 张 · 人车合影 1 张 · 磅单 0 张」+ 箭头；
 * 点击弹底部只读弹层（3 组图 64×64）。
 *
 * 右上入口默认是「上传」（仅运输中可见）；详情页用 `actions` 插槽换成「装货 / 卸货」两个入口，
 * 由页面决定带哪个类型进凭证页（已有该类型记录时进编辑，没有则新增）。
 *
 * 接口口径（评审 P0-4）：
 * - 列表接口 `goodsrecord/query-all` **只给数量**，所以摘要用 `voucherNumber/sceneNumber/poundListNumber`；
 * - 三组图片要按条调 `goodsrecord/query-one?waybillId=&waybillPathId=` 懒加载，
 *   因此弹层打开时才请求，不拖慢详情首屏。
 */
interface Props {
  vouchers: WaybillVoucher[]
  /** 运单 ID：打开弹层时拉该条记录详情用 */
  waybillId: string
  /** 运输中才允许上传 / 编辑 */
  editable?: boolean
  title?: string
}

const props = withDefaults(defineProps<Props>(), {
  editable: false,
  title: '装卸货记录',
})

const emit = defineEmits<{
  (e: 'upload'): void
}>()

const toast = useGlobalToast()

const ORDER = [VOUCHER_TYPE.LOAD, VOUCHER_TYPE.UNLOAD, VOUCHER_TYPE.LOAD_CONTAINER, VOUCHER_TYPE.UNLOAD_CONTAINER]

const groups = computed(() => [...props.vouchers].sort(
  (a, b) => ORDER.indexOf(a.type) - ORDER.indexOf(b.type),
))

const visible = ref(false)
const loading = ref(false)
const current = ref<WaybillVoucher>()

const currentGroups = computed(() => {
  if (!current.value)
    return []
  return [
    { key: 'attachment', title: '凭证', files: current.value.attachment },
    { key: 'scene', title: '人车合影', files: current.value.sceneAttachment },
    { key: 'pound', title: '磅单', files: current.value.poundListAttachment },
  ].filter(item => item.files.length > 0)
})

function tagStyle(type: number) {
  const isLoad = type === VOUCHER_TYPE.LOAD || type === VOUCHER_TYPE.LOAD_CONTAINER
  return isLoad
    ? { color: '#2d7aff', background: '#eef4ff' }
    : { color: '#ff8f1f', background: '#fff4e8' }
}

/** 摘要：优先用列表下发的数量，详情加载完成后自动变成真实图片张数 */
function summary(voucher: WaybillVoucher) {
  const parts: string[] = []
  if (voucher.poundListQuantity != null)
    parts.push(`磅重 ${Number(voucher.poundListQuantity).toFixed(2)}`)
  parts.push(`凭证 ${voucher.attachment.length || voucher.voucherNumber || 0} 张`)
  parts.push(`人车合影 ${voucher.sceneAttachment.length || voucher.sceneNumber || 0} 张`)
  parts.push(`磅单 ${voucher.poundListAttachment.length || voucher.poundListNumber || 0} 张`)
  return parts.join(' · ')
}

function recordKey(voucher: WaybillVoucher) {
  return voucher.waybillPathId || voucher.waybillVoucherId || voucher.handleTime || String(voucher.type)
}

/** 是否具备查看/编辑的记录定位条件（评审 P0-3：列表 DTO 目前没有主键） */
function canLocate(voucher: WaybillVoucher) {
  return !!(voucher.waybillPathId || voucher.waybillVoucherId)
}

/** 打开弹层的自增令牌：连续点两条记录时，只认最后一次的图片明细 */
let openSeq = 0

async function open(voucher: WaybillVoucher) {
  const token = ++openSeq
  current.value = voucher
  visible.value = true
  if (!props.waybillId || !canLocate(voucher))
    return
  loading.value = true
  try {
    const detail = await fetchLoadUnloadRecord({
      waybillId: props.waybillId,
      waybillVoucherId: voucher.waybillVoucherId,
      waybillPathId: voucher.waybillPathId,
    })
    // 批注：手快连点两条记录时，先发的请求可能后回来，别让它盖掉后点的那条
    if (token !== openSeq)
      return
    // 保留列表侧已有字段（编辑定位键以记录详情为准）
    current.value = { ...voucher, ...detail }
  }
  catch {
    if (token === openSeq)
      toast.error({ msg: '装卸货明细加载失败', duration: 1600 })
  }
  finally {
    if (token === openSeq)
      loading.value = false
  }
}

function preview(files: Array<{ fileKey: string, fileUrl?: string }>, index: number) {
  const urls = files.map(item => fileUrl(item)).filter(Boolean)
  uni.previewImage({ urls, current: urls[index] })
}
</script>

<template>
  <detail-section :title="title">
    <template #right>
      <!-- 页面可自定义右上入口（详情页给「装货 / 卸货」两个按钮）；未提供时退回原型的单个「上传」 -->
      <slot name="actions">
        <view v-if="editable" class="record__upload" @click="emit('upload')">
          上传
        </view>
      </slot>
    </template>

    <view v-if="groups.length" class="record">
      <view v-for="voucher in groups" :key="recordKey(voucher)" class="record__item" @click="open(voucher)">
        <view class="record__main">
          <view class="record__head">
            <text class="record__tag" :style="tagStyle(voucher.type)">
              {{ VOUCHER_TYPE_LABEL[voucher.type] }}
            </text>
            <text class="record__time">
              {{ formatDateTime(voucher.handleTime || voucher.createTime) }}
            </text>
          </view>
          <text class="record__summary">
            {{ summary(voucher) }}
          </text>
        </view>
        <wd-icon name="arrow-right" size="14px" custom-class="record__arrow" />
      </view>
    </view>

    <text v-else class="record__empty">
      暂无装卸货记录
    </text>

    <wd-popup v-model="visible" position="bottom" round safe-area-inset-bottom custom-style="max-height:72vh;">
      <view v-if="current" class="record-sheet">
        <!-- 原型：左占位 56px、居中标题「装卸货记录」、右侧关闭 -->
        <view class="record-sheet__head">
          <text class="record-sheet__placeholder" />
          <text class="record-sheet__title">
            装卸货记录
          </text>
          <text class="record-sheet__close" @click="visible = false">
            关闭
          </text>
        </view>
        <!-- 原型 .lv-head：标签 + 时间 + 磅重同一行 -->
        <view class="record-sheet__meta">
          <text class="record-sheet__tag" :style="tagStyle(current.type)">
            {{ VOUCHER_TYPE_LABEL[current.type] }}
          </text>
          <text class="record-sheet__time">
            {{ formatDateTime(current.handleTime || current.createTime) }}
          </text>
          <text v-if="current.poundListQuantity != null" class="record-sheet__pound">
            磅重 {{ Number(current.poundListQuantity).toFixed(2) }}
          </text>
        </view>

        <view v-if="loading" class="record-sheet__loading">
          <wd-loading />
        </view>

        <view v-for="group in currentGroups" :key="group.key" class="record-sheet__group">
          <text class="record-sheet__group-title">
            {{ group.title }}（{{ group.files.length }}）
          </text>
          <view class="record-sheet__images">
            <image
              v-for="(file, index) in group.files"
              :key="`${file.fileKey}-${index}`"
              :src="fileUrl(file)"
              mode="aspectFill"
              class="record-sheet__image"
              @click="preview(group.files, index)"
            />
          </view>
        </view>

        <text v-if="!loading && !currentGroups.length" class="record-sheet__empty">
          {{ canLocate(current) ? '该次装卸货暂无图片' : '列表未下发记录 ID，暂无图片明细（评审 P0-3）' }}
        </text>
      </view>
    </wd-popup>
  </detail-section>
</template>

<style scoped>
.record__upload {
  padding: 5px 18px;
  font-size: 14px;
  color: #2d7aff;
  border: 1px solid #2d7aff;
  border-radius: 4px;
}

.record__item {
  display: flex;
  align-items: center;
  gap: 10px;
  padding: 14px 0;
  border-bottom: 1px solid #f0f0f0;
}

.record__item:last-child {
  border-bottom: none;
}

.record__item:active {
  background: #f7f9fc;
}

.record__main {
  flex: 1;
  min-width: 0;
}

.record__head {
  display: flex;
  align-items: center;
  gap: 8px;
}

.record__tag {
  padding: 2px 8px;
  font-size: 12px;
  border-radius: 4px;
}

.record__time {
  font-size: 15px;
  font-weight: 600;
  color: #222;
}

.record__summary {
  display: block;
  margin-top: 6px;
  font-size: 12.5px;
  color: #999;
}

.record__arrow {
  color: #ccc;
}

.record__empty {
  display: block;
  padding: 16px 0;
  font-size: 13px;
  color: #bbb;
  text-align: center;
}

.record-sheet {
  padding: 16px;
}

.record-sheet__head {
  display: flex;
  align-items: center;
  justify-content: space-between;
  height: 50px;
}

/* 原型：左占位与右侧「关闭」等宽，标题才真正居中 */
.record-sheet__placeholder,
.record-sheet__close {
  width: 56px;
}

.record-sheet__title {
  flex: 1;
  font-size: 16px;
  font-weight: 600;
  color: #222;
  text-align: center;
}

.record-sheet__close {
  font-size: 15px;
  color: #999;
  text-align: right;
}

.record-sheet__meta {
  display: flex;
  flex-wrap: wrap;
  align-items: center;
  gap: 8px;
}

.record-sheet__tag {
  padding: 2px 8px;
  font-size: 12px;
  border-radius: 4px;
}

.record-sheet__time {
  font-size: 15px;
  font-weight: 600;
  color: #222;
}

.record-sheet__pound {
  font-size: 13px;
  color: #666;
}

.record-sheet__loading {
  padding: 20px 0;
  text-align: center;
}

.record-sheet__group {
  margin-top: 14px;
}

.record-sheet__group-title {
  display: block;
  margin-bottom: 8px;
  font-size: 13px;
  color: #666;
}

.record-sheet__images {
  display: flex;
  flex-wrap: wrap;
  gap: 10px;
}

.record-sheet__image {
  width: 64px;
  height: 64px;
  background: #eef4ff;
  border-radius: 6px;
}

.record-sheet__empty {
  display: block;
  padding: 18px 0 4px;
  font-size: 13px;
  color: #bbb;
  text-align: center;
}

.dark .record__time,
.dark .record-sheet__title,
.dark .record-sheet__time {
  color: rgba(255, 255, 255, 0.9);
}

.dark .record__item {
  border-bottom-color: rgba(255, 255, 255, 0.08);
}
</style>
