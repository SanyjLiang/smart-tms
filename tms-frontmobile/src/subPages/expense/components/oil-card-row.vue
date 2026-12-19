<script lang="ts" setup>
import type { OptionSheetItem } from './types'
import type { OilCard } from '@/api/business/types'
import { computed, ref, watch } from 'vue'
import { dictValueLabel } from '@/api/business/dict'
import { fetchOilCardsByVehicle } from '@/api/business/oilcard'
import FormRow from './form-row.vue'
import OptionSheet from './option-sheet.vue'

/**
 * 油卡选择行（费用上报 / 申请共用）。
 *
 * 接口：`GET /oil/query-card-names`（`api/business/oilcard`）。
 * 注意后端**没有 vehicleId 条件**（评审 4.2），只有 driverId / fuelType，
 * 因此这里不再要求「先选车辆」才能选卡；`vehicleId` 仅用于展示上下文。
 * 抽屉里同时展示卡号、品牌与余额（原型 transit-fuel / transit-urea / transit-recharge 的油卡行）。
 */
const props = withDefaults(defineProps<{
  modelValue: string
  vehicleId?: string
  label?: string
  placeholder?: string
  required?: boolean
}>(), {
  vehicleId: '',
  label: '支出油卡',
  placeholder: '请选择支出油卡',
  required: true,
})

const emit = defineEmits<{
  (e: 'update:modelValue', value: string): void
  (e: 'change', card?: OilCard): void
}>()

const cards = ref<OilCard[]>([])
const visible = ref(false)
const loading = ref(false)

const selected = computed(() => cards.value.find(item => item.oilCardId === props.modelValue))

const selectedText = computed(() => {
  if (!selected.value)
    return ''
  const brand = dictValueLabel(selected.value.brand)
  return `${selected.value.oilCardNo}${brand ? `(${brand})` : ''}`
})

const options = computed<OptionSheetItem[]>(() => cards.value.map((card) => {
  const brand = dictValueLabel(card.brand)
  return {
    label: `${card.oilCardNo}${brand ? `(${brand})` : ''}`,
    value: card.oilCardId,
    description: card.balance != null ? `余额 ¥${Number(card.balance).toFixed(2)}` : undefined,
  }
}))

const emptyText = computed(() => (loading.value ? '加载中…' : '暂无可选油卡'))

async function load() {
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

function pick(value: string) {
  emit('update:modelValue', value)
  emit('change', cards.value.find(item => item.oilCardId === value))
}
</script>

<template>
  <form-row
    :label="label"
    :required="required"
    arrow
    clickable
    :placeholder="!selectedText"
    :value="selectedText || placeholder"
    @click="visible = true"
  />
  <option-sheet
    v-model:visible="visible"
    :title="placeholder"
    :options="options"
    :empty-text="emptyText"
    @select="pick"
  />
</template>
