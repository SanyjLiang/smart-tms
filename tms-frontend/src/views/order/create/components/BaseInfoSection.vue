<template>
  <my-form
    ref="formRef"
    :model="form"
    :items="items"
    :rules="rules"
    formtitle="基础信息"
    :columns="5"
    :formattr="{ 'label-width': '100px' }"
    :showback="false"
    :showreset="false"
    :showfooter="false"
    @item-change="handleItemChange"
  >
    <!-- 货主后面的「新建」入口 -->
    <template #itemtail="{ item }">
      <el-link
        v-if="item.prop === 'shipperId'"
        class="base-info__link"
        type="primary"
        underline="never"
        @click="emit('create-shipper')"
      >
        新建
      </el-link>
    </template>
    <!-- 所属区域需要逐级懒加载，交给 AreaCascader -->
    <template #itemdefault="{ item }">
      <area-cascader
        v-if="item.prop === 'areaId'"
        v-model="form.areaId"
        :path="form.areaPath"
        placeholder="请选择所属区域"
        @select="handleAreaSelect"
      />
    </template>
  </my-form>
</template>

<script setup lang="ts">
import { computed, ref } from 'vue'
import type { FormItemRule, FormRules } from 'element-plus'
import MyForm from '@/components/myform/MyForm.vue'
import type { MyFormItemAttr } from '@/components/myform/type'
import {
  queryBusinessTypes,
  queryCabinets,
  queryEmployees
} from '@/apis/order'
import {
  DATE_TIME_FORMAT,
  TRANSPORT_TYPE,
  TRANSPORT_TYPE_OPTIONS
} from '@/apis/order/constants'
import type { ShipperContactVO, ShipperOptionVO } from '@/apis/shipper/type'
import AreaCascader from './AreaCascader.vue'
import type { AreaSelectPayload, OrderFormModel } from '../type'

/** 组件属性：直接复用页面上的同一份表单模型 */
const props = defineProps<{
  model: OrderFormModel
  /** 当前货主的联系人选项，由页面在货主变化时统一加载 */
  contactList?: ShipperContactVO[]
  /** 联系人选项是否加载中 */
  contactLoading?: boolean
  /** 编辑订单回显：当前货主不在下拉前 N 条时用于显示名称 */
  shipperOption?: ShipperOptionVO | null
}>()

/**
 * 表单模型别名
 * 四个区块共享同一个对象，直接改字段即可保持四处同步；
 * 用别名是为了绕过 vue/no-mutating-props 对 props.model.x 的误报（对象本身仍是页面那一份）
 */
const form = props.model

/** 组件事件 */
const emit = defineEmits<{
  /** 点击货主后面的「新建」 */
  (event: 'create-shipper'): void
  /** 货主变化：页面据此加载联系人/地址并清理失效数据 */
  (event: 'shipper-change', value: number | null, option: ShipperOptionVO | null): void
}>()

/** MyForm 暴露出来的方法，单独声明避免泛型组件推断问题 */
interface MyFormInstance {
  validate: () => Promise<boolean>
  clearValidate: () => void
  resetFields: () => void
}

/** 表单实例 */
const formRef = ref<MyFormInstance>()

/** 是否集装箱运输：只有集装箱才需要业务类型和柜型 */
const isContainer = computed(() => props.model.businessTypeCode === TRANSPORT_TYPE.CONTAINER)

/** 客户联系人选项：值用联系人姓名，与 OrderAddDTO.shipperContact 对齐 */
const contactOptions = computed(() =>
  (props.contactList ?? [])
    .filter((item) => item.contactName)
    .map((item) => ({
      value: item.contactName,
      label: item.contactPhone ? `${item.contactName}（${item.contactPhone}）` : item.contactName
    }))
)

/** 联系人占位文案：区分未选货主、加载中、无联系人三种状态 */
const contactPlaceholder = computed(() => {
  if (!props.model.shipperId) return '请先选择货主'
  if (props.contactLoading) return '联系人加载中…'
  if (!contactOptions.value.length) return '该货主暂无联系人，可手动输入'
  return '请选择或输入客户联系人'
})

/**
 * MyForm 字段变化：货主变化时清空上一货主的联系人，并通知页面加载新数据
 * @param prop 字段名
 * @param value 新值
 * @param row 选择器回传的完整对象
 */
function handleItemChange(prop: string, value: unknown, row: unknown) {
  if (prop !== 'shipperId') return
  // 已选联系人属于旧货主，切换后必须清空，避免带着失效值提交
  form.shipperContact = undefined
  emit(
    'shipper-change',
    (value ?? null) as number | null,
    (row as ShipperOptionVO | null) ?? null
  )
}

/** 调度员下拉数据源 */
function loadEmployees(params?: Record<string, any>) {
  return queryEmployees(params?.keyword)
}

/** 柜型下拉数据源 */
function loadCabinets() {
  return queryCabinets()
}

/** 业务类型下拉数据源 */
function loadBusinessTypes() {
  return queryBusinessTypes()
}

/**
 * 条件必填规则：普货运输时直接放行，避免禁用字段拦住提交
 * @param message 校验提示
 */
function containerRule(message: string): FormItemRule {
  return {
    required: true,
    trigger: 'change',
    validator: (_rule, value, callback) => {
      if (!isContainer.value) {
        callback()
        return
      }
      if (value === undefined || value === null || value === '') {
        callback(new Error(message))
        return
      }
      callback()
    }
  }
}

/** 校验规则：与原型红星、接口必填项保持一致 */
const rules: FormRules = {
  shipperId: [{ required: true, message: '请选择货主', trigger: 'change' }],
  scheduleId: [{ required: true, message: '请选择本单调度员', trigger: 'change' }],
  businessTypeCode: [{ required: true, message: '请选择运输类型', trigger: 'change' }],
  containerBusinessTypeId: [containerRule('请选择业务类型')],
  cabinetId: [containerRule('请选择柜型')],
  loadTime: [{ required: true, message: '请选择装货时间', trigger: 'change' }],
  unloadTime: [{ required: true, message: '请选择卸货时间', trigger: 'change' }],
  taxPoint: [{ type: 'number', min: 0, max: 100, message: '税点范围为 0~100', trigger: 'change' }]
}

/** 基础信息表单配置：顺序即原型中的行列顺序（每行 5 组） */
const items = computed<MyFormItemAttr[]>(() => [
  {
    type: 'shipper',
    prop: 'shipperId',
    label: '货主',
    fprops: {
      fallbackOption: props.shipperOption,
      placeholder: '请选择货主',
      clearable: true,
      // 给右侧「新建」链接留出位置，避免换行撑高单元格
      width: 'calc(100% - 44px)'
    }
  },
  {
    type: 'entity',
    prop: 'scheduleId',
    label: '本单调度员',
    fprops: {
      valueKey: 'employeeId',
      labelKey: 'actualName',
      loadOptions: loadEmployees,
      placeholder: '请选择调度员',
      clearable: true
    }
  },
  {
    type: 'enum',
    prop: 'businessTypeCode',
    label: '运输类型',
    fprops: {
      options: TRANSPORT_TYPE_OPTIONS,
      placeholder: '请选择运输类型',
      clearable: false
    }
  },
  {
    type: 'entity',
    prop: 'containerBusinessTypeId',
    label: '业务类型',
    fprops: {
      valueKey: 'businessTypeId',
      labelKey: 'businessTypeName',
      loadOptions: loadBusinessTypes,
      placeholder: isContainer.value ? '请选择业务类型' : '普货运输无需填写',
      disabled: !isContainer.value,
      clearable: true
    }
  },
  {
    type: 'entity',
    prop: 'cabinetId',
    label: '柜型',
    fprops: {
      valueKey: 'cabinetId',
      labelKey: 'cabinetName',
      loadOptions: loadCabinets,
      placeholder: isContainer.value ? '请选择柜型' : '普货运输无需填写',
      disabled: !isContainer.value,
      clearable: true
    }
  },
  {
    type: 'date',
    prop: 'loadTime',
    label: '装货时间',
    fprops: {
      type: 'datetime',
      format: 'YYYY-MM-DD HH:mm',
      valueFormat: DATE_TIME_FORMAT,
      placeholder: '请选择装货时间',
      style: 'width:100%'
    }
  },
  {
    type: 'date',
    prop: 'unloadTime',
    label: '卸货时间',
    fprops: {
      type: 'datetime',
      format: 'YYYY-MM-DD HH:mm',
      valueFormat: DATE_TIME_FORMAT,
      placeholder: '请选择卸货时间',
      style: 'width:100%'
    }
  },
  {
    type: 'switch',
    prop: 'splitTransportFlag',
    label: '是否分段',
    fprops: {
      activeText: '分段',
      inactiveText: '不分段',
      inlinePrompt: true
    }
  },
  {
    type: 'cascader',
    prop: 'areaId',
    label: '所属区域',
    // 实际渲染由上方 itemdefault 插槽接管（AreaCascader 懒加载）
    fprops: { placeholder: '请选择所属区域' }
  },
  {
    type: 'number',
    prop: 'taxPoint',
    label: '税点(%)',
    fprops: {
      min: 0,
      max: 100,
      precision: 2,
      controls: false,
      placeholder: '请输入税点',
      style: 'width:100%'
    }
  },
  {
    type: 'input',
    prop: 'remark',
    label: '备注',
    span: 2,
    fprops: { placeholder: '请输入备注', clearable: true, maxlength: 200 }
  },
  {
    type: 'select',
    prop: 'shipperContact',
    label: '客户联系人',
    fprops: {
      options: contactOptions.value,
      placeholder: contactPlaceholder.value,
      clearable: true,
      filterable: true,
      allowCreate: true,
      defaultFirstOption: true,
      loading: Boolean(props.contactLoading),
      style: 'width:100%'
    }
  },
  {
    type: 'input',
    prop: 'shipperOrderNumber',
    label: '客户订单号',
    fprops: { placeholder: '请输入客户订单号', clearable: true, maxlength: 100 }
  },
  {
    type: 'date',
    prop: 'latestPackingTime',
    label: '最迟提箱时间',
    fprops: {
      type: 'datetime',
      format: 'YYYY-MM-DD HH:mm',
      valueFormat: DATE_TIME_FORMAT,
      placeholder: '请选择最迟提箱时间',
      style: 'width:100%'
    }
  }
])

/** 校验基础信息 */
async function validate(): Promise<boolean> {
  if (!formRef.value) return true
  return formRef.value.validate()
}

/** 所属区域选择后同步完整编码路径，供编辑回显与级联内部状态使用 */
function handleAreaSelect(payload: AreaSelectPayload | null) {
  form.areaPath = payload?.codes
}

/** 清除校验提示 */
function clearValidate() {
  formRef.value?.clearValidate()
}

defineExpose({ validate, clearValidate, isContainer })
</script>

<style scoped>
.base-info__link {
  flex: none;
  margin-left: 8px;
  font-size: 13px;
}
</style>
