<template>
  <el-dialog
    v-model="visible"
    title="填写铅封号"
    width="min(460px, 92vw)"
    append-to-body
    destroy-on-close
    :close-on-click-modal="false"
    @open="initForm"
  >
    <el-form ref="formRef" :model="form" :rules="rules" label-width="82px" label-suffix=":">
      <el-form-item label="运单号">
        <span class="waybill-number">{{ waybillNumber || '--' }}</span>
      </el-form-item>
      <el-form-item label="箱号" prop="containerNumber">
        <el-input
          v-model="form.containerNumber"
          placeholder="请输入箱号，无箱号可留空"
          clearable
          maxlength="1000"
        />
      </el-form-item>
      <el-form-item label="铅封号" prop="leadSealNumber">
        <el-input
          v-model="form.leadSealNumber"
          placeholder="请输入铅封号，多个可用英文逗号分隔"
          clearable
          maxlength="1000"
          show-word-limit
        />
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
import { modifyLeadSealNumber } from '@/apis/waybill'

const props = defineProps<{
  /** 是否显示弹窗 */
  modelValue: boolean
  /** 运单主键 */
  waybillId?: string | number
  /** 运单号，仅用于展示 */
  waybillNumber?: string
  /** 当前铅封号 */
  leadSealNumber?: string
  /** 当前箱号 */
  containerNumber?: string
}>()

const emit = defineEmits<{
  /** 更新显示状态 */
  'update:modelValue': [value: boolean]
  /** 保存成功 */
  success: []
}>()

const visible = computed({
  get: () => props.modelValue,
  set: (value: boolean) => emit('update:modelValue', value)
})

const formRef = ref<FormInstance>()
const submitting = ref(false)
const form = reactive({ containerNumber: '', leadSealNumber: '' })

const rules: FormRules = {
  leadSealNumber: [{ required: true, message: '请输入铅封号', trigger: 'blur' }]
}

function initForm() {
  form.containerNumber = props.containerNumber || ''
  form.leadSealNumber = props.leadSealNumber || ''
  formRef.value?.clearValidate()
}

async function submit() {
  if (props.waybillId == null) {
    ElMessage.warning('缺少运单信息')
    return
  }
  const valid = await formRef.value?.validate().catch(() => false)
  if (!valid) return
  submitting.value = true
  try {
    await modifyLeadSealNumber({
      waybillId: props.waybillId,
      containerNumber: form.containerNumber.trim(),
      leadSealNumber: form.leadSealNumber.trim()
    })
    ElMessage.success('铅封号已修改')
    visible.value = false
    emit('success')
  } catch (error) {
    ElMessage.error(error instanceof Error ? error.message : '修改失败')
  } finally {
    submitting.value = false
  }
}
</script>

<style scoped>
.waybill-number {
  font-weight: 600;
  font-variant-numeric: tabular-nums;
  color: var(--el-text-color-primary);
}
</style>
