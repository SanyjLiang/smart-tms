<script lang="ts" setup>
import type { OrderPath } from '@/api/business/types'
import { PATH_TYPE } from '@/api/business/types'

/**
 * 运单详情 - 线路信息（严格对齐原型 waybill-detail.html）。
 *
 * 圆标 22×22（装 #2d7aff / 卸 #ff8f1f），地址 15px/600 行高 22，联系人 13px #999 mt4。
 */
interface Props {
  paths: OrderPath[]
  title?: string
}

const props = withDefaults(defineProps<Props>(), {
  title: '线路信息',
})

const emit = defineEmits<{
  (e: 'call', phone: string): void
}>()

function meta(type: number) {
  switch (type) {
    case PATH_TYPE.PLACING:
      return { short: '装', color: '#2d7aff' }
    case PATH_TYPE.UNLOADING:
      return { short: '卸', color: '#ff8f1f' }
    case PATH_TYPE.CONTAINER:
      return { short: '提', color: '#2d7aff' }
    default:
      return { short: '还', color: '#909399' }
  }
}

function fullAddress(path: OrderPath) {
  return [path.provinceName, path.cityName, path.districtName, path.address].filter(Boolean).join('')
}

function call(phone?: string) {
  if (!phone)
    return
  uni.makePhoneCall({ phoneNumber: phone })
  emit('call', phone)
}
</script>

<template>
  <detail-section :title="title">
    <view class="route">
      <view v-for="path in props.paths" :key="path.orderPathId" class="route__item">
        <view class="route__tag" :style="{ background: meta(path.type).color }">
          {{ meta(path.type).short }}
        </view>
        <view class="route__body">
          <text class="route__address">
            {{ fullAddress(path) || '--' }}
          </text>
          <view v-if="path.contactName || path.contactPhone" class="route__contact">
            <text class="route__contact-text">
              联系人：{{ path.contactName || '--' }} {{ path.contactPhone || '' }}
            </text>
            <text v-if="path.contactPhone" class="route__phone" @click="call(path.contactPhone)">
              拨号
            </text>
          </view>
        </view>
      </view>
      <text v-if="!props.paths.length" class="route__empty">
        暂无线路信息
      </text>
    </view>
  </detail-section>
</template>

<style scoped>
.route__item {
  display: flex;
  gap: 10px;
  padding: 10px 0;
  border-bottom: 1px solid #f0f0f0;
}

.route__item:last-child {
  border-bottom: none;
}

.route__tag {
  display: flex;
  flex: none;
  align-items: center;
  justify-content: center;
  width: 22px;
  height: 22px;
  margin-top: 1px;
  font-size: 12px;
  color: #fff;
  border-radius: 50%;
}

.route__body {
  flex: 1;
  min-width: 0;
}

.route__address {
  display: block;
  font-size: 15px;
  font-weight: 600;
  line-height: 22px;
  color: #333;
  word-break: break-all;
}

.route__contact {
  display: flex;
  align-items: center;
  gap: 8px;
  margin-top: 4px;
}

.route__contact-text {
  font-size: 13px;
  color: #999;
}

.route__phone {
  font-size: 13px;
  color: #2d7aff;
}

.route__empty {
  padding: 16px 0;
  font-size: 13px;
  color: #bbb;
  text-align: center;
}

.dark .route__address {
  color: rgba(255, 255, 255, 0.88);
}

.dark .route__contact-text {
  color: rgba(255, 255, 255, 0.45);
}
</style>
