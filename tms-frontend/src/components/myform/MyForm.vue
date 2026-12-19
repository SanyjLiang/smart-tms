<template>
  <section class="my-form" :class="{ 'is-bordered': bordered, 'is-plain': !bordered }">
    <!-- 卡片头部 -->
    <header v-if="showheader && (formtitle || $slots.header)" class="my-form__header">
      <section class="my-form__title">
        <span class="my-form__bar" />
        <span>{{ formtitle }}</span>
      </section>
      <section class="my-form__header-slot">
        <slot name="header" :form="formRef" :model="formModel" />
      </section>
    </header>

    <el-form
      ref="formRef"
      class="my-form__form"
      :model="formModel"
      :rules="rules"
      v-bind="formattr"
      label-width="0px"
    >
      <section v-for="group in groups" :key="group.key" class="my-form__group">
        <section v-if="group.title" class="my-form__group-title">
          <span class="my-form__bar" />
          <span>{{ group.title }}</span>
        </section>

        <table class="my-form__table">
          <tbody>
            <tr v-for="(row, rowIndex) in group.rows" :key="rowIndex">
              <template v-for="cell in row.cells" :key="cell.item.prop">
                <th
                  class="my-form__label"
                  :class="{ 'is-required': cell.required }"
                  :style="{ width: labelWidth }"
                >
                  <span class="my-form__label-text">{{ cell.item.label }}</span>
                  <el-tooltip v-if="cell.item.tip" :content="cell.item.tip" placement="top">
                    <span class="my-form__tip">?</span>
                  </el-tooltip>
                </th>
                <td class="my-form__control" :colspan="cell.colspan">
                  <el-form-item
                    class="my-form__item"
                    :prop="cell.item.prop"
                    :rules="cell.item.rules"
                    :required="cell.required"
                  >
                    <!-- 前置插槽：用于在控件前追加内容 -->
                    <slot name="itemahead" :item="cell.item" :model="formModel" />
                    <!-- 默认渲染：统一交给 MyFormRender -->
                    <slot name="itemdefault" :item="cell.item" :model="formModel">
                      <my-form-render
                        :item="cell.item"
                        :model="formModel[cell.item.prop]"
                        @update:model="(val: any) => handleItemChange(cell.item, val)"
                        @change="(val: any, row: any) => emit('item-change', cell.item.prop, val, row)"
                      />
                    </slot>
                    <!-- 后置插槽 -->
                    <slot name="itemtail" :item="cell.item" :model="formModel" />
                  </el-form-item>
                </td>
              </template>
              <!-- 补齐当前行剩余单元格，保证边框完整 -->
              <td v-if="row.filler" class="my-form__filler" :colspan="row.filler"></td>
            </tr>
          </tbody>
        </table>
      </section>
    </el-form>

    <!-- 底部操作栏 -->
    <footer v-if="showfooter" class="my-form__footer">
      <section class="my-form__footer-left">
        <slot name="footer" :form="formRef" :model="formModel" />
      </section>
      <section class="my-form__footer-right">
        <el-button v-if="showback" plain icon="IconBack" @click="handleBack">返回</el-button>
        <el-button
          v-if="showreset && !formattr?.disabled"
          type="warning"
          plain
          icon="IconReset"
          @click="handleReset"
        >
          重置
        </el-button>
        <el-button
          v-if="!formattr?.disabled"
          type="primary"
          icon="IconFinished"
          @click="submitForm"
        >
          {{ submittext }}
        </el-button>
      </section>
    </footer>
  </section>
</template>

<script setup lang="ts" generic="T extends Record<string, any> = Record<string, any>">
import { computed, ref } from 'vue'
import { ElMessage, ElMessageBox, type FormInstance, type FormItemRule } from 'element-plus'
import { cloneDeep } from 'lodash-es'
import { useRouter } from 'vue-router'
import MyFormRender from './MyFormRender.vue'
import type { MyFormItemAttr, MyFormProps } from './type'

/** 组件属性 */
const props = withDefaults(defineProps<MyFormProps<T>>(), {
  showback: true,
  showreset: true,
  submittext: '提交',
  showheader: true,
  showfooter: true,
  bordered: true,
  columns: 3
})

/** 组件事件 */
const emit = defineEmits<{
  /** 表单值改变事件 */
  (event: 'model-change', prop: string, val: any): void
  /** 表单控件改变事件，额外回传选中对象（选择器场景） */
  (event: 'item-change', prop: string, val: any, row: any): void
  /** 提交事件 */
  (event: 'do-submit', data: T): void
  /** v-model 形式的数据同步 */
  (event: 'update:modelValue', data: T): void
  /** 重置事件 */
  (event: 'reset'): void
}>()

/** 路由对象，用于返回 */
const router = useRouter()
/** 表单实例 */
const formRef = ref<FormInstance>()

/** 表单数据：优先使用 v-model，其次兼容旧的 model 属性；直接操作原对象，保证外部回填能实时生效 */
const formModel = computed<T>({
  get: () => (props.modelValue ?? props.model) as T,
  set: (val) => emit('update:modelValue', val)
})

/** 挂载时的数据快照，用于返回时的未保存提醒 */
const initialSnapshot = JSON.stringify(cloneDeep(props.modelValue ?? props.model))

/** 标签单元格宽度 */
const labelWidth = computed(() => {
  const width = props.formattr?.['label-width'] ?? '120px'
  return typeof width === 'number' ? `${width}px` : width
})

/** 分组、行、单元格结构 */
interface FormCell {
  item: MyFormItemAttr
  colspan: number
  required: boolean
}
interface FormRow {
  cells: FormCell[]
  filler?: number
}
interface FormGroup {
  key: string
  title: string
  rows: FormRow[]
}

/**
 * 判断表单项是否必填（显式 required 或规则中声明 required）
 * @param item 表单域配置
 */
function isRequired(item: MyFormItemAttr): boolean {
  if (item.required) return true
  const itemRules = item.rules
  if (Array.isArray(itemRules)) return itemRules.some((rule) => (rule as FormItemRule)?.required)
  if (itemRules && (itemRules as FormItemRule).required) return true
  const globalRules = props.rules?.[item.prop]
  const list = Array.isArray(globalRules) ? globalRules : globalRules ? [globalRules] : []
  return list.some((rule) => (rule as FormItemRule)?.required)
}

/**
 * 把平铺的表单项按 group 分组，并按 columns 计算每一行
 */
const groups = computed<FormGroup[]>(() => {
  const columns = Math.max(1, props.columns)
  const visibleItems = props.items.filter((item) => {
    if (typeof item.hidden === 'function') return !item.hidden(formModel.value)
    return !item.hidden
  })

  // 保持分组首次出现的顺序
  const map = new Map<string, MyFormItemAttr[]>()
  visibleItems.forEach((item) => {
    const key = item.group ?? ''
    if (!map.has(key)) map.set(key, [])
    map.get(key)?.push(item)
  })

  return Array.from(map.entries()).map(([key, list]) => {
    const rows: FormRow[] = []
    let current: FormRow = { cells: [] }
    let usedUnits = 0

    list.forEach((item) => {
      const span = Math.min(Math.max(item.span ?? 1, 1), columns)
      // 当前行放不下时先换行
      if (usedUnits + span > columns) {
        rows.push(current)
        current = { cells: [] }
        usedUnits = 0
      }
      current.cells.push({
        item,
        // 每个 span 由“标签 + 控件”两列组成，控件列的 colspan 为 2*span-1
        colspan: span * 2 - 1,
        required: isRequired(item)
      })
      usedUnits += span
      if (usedUnits >= columns) {
        rows.push(current)
        current = { cells: [] }
        usedUnits = 0
      }
    })

    if (current.cells.length) {
      // 最后一行不足时补齐剩余列，保证表格右边框完整
      current.filler = (columns - usedUnits) * 2
      if (current.filler <= 0) delete current.filler
      rows.push(current)
    }

    return { key, title: key, rows }
  })
})

/**
 * 表单控件值变化：同步写回模型并抛出事件
 * @param item 表单域配置
 * @param val 新值
 */
function handleItemChange(item: MyFormItemAttr, val: any) {
  if (formModel.value) (formModel.value as Record<string, any>)[item.prop] = val
  emit('model-change', item.prop, val)
  emit('update:modelValue', formModel.value)
}

/** 校验表单，返回是否通过 */
async function validate(): Promise<boolean> {
  if (!formRef.value) return true
  try {
    await formRef.value.validate()
    return true
  } catch {
    return false
  }
}

/** 提交表单 */
async function submitForm() {
  const valid = await validate()
  if (!valid) {
    ElMessage.error('请检查你的表单数据是否均填写正确')
    return
  }
  emit('do-submit', formModel.value)
  emit('update:modelValue', formModel.value)
}

/** 重置表单 */
function handleReset() {
  formRef.value?.resetFields()
  emit('reset')
}

/** 返回：有未提交修改时二次确认 */
async function handleBack() {
  const changed =
    !props.disableBeforeClose &&
    JSON.stringify(cloneDeep(props.modelValue ?? props.model)) !== initialSnapshot
  if (!changed || props.formattr?.disabled) {
    router.go(-1)
    return
  }
  try {
    await ElMessageBox.confirm('你有尚未提交的更改，确定返回？', '提示', {
      confirmButtonText: '确定返回',
      cancelButtonText: '点错了',
      type: 'warning'
    })
    router.go(-1)
  } catch {
    // 用户取消，停留当前页面
  }
}

/** 暴露方法给外部（弹窗、页面）使用 */
defineExpose({
  /** 校验表单 */
  validate,
  /** 重置表单 */
  resetFields: () => formRef.value?.resetFields(),
  /** 清除校验提示 */
  clearValidate: () => formRef.value?.clearValidate(),
  /** 获取 el-form 实例 */
  getFormRef: () => formRef.value,
  /** 获取当前表单数据 */
  getModel: () => formModel.value
})
</script>

<style scoped>
.my-form {
  width: 100%;
  box-sizing: border-box;
  background-color: #fff;
  border-radius: 5px;
  padding: 10px 14px;
}

.my-form__header {
  display: flex;
  align-items: center;
  justify-content: space-between;
  gap: 12px;
  margin-bottom: 10px;
}

.my-form__title {
  display: flex;
  align-items: center;
  gap: 8px;
  font-size: 15px;
  font-weight: 600;
  color: var(--el-text-color-primary);
}

.my-form__bar {
  width: 3px;
  height: 16px;
  border-radius: 2px;
  background-color: var(--el-color-primary);
}

.my-form__group + .my-form__group {
  margin-top: 14px;
}

.my-form__group-title {
  display: flex;
  align-items: center;
  gap: 8px;
  margin: 6px 0 10px;
  font-size: 14px;
  font-weight: 600;
  color: var(--el-text-color-primary);
}

.my-form__table {
  width: 100%;
  border-collapse: collapse;
  table-layout: fixed;
}

.my-form__table th,
.my-form__table td {
  border: 1px solid var(--el-border-color-lighter);
  padding: 6px 12px;
  vertical-align: middle;
}

.my-form__table th {
  background-color: #f7f8fa;
  font-weight: 400;
  color: var(--el-text-color-regular);
  text-align: right;
  font-size: 13px;
  white-space: nowrap;
}

.my-form__table th.is-required .my-form__label-text::before {
  content: '*';
  color: var(--el-color-danger);
  margin-right: 4px;
}

.my-form__tip {
  display: inline-flex;
  align-items: center;
  justify-content: center;
  width: 14px;
  height: 14px;
  margin-left: 4px;
  border-radius: 50%;
  border: 1px solid var(--el-border-color);
  color: var(--el-text-color-secondary);
  font-size: 11px;
  cursor: help;
}

.my-form__control {
  background-color: #fff;
}

.my-form__filler {
  background-color: #f7f8fa;
}

/* 表单域内部：去掉 Element Plus 自带的标签与下边距，错误提示仍在单元格内显示 */
.my-form__item {
  margin-bottom: 0;
}

.my-form__item :deep(.el-form-item__label) {
  display: none;
}

.my-form__item :deep(.el-form-item__content) {
  width: 100%;
}

.my-form__item :deep(.el-form-item__error) {
  position: static;
  padding-top: 2px;
}

.is-plain .my-form__table th,
.is-plain .my-form__table td {
  border: none;
  padding: 8px 10px;
}

.is-plain .my-form__table th {
  background-color: transparent;
  color: var(--el-text-color-regular);
}

.is-plain .my-form__filler {
  background-color: transparent;
}

.my-form__footer {
  display: flex;
  align-items: center;
  justify-content: space-between;
  gap: 12px;
  margin-top: 14px;
}

.my-form__footer-right {
  display: flex;
  align-items: center;
  gap: 10px;
}
</style>
