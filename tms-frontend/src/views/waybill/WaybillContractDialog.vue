<template>
  <el-dialog
    v-model="visible"
    title="创建合同"
    width="min(620px, 92vw)"
    append-to-body
    destroy-on-close
    :close-on-click-modal="false"
    @open="initForm"
  >
    <el-form ref="formRef" :model="form" :rules="rules" label-width="96px" label-suffix=":">
      <el-form-item label="运单号">
        <span class="waybill-number">{{ waybillNumber || '--' }}</span>
      </el-form-item>
      <el-form-item label="合同形式" prop="signType">
        <el-select v-model="form.signType" placeholder="请选择" class="full-width">
          <el-option label="线上签约" :value="1" />
          <el-option label="线下签约" :value="2" />
        </el-select>
      </el-form-item>
      <el-form-item label="合同名称" prop="contractName">
        <el-input
          v-model="form.contractName"
          placeholder="请输入合同名称"
          maxlength="200"
          show-word-limit
        />
      </el-form-item>
      <el-form-item label="合同类型" prop="contractType">
        <el-select v-model="form.contractType" placeholder="请选择合同类型" class="full-width">
          <el-option
            v-for="item in typeOptions"
            :key="item.value"
            :label="item.label"
            :value="item.value"
          />
        </el-select>
      </el-form-item>
      <el-form-item label="合同模板" prop="templateId">
        <el-select v-model="form.templateId" placeholder="请选择合同模板" class="full-width">
          <el-option
            v-for="item in templateOptions"
            :key="item.value"
            :label="item.label"
            :value="String(item.value)"
          />
        </el-select>
      </el-form-item>
      <el-form-item label="合同有效期" prop="expirationDate">
        <el-date-picker
          v-model="form.expirationDate"
          type="date"
          value-format="YYYY-MM-DD 00:00:00"
          placeholder="请选择日期"
          class="full-width"
        />
      </el-form-item>
      <el-form-item v-if="form.signType === 2" label="合同附件">
        <FileUpload
          v-model="files"
          :upload-fn="uploadFile"
          :limit="1"
          accept=".pdf,.jpg,.jpeg,.png,.doc,.docx"
          list-type="text"
          tip="线下签约需上传合同附件"
        />
      </el-form-item>
      <el-form-item label="备注">
        <el-input v-model="form.remark" type="textarea" :rows="3" placeholder="请输入备注" />
      </el-form-item>
    </el-form>

    <template #footer>
      <el-button @click="visible = false">取消</el-button>
      <el-button type="primary" :loading="submitting" @click="submit">确定</el-button>
    </template>
  </el-dialog>
</template>

<script setup lang="ts">
import { computed, reactive, ref } from 'vue'
import { ElMessage, type FormInstance, type FormRules } from 'element-plus'
import { MOCK_BUSINESS_ENABLED } from '@/mocks'
import { createWaybillContract } from '@/apis/waybill'
import { uploadWaybillFile } from '@/apis/waybill/options'
import FileUpload from '@/components/file-upload/FileUpload.vue'
import type { FileItem } from '@/components/file-upload/type'
import { contractTemplates, contractTypes } from '@/apis/transport-management/contract'

const props = defineProps<{
  modelValue: boolean
  waybillId?: string | number
  waybillNumber?: string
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
const submitting = ref(false)
const typeOptions = ref<{ value: number; label: string }[]>([])
const templateOptions = ref<{ value: string | number; label: string }[]>([])
const files = ref<FileItem[]>([])

const form = reactive({
  signType: 1 as 1 | 2,
  contractName: '',
  contractType: undefined as number | undefined,
  templateId: '',
  expirationDate: '',
  remark: ''
})

const rules: FormRules = {
  signType: [{ required: true, message: '请选择合同形式', trigger: 'change' }],
  contractName: [{ required: true, message: '请输入合同名称', trigger: 'blur' }],
  contractType: [{ required: true, message: '请选择合同类型', trigger: 'change' }],
  templateId: [{ required: true, message: '请选择合同模板', trigger: 'change' }],
  expirationDate: [{ required: true, message: '请选择合同有效期', trigger: 'change' }]
}

function toId(value: string): string | number {
  const num = Number(value)
  return Number.isSafeInteger(num) ? num : value
}

async function uploadFile(file: File): Promise<FileItem> {
  const { key, name } = await uploadWaybillFile(file)
  return { id: key, url: key, name, size: file.size, type: file.type, status: 'success' }
}

async function initForm() {
  form.signType = 1
  form.contractName = ''
  form.contractType = undefined
  form.templateId = ''
  form.expirationDate = ''
  form.remark = ''
  files.value = []
  formRef.value?.clearValidate()
  if (MOCK_BUSINESS_ENABLED) return
  const [types, templates] = await Promise.allSettled([contractTypes(), contractTemplates()])
  if (types.status === 'fulfilled') typeOptions.value = types.value
  if (templates.status === 'fulfilled') templateOptions.value = templates.value
}

async function submit() {
  if (props.waybillId == null || submitting.value) return
  const valid = await formRef.value?.validate().catch(() => false)
  if (!valid) return
  if (form.signType === 2 && !files.value.length) {
    ElMessage.warning('线下签约请上传合同附件')
    return
  }
  submitting.value = true
  try {
    const contractId = await createWaybillContract({
      waybillId: props.waybillId,
      signType: form.signType,
      contractName: form.contractName.trim(),
      contractType: form.contractType as number,
      templateId: toId(form.templateId),
      expirationDate: form.expirationDate,
      remark: form.remark.trim() || undefined,
      contractFile: form.signType === 2 ? files.value[0]?.id : undefined
    })
    ElMessage.success(`合同已生成（ID：${contractId}）`)
    visible.value = false
    emit('success')
  } catch (error) {
    ElMessage.error(error instanceof Error ? error.message : '生成合同失败')
  } finally {
    submitting.value = false
  }
}
</script>

<style scoped>
.full-width {
  width: 100%;
}
.waybill-number {
  font-weight: 600;
  font-variant-numeric: tabular-nums;
  color: var(--el-text-color-primary);
}
</style>
