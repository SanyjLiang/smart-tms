<template>
  <el-dialog
    v-model="visible"
    title="修改"
    width="min(560px, 92vw)"
    append-to-body
    destroy-on-close
    :close-on-click-modal="false"
    @open="initForm"
  >
    <el-form ref="formRef" :model="form" :rules="rules" label-width="96px" label-suffix=":">
      <el-form-item label="结算方式" prop="settleMode">
        <el-select v-model="form.settleMode" placeholder="请选择结算方式" class="full-width">
          <el-option
            v-for="item in settleModeOptions"
            :key="item.value"
            :label="item.label"
            :value="item.value"
          />
        </el-select>
      </el-form-item>
      <el-form-item label="结算类型" prop="settleType">
        <el-select v-model="form.settleType" placeholder="请选择结算类型" class="full-width">
          <el-option
            v-for="item in settleTypeOptions"
            :key="item.value"
            :label="item.label"
            :value="item.value"
          />
        </el-select>
      </el-form-item>
      <el-form-item label="运输方式" prop="transportMode">
        <el-select v-model="form.transportMode" placeholder="请选择运输方式" class="full-width">
          <el-option
            v-for="item in transportModeOptions"
            :key="item.value"
            :label="item.label"
            :value="item.value"
          />
        </el-select>
      </el-form-item>
      <el-form-item v-if="form.settleType === SETTLE_TYPE.FLEET" label="车队" prop="fleetId">
        <el-select v-model="form.fleetId" placeholder="请选择车队" class="full-width" filterable>
          <el-option
            v-for="item in fleetOptions"
            :key="item.value"
            :label="item.label"
            :value="String(item.value)"
          />
        </el-select>
      </el-form-item>
      <el-form-item label="司机" prop="driverId">
        <el-select v-model="form.driverId" placeholder="请选择司机" class="full-width" filterable>
          <el-option
            v-for="item in driverOptions"
            :key="item.value"
            :label="item.label"
            :value="String(item.value)"
          />
        </el-select>
      </el-form-item>
      <el-form-item label="车辆" prop="vehicleId">
        <el-select v-model="form.vehicleId" placeholder="请选择车辆" class="full-width" filterable>
          <el-option
            v-for="item in vehicleOptions"
            :key="item.value"
            :label="item.label"
            :value="String(item.value)"
          />
        </el-select>
      </el-form-item>
      <el-form-item label="业务日期" prop="businessDate">
        <el-date-picker
          v-model="form.businessDate"
          type="month"
          value-format="YYYY-MM"
          placeholder="请选择业务日期"
          class="full-width"
        />
      </el-form-item>
      <el-form-item label="装货时间" prop="loadTime">
        <el-date-picker
          v-model="form.loadTime"
          type="datetime"
          value-format="YYYY-MM-DD HH:mm:ss"
          placeholder="请选择装货时间"
          class="full-width"
        />
      </el-form-item>
      <el-form-item label="卸货时间" prop="unloadTime">
        <el-date-picker
          v-model="form.unloadTime"
          type="datetime"
          value-format="YYYY-MM-DD HH:mm:ss"
          placeholder="请选择卸货时间"
          class="full-width"
        />
      </el-form-item>
      <el-form-item label="备注">
        <el-input v-model="form.remark" type="textarea" :rows="3" placeholder="请输入备注" />
      </el-form-item>
    </el-form>

    <template #footer>
      <el-button @click="visible = false">取消</el-button>
      <el-button type="primary" :loading="submitting" @click="submit">保存</el-button>
    </template>
  </el-dialog>
</template>

<script setup lang="ts">
import { computed, reactive, ref } from 'vue'
import { ElMessage, type FormInstance, type FormRules } from 'element-plus'
import { MOCK_BUSINESS_ENABLED } from '@/mocks'
import { updateWaybill } from '@/apis/waybill'
import {
  listDriverOptions,
  listFleetOptions,
  listVehicleOptions,
  type WaybillSelectOption
} from '@/apis/waybill/options'
import {
  SETTLE_MODE,
  SETTLE_TYPE,
  TRANSPORT_MODE,
  type SettleMode,
  type SettleType,
  type TransportMode,
  type WaybillVO
} from '@/apis/waybill/type'

const props = defineProps<{
  modelValue: boolean
  waybill: WaybillVO | null
}>()

const emit = defineEmits<{
  'update:modelValue': [value: boolean]
  success: []
}>()

const visible = computed({
  get: () => props.modelValue,
  set: (value: boolean) => emit('update:modelValue', value)
})

const settleModeOptions = [
  { value: SETTLE_MODE.ARRIVAL_PAY, label: '到付' },
  { value: SETTLE_MODE.MONTHLY, label: '月结' }
]
const settleTypeOptions = [
  { value: SETTLE_TYPE.DRIVER, label: '司机' },
  { value: SETTLE_TYPE.FLEET, label: '车队' }
]
const transportModeOptions = [
  { value: TRANSPORT_MODE.LONG_DISTANCE, label: '长途' },
  { value: TRANSPORT_MODE.SHORT_INTERNAL, label: '短驳内部' },
  { value: TRANSPORT_MODE.SHORT_EXTERNAL, label: '短驳外部' }
]

const formRef = ref<FormInstance>()
const submitting = ref(false)
const driverOptions = ref<WaybillSelectOption[]>([])
const vehicleOptions = ref<WaybillSelectOption[]>([])
const fleetOptions = ref<WaybillSelectOption[]>([])

const form = reactive({
  settleMode: undefined as SettleMode | undefined,
  settleType: SETTLE_TYPE.DRIVER as SettleType,
  transportMode: undefined as TransportMode | undefined,
  fleetId: '',
  driverId: '',
  vehicleId: '',
  businessDate: '',
  loadTime: '',
  unloadTime: '',
  remark: ''
})

const rules: FormRules = {
  settleMode: [{ required: true, message: '请选择结算方式', trigger: 'change' }],
  settleType: [{ required: true, message: '请选择结算类型', trigger: 'change' }],
  transportMode: [{ required: true, message: '请选择运输方式', trigger: 'change' }],
  driverId: [{ required: true, message: '请选择司机', trigger: 'change' }],
  vehicleId: [{ required: true, message: '请选择车辆', trigger: 'change' }],
  businessDate: [{ required: true, message: '请选择业务日期', trigger: 'change' }],
  loadTime: [{ required: true, message: '请选择装货时间', trigger: 'change' }],
  unloadTime: [{ required: true, message: '请选择卸货时间', trigger: 'change' }]
}

/** 非空 ID 转数字，保留超大整数为字符串 */
function toId(value: string): string | number | undefined {
  if (!value) return undefined
  const num = Number(value)
  return Number.isSafeInteger(num) ? num : value
}

async function initForm() {
  const waybill = props.waybill
  form.settleMode = waybill?.settleMode as SettleMode | undefined
  form.settleType = (waybill?.settleType as SettleType | undefined) ?? SETTLE_TYPE.DRIVER
  form.transportMode = waybill?.transportMode as TransportMode | undefined
  form.fleetId = waybill?.fleetId == null ? '' : String(waybill.fleetId)
  form.driverId = waybill?.driverId == null ? '' : String(waybill.driverId)
  form.vehicleId = waybill?.vehicleId == null ? '' : String(waybill.vehicleId)
  form.businessDate = waybill?.businessDate ?? ''
  form.loadTime = waybill?.loadTime ?? ''
  form.unloadTime = waybill?.unloadTime ?? ''
  form.remark = waybill?.remark ?? ''
  formRef.value?.clearValidate()
  if (MOCK_BUSINESS_ENABLED) return
  const [drivers, vehicles, fleets] = await Promise.allSettled([
    listDriverOptions(),
    listVehicleOptions(),
    listFleetOptions()
  ])
  if (drivers.status === 'fulfilled') driverOptions.value = drivers.value
  if (vehicles.status === 'fulfilled') vehicleOptions.value = vehicles.value
  if (fleets.status === 'fulfilled') fleetOptions.value = fleets.value
}

async function submit() {
  if (!props.waybill || submitting.value) return
  const valid = await formRef.value?.validate().catch(() => false)
  if (!valid) return
  submitting.value = true
  try {
    await updateWaybill({
      waybillId: props.waybill.waybillId,
      settleMode: form.settleMode as SettleMode,
      settleType: form.settleType,
      transportMode: form.transportMode as TransportMode,
      fleetId: form.settleType === SETTLE_TYPE.FLEET ? toId(form.fleetId) : undefined,
      driverId: toId(form.driverId) as string | number,
      vehicleId: toId(form.vehicleId) as string | number,
      businessDate: form.businessDate,
      loadTime: form.loadTime,
      unloadTime: form.unloadTime,
      remark: form.remark.trim() || undefined
    })
    ElMessage.success('运单已修改')
    visible.value = false
    emit('success')
  } catch (error) {
    ElMessage.error(error instanceof Error ? error.message : '修改运单失败')
  } finally {
    submitting.value = false
  }
}
</script>

<style scoped>
.full-width {
  width: 100%;
}
</style>
