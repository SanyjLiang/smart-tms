<template>
  <el-dialog
    v-model="visible"
    :title="title"
    :width="width"
    :fullscreen="fullscreen"
    :draggable="draggable"
    :close-on-click-modal="false"
    :before-close="handleBeforeClose"
    append-to-body
    class="my-form-dialog"
    @closed="handleClosed"
  >
    <!-- 表单区域：与页面表单共用同一套渲染体系 -->
    <my-form
      ref="formRef"
      :model="formData"
      :items="formitemdata"
      :rules="rules"
      :formattr="formattr"
      :columns="columns"
      :bordered="bordered"
      :showheader="false"
      :showfooter="false"
      :disable-before-close="disableBeforeClose"
      @model-change="(prop: string, val: any) => emit('model-change', prop, val)"
    >
      <!-- 表单项插槽按需透传，未使用时不覆盖默认渲染 -->
      <template v-if="$slots.itemahead" #itemahead="scope">
        <slot name="itemahead" v-bind="scope" />
      </template>
      <template v-if="$slots.itemdefault" #itemdefault="scope">
        <slot name="itemdefault" v-bind="scope" />
      </template>
      <template v-if="$slots.itemtail" #itemtail="scope">
        <slot name="itemtail" v-bind="scope" />
      </template>
    </my-form>

    <template #footer>
      <slot name="footer" :form="formRef" v-bind="props">
        <el-button @click="handleClose">{{ cancelText || '关闭' }}</el-button>
        <el-button
          v-if="reset && !formattr?.disabled"
          type="warning"
          plain
          @click="formRef?.resetFields()"
        >
          重置
        </el-button>
        <el-button
          v-if="!formattr?.disabled"
          :type="danger ? 'danger' : 'primary'"
          :loading="loading || submitting"
          @click="submitForm"
        >
          {{ submitText || '提交' }}
        </el-button>
      </slot>
    </template>
  </el-dialog>
</template>

<script setup lang="ts" generic="T extends Record<string, any>">
import { nextTick, reactive, ref, watch } from 'vue'
import { ElMessageBox } from 'element-plus'
import MyForm from '@/components/myform/MyForm.vue'
import type { MyFormDialogProps } from './type'

/** 组件属性 */
const props = withDefaults(defineProps<MyFormDialogProps<T>>(), {
  width: '40vw',
  draggable: true,
  title: '表单',
  bordered: true,
  columns: 3,
  reset: false,
  loading: false
})

/** 组件事件 */
const emit = defineEmits<{
  /** 表单值改变事件 */
  (event: 'model-change', prop: string, val: any): void
  /** 提交事件，父组件在这里调用接口 */
  (event: 'confirm', data: T): void
  /** 弹窗打开事件 */
  (event: 'open'): void
  /** 弹窗关闭事件 */
  (event: 'closed'): void
}>()

/** 弹窗显示状态 */
const visible = ref(false)
/** 表单组件引用，只声明需要用到的方法，避免泛型组件无法 InstanceType */
const formRef = ref<{
  validate: () => Promise<boolean>
  resetFields: () => void
  clearValidate: () => void
}>()
/** 表单数据：每次打开按传入数据重建，避免不同记录之间互相残留 */
const formData = reactive<Record<string, any>>({})
/** 提交中的内部状态，防止重复点击（接口完成后由 loading 或 done 复位） */
const submitting = ref(false)
/** 打开时的数据快照，用于关闭前的未保存提醒 */
let snapshot = '{}'

/** 清空并写入新的表单数据 */
function resetFormData(source?: Record<string, any>) {
  Object.keys(formData).forEach((key) => delete formData[key])
  Object.assign(formData, JSON.parse(JSON.stringify(source ?? props.data ?? {})))
  snapshot = JSON.stringify(formData)
}

/**
 * 打开弹窗
 * @param data 本次要编辑的数据；不传则使用 props.data
 */
async function open(data?: Record<string, any>) {
  resetFormData(data)
  visible.value = true
  submitting.value = false
  await nextTick()
  formRef.value?.clearValidate()
  emit('open')
}

/** 兼容旧调用：openDialog(true) 等价于按最新 data 重新初始化 */
function openDialog(reload?: boolean) {
  return open(reload === false ? undefined : (props.data as Record<string, any>))
}

/** 关闭弹窗 */
function close() {
  visible.value = false
}

/** 兼容旧调用 */
function closeDialog() {
  close()
}

/**
 * 关闭前检查：有未提交修改时二次确认
 * @param done el-dialog 的关闭回调
 */
async function handleBeforeClose(done: () => void) {
  if (props.disableBeforeClose || props.formattr?.disabled) {
    done()
    return
  }
  if (JSON.stringify(formData) === snapshot) {
    done()
    return
  }
  try {
    await ElMessageBox.confirm('你有尚未提交的更改，确定关闭？', '提示', {
      confirmButtonText: '确定关闭',
      cancelButtonText: '点错了',
      type: 'warning'
    })
    done()
  } catch {
    // 用户取消，保持弹窗
  }
}

/** 底部关闭按钮 */
function handleClose() {
  visible.value = false
}

/** 提交：先校验，再抛给父组件执行接口 */
async function submitForm() {
  if (submitting.value) return
  const valid = await formRef.value?.validate()
  if (!valid) return
  submitting.value = true
  emit('confirm', formData as T)
}

/** 弹窗完全关闭后清理数据，避免下次打开看到旧值 */
function handleClosed() {
  submitting.value = false
  emit('closed')
}

/** 父组件把 loading 置回 false 时，同步解除内部防重复状态 */
watch(
  () => props.loading,
  (loading) => {
    if (!loading) submitting.value = false
  }
)

/** 外部更新 data 时，如果弹窗处于打开状态则同步刷新 */
watch(
  () => props.data,
  (data) => {
    if (visible.value && !submitting.value) resetFormData(data as Record<string, any>)
  },
  { deep: true }
)

/**
 * 接口成功后由父组件调用，关闭弹窗
 */
function done(closeAfter = true) {
  submitting.value = false
  if (closeAfter) visible.value = false
}

defineExpose({
  open,
  openDialog,
  close,
  closeDialog,
  done,
  /** 获取表单组件实例，便于调用 validate / resetFields */
  getFormRef: () => formRef.value,
  /** 获取当前表单数据 */
  getModel: () => formData
})
</script>

<style scoped>
.my-form-dialog :deep(.el-dialog__body) {
  padding-top: 8px;
}
</style>
