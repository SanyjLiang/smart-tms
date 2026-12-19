<script lang="ts" setup>
import type { OilCard } from '@/api/business/types'
import { computed, ref, watch } from 'vue'
import { dictValueLabel, FUEL_TYPE_OPTIONS } from '@/api/business/dict'
import { fetchOilCardsByVehicle } from '@/api/business/oilcard'
import { formatAmount } from '@/utils/format'

/**
 * 油卡选择（对齐参考项目 VehicleOilCardSelect）。
 *
 * 油卡按车辆绑定：`GET /oil/card/vehicle/query/list/{vehicleId}`，
 * 所以必须先有运单（运单带出 vehicleId）才能选卡；列表项展示卡号、品牌、燃料类型、余额。
 */
interface Props {
  modelValue: string
  /** 运单带出的车辆 id；为空时提示先选运单 */
  vehicleId?: string
  label?: string
  placeholder?: string
  required?: boolean
  disabled?: boolean
  customClass?: string
}

const props = withDefaults(defineProps<Props>(), {
  vehicleId: '',
  label: '使用油卡',
  placeholder: '请选择油卡',
  required: false,
  disabled: false,
  customClass: '',
})

const emit = defineEmits<{
  (e: 'update:modelValue', oilCardId: string): void
  (e: 'change', card?: OilCard): void
}>()

const cards = ref<OilCard[]>([])
const loading = ref(false)
const visible = ref(false)

const selected = computed(() => cards.value.find(item => item.oilCardId === props.modelValue))

const selectedText = computed(() => {
  if (!selected.value)
    return ''
  const brand = dictValueLabel(selected.value.brand)
  return `${selected.value.oilCardNo}${brand ? `（${brand}）` : ''}`
})

function fuelTypeLabel(card: OilCard) {
  if (card.fuelType == null)
    return ''
  return FUEL_TYPE_OPTIONS.find(item => item.value === card.fuelType)?.label ?? ''
}

async function load() {
  if (!props.vehicleId) {
    cards.value = []
    return
  }
  loading.value = true
  try {
    cards.value = await fetchOilCardsByVehicle(props.vehicleId)
  }
  finally {
    loading.value = false
  }
}

watch(() => props.vehicleId, () => {
  void load()
}, { immediate: true })

async function open() {
  if (props.disabled)
    return
  if (!props.vehicleId) {
    uni.showToast({ title: '请先选择运单', icon: 'none' })
    return
  }
  visible.value = true
  await load()
}

function pick(card: OilCard) {
  emit('update:modelValue', card.oilCardId)
  emit('change', card)
  visible.value = false
}
</script>

<template>
  <view class="oil-card-select" :class="customClass">
    <text class="oil-card-select__label">
      {{ label }}
      <text v-if="required" class="oil-card-select__required">
        *
      </text>
    </text>

    <view class="oil-card-select__value" :class="{ 'is-disabled': disabled }" @click="open">
      <view class="oil-card-select__content">
        <text v-if="selected" class="oil-card-select__card-no">
          {{ selectedText }}
        </text>
        <text v-else class="oil-card-select__placeholder">
          {{ vehicleId ? placeholder : '请先选择运单' }}
        </text>
        <text v-if="selected" class="oil-card-select__balance">
          余额 {{ formatAmount(selected.balance) }}<text v-if="fuelTypeLabel(selected)">
            · {{ fuelTypeLabel(selected) }}
          </text>
        </text>
      </view>
      <wd-icon name="arrow-right" size="14px" custom-class="oil-card-select__arrow" />
    </view>

    <wd-popup v-model="visible" position="bottom" round safe-area-inset-bottom>
      <view class="oil-card-select__popup">
        <text class="oil-card-select__popup-title">
          选择油卡
        </text>

        <view v-if="loading" class="oil-card-select__state">
          <wd-loading />
        </view>

        <view v-else class="oil-card-select__list">
          <view
            v-for="card in cards"
            :key="card.oilCardId"
            class="oil-card-select__item"
            :class="{ 'is-active': card.oilCardId === modelValue }"
            @click="pick(card)"
          >
            <view class="oil-card-select__item-main">
              <text class="oil-card-select__item-no">
                {{ card.oilCardNo }}
              </text>
              <text class="oil-card-select__item-meta">
                {{ dictValueLabel(card.brand) || '-' }}<text v-if="fuelTypeLabel(card)">
                  · {{ fuelTypeLabel(card) }}
                </text>
              </text>
            </view>
            <text class="oil-card-select__item-balance">
              {{ formatAmount(card.balance) }}
            </text>
            <wd-icon
              v-if="card.oilCardId === modelValue"
              name="check"
              size="16px"
              custom-class="oil-card-select__check"
            />
          </view>

          <view v-if="!cards.length" class="oil-card-select__empty">
            该车辆暂无绑定油卡
          </view>
        </view>

        <view class="oil-card-select__popup-foot">
          <wd-button variant="plain" :round="false" block @click="visible = false">
            关闭
          </wd-button>
        </view>
      </view>
    </wd-popup>
  </view>
</template>

<style scoped>
.oil-card-select {
  width: 100%;
}

.oil-card-select__label {
  display: block;
  margin-bottom: 6px;
  font-size: 13px;
  font-weight: 500;
  color: var(--wot-text-main);
}

.oil-card-select__required {
  color: #ef4444;
}

.oil-card-select__value {
  display: flex;
  align-items: center;
  gap: 6px;
  padding: 9px 10px;
  background-color: rgba(15, 23, 42, 0.04);
  border-radius: 8px;
}

.oil-card-select__value.is-disabled {
  opacity: 0.6;
}

.oil-card-select__content {
  flex: 1;
  min-width: 0;
}

.oil-card-select__card-no {
  display: block;
  font-size: 13px;
  color: var(--wot-text-main);
}

.oil-card-select__balance {
  display: block;
  margin-top: 2px;
  font-size: 11px;
  color: var(--wot-text-auxiliary);
}

.oil-card-select__placeholder {
  font-size: 13px;
  color: var(--wot-text-placeholder);
}

.oil-card-select__arrow {
  color: var(--wot-text-placeholder);
}

.oil-card-select__popup {
  padding: 16px 16px 12px;
}

.oil-card-select__popup-title {
  display: block;
  margin-bottom: 10px;
  font-size: 15px;
  font-weight: 600;
  text-align: center;
  color: var(--wot-text-main);
}

.oil-card-select__state {
  padding: 24px 0;
  text-align: center;
}

.oil-card-select__list {
  max-height: 50vh;
  overflow-y: auto;
}

.oil-card-select__item {
  display: flex;
  align-items: center;
  gap: 8px;
  padding: 10px 8px;
  border-bottom: 1px solid var(--wot-border-light);
  border-radius: 8px;
}

.oil-card-select__item.is-active {
  background-color: rgba(47, 107, 255, 0.06);
}

.oil-card-select__item-main {
  flex: 1;
  min-width: 0;
}

.oil-card-select__item-no {
  display: block;
  font-size: 14px;
  color: var(--wot-text-main);
}

.oil-card-select__item-meta {
  display: block;
  margin-top: 2px;
  font-size: 11px;
  color: var(--wot-text-auxiliary);
}

.oil-card-select__item-balance {
  font-size: 13px;
  font-weight: 500;
  color: #ef4444;
}

.oil-card-select__check {
  color: #2f6bff;
}

.oil-card-select__empty {
  padding: 24px 0;
  font-size: 12px;
  color: var(--wot-text-placeholder);
  text-align: center;
}

.oil-card-select__popup-foot {
  margin-top: 12px;
}

.dark .oil-card-select__label {
  color: rgba(255, 255, 255, 0.85);
}

.dark .oil-card-select__value {
  background-color: rgba(255, 255, 255, 0.06);
}

.dark .oil-card-select__card-no,
.dark .oil-card-select__popup-title {
  color: rgba(255, 255, 255, 0.9);
}

.dark .oil-card-select__balance,
.dark .oil-card-select__item-meta {
  color: rgba(255, 255, 255, 0.45);
}

.dark .oil-card-select__item {
  border-bottom-color: rgba(255, 255, 255, 0.08);
}

.dark .oil-card-select__item-no {
  color: rgba(255, 255, 255, 0.88);
}
</style>
