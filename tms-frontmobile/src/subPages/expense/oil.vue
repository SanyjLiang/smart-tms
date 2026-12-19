<script lang="ts" setup>
import type { OilCard } from '@/api/business/types'
import type { CarCostFormModel } from '@/composables/useExpenseForm'
import { onLoad } from '@dcloudio/uni-app'
import { computed, ref } from 'vue'
import { FUEL_TYPE_OPTIONS } from '@/api/business/dict'
import { formatAmount } from '@/utils/format'
import ExpenseFormShell from './components/expense-form-shell.vue'
import FormRow from './components/form-row.vue'
import OilCardRow from './components/oil-card-row.vue'
import OptionSheet from './components/option-sheet.vue'

/**
 * 申请加油（严格对齐原型 driver/report/transit-fuel.html）。
 *
 * 费用项（油卡加油 / 现金加油）→ 车辆 → 支出油卡 → 油卡余额 → 加油类型 →
 * 费用金额 → 升数 → 费用时间 → 凭证 → 备注 + 提交。
 */
definePage({
  name: 'expense-oil',
  type: 'page',
  style: {
    navigationBarTitleText: '申请加油',
  },
})

const waybillId = ref('')
const waybillNumber = ref('')
const vehicleId = ref('')
const vehicleNumber = ref('')
const from = ref<'report' | 'waybill'>('report')

onLoad((options) => {
  waybillId.value = String(options?.waybillId ?? '')
  waybillNumber.value = String(options?.waybillNumber ?? '')
  vehicleId.value = String(options?.vehicleId ?? '')
  vehicleNumber.value = String(options?.vehicleNumber ?? '')
  from.value = options?.from === 'waybill' ? 'waybill' : 'report'
})

/** 油卡余额：随所选油卡变化（原型 CARD_BALANCE[value]） */
const selectedCard = ref<OilCard>()
const balanceText = computed(() => (selectedCard.value?.balance != null
  ? `${formatAmount(selectedCard.value.balance)}元`
  : '--'))

const fuelTypeVisible = ref(false)
const fuelTypeOptions = FUEL_TYPE_OPTIONS.map(item => ({ label: item.label, value: String(item.value) }))

function fuelTypeText(form: CarCostFormModel) {
  return FUEL_TYPE_OPTIONS.find(item => item.value === form.fuelType)?.label ?? ''
}

function onPickFuelType(form: CarCostFormModel, value: string) {
  const hit = FUEL_TYPE_OPTIONS.find(item => String(item.value) === value)
  if (hit)
    form.fuelType = hit.value
}

function onLitersInput(form: CarCostFormModel, event: { detail: { value: string } }) {
  const raw = event?.detail?.value ?? ''
  const num = Number(raw)
  form.oilConsumption = raw === '' || Number.isNaN(num) ? undefined : num
}
</script>

<template>
  <expense-form-shell
    scene="oil"
    subject="加油费用"
    amount-label="费用金额"
    show-fee-item
    :waybill-id="waybillId"
    :waybill-number="waybillNumber"
    :vehicle-id="vehicleId"
    :vehicle-number="vehicleNumber"
    :from="from"
  >
    <template #after-vehicle="{ form, needOilCard, selectOilCard }">
      <oil-card-row
        v-if="needOilCard"
        v-model="form.oilCardId"
        :vehicle-id="form.vehicleId"
        label="支出油卡"
        placeholder="请选择支出油卡"
        @change="selectedCard = $event; selectOilCard($event)"
      />
      <form-row v-if="needOilCard" label="油卡余额" :value="balanceText" tip="未计入待审核的费用金额" />
      <form-row
        label="加油类型"
        required
        arrow
        clickable
        :placeholder="!form.fuelType"
        :value="fuelTypeText(form) || '请选择加油类型'"
        @click="fuelTypeVisible = true"
      />
      <option-sheet
        v-model:visible="fuelTypeVisible"
        title="请选择加油类型"
        :options="fuelTypeOptions"
        @select="(value: string) => onPickFuelType(form, value)"
      />
    </template>

    <template #after-amount="{ form }">
      <form-row label="升数" required>
        <input
          class="expense-input"
          type="number"
          :value="form.oilConsumption != null ? String(form.oilConsumption) : ''"
          placeholder="请输入升数"
          placeholder-style="color: #bbbbbb"
          @input="onLitersInput(form, $event)"
        >
      </form-row>
    </template>
  </expense-form-shell>
</template>
