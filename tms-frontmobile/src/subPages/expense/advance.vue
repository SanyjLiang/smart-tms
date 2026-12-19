<script lang="ts" setup>
import { onLoad } from '@dcloudio/uni-app'
import { ref } from 'vue'
import ExpenseFormShell from './components/expense-form-shell.vue'

/**
 * 申请出车款（严格对齐原型 driver/report/transit-apply.html）。
 *
 * 车辆 → 申请金额 → 费用时间 → 凭证（选填）→ 备注 + 提交。
 * 申请场景没有费用项，凭证也非必填。
 */
definePage({
  name: 'expense-advance',
  type: 'page',
  style: {
    navigationBarTitleText: '申请出车款',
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
    scene="advance"
    subject="出车款"
    amount-label="申请金额"
    :waybill-id="waybillId"
    :waybill-number="waybillNumber"
    :vehicle-id="vehicleId"
    :vehicle-number="vehicleNumber"
    :from="from"
  />
</template>
