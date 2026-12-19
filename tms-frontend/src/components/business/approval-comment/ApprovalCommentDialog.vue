<template>
  <my-dialog
    ref="dialogRef"
    v-bind="dialogProps"
    :before-close="handleBeforeClose"
    @closed="handleClosed"
  >
    <template #header>
      <div class="comment-dialog-header">
        <span class="comment-dialog-title">{{ currentTitle }}</span>
      </div>
    </template>

    <template #default>
      <el-form
        ref="formRef"
        class="comment-form"
        :model="form"
        :rules="rules"
        label-width="90px"
      >
        <el-form-item label="评论内容" prop="content">
          <el-input
            v-model="form.content"
            type="textarea"
            :rows="rows"
            :placeholder="placeholder"
            :maxlength="maxLength"
            :disabled="combinedSubmitting"
            show-word-limit
          />
        </el-form-item>
        <slot :form="form"></slot>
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
import type {
  ApprovalCommentDialogOpenOptions,
  ApprovalCommentDialogProps
} from './type'

/** 评论表单模型 */
interface CommentForm {
  /** 评论内容 */
  content: string
}

/**
 * 组件属性
 */
const props = withDefaults(defineProps<ApprovalCommentDialogProps>(), {
  title: '评论',
  width: '560px',
  placeholder: '请输入评论',
  rows: 4,
  maxLength: 500,
  required: true,
  submitText: '提交',
  cancelText: '取消',
  defaultContent: '',
  submitLoading: false,
  submitHandler: undefined
})

/**
 * 组件事件
 */
const emit = defineEmits<{
  /** 点击提交 */
  (event: 'submit', content: string, payload: Record<string, any>): void
  /** 提交成功 */
  (event: 'success', content: string, payload: Record<string, any>): void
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
// 当前标题
const currentTitle = ref(props.title)
// 本次提交附带的业务数据
const extraPayload = ref<Record<string, any>>({})

// 表单数据
const form = reactive<CommentForm>({
  content: ''
})

// 弹窗属性
const dialogProps = computed<MyDialogProps<Record<string, never>>>(() => ({
  data: {},
  title: currentTitle.value,
  width: props.width,
  'close-on-click-modal': false,
  draggable: true
}))

// 是否提交中
const combinedSubmitting = computed(() => submitting.value || props.submitLoading)

// 表单校验规则
const rules = computed<FormRules<CommentForm>>(() => ({
  content: [
    {
      validator: (
        _rule: unknown,
        value: string,
        callback: (error?: string | Error) => void
      ) => {
        const text = String(value || '').trim()
        if (props.required && !text) {
          callback(new Error('请输入评论内容'))
          return
        }
        if (text.length > props.maxLength) {
          callback(new Error(`评论内容不能超过 ${props.maxLength} 个字符`))
          return
        }
        callback()
      },
      trigger: 'blur'
    }
  ]
}))

/**
 * 打开弹窗
 * @param options 打开配置
 */
function openDialog(options?: ApprovalCommentDialogOpenOptions) {
  form.content = options?.content ?? props.defaultContent
  currentTitle.value = options?.title ?? props.title
  extraPayload.value = { ...options?.payload }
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
    ElMessage.error('请输入正确的评论内容')
    return
  }
  const content = form.content.trim()
  const payload = { ...extraPayload.value }
  emit('submit', content, payload)

  if (!props.submitHandler) {
    emit('success', content, payload)
    closeDialog(true)
    return
  }

  submitting.value = true
  try {
    await props.submitHandler(content, payload)
    ElMessage.success('评论成功')
    emit('success', content, payload)
    closeDialog(true)
  } catch (error) {
    ElMessage.error(error instanceof Error ? error.message : '评论失败，请稍后重试')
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
  getContent() {
    return form.content
  },
  setLoading
})

defineOptions({ name: 'ApprovalCommentDialog' })
</script>

<style scoped>
.comment-dialog-header {
  display: flex;
  flex-direction: row;
  align-items: center;
}

.comment-dialog-title {
  font-size: 16px;
  font-weight: 600;
  color: var(--el-text-color-primary);
}

.comment-form {
  padding: 4px 8px 0 0;
}
</style>
