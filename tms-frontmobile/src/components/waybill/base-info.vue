<script lang="ts" setup>
import type { WaybillDetail } from '@/api/business/types'
import { computed } from 'vue'
import { waybillBadgeTone } from '@/api/business/badge'
import { waybillStatusMeta } from '@/api/business/dict'
import { formatAmount } from '@/utils/format'

/**
 * 运单详情 - 基本信息（严格对齐原型 waybill-detail.html）。
 *
 * 8 行：运单号（值含状态徽章）/ 铅封号（运输中可点，弹层修改）/ 订单号 / 车队 / 司机 /
 * 车辆 / 应付金额（纯文本）/ 备注。字段行 56px、值右对齐 15px、空值 #bbb。
 */
interface Props {
  data: WaybillDetail
  /** 仅「运输中」可改铅封号 */
  editable?: boolean
  title?: string
}

const props = withDefaults(defineProps<Props>(), {
  editable: false,
  title: '基本信息',
})

const emit = defineEmits<{
  (e: 'edit-seal'): void
}>()

const statusMeta = computed(() => waybillStatusMeta(props.data.waybillStatus))
const badgeTone = computed(() => waybillBadgeTone(props.data.waybillStatus))

const fields = computed(() => [
  { label: '订单号', value: props.data.orderNo },
  { label: '车队', value: props.data.fleetName },
  { label: '司机', value: props.data.driverName },
  { label: '车辆', value: props.data.vehicleNumber },
  // 接单 / 发车时间由后端补字段后展示；当前方案 B 通过 departTime 判断是否已发车
  ...(props.data.acceptTime
    ? [{ label: '接单时间', value: props.data.acceptTime }]
    : []),
  ...(props.data.departTime
    ? [{ label: '发车时间', value: props.data.departTime }]
    : []),
  {
    label: '应付金额',
    value: props.data.payableAmount != null ? formatAmount(props.data.payableAmount) : '',
  },
  { label: '备注', value: props.data.remark },
])

function text(value?: string | number | null) {
  return value === undefined || value === null || value === '' ? '--' : String(value)
}

function onSealClick() {
  if (props.editable)
    emit('edit-seal')
  else
    uni.showToast({ title: '该运单不可修改', icon: 'none' })
}
</script>

<template>
  <detail-section :title="title">
    <view class="base-info">
      <view class="base-info__row">
        <text class="base-info__label">
          运单号
        </text>
        <view class="base-info__value-wrap">
          <text class="base-info__value">
            {{ data.waybillNumber || '--' }}
          </text>
          <detail-status-badge :label="statusMeta.label" :tone="badgeTone" variant="bordered" />
        </view>
      </view>

      <view class="base-info__row" @click="onSealClick">
        <text class="base-info__label">
          铅封号
        </text>
        <view class="base-info__value-wrap">
          <text class="base-info__value" :class="{ 'is-empty': !data.leadSealNumber }">
            {{ text(data.leadSealNumber) }}
          </text>
          <wd-icon name="arrow-right" size="14px" custom-class="base-info__arrow" />
        </view>
      </view>

      <view v-for="field in fields" :key="field.label" class="base-info__row">
        <text class="base-info__label">
          {{ field.label }}
        </text>
        <view class="base-info__value-wrap">
          <text class="base-info__value" :class="{ 'is-empty': !field.value }">
            {{ text(field.value) }}
          </text>
        </view>
      </view>
    </view>
  </detail-section>
</template>

<style scoped>
.base-info__row {
  display: flex;
  align-items: center;
  justify-content: space-between;
  gap: 12px;
  min-height: 56px;
  border-bottom: 1px solid #f0f0f0;
}

.base-info__row:last-child {
  border-bottom: none;
}

.base-info__row:active {
  background: #f7f9fc;
}

.base-info__label {
  flex-shrink: 0;
  font-size: 15px;
  color: #333;
}

.base-info__value-wrap {
  display: flex;
  flex: 1;
  align-items: center;
  justify-content: flex-end;
  gap: 8px;
  min-width: 0;
}

.base-info__value {
  font-size: 15px;
  color: #333;
  text-align: right;
  word-break: break-all;
}

.base-info__value.is-empty {
  color: #bbb;
}

.base-info__arrow {
  color: #ccc;
}

.dark .base-info__label,
.dark .base-info__value {
  color: rgba(255, 255, 255, 0.88);
}

.dark .base-info__row {
  border-bottom-color: rgba(255, 255, 255, 0.08);
}
</style>
