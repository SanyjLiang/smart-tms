<template>
  <el-dialog
    v-model="visible"
    title="分配司机"
    width="520px"
    :close-on-click-modal="false"
    @close="handleClose"
  >
    <el-form ref="formRef" :model="form" :rules="rules" label-width="90px">
      <el-form-item label="订单ID">
        <el-text type="info">{{ orderId ?? '-' }}</el-text>
      </el-form-item>
      <el-form-item label="司机" prop="driverId">
        <entity-select
          v-model="form.driverId"
          value-key="driverId"
          label-key="driverName"
          :load-options="loadDrivers"
          placeholder="请选择司机"
          clearable
          filterable
          width="100%"
        />
      </el-form-item>
      <el-form-item label="车辆" prop="vehicleId">
        <entity-select
          v-model="form.vehicleId"
          value-key="vehicleId"
          label-key="plateNumber"
          :load-options="loadVehicles"
          placeholder="请选择车辆"
          clearable
          filterable
          width="100%"
        />
      </el-form-item>
      <el-form-item label="备注" prop="remark">
        <el-input
          v-model="form.remark"
          type="textarea"
          :rows="3"
          maxlength="200"
          show-word-limit
          placeholder="选填，如优先走高速、到厂联系人等"
        />
      </el-form-item>
    </el-form>

    <template #footer>
      <el-button @click="visible = false">取消</el-button>
      <el-button type="primary" :loading="submitting" @click="handleSubmit">确认分配</el-button>
    </template>
  </el-dialog>
</template>

<script setup lang="ts">
import { reactive, ref, watch } from 'vue'
import { ElMessage, type FormInstance, type FormRules } from 'element-plus'
import EntitySelect from '@/components/entity-select/EntitySelect.vue'
import { assignDriver, queryDrivers, queryVehicles } from '@/apis/order'

/** 组件属性 */
const props = defineProps<{
  /** 弹窗显隐，支持 v-model */
  modelValue: boolean
  /** 已保存成功的订单ID，提交时必带 */
  orderId?: number
}>()

/** 组件事件 */
const emit = defineEmits<{
  (event: 'update:modelValue', value: boolean): void
  /** 分配成功 */
  (event: 'success', orderId: number): void
  /** 关闭弹窗（含点取消/右上角 X） */
  (event: 'cancel'): void
}>()

/** 弹窗显隐双向绑定 */
const visible = ref(props.modelValue)
watch(
  () => props.modelValue,
  (value) => {
    visible.value = value
    if (value) resetForm()
  }
)
watch(visible, (value) => emit('update:modelValue', value))

/** 表单实例 */
const formRef = ref<FormInstance>()
const submitting = ref(false)

/** 弹窗表单：本期最小可用字段，车队/箱号/铅封/结算等字段待司机车辆接口明确后补 */
const form = reactive<{
  driverId?: number
  vehicleId?: number
  remark?: string
}>({
  driverId: undefined,
  vehicleId: undefined,
  remark: ''
})

/** 校验规则 */
const rules: FormRules = {
  driverId: [{ required: true, message: '请选择司机', trigger: 'change' }],
  vehicleId: [{ required: true, message: '请选择车辆', trigger: 'change' }]
}

/** 司机下拉数据源（FIXME[ORDER_DRIVER_API]：当前走 mock） */
function loadDrivers(params?: Record<string, any>) {
  return queryDrivers(params?.keyword)
}

/** 车辆下拉数据源（FIXME[ORDER_VEHICLE_API]：当前走 mock） */
function loadVehicles(params?: Record<string, any>) {
  return queryVehicles(params?.keyword)
}

/** 每次打开时重置表单，避免上一次选择残留 */
function resetForm() {
  form.driverId = undefined
  form.vehicleId = undefined
  form.remark = ''
  formRef.value?.clearValidate()
}

/** 确认分配 */
async function handleSubmit() {
  if (!props.orderId) {
    ElMessage.warning('订单尚未保存，无法分配司机')
    return
  }
  const valid = await formRef.value?.validate().catch(() => false)
  if (!valid) return

  submitting.value = true
  try {
    await assignDriver({
      orderId: props.orderId,
      driverId: form.driverId,
      vehicleId: form.vehicleId,
      remark: form.remark || undefined
    })
    ElMessage.success('分配成功（本地 mock）')
    emit('success', props.orderId)
    visible.value = false
  } catch (err) {
    ElMessage.error((err as Error).message || '分配失败，请稍后重试')
  } finally {
    submitting.value = false
  }
}

/** 关闭弹窗：通知外层（用于「订单已保存但未分配」时的跳转处理） */
function handleClose() {
  emit('cancel')
}
</script>
