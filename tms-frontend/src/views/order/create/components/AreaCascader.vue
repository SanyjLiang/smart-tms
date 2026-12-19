<template>
  <el-cascader
    ref="cascaderRef"
    class="area-cascader"
    :model-value="innerValue"
    :props="cascaderProps"
    :placeholder="placeholder || '请选择所属区域'"
    :disabled="disabled"
    :clearable="clearable"
    :show-all-levels="true"
    @change="handleChange"
  /></template>

<script setup lang="ts">
import { ref, watch } from 'vue'
import { queryAreas } from '@/apis/order'
import type { AreaSelectPayload } from '../type'

/** 组件属性 */
const props = withDefaults(
  defineProps<{
    /** 绑定值：末级地区编码 */
    modelValue?: string
    /** 完整路径编码（省, 市, 区），用于编辑回显；不传则只按 modelValue 清空 */
    path?: string[]
    /** 占位文本 */
    placeholder?: string
    /** 是否禁用 */
    disabled?: boolean
    /** 是否可清空，默认 true */
    clearable?: boolean
  }>(),
  {
    modelValue: undefined,
    path: undefined,
    placeholder: '请选择所属区域',
    disabled: false,
    clearable: true
  }
)

/** 组件事件 */
const emit = defineEmits<{
  (event: 'update:modelValue', value?: string): void
  (event: 'select', payload: AreaSelectPayload | null): void
}>()

/** 级联选择实例 */
const cascaderRef = ref<any>()

/** 内部选中路径：el-cascader 的 lazy + emitPath 需要完整路径，而外部只存末级编码 */
const innerValue = ref<string[]>([])

/**
 * 懒加载子级地区
 * 接口 /area/query-area-list 按 parentCode 查下一级，顶级传 0，所以必须逐级请求
 * @param node 当前节点
 * @param resolve 回调，传入子节点数组
 */
async function lazyLoad(node: any, resolve: (data: any[]) => void) {
  const parentCode = node?.level === 0 ? 0 : node?.value
  try {
    const areas = await queryAreas(parentCode)
    resolve(
      areas.map((area) => ({
        value: String(area.areaCode),
        label: area.areaName,
        // 区县或没有下级的节点视为叶子
        leaf: area.depth >= 3 || (area.childCount ?? 0) === 0
      }))
    )
  } catch {
    // 请求失败时结束当前分支，避免级联一直转圈
    resolve([])
  }
}

/** 级联属性：开启懒加载，值/文本/叶子字段与 lazyLoad 返回结构保持一致 */
const cascaderProps = {
  lazy: true,
  lazyLoad,
  value: 'value',
  label: 'label',
  leaf: 'leaf',
  emitPath: true,
  expandTrigger: 'click' as const
}

/**
 * 选择变化
 * @param value 完整路径编码
 */
function handleChange(value: any) {
  const codes = Array.isArray(value) ? value : value ? [value] : []
  innerValue.value = codes
  const code = codes[codes.length - 1]
  emit('update:modelValue', code || undefined)
  if (!code) {
    emit('select', null)
    return
  }
  const node = cascaderRef.value?.getCheckedNodes?.()[0]
  emit('select', {
    code,
    codes,
    names: (node?.pathLabels as string[]) ?? []
  })
}

/** 外部清空（例如保存并继续创建后重置）时同步清掉内部路径 */
watch(
  () => props.modelValue,
  (value) => {
    if (!value) innerValue.value = []
  }
)

/**
 * 选中运输路线后，地点行会带着省市区编码回填，
 * 这里把完整编码还原成级联路径，保证下拉框显示「浙江省 / 杭州市 / 余杭区」而不是空占位
 */
watch(
  () => props.path,
  (value) => {
    if (!value || !value.length) return
    const next = value.filter(Boolean).map(String)
    if (next.join('/') === innerValue.value.join('/')) return
    innerValue.value = next
  },
  { deep: true, immediate: true }
)
</script>

<style scoped>
.area-cascader {
  width: 100%;
}
</style>
