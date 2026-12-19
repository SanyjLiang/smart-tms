<template>
  <my-dialog
    ref="dialogRef"
    v-bind="dialogProps"
    :before-close="handleBeforeClose"
    @closed="handleClosed"
  >
    <template #header>
      <div class="audit-dialog-header">
        <span class="audit-dialog-title">{{ title }}</span>
        <el-tag v-if="mode === 'batch'" size="small" type="warning">
          批量审核 {{ count }} 条
        </el-tag>
      </div>
    </template>

    <template #default>
      <el-form
        ref="formRef"
        class="audit-form"
        :model="form"
        :rules="rules"
        label-width="90px"
      >
        <el-form-item label="审核结果" prop="auditStatus">
          <el-radio-group v-model="form.auditStatus" :disabled="combinedSubmitting">
            <el-radio
              v-for="item in resultOptions"
              :key="item.value"
              class="audit-result-radio"
              :value="item.value"
            >
              {{ item.label }}
              <span v-if="item.description" class="audit-result-desc">
                {{ item.description }}
              </span>
            </el-radio>
          </el-radio-group>
          <slot name="result-extra" :form="form" :mode="mode"></slot>
        </el-form-item>

        <el-form-item v-if="showRemark" :label="remarkLabel" prop="auditRemark">
          <el-input
            v-model="form.auditRemark"
            type="textarea"
            :rows="remarkRows"
            :placeholder="remarkPlaceholder"
            :disabled="combinedSubmitting"
            maxlength="500"
            show-word-limit
          />
          <div v-if="remarkTip" class="audit-remark-tip">{{ remarkTip }}</div>
        </el-form-item>

        <slot :form="form" :mode="mode" :count="count"></slot>
      </el-form>
    </template>

    <template #footer>
      <el-button :disabled="combinedSubmitting" @click="handleCancel">
        {{ cancelText }}
      </el-button>
      <el-button type="primary" :loading="combinedSubmitting" @click="handleSubmit">
        {{ submitText }}
      </el-button>
    </template>
  </my-dialog>
</template>

<script setup lang="ts">
import { computed, reactive, ref } from 'vue'
import { ElMessage, type FormInstance, type FormRules } from 'element-plus'
import MyDialog from '@/components/mydialog/MyDialog.vue'
import type { MyDialogProps } from '@/components/mydialog/type'
import { toKey } from '../shared'
import type {
  AuditDialogOpenOptions,
  AuditDialogProps,
  AuditPayload,
  AuditResultValue
} from './type'

/** 审核表单模型 */
interface AuditForm {
  /** 审核结果 */
  auditStatus: AuditResultValue | undefined
  /** 审核备注 */
  auditRemark: string
}

/**
 * 组件属性
 */
const props = withDefaults(defineProps<AuditDialogProps>(), {
  title: '审核',
  width: '560px',
  results: () => [
    { value: 'pass', label: '审核通过' },
    { value: 'reject', label: '审核驳回', requireRemark: true }
  ],
  auditStatusKey: 'auditStatus',
  remarkKey: 'auditRemark',
  remarkLabel: '审核备注',
  remarkPlaceholder: '请输入审核备注',
  showRemark: true,
  remarkRequired: false,
  remarkRows: 4,
  submitText: '提交',
  cancelText: '取消',
  submitLoading: false,
  defaultStatus: undefined,
  basePayload: () => ({}),
  submitHandler: undefined
})

/**
 * 组件事件
 */
const emit = defineEmits<{
  /** 点击提交 */
  (event: 'submit', payload: AuditPayload): void
  /** 提交成功 */
  (event: 'success', payload: AuditPayload): void
  /** 提交失败 */
  (event: 'error', error: unknown): void
  /** 取消 */
  (event: 'cancel'): void
  /** 弹窗打开 */
  (event: 'open'): void
  /** 弹窗关闭 */
  (event: 'close'): void
}>()

// 弹窗实例
const dialogRef = ref()
// 表单实例
const formRef = ref<FormInstance>()
// 内部提交中
const submitting = ref(false)
// 审核模式
const mode = ref<'single' | 'batch'>('single')
// 审核条数
const count = ref(1)
// 本次提交附带的业务数据
const extraPayload = ref<Record<string, any>>({})

// 表单数据
const form = reactive<AuditForm>({
  auditStatus: undefined,
  auditRemark: ''
})

// 弹窗属性
const dialogProps = computed<MyDialogProps<Record<string, never>>>(() => ({
  data: {},
  title: props.title,
  width: props.width,
  'close-on-click-modal': false,
  draggable: true
}))

// 审核结果选项
const resultOptions = computed(() => props.results)
// 当前选中的结果
const selectedOption = computed(() =>
  resultOptions.value.find((item) => toKey(item.value) === toKey(form.auditStatus))
)
// 是否提交中
const combinedSubmitting = computed(() => submitting.value || props.submitLoading)
// 是否必须填写备注
const remarkRequiredFlag = computed(
  () => props.remarkRequired || Boolean(selectedOption.value?.requireRemark)
)
// 备注提示
const remarkTip = computed(() => {
  if (props.remarkRequired) {
    return '审核备注为必填项'
  }
  if (selectedOption.value?.requireRemark) {
    return '选择该审核结果时必须填写备注'
  }
  return ''
})

// 表单校验规则
const rules = computed<FormRules<AuditForm>>(() => ({
  auditStatus: [{ required: true, message: '请选择审核结果', trigger: 'change' }],
  auditRemark: [
    {
      validator: (
        _rule: unknown,
        value: string,
        callback: (error?: string | Error) => void
      ) => {
        if (remarkRequiredFlag.value && !String(value || '').trim()) {
          callback(
            new Error(
              selectedOption.value?.requireRemark
                ? '选择该审核结果时必须填写备注'
                : '请输入审核备注'
            )
          )
          return
        }
        callback()
      },
      trigger: 'blur'
    }
  ]
}))

/**
 * 构建当前提交数据
 * @returns 审核提交数据
 */
function buildPayload(): AuditPayload {
  return {
    ...extraPayload.value,
    auditStatus: form.auditStatus as AuditResultValue,
    auditRemark: form.auditRemark,
    [props.auditStatusKey]: form.auditStatus,
    [props.remarkKey]: form.auditRemark,
    mode: mode.value,
    count: count.value
  } as AuditPayload
}

/**
 * 打开弹窗
 * @param options 打开配置
 */
function openDialog(options?: AuditDialogOpenOptions) {
  mode.value = options?.mode ?? 'single'
  count.value = options?.count ?? 1
  extraPayload.value = { ...props.basePayload, ...options?.payload }
  form.auditStatus = options?.defaultStatus ?? props.defaultStatus
  form.auditRemark = options?.defaultRemark ?? ''
  submitting.value = false
  dialogRef.value?.openDialog()
  emit('open')
}

/**
 * 关闭弹窗
 * @param force 是否强制关闭
 */
function closeDialog(force = false) {
  if (combinedSubmitting.value && !force) {
    return
  }
  dialogRef.value?.closeDialog()
}

/**
 * 关闭前检查
 * @param done 关闭回调
 */
function handleBeforeClose(done: () => void) {
  if (combinedSubmitting.value) {
    ElMessage.warning('正在提交，请稍候')
    return
  }
  done()
}

/**
 * 弹窗关闭完成
 */
function handleClosed() {
  emit('close')
}

/**
 * 取消
 */
function handleCancel() {
  if (combinedSubmitting.value) {
    return
  }
  emit('cancel')
  closeDialog(true)
}

/**
 * 提交
 */
async function handleSubmit() {
  if (combinedSubmitting.value) {
    return
  }
  const valid = await formRef.value
    ?.validate()
    .then(() => true)
    .catch(() => false)
  if (!valid) {
    ElMessage.error('请检查审核信息是否填写正确')
    return
  }
  if (remarkRequiredFlag.value && !String(form.auditRemark || '').trim()) {
    ElMessage.error(
      selectedOption.value?.requireRemark ? '选择该审核结果时必须填写备注' : '请输入审核备注'
    )
    return
  }

  const payload = buildPayload()
  emit('submit', payload)

  if (!props.submitHandler) {
    emit('success', payload)
    closeDialog(true)
    return
  }

  submitting.value = true
  try {
    await props.submitHandler(payload)
    ElMessage.success('操作成功')
    emit('success', payload)
    closeDialog(true)
  } catch (error) {
    ElMessage.error(error instanceof Error ? error.message : '操作失败，请稍后重试')
    emit('error', error)
  } finally {
    submitting.value = false
  }
}

/**
 * 设置提交中状态
 * @param loading 是否提交中
 */
function setLoading(loading: boolean) {
  submitting.value = loading
}

/**
 * 暴露方法
 */
defineExpose({
  openDialog,
  closeDialog,
  getPayload() {
    return buildPayload()
  },
  setLoading
})

defineOptions({ name: 'AuditDialog' })
</script>

<style scoped>
.audit-dialog-header {
  display: flex;
  flex-direction: row;
  align-items: center;
  gap: 10px;
}

.audit-dialog-title {
  font-size: 16px;
  font-weight: 600;
  color: var(--el-text-color-primary);
}

.audit-form {
  padding: 4px 8px 0 0;
}

.audit-result-radio {
  height: 32px;
  margin-right: 24px;
}

.audit-result-desc {
  margin-left: 6px;
  font-size: 12px;
  color: var(--el-text-color-secondary);
}

.audit-remark-tip {
  width: 100%;
  margin-top: 4px;
  font-size: 12px;
  line-height: 1.5;
  color: var(--el-color-danger);
}
</style>
