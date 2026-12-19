<template>
  <!-- 货主选择：与货主模块共用同一套接口与字段映射 -->
  <shipper-select
    v-if="item.type === 'shipper'"
    v-model="value"
    :fallback-option="f.fallbackOption"
    :clearable="f.clearable !== false"
    :disabled="f.disabled"
    :placeholder="f.placeholder"
    :width="f.width"
    @change="handleSelectChange"
  />
  <!-- 实体选择：负责远程加载、搜索、回显与联动重查 -->
  <entity-select
    v-else-if="item.type === 'entity'"
    v-model="value"
    :value-key="f.valueKey || 'id'"
    :label-key="f.labelKey || 'name'"
    :multiple="Boolean(f.multiple)"
    :options="f.options"
    :load-options="f.loadOptions"
    :params="f.params"
    :remote="Boolean(f.remote)"
    :search-key="f.searchKey"
    :clearable="f.clearable !== false"
    :disabled="f.disabled"
    :placeholder="f.placeholder"
    :width="f.width"
    :default-first="Boolean(f.defaultFirst)"
    :debounce="f.debounce"
    @change="handleSelectChange"
  />
  <!-- 字典选择 -->
  <dict-select
    v-else-if="item.type === 'dict'"
    v-model="value"
    :code="f.code"
    :items="f.items"
    :item-value-key="f.itemValueKey || 'id'"
    :multiple="Boolean(f.multiple)"
    :clearable="f.clearable !== false"
    :disabled="f.disabled"
    :placeholder="f.placeholder"
    :width="f.width"
    :filterable="f.filterable !== false"
    @change="handleSelectChange"
  />
  <!-- 枚举选择 -->
  <enum-select
    v-else-if="item.type === 'enum'"
    v-model="value"
    :options="f.options"
    :multiple="Boolean(f.multiple)"
    :clearable="f.clearable !== false"
    :disabled="f.disabled"
    :placeholder="f.placeholder"
    :width="f.width"
    :filterable="f.filterable !== false"
    @change="handleSelectChange"
  />
  <!-- 树选择 -->
  <tree-select
    v-else-if="item.type === 'tree'"
    v-model="value"
    :data="f.data"
    :node-key="f.nodeKey || 'id'"
    :label-key="f.labelKey || 'name'"
    :children-key="f.childrenKey || 'children'"
    :parent-key="f.parentKey"
    :multiple="Boolean(f.multiple)"
    :check-strictly="Boolean(f.checkStrictly)"
    :only-leaf="Boolean(f.onlyLeaf)"
    :filterable="f.filterable !== false"
    :clearable="f.clearable !== false"
    :disabled="f.disabled"
    :placeholder="f.placeholder"
    :width="f.width"
    :default-expand-all="Boolean(f.defaultExpandAll)"
    :load="f.load"
    @change="handleSelectChange"
  />
  <!-- 费用项目选择：费用录入、调度附加费等表单共用 -->
  <cost-item-select
    v-else-if="item.type === 'cost-item'"
    v-model="value"
    :type="f.type"
    :multiple="Boolean(f.multiple)"
    :clearable="f.clearable !== false"
    :disabled="f.disabled"
    :placeholder="f.placeholder"
    :fallback-label="f.fallbackLabel"
    @change="handleSelectChange"
  />
  <!-- 文本 / 多行文本 -->
  <el-input
    v-else-if="item.type === 'input' || item.type === 'textarea'"
    v-model="value"
    :type="item.type === 'textarea' ? 'textarea' : undefined"
    v-bind="baseProps"
  />
  <!-- 数字输入 -->
  <el-input-number v-else-if="item.type === 'number'" v-model="value" v-bind="baseProps" />
  <!-- 静态下拉 -->
  <el-select v-else-if="item.type === 'select'" v-model="value" v-bind="selectProps">
    <el-option
      v-for="(option, index) in f.options || []"
      :key="index"
      :value="option.value"
      :label="option.label"
      :disabled="option.disabled"
    />
  </el-select>
  <!-- 日期 / 日期时间 / 日期区间 -->
  <el-date-picker v-else-if="item.type === 'date'" v-model="value" v-bind="baseProps" />
  <!-- 开关 -->
  <el-switch v-else-if="item.type === 'switch'" v-model="value" v-bind="baseProps" />
  <!-- 单个复选框 -->
  <el-checkbox v-else-if="item.type === 'checkbox'" v-model="value" v-bind="baseProps" />
  <!-- 复选框组 -->
  <el-checkbox-group v-else-if="item.type === 'checkbox-group'" v-model="value" v-bind="baseProps">
    <el-checkbox
      v-for="(checkbox, index) in f.checkboxes || []"
      :key="index"
      :label="checkbox.label"
      :value="checkbox.value"
      :disabled="checkbox.disabled"
    />
  </el-checkbox-group>
  <!-- 单个单选框 -->
  <el-radio v-else-if="item.type === 'radio'" v-model="value" v-bind="baseProps" />
  <!-- 单选框组 -->
  <el-radio-group v-else-if="item.type === 'radio-group'" v-model="value" v-bind="baseProps">
    <el-radio
      v-for="(radio, index) in f.radioboxes || []"
      :key="index"
      :label="radio.label"
      :value="radio.value"
      :disabled="radio.disabled"
    />
  </el-radio-group>
  <!-- 级联选择 -->
  <el-cascader v-else-if="item.type === 'cascader'" v-model="value" v-bind="cascaderProps" />
  <!-- 级联面板 -->
  <el-cascader-panel
    v-else-if="item.type === 'cascader-panel'"
    v-model="value"
    v-bind="cascaderProps"
  />
  <!-- 文件：默认只占位，实际上传控件由页面通过 itemdefault 插槽接管 -->
  <section v-else-if="item.type === 'file'" class="my-form-render__placeholder">
    <slot name="file" :item="item" :model="value">
      <el-text type="info" size="small"
        >文件上传区域（请通过 itemdefault 插槽接入 FileUpload）</el-text
      >
    </slot>
  </section>
  <!-- 未识别类型给出明确提示，避免静默渲染失败 -->
  <el-text v-else type="danger" size="small">未支持的表单类型：{{ item.type }}</el-text>
</template>

<script setup lang="ts">
import { computed } from 'vue'
import EntitySelect from '@/components/entity-select/EntitySelect.vue'
import ShipperSelect from '@/components/shipper-select/ShipperSelect.vue'
import DictSelect from '@/components/dict-select/DictSelect.vue'
import EnumSelect from '@/components/enum-select/EnumSelect.vue'
import TreeSelect from '@/components/tree-select/TreeSelect.vue'
import CostItemSelect from '@/components/cost-item-select/CostItemSelect.vue'
import type { MyFormItemAttr } from './type'
import type { EntityRecord } from '@/composables/useSelectOptions'

/** 组件属性 */
const props = defineProps<{
  /** 表单域配置 */
  item: MyFormItemAttr
  /** 表单值 */
  model: any
  /** 兼容旧调用：部分场景以 modelValue 传入 */
  modelValue?: any
}>()

/** 组件事件：同时兼容 update:model（旧）与 update:modelValue（新） */
const emit = defineEmits<{
  (event: 'update:model', value: any): void
  (event: 'update:modelValue', value: any): void
  (event: 'change', value: any, row?: EntityRecord | EntityRecord[] | null): void
}>()

/** 表单组件属性 */
const f = computed<Record<string, any>>(() => (props.item.fprops ?? {}) as Record<string, any>)

/** 双向绑定值 */
const value = computed<any>({
  get: () => props.modelValue ?? props.model,
  set: (val) => {
    emit('update:model', val)
    emit('update:modelValue', val)
  }
})

/** 不属于 el 组件的自定义键，透传前必须剔除，避免脏属性 */
const CUSTOM_KEYS = [
  'width',
  'options',
  'checkboxes',
  'radioboxes',
  'code',
  'items',
  'itemValueKey',
  'loadOptions',
  'params',
  'valueKey',
  'labelKey',
  'remote',
  'defaultFirst',
  'data',
  'nodeKey',
  'childrenKey',
  'parentKey',
  'checkStrictly',
  'onlyLeaf',
  'lazy',
  'mode',
  'searchKey',
  'debounce',
  'multiple',
  'filterable',
  'tip'
]

/** 基础控件属性：剔除自定义键后的干净属性 */
const baseProps = computed<Record<string, any>>(() => {
  const result: Record<string, any> = {}
  Object.keys(f.value).forEach((key) => {
    if (!CUSTOM_KEYS.includes(key)) result[key] = f.value[key]
  })
  return result
})

/** 下拉属性：补回 options / multiple / filterable */
const selectProps = computed<Record<string, any>>(() => ({
  ...baseProps.value,
  options: f.value.options ?? [],
  multiple: Boolean(f.value.multiple),
  filterable: Boolean(f.value.filterable)
}))

/** 级联属性：补回 options 与 props */
const cascaderProps = computed<Record<string, any>>(() => ({
  ...baseProps.value,
  options: f.value.options ?? [],
  props: f.value.props
}))

/** 选择器值变化：向上抛出完整对象，便于业务做联动 */
function handleSelectChange(val: any, row?: EntityRecord | EntityRecord[] | null) {
  emit('change', val, row ?? null)
}
</script>

<style scoped>
.my-form-render__placeholder {
  width: 100%;
  min-height: 32px;
  display: flex;
  align-items: center;
}
</style>
