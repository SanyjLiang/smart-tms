<script lang="ts" setup>
import { onLoad } from '@dcloudio/uni-app'
import { ref } from 'vue'
import ExpenseFormShell from './components/expense-form-shell.vue'
import FormRow from './components/form-row.vue'

/**
 * 新增现金费用（严格对齐原型 driver/report/transit-cash.html）。
 *
 * 费用项（抽屉）→ 车辆（运单带出，只读）→ 当前余额 → 费用金额 →
 * 费用时间 → 凭证（必填）→ 备注（140 字）+ 提交 → 上报成功页。
 */
definePage({
  name: 'expense-cash',
  type: 'page',
  style: {
    navigationBarTitleText: '新增现金费用',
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
    scene="cash"
    subject="现金费用"
    amount-label="费用金额"
    show-fee-item
    :waybill-id="waybillId"
    :waybill-number="waybillNumber"
    :vehicle-id="vehicleId"
    :vehicle-number="vehicleNumber"
    :from="from"
  >
    <template #after-vehicle>
      <!-- 批注：原型固定展示 -500 元（后端暂无司机现金余额接口，联调时换成接口值） -->
      <form-row label="当前余额" value="-500元" tip="未计入待审核的费用金额" />
    </template>
  </expense-form-shell>
</template>
