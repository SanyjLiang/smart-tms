<template>
  <my-form
    ref="formRef"
    :model="model"
    :items="items"
    :rules="rules"
    formtitle="运价信息"
    :columns="3"
    :formattr="{ 'label-width': '170px' }"
    :showback="false"
    :showreset="false"
    :showfooter="false"
  />
</template>

<script setup lang="ts">
import { computed, ref } from 'vue'
import type { FormRules } from 'element-plus'
import MyForm from '@/components/myform/MyForm.vue'
import type { MyFormItemAttr } from '@/components/myform/type'
import type { OrderFormModel } from '../type'

/** 组件属性：运价两项直接复用页面上的表单模型 */
defineProps<{
  model: OrderFormModel
}>()

/** MyForm 暴露的方法 */
interface MyFormInstance {
  validate: () => Promise<boolean>
  clearValidate: () => void
}

/** 表单实例 */
const formRef = ref<MyFormInstance>()

/** 校验规则：接口里两个运价都是必填 */
const rules: FormRules = {
  singleTripReceiveAmount: [
    { required: true, message: '请输入单趟应收运价', trigger: 'change' },
    { type: 'number', min: 0, message: '运价不能为负数', trigger: 'change' }
  ],
  singleTripFreightAmount: [
    { required: true, message: '请输入单趟应付运价', trigger: 'change' },
    { type: 'number', min: 0, message: '运价不能为负数', trigger: 'change' }
  ]
}

/** 运价字段：金额保留两位小数 */
const items = computed<MyFormItemAttr[]>(() => [
  {
    type: 'number',
    prop: 'singleTripReceiveAmount',
    label: '单趟应收运价(元/车)',
    fprops: {
      min: 0,
      precision: 2,
      controls: false,
      placeholder: '请输入单趟应收运价',
      style: 'width:100%'
    }
  },
  {
    type: 'number',
    prop: 'singleTripFreightAmount',
    label: '单趟应付运价(元/车)',
    fprops: {
      min: 0,
      precision: 2,
      controls: false,
      placeholder: '请输入单趟应付运价',
      style: 'width:100%'
    }
  }
])

/** 校验运价 */
async function validate(): Promise<boolean> {
  if (!formRef.value) return true
  return formRef.value.validate()
}

/** 清除校验提示 */
function clearValidate() {
  formRef.value?.clearValidate()
}

defineExpose({ validate, clearValidate })
</script>
