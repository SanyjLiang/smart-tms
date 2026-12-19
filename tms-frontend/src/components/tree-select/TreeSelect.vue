<template>
  <el-tree-select
    ref="treeRef"
    v-model="innerValue"
    :data="treeData"
    :props="treeProps"
    :node-key="nodeKey"
    :multiple="multiple"
    :check-strictly="checkStrictly"
    :filterable="filterable"
    :clearable="clearable"
    :disabled="disabled"
    :placeholder="placeholder || '请选择'"
    :default-expand-all="defaultExpandAll"
    :lazy="isLazy"
    :load="load"
    :render-after-expand="false"
    :style="{ width: width || '100%' }"
    show-checkbox
    @change="handleChange"
  />
</template>

<script setup lang="ts">
import { computed, ref } from 'vue'
import type { TreeSelectEmits, TreeSelectProps, TreeNode } from './type'

/** 组件属性 */
const props = withDefaults(defineProps<TreeSelectProps>(), {
  nodeKey: 'id',
  labelKey: 'name',
  childrenKey: 'children',
  multiple: false,
  checkStrictly: false,
  onlyLeaf: false,
  filterable: true,
  clearable: true,
  disabled: false,
  defaultExpandAll: false,
  width: '100%'
})

/** 组件事件 */
const emit = defineEmits<TreeSelectEmits>()

/** 树组件实例 */
const treeRef = ref()

/** 是否懒加载 */
const isLazy = computed(() => Boolean(props.load))

/**
 * 把扁平结构的 parentId 数据组装成树，便于直接对接后端返回
 * @param list 扁平数据
 */
function buildTree(list: TreeNode[]): TreeNode[] {
  const parentKey = props.parentKey
  if (!parentKey) return list
  const map = new Map<any, TreeNode>()
  list.forEach((item) => map.set(item[props.nodeKey], { ...item, [props.childrenKey]: [] }))
  const roots: TreeNode[] = []
  map.forEach((node) => {
    const parentId = node[parentKey]
    const parent = parentId === undefined || parentId === null ? undefined : map.get(parentId)
    if (parent && parent !== node) parent[props.childrenKey].push(node)
    else roots.push(node)
  })
  return roots
}

/** 树数据 */
const treeData = computed<TreeNode[]>(() => buildTree(props.data ?? []))

/** el-tree 的字段映射与可选规则 */
const treeProps = computed(() => ({
  value: props.nodeKey,
  label: props.labelKey,
  children: props.childrenKey,
  disabled: (data: TreeNode) => props.onlyLeaf && Array.isArray(data[props.childrenKey]) && data[props.childrenKey].length > 0
}))

/** 双向绑定值 */
const innerValue = computed<any>({
  get: () => props.modelValue ?? (props.multiple ? [] : undefined),
  set: (value) => emit('update:modelValue', value)
})

/**
 * 值变化时回传节点对象
 * @param value 新值
 */
function handleChange(value: any) {
  if (props.multiple) {
    const nodes = treeRef.value?.getCheckedNodes?.() ?? []
    emit('change', value, nodes)
  } else {
    const node = treeRef.value?.getCurrentNode?.() ?? null
    emit('change', value, node)
  }
}

defineExpose({
  /** 获取树组件实例 */
  getTreeRef: () => treeRef.value,
  /** 获取选中节点 */
  getCheckedNodes: () => treeRef.value?.getCheckedNodes?.() ?? []
})
</script>
