<template>
  <el-dialog
    :model-value="true"
    :title="row ? '编辑合同' : '新建合同'"
    width="min(620px, 95vw)"
    :close-on-click-modal="false"
    :before-close="() => !saving && emit('close')"
  >
    <el-form :disabled="saving" label-width="110px" @submit.prevent>
      <el-form-item label="合同形式" required>
        <el-radio-group v-model="form.signType" :disabled="Boolean(row)">
          <el-radio :value="1">线上签约</el-radio>
          <el-radio :value="2">线下签约</el-radio>
        </el-radio-group>
      </el-form-item>
      <el-form-item v-if="form.signType === 2" label="合同编号" required>
        <el-input v-model="form.contractCode" maxlength="255" />
      </el-form-item>
      <el-form-item label="合同名称" required>
        <el-input v-model="form.contractName" maxlength="255" />
      </el-form-item>
      <el-form-item label="合同类型" required>
        <el-select v-model="form.contractType" filterable>
          <el-option v-for="item in typeOptions" :key="item.value" v-bind="item" />
        </el-select>
      </el-form-item>
      <el-form-item v-if="!row" label="合同模板" required>
        <el-select v-model="form.templateId" :loading="loadingTemplates" filterable>
          <el-option v-for="item in templates" :key="item.value" v-bind="item" />
        </el-select>
        <el-button v-if="templateError" link type="primary" @click="loadTemplates"
          >重试读取模板</el-button
        >
      </el-form-item>
      <el-form-item label="合同负责人" :required="!row">
        <EntitySelect
          v-model="form.responsibleUserId"
          :load-options="contractEmployees"
          remote
          :placeholder="row?.responsibleUserName || '按姓名搜索员工'"
        />
      </el-form-item>
      <el-form-item v-if="!row && form.signType === 1" label="签署人类型" required>
        <el-select v-model="form.signerType" @change="form.signerBelongId = null">
          <el-option label="司机" value="1" />
          <el-option label="车队" value="2" />
          <el-option label="货主" value="3" />
        </el-select>
      </el-form-item>
      <el-form-item v-if="!row && form.signType === 1 && form.signerType" label="签署人" required>
        <EntitySelect
          :key="form.signerType"
          v-model="form.signerBelongId"
          :load-options="loadSigners"
          remote
          placeholder="按名称搜索"
        />
      </el-form-item>
      <el-form-item label="合同有效期" required>
        <el-date-picker
          v-model="form.expirationDate"
          type="date"
          value-format="YYYY-MM-DD"
          placeholder="选择有效期"
        />
      </el-form-item>
      <el-form-item v-if="form.signType === 2" label="合同附件" :required="!row">
        <div class="attachment">
          <span v-if="row?.contractFile?.[0]">当前附件 {{ row.contractFile[0].fileName }}</span>
          <input type="file" aria-label="合同附件" :disabled="saving" @change="selectFile" />
        </div>
      </el-form-item>
      <el-form-item label="备注">
        <el-input v-model="form.remark" type="textarea" maxlength="1000" show-word-limit />
      </el-form-item>
    </el-form>
    <template #footer>
      <el-button :disabled="saving" @click="emit('close')">取消</el-button>
      <el-button type="primary" :loading="saving" @click="submit">保存</el-button>
    </template>
  </el-dialog>
</template>

<script setup lang="ts">
import { computed, onMounted, reactive, ref } from 'vue'
import { ElMessage } from 'element-plus'
import EntitySelect from '@/components/entity-select/EntitySelect.vue'
import {
  contractEmployees,
  contractSigners,
  contractTemplates,
  saveContract,
  uploadContract,
  type ContractRow,
  type ContractForm
} from '@/apis/transport-management/contract'

const props = defineProps<{ row?: ContractRow; types: { value: number; label: string }[] }>()
const emit = defineEmits<{ close: []; saved: [] }>()
const row = props.row
const form = reactive({
  signType: Number(row?.signType ?? 2),
  contractName: row?.contractName ?? '',
  contractCode: row?.contractCode ?? '',
  contractType: row?.contractType ? Number(row.contractType) : undefined,
  responsibleUserId: null as number | string | null,
  templateId: undefined as number | string | undefined,
  signerType: undefined as string | undefined,
  signerBelongId: null as number | string | null,
  expirationDate: row?.expirationDate?.slice(0, 10) ?? '',
  remark: row?.remark ?? ''
})
const typeOptions = computed(() =>
  row && !props.types.some(({ value }) => value === form.contractType)
    ? [
        {
          value: Number(row.contractType),
          label: row.contractTypeName || String(row.contractType)
        },
        ...props.types
      ]
    : props.types
)
const templates = ref<Awaited<ReturnType<typeof contractTemplates>>>([])
const saving = ref(false)
const loadingTemplates = ref(false)
const templateError = ref(false)
const attachment = ref<File>()
let uploadedFileKey: string | undefined

async function loadTemplates() {
  loadingTemplates.value = true
  templateError.value = false
  try {
    templates.value = await contractTemplates()
  } catch (error) {
    templateError.value = true
    ElMessage.error((error as Error).message)
  } finally {
    loadingTemplates.value = false
  }
}

onMounted(() => {
  if (!row) void loadTemplates()
})

function loadSigners({ keyword }: { keyword?: string } = {}) {
  return form.signerType ? contractSigners(form.signerType, keyword) : Promise.resolve([])
}

function selectFile(event: Event) {
  attachment.value = (event.target as HTMLInputElement).files?.[0]
  uploadedFileKey = undefined
}

async function submit() {
  if (saving.value) return
  saving.value = true
  try {
    const name = form.contractName.trim()
    const code = form.contractCode.trim()
    if (!name || !form.contractType || !form.expirationDate)
      throw new Error('请填写合同名称、合同类型和有效期')
    if (!row && (!form.responsibleUserId || !form.templateId))
      throw new Error('请选择合同负责人和模板')

    const data: ContractForm = {
      signType: form.signType,
      contractName: name,
      contractType: form.contractType,
      expirationDate: `${form.expirationDate}T23:59:59`,
      remark: form.remark.trim(),
      responsibleUserId: form.responsibleUserId ?? undefined,
      templateId: form.templateId
    }
    if (form.signType === 2) {
      if (!code || (!row && !attachment.value)) throw new Error('请填写线下合同编号并选择附件')
      data.contractCode = code
      if (attachment.value) {
        uploadedFileKey ??= await uploadContract(attachment.value)
        data.contractFile = uploadedFileKey
      }
    } else if (!row) {
      if (!form.signerType || !form.signerBelongId) throw new Error('请选择签署人类型和签署人')
      data.signerType = form.signerType
      data.signerBelongId = form.signerBelongId
    }

    await saveContract(data, row?.contractId)
    ElMessage.success('合同已保存')
    emit('saved')
  } catch (error) {
    ElMessage.error((error as Error).message)
  } finally {
    saving.value = false
  }
}
</script>

<style scoped>
.attachment {
  display: grid;
  gap: 8px;
}
</style>
