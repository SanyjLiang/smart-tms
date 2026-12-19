<script lang="ts" setup>
import { onLoad } from '@dcloudio/uni-app'
import { ref } from 'vue'
import ExpenseFormShell from './components/expense-form-shell.vue'
import OilCardRow from './components/oil-card-row.vue'

/**
 * 新增尿素费用（严格对齐原型 driver/report/transit-urea.html）。
 *
 * 费用项（现金支付 / 油卡支付）→ 车辆 → 支出油卡 → 费用金额 →
 * 费用时间 → 凭证 → 备注 + 提交。选「油卡支付」时支出油卡必填（壳内统一校验）。
 */
definePage({
  name: 'expense-urea',
  type: 'page',
  style: {
    navigationBarTitleText: '新增尿素费用',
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
</script>

<template>
  <expense-form-shell
    scene="urea"
    subject="尿素费用"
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
        v-model="form.oilCardId"
        :vehicle-id="form.vehicleId"
        label="支出油卡"
        placeholder="请选择支出油卡"
        :required="needOilCard"
        @change="selectOilCard($event)"
      />
    </template>
  </expense-form-shell>
</template>
