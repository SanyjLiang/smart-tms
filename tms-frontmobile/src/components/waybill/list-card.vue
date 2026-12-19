<!-- src/components/waybill/list-card.vue -->
<script lang="ts" setup>
import type { Waybill } from '@/api/business/types'
import type { RecordAction } from '@/types/mobile'
import { waybillStatusMeta } from '@/api/business/dict'
import { WAYBILL_STATUS } from '@/api/business/types'

/**
 * 运单列表卡片（严格对齐原型 driver/waybill/waybill.html `.waybill-card`）。
 *
 * 结构：运单号 17px + 状态角标 14px（纯色底、无描边）/ 车辆行 / 司机行（可选）/ 装·卸路线行（22px 圆标）/
 * 右对齐操作按钮组（34px 圆角 8）。
 * 卡片只负责展示与事件上抛，按钮矩阵由 `@/utils/waybill-action` 按角色和状态算好。
 */
const props = withDefaults(defineProps<{
  waybill: Waybill
  /** 司机展示文案（页面按角色决定是否脱敏），空则显示 -- */
  driverText?: string
  actions?: RecordAction[]
  /**
   * 是否显示「司机」行。
   * 批注：司机端看自己的运单，司机行是冗余信息（验收要的卡片字段只有 运单号/状态/车辆/装·卸地点）；
   * 员工端要跨司机查看，必须保留。页面按 `isStaff` 传入。
   */
  showDriver?: boolean
}>(), {
  driverText: '',
  actions: () => [],
  showDriver: true,
})

const emit = defineEmits<{
  (e: 'click'): void
  (e: 'action', key: string): void
}>()

const visibleActions = computed(() => props.actions.filter(action => action.visible !== false))

const statusLabel = computed(() => waybillStatusMeta(props.waybill.waybillStatus).label)

/** 原型 6 种角标配色，运单状态只用到 4 种（未申请/已支付是运输完成的结算子状态，不单独上角标） */
const statusKey = computed(() => {
  switch (props.waybill.waybillStatus) {
    case WAYBILL_STATUS.WAIT_RECEIVE:
      return 'wait'
    case WAYBILL_STATUS.TRANSPORT:
      return 'transit'
    case WAYBILL_STATUS.COMPLETE:
      return 'done'
    case WAYBILL_STATUS.CANCEL:
      return 'cancel'
    default:
      return 'cancel'
  }
})

function display(value?: string | null) {
  return value || '--'
}

function handleAction(action: RecordAction) {
  if (action.disabled)
    return
  emit('action', action.key)
}
</script>

<script lang="ts">
export default {
  options: { addGlobalClass: true, virtualHost: true, styleIsolation: 'shared' },
}
</script>

<template>
  <view class="waybill-card" @click="emit('click')">
    <view class="waybill-card__head">
      <text class="waybill-card__no">
        {{ display(waybill.waybillNumber) }}
      </text>
      <text class="waybill-card__badge" :class="`waybill-card__badge--${statusKey}`">
        {{ statusLabel }}
      </text>
    </view>

    <view class="waybill-card__body">
      <view class="waybill-card__row">
        <text class="waybill-card__label">
          车辆：
        </text>
        <text class="waybill-card__value">
          {{ display(waybill.vehicleNumber) }}
        </text>
      </view>
      <view v-if="showDriver" class="waybill-card__row">
        <text class="waybill-card__label">
          司机：
        </text>
        <text class="waybill-card__value">
          {{ display(driverText) }}
        </text>
      </view>
      <view class="waybill-card__route">
        <text class="waybill-card__tag waybill-card__tag--load">
          装
        </text>
        <text class="waybill-card__route-text">
          {{ display(waybill.placingLocation) }}
        </text>
      </view>
      <view class="waybill-card__route">
        <text class="waybill-card__tag waybill-card__tag--unload">
          卸
        </text>
        <text class="waybill-card__route-text">
          {{ display(waybill.unloadingLocation) }}
        </text>
      </view>
    </view>

    <view v-if="visibleActions.length" class="waybill-card__foot">
      <text
        v-for="action in visibleActions"
        :key="action.key"
        class="waybill-card__btn"
        :class="[
          `waybill-card__btn--${action.type || 'default'}`,
          { 'waybill-card__btn--disabled': action.disabled },
        ]"
        @click.stop="handleAction(action)"
      >
        {{ action.label }}
      </text>
    </view>
  </view>
</template>

<style scoped>
.waybill-card {
  padding: 14px;
  margin: 0 12px 12px;
  background: #fff;
  border-radius: 10px;
}

.waybill-card__head {
  display: flex;
  align-items: center;
  justify-content: space-between;
  padding-bottom: 12px;
  border-bottom: 1px solid #f0f0f0;
}

.waybill-card__no {
  font-size: 17px;
  color: #333;
}

.waybill-card__badge {
  display: inline-block;
  flex-shrink: 0;
  padding: 3px 10px;
  font-size: 14px;
  border-radius: 4px;
}

.waybill-card__badge--wait { color: #e6a23c; background: #fdf3e3; }

.waybill-card__badge--transit { color: #2d7aff; background: #e8f1ff; }

.waybill-card__badge--done { color: #2faf6f; background: #e6f7ee; }

.waybill-card__badge--cancel { color: #999; background: #f2f3f5; }

.waybill-card__body {
  padding: 12px 0;
  border-bottom: 1px solid #f0f0f0;
}

.waybill-card__body:active { background: #f3f6fb; }

.waybill-card__row {
  display: flex;
  margin-bottom: 12px;
  font-size: 16px;
  color: #333;
}

.waybill-card__label { color: #808080; }

.waybill-card__value { font-weight: 700; }

.waybill-card__route {
  display: flex;
  gap: 8px;
  align-items: center;
  font-size: 16px;
  color: #333;
}

.waybill-card__route + .waybill-card__route { margin-top: 10px; }

.waybill-card__tag {
  flex-shrink: 0;
  width: 22px;
  height: 22px;
  font-size: 12px;
  line-height: 22px;
  color: #fff;
  text-align: center;
  border-radius: 50%;
}

.waybill-card__tag--load { background: #2d7aff; }

.waybill-card__tag--unload { background: #ff8f3d; }

.waybill-card__route-text {
  flex: 1;
  min-width: 0;
}

.waybill-card__foot {
  display: flex;
  flex-wrap: wrap;
  gap: 8px;
  justify-content: flex-end;
  padding-top: 12px;
}

.waybill-card__btn {
  display: inline-flex;
  align-items: center;
  justify-content: center;
  box-sizing: border-box;
  min-width: 58px;
  height: 34px;
  padding: 0 8px;
  font-size: 14px;
  font-weight: 600;
  letter-spacing: 1px;
  white-space: nowrap;
  border-radius: 8px;
}

.waybill-card__btn:active { filter: brightness(0.94); }

.waybill-card__btn--default {
  color: #2d7aff;
  background: #fff;
  border: 1px solid #2d7aff;
}

.waybill-card__btn--primary {
  color: #fff;
  background: linear-gradient(135deg, #4facfe 0%, #2d7aff 100%);
  box-shadow: 0 3px 8px rgba(45, 122, 255, 0.35);
}

.waybill-card__btn--danger {
  color: #fff;
  background: linear-gradient(135deg, #ff8a80 0%, #f5605f 100%);
  box-shadow: 0 3px 8px rgba(245, 108, 108, 0.35);
}

.waybill-card__btn--disabled { opacity: 0.5; }
</style>
