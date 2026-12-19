<script lang="ts" setup>
import { onLoad } from '@dcloudio/uni-app'
import { ref } from 'vue'
import ExpenseFormShell from './components/expense-form-shell.vue'
import OilCardRow from './components/oil-card-row.vue'

/**
 * 申请油卡充值（严格对齐原型 driver/report/transit-recharge.html）。
 *
 * 车辆 → 充值油卡 → 申请金额 → 费用时间 → 凭证（必填）→ 备注 + 提交。
 * 油卡充值场景油卡必填（壳内统一校验）。
 */
definePage({
  name: 'expense-oil-recharge',
  type: 'page',
  style: {
    navigationBarTitleText: '申请充值',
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
    scene="oilRecharge"
    subject="油卡充值"
    amount-label="申请金额"
    :waybill-id="waybillId"
    :waybill-number="waybillNumber"
    :vehicle-id="vehicleId"
    :vehicle-number="vehicleNumber"
    :from="from"
  >
    <template #after-vehicle="{ form, selectOilCard }">
      <oil-card-row
        v-model="form.oilCardId"
        :vehicle-id="form.vehicleId"
        label="充值油卡"
        placeholder="请选择充值油卡"
        @change="selectOilCard($event)"
      />
    </template>
  </expense-form-shell>
</template>
