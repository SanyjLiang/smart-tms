<script lang="ts" setup>
import { onLoad } from '@dcloudio/uni-app'
import { ref } from 'vue'
import ExpenseFormShell from './components/expense-form-shell.vue'

/**
 * 新增 ETC 费用（严格对齐原型 driver/report/transit-etc.html）。
 *
 * 费用项（ETC 支付 / 现金支付）→ 车辆 → 费用金额 → 费用时间 → 凭证 → 备注 + 提交。
 * 原型 ETC 页没有油卡联动。
 */
definePage({
  name: 'expense-etc',
  type: 'page',
  style: {
    navigationBarTitleText: '新增ETC费用',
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
    scene="etc"
    subject="ETC费用"
    amount-label="费用金额"
    show-fee-item
    :waybill-id="waybillId"
    :waybill-number="waybillNumber"
    :vehicle-id="vehicleId"
    :vehicle-number="vehicleNumber"
    :from="from"
  />
</template>
