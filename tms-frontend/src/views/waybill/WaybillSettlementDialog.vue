<template>
  <el-dialog
    v-model="visible"
    :title="kind === 'cash' ? '现金费用结算' : '油卡充值'"
    width="min(720px, 94vw)"
    append-to-body
    destroy-on-close
    :close-on-click-modal="false"
    @open="initForm"
  >
    <div v-loading="loading" class="settlement-dialog">
      <el-descriptions v-if="detail" :column="3" border size="small">
        <el-descriptions-item label="结算类型">
          {{ settlementTypeText }}
        </el-descriptions-item>
        <el-descriptions-item label="结算对象">{{ subjectText }}</el-descriptions-item>
        <el-descriptions-item label="联系电话">{{
          waybill?.driverTelephone || '--'
        }}</el-descriptions-item>
      </el-descriptions>

      <el-form ref="formRef" :model="form" :rules="rules" label-width="96px" label-suffix=":">
        <el-form-item v-if="kind === 'cash'" label="收款银行" prop="bankId">
          <el-select v-model="form.bankId" placeholder="请选择" class="full-width" filterable>
            <el-option
              v-for="item in bankOptions"
              :key="item.value"
              :label="item.label"
              :value="String(item.value)"
            />
          </el-select>
        </el-form-item>
        <el-form-item v-else label="油卡" prop="oilCardId">
          <el-select
            v-model="form.oilCardId"
            placeholder="请选择油卡"
            class="full-width"
            filterable
          >
            <el-option
              v-for="item in oilCardOptions"
              :key="item.value"
              :label="item.label"
              :value="String(item.value)"
            />
          </el-select>
        </el-form-item>
        <el-form-item label="备注">
          <el-input v-model="form.remark" type="textarea" :rows="3" placeholder="请输入备注" />
        </el-form-item>
      </el-form>

      <el-table v-if="kind === 'cash'" :data="payableRows" empty-text="暂无可结算的应付费用">
        <el-table-column prop="costItemName" label="费用名称" min-width="150" />
        <el-table-column label="应付金额" min-width="130" align="right">
          <template #default="{ row }">{{ money(row.costAmount) }}</template>
        </el-table-column>
        <el-table-column label="费用类型" min-width="100">
          <template #default>应付</template>
        </el-table-column>
      </el-table>
    </div>

    <template #footer>
      <el-button @click="visible = false">取消</el-button>
      <el-button type="primary" :loading="submitting" @click="submit">提交</el-button>
    </template>
  </el-dialog>
</template>

<script setup lang="ts">
import { computed, reactive, ref } from 'vue'
import { ElMessage, type FormInstance, type FormRules } from 'element-plus'
import { MOCK_BUSINESS_ENABLED } from '@/mocks'
import { addCashSettlement, addOilCardSettlement, getWaybillCostDetail } from '@/apis/waybill'
import {
  listBankOptions,
  listOilCardOptions,
  type WaybillSelectOption
} from '@/apis/waybill/options'
import { SETTLE_TYPE, type WaybillFeeDetailVO, type WaybillVO } from '@/apis/waybill/type'

const props = defineProps<{
  modelValue: boolean
  waybillId?: string | number
  waybill?: WaybillVO | null
  kind: 'cash' | 'oil'
}>()

const emit = defineEmits<{
  'update:modelValue': [value: boolean]
  success: []
}>()

const visible = computed({
  get: () => props.modelValue,
  set: (value: boolean) => emit('update:modelValue', value)
})

const formRef = ref<FormInstance>()
const loading = ref(false)
const submitting = ref(false)
const detail = ref<WaybillFeeDetailVO>()
const bankOptions = ref<WaybillSelectOption[]>([])
const oilCardOptions = ref<WaybillSelectOption[]>([])
const payableRows = computed(() => detail.value?.costList ?? [])

const form = reactive({ bankId: '', oilCardId: '', remark: '' })

const rules: FormRules = {
  bankId: [{ required: true, message: '请选择收款银行', trigger: 'change' }],
  oilCardId: [{ required: true, message: '请选择油卡', trigger: 'change' }]
}

const settlementTypeText = computed(() => {
  const type = detail.value?.settleType ?? props.waybill?.settleType
  if (type === SETTLE_TYPE.FLEET) return '车队'
  if (type === SETTLE_TYPE.DRIVER) return '司机'
  return '--'
})
const subjectText = computed(() => {
  const type = detail.value?.settleType ?? props.waybill?.settleType
  return type === SETTLE_TYPE.FLEET
    ? detail.value?.fleetName || props.waybill?.fleetName || '--'
    : detail.value?.driverName || props.waybill?.driverName || '--'
})

function money(value?: number) {
  return value == null
    ? '--'
    : Number(value).toLocaleString('zh-CN', { style: 'currency', currency: 'CNY' })
}

function toId(value: string): string | number {
  const num = Number(value)
  return Number.isSafeInteger(num) ? num : value
}

async function initForm() {
  form.bankId = ''
  form.oilCardId = ''
  form.remark = ''
  detail.value = undefined
  formRef.value?.clearValidate()
  if (props.waybillId == null) return
  if (MOCK_BUSINESS_ENABLED) return
  loading.value = true
  try {
    const [cost, banks, cards] = await Promise.allSettled([
      getWaybillCostDetail(props.waybillId),
      props.kind === 'cash' ? listBankOptions() : Promise.resolve([]),
      props.kind === 'oil' ? listOilCardOptions() : Promise.resolve([])
    ])
    if (cost.status === 'fulfilled') detail.value = cost.value
    if (banks.status === 'fulfilled') bankOptions.value = banks.value
    if (cards.status === 'fulfilled') oilCardOptions.value = cards.value
    if (props.kind === 'cash' && banks.status === 'rejected') {
      ElMessage.error(banks.reason instanceof Error ? banks.reason.message : '收款银行加载失败')
    }
    if (props.kind === 'oil' && cards.status === 'rejected') {
      ElMessage.error(cards.reason instanceof Error ? cards.reason.message : '油卡列表加载失败')
    }
  } finally {
    loading.value = false
  }
}

async function submit() {
  if (props.waybillId == null || submitting.value) return
  const valid = await formRef.value?.validate().catch(() => false)
  if (!valid) return
  submitting.value = true
  try {
    const remark = form.remark.trim() || undefined
    if (props.kind === 'cash') {
      await addCashSettlement({ waybillId: props.waybillId, bankId: toId(form.bankId), remark })
    } else {
      await addOilCardSettlement({
        waybillId: props.waybillId,
        oilCardId: toId(form.oilCardId),
        remark
      })
    }
    ElMessage.success(props.kind === 'cash' ? '结算已提交' : '油卡充值申请已提交')
    visible.value = false
    emit('success')
  } catch (error) {
    ElMessage.error(error instanceof Error ? error.message : '提交失败')
  } finally {
    submitting.value = false
  }
}
</script>

<style scoped>
.settlement-dialog {
  display: grid;
  gap: 14px;
}
.full-width {
  width: 100%;
}
</style>
