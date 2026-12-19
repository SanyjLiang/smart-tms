<template>
  <section v-loading="loading" class="permission-tree">
    <!-- 工具栏 -->
    <header v-if="showToolbar" class="permission-toolbar">
      <slot
        name="header"
        :checked-keys="checkedValue"
        :select-all="selectAll"
        :clear="clear"
        :save="handleSave"
      >
        <el-input
          v-if="showSearch"
          v-model="keyword"
          class="permission-search"
          placeholder="请输入菜单或权限点名称"
          :prefix-icon="Search"
          clearable
        />
      </slot>
      <section class="permission-actions">
        <slot
          name="toolbar"
          :checked-keys="checkedValue"
          :select-all="selectAll"
          :clear="clear"
          :save="handleSave"
        >
          <el-button size="small" :disabled="disabled" @click="selectAll">
            {{ selectAllText }}
          </el-button>
          <el-button size="small" :disabled="disabled" @click="clear">
            {{ clearText }}
          </el-button>
          <el-button size="small" :disabled="disabled" @click="expandAll">展开</el-button>
          <el-button size="small" :disabled="disabled" @click="collapseAll">收起</el-button>
          <el-button
            v-if="showSave"
            type="primary"
            size="small"
            :disabled="disabled"
            @click="handleSave"
          >
            {{ saveText }}
          </el-button>
        </slot>
      </section>
    </header>

    <!-- 权限树 -->
    <el-scrollbar class="permission-scroll" :style="{ maxHeight: heightStyle }">
      <el-tree
        v-if="hasTreeData"
        :key="renderKey"
        ref="treeRef"
        class="permission-tree-inner"
        :data="displayTreeData"
        :node-key="idKey"
        :props="treeProps"
        :default-expand-all="forceExpandAll"
        :filter-node-method="filterMethod"
        :expand-on-click-node="false"
      >
        <template #default="{ data }">
          <slot name="node" :data="data" :checked="isNodeChecked(data)">
            <div class="permission-node">
              <el-checkbox
                class="permission-node-checkbox"
                :model-value="isNodeChecked(data)"
                :indeterminate="isNodeIndeterminate(data)"
                :disabled="isNodeDisabled(data)"
                @change="(value: string | number | boolean) => handleToggle(data, Boolean(value))"
              >
                {{ data[labelKey] }}
              </el-checkbox>

              <div v-if="data.__points && data.__points.length" class="permission-points">
                <el-checkbox
                  v-for="point in data.__points"
                  :key="point[idKey]"
                  class="permission-point-checkbox"
                  :model-value="isNodeChecked(point)"
                  :disabled="isNodeDisabled(point)"
                  @change="(value: string | number | boolean) => handleToggle(point, Boolean(value))"
                >
                  {{ point[labelKey] }}
                </el-checkbox>
              </div>
            </div>
          </slot>
        </template>
      </el-tree>
      <el-empty v-else :description="emptyText" :image-size="64" />
    </el-scrollbar>

    <!-- 底部统计 -->
    <footer class="permission-footer">
      <slot name="footer" :checked-keys="checkedValue" :checked-count="checkedCount">
        <span class="permission-summary">已选 {{ checkedCount }} 项权限</span>
      </slot>
    </footer>
  </section>
</template>

<script setup lang="ts">
import { computed, nextTick, ref, watch } from 'vue'
import { ElMessage } from 'element-plus'
import type { TreeInstance } from 'element-plus'
import { Search } from '@element-plus/icons-vue'
import { isAvailableKey, isSameKeyList, toKey, walkTree } from '../shared'
import type { PermissionKey, PermissionNode, PermissionTreeProps } from './type'

/**
 * 带权限点信息的展示节点
 */
interface DisplayPermissionNode extends PermissionNode {
  /** 内联展示的权限点 */
  __points?: PermissionNode[]
}

/**
 * 组件属性
 */
const props = withDefaults(defineProps<PermissionTreeProps>(), {
  treeData: () => [],
  modelValue: () => [],
  fieldNames: () => ({
    id: 'menuId',
    label: 'menuName',
    children: 'children',
    parentId: 'parentId',
    type: 'menuType',
    contextMenuId: 'contextMenuId',
    disabled: 'disabled'
  }),
  pointType: 3,
  pointTagType: 'info',
  disabled: false,
  showToolbar: true,
  showSearch: true,
  showSave: true,
  defaultExpandAll: true,
  linkParent: true,
  linkContextMenu: true,
  unlinkContextMenu: false,
  checkStrictly: false,
  loading: false,
  height: '520px',
  emptyText: '暂无权限数据',
  saveText: '保存',
  selectAllText: '全选',
  clearText: '清空'
})

/**
 * 组件事件
 */
const emit = defineEmits<{
  /** 已选权限变化 */
  (event: 'update:modelValue', keys: PermissionKey[]): void
  /** 已选权限变化，附带触发节点 */
  (event: 'change', keys: PermissionKey[], node?: PermissionNode, checked?: boolean): void
  /** 点击保存 */
  (event: 'save', keys: PermissionKey[]): void
}>()

// el-tree 实例
const treeRef = ref<TreeInstance>()
// 搜索关键字
const keyword = ref('')
// 已选主键（字符串形式，便于跨类型比较）
const checkedKeySet = ref<Set<string>>(new Set())
// 字符串主键到原始主键的映射，保证回传类型不变
const keyLookup = ref<Map<string, PermissionKey>>(new Map())
// 是否展开全部
const forceExpandAll = ref(props.defaultExpandAll)
// 树重渲染标识，用于展开/收起
const renderKey = ref(0)

// 字段名
const idKey = computed(() => props.fieldNames.id || 'menuId')
const labelKey = computed(() => props.fieldNames.label || 'menuName')
const childrenKey = computed(() => props.fieldNames.children || 'children')
const typeKey = computed(() => props.fieldNames.type || 'menuType')
const contextMenuKey = computed(() => props.fieldNames.contextMenuId || 'contextMenuId')
const disabledKey = computed(() => props.fieldNames.disabled || 'disabled')

// 树是否有数据
const hasTreeData = computed(() => (props.treeData?.length || 0) > 0)
// 最大高度样式
const heightStyle = computed(() =>
  typeof props.height === 'number' ? `${props.height}px` : props.height
)
// 已选数量
const checkedCount = computed(() => checkedKeySet.value.size)
// 已选主键数组
const checkedValue = computed<PermissionKey[]>(() =>
  Array.from(checkedKeySet.value).map((key) => keyLookup.value.get(key) ?? key)
)

/**
 * 判断节点是否权限点
 * @param node 权限节点
 * @returns 是否权限点
 */
function isPointNode(node: PermissionNode): boolean {
  if (typeof props.pointType === 'function') {
    return props.pointType(node)
  }
  return toKey(node[typeKey.value]) === toKey(props.pointType)
}

/**
 * 构建展示树：把权限点从 children 中取出，内联到父节点下面
 * @param nodes 权限节点数组
 * @returns 展示节点数组
 */
function buildDisplayNodes(nodes: PermissionNode[]): DisplayPermissionNode[] {
  return nodes.map((node) => {
    const children = Array.isArray(node[childrenKey.value])
      ? (node[childrenKey.value] as PermissionNode[])
      : []
    const points = children.filter((child) => isPointNode(child))
    const normalChildren = children.filter((child) => !isPointNode(child))
    return {
      ...node,
      __points: points,
      [childrenKey.value]: buildDisplayNodes(normalChildren)
    }
  })
}

// 展示树
const displayTreeData = computed(() => buildDisplayNodes(props.treeData))

// el-tree 字段映射
const treeProps = computed(() => ({
  label: labelKey.value,
  children: childrenKey.value,
  disabled: disabledKey.value,
  isLeaf: (data: PermissionNode) => {
    const children = data[childrenKey.value]
    return !Array.isArray(children) || children.length === 0
  }
}))

/**
 * 所有权限主键映射，用于恢复原始主键类型
 */
const allKeyMap = computed(() => {
  const map = new Map<string, PermissionKey>()
  walkTree(props.treeData, childrenKey.value, (node) => {
    const key = node[idKey.value]
    if (isAvailableKey(key)) {
      map.set(toKey(key), key)
    }
  })
  return map
})

/**
 * 父节点映射
 */
const parentMap = computed(() => {
  const map = new Map<string, PermissionKey>()
  walkTree(props.treeData, childrenKey.value, (node, parent) => {
    if (!parent) {
      return
    }
    const key = node[idKey.value]
    const parentKey = parent[idKey.value]
    if (isAvailableKey(key) && isAvailableKey(parentKey)) {
      map.set(toKey(key), parentKey)
    }
  })
  return map
})

/**
 * 收集展示节点及其所有后代主键（包含内联权限点）
 * @param node 展示节点
 * @returns 主键数组
 */
function collectDisplayKeys(node: DisplayPermissionNode): PermissionKey[] {
  const keys: PermissionKey[] = []
  const visit = (current: DisplayPermissionNode) => {
    const key = current[idKey.value]
    if (isAvailableKey(key)) {
      keys.push(key)
    }
    ;(current.__points || []).forEach((point) => {
      const pointKey = point[idKey.value]
      if (isAvailableKey(pointKey)) {
        keys.push(pointKey)
      }
    })
    const children = current[childrenKey.value]
    if (Array.isArray(children)) {
      ;(children as DisplayPermissionNode[]).forEach(visit)
    }
  }
  visit(node)
  return keys
}

/**
 * 收集某个节点的所有祖先主键
 * @param node 权限节点
 * @returns 主键数组
 */
function collectParentKeys(node: PermissionNode): PermissionKey[] {
  const keys: PermissionKey[] = []
  const currentKey = node[idKey.value]
  if (!isAvailableKey(currentKey)) {
    return keys
  }
  let parentKey = parentMap.value.get(toKey(currentKey))
  while (isAvailableKey(parentKey)) {
    keys.push(parentKey)
    parentKey = parentMap.value.get(toKey(parentKey))
  }
  return keys
}

/**
 * 判断节点是否已勾选
 * @param node 权限节点
 * @returns 是否勾选
 */
function isNodeChecked(node: PermissionNode): boolean {
  return checkedKeySet.value.has(toKey(node[idKey.value]))
}

/**
 * 判断节点是否半选
 * @param node 展示节点
 * @returns 是否半选
 */
function isNodeIndeterminate(node: DisplayPermissionNode): boolean {
  if (isNodeChecked(node)) {
    return false
  }
  const descendants = collectDisplayKeys(node).slice(1)
  return descendants.some((key) => checkedKeySet.value.has(toKey(key)))
}

/**
 * 判断节点是否禁用
 * @param node 权限节点
 * @returns 是否禁用
 */
function isNodeDisabled(node: PermissionNode): boolean {
  return props.disabled || Boolean(node[disabledKey.value])
}

/**
 * 将主键写入 Set 和 Map
 * @param set 目标 Set
 * @param map 目标 Map
 * @param key 主键
 */
function addKey(set: Set<string>, map: Map<string, PermissionKey>, key: PermissionKey) {
  const normalized = toKey(key)
  set.add(normalized)
  map.set(normalized, allKeyMap.value.get(normalized) ?? key)
}

/**
 * 从 Set 和 Map 中移除主键
 * @param set 目标 Set
 * @param map 目标 Map
 * @param key 主键
 */
function removeKey(set: Set<string>, map: Map<string, PermissionKey>, key: PermissionKey) {
  const normalized = toKey(key)
  set.delete(normalized)
  map.delete(normalized)
}

/**
 * 用新的主键数组替换内部状态
 * @param keys 主键数组
 */
function replaceCheckedKeys(keys: PermissionKey[]) {
  const set = new Set<string>()
  const map = new Map<string, PermissionKey>()
  keys.filter(isAvailableKey).forEach((key) => addKey(set, map, key))
  checkedKeySet.value = set
  keyLookup.value = map
}

/**
 * 发出选中变化事件
 * @param node 触发节点
 * @param checked 是否勾选
 */
function emitChange(node?: PermissionNode, checked?: boolean) {
  const keys = checkedValue.value
  emit('update:modelValue', keys)
  emit('change', keys, node, checked)
}

/**
 * 勾选/取消勾选节点
 * @param node 展示节点或权限点
 * @param checked 是否勾选
 */
function handleToggle(node: DisplayPermissionNode | PermissionNode, checked: boolean) {
  if (isNodeDisabled(node)) {
    return
  }
  const set = new Set(checkedKeySet.value)
  const map = new Map(keyLookup.value)
  const nodeKey = node[idKey.value]
  if (!isAvailableKey(nodeKey)) {
    return
  }

  if (props.checkStrictly) {
    if (checked) {
      addKey(set, map, nodeKey)
    } else {
      removeKey(set, map, nodeKey)
    }
  } else if (checked) {
    // 选中本级及全部子级（权限点也包含在内）
    collectDisplayKeys(node as DisplayPermissionNode).forEach((key) => addKey(set, map, key))
    // 选中所有上级
    if (props.linkParent) {
      collectParentKeys(node).forEach((key) => addKey(set, map, key))
    }
    // 选中关联菜单
    if (props.linkContextMenu && isAvailableKey(node[contextMenuKey.value])) {
      addKey(set, map, node[contextMenuKey.value] as PermissionKey)
    }
  } else {
    // 取消本级及全部子级
    collectDisplayKeys(node as DisplayPermissionNode).forEach((key) => removeKey(set, map, key))
    // 按配置同步取消关联菜单
    if (props.unlinkContextMenu && isAvailableKey(node[contextMenuKey.value])) {
      removeKey(set, map, node[contextMenuKey.value] as PermissionKey)
    }
  }

  checkedKeySet.value = set
  keyLookup.value = map
  emitChange(node, checked)
}

/**
 * 全选
 */
function selectAll() {
  if (props.disabled) {
    return
  }
  replaceCheckedKeys(Array.from(allKeyMap.value.values()))
  emitChange()
}

/**
 * 清空
 */
function clear() {
  if (props.disabled) {
    return
  }
  replaceCheckedKeys([])
  emitChange()
}

/**
 * 展开全部
 */
function expandAll() {
  forceExpandAll.value = true
  renderKey.value += 1
  nextTick(() => treeRef.value?.filter(keyword.value))
}

/**
 * 收起全部
 */
function collapseAll() {
  forceExpandAll.value = false
  renderKey.value += 1
  nextTick(() => treeRef.value?.filter(keyword.value))
}

/**
 * 保存
 */
function handleSave() {
  if (props.disabled) {
    return
  }
  if (checkedCount.value === 0) {
    ElMessage.warning('还未选择任何权限')
    return
  }
  emit('save', checkedValue.value)
}

/**
 * 过滤树
 * @param value 关键字
 * @param data 节点数据
 * @returns 是否匹配
 */
function filterMethod(value: string, data: DisplayPermissionNode): boolean {
  if (!value) {
    return true
  }
  const normalized = value.toLowerCase()
  const label = String(data[labelKey.value] ?? '').toLowerCase()
  const pointMatched = (data.__points || []).some((point) =>
    String(point[labelKey.value] ?? '')
      .toLowerCase()
      .includes(normalized)
  )
  return label.includes(normalized) || pointMatched
}

/**
 * 监听外部已选值
 */
watch(
  () => props.modelValue,
  (keys) => {
    if (!isSameKeyList(keys || [], checkedValue.value)) {
      replaceCheckedKeys(keys || [])
    }
  },
  { deep: true, immediate: true }
)

/**
 * 监听搜索关键字
 */
watch(keyword, (value) => {
  treeRef.value?.filter(value)
})

/**
 * 监听树数据变化，恢复原始主键类型
 */
watch(
  () => props.treeData,
  () => {
    const nextMap = new Map<string, PermissionKey>()
    checkedKeySet.value.forEach((key) => {
      nextMap.set(key, allKeyMap.value.get(key) ?? keyLookup.value.get(key) ?? key)
    })
    keyLookup.value = nextMap
    nextTick(() => treeRef.value?.filter(keyword.value))
  },
  { deep: true }
)

/**
 * 暴露方法
 */
defineExpose({
  getCheckedKeys() {
    return checkedValue.value
  },
  setCheckedKeys(keys: PermissionKey[]) {
    replaceCheckedKeys(keys)
    emitChange()
  },
  selectAll,
  clear,
  expandAll,
  collapseAll,
  getTreeInstance() {
    return treeRef.value
  }
})

defineOptions({ name: 'PermissionTree' })
</script>

<style scoped>
.permission-tree {
  display: flex;
  flex-direction: column;
  width: 100%;
  min-height: 0;
}

.permission-toolbar {
  display: flex;
  flex-direction: row;
  align-items: center;
  justify-content: space-between;
  gap: 12px;
  margin-bottom: 10px;
}

.permission-search {
  width: 260px;
}

.permission-actions {
  display: flex;
  flex-wrap: wrap;
  align-items: center;
  gap: 6px;
  margin-left: auto;
}

.permission-scroll {
  border: 1px solid var(--el-border-color-lighter);
  border-radius: 6px;
  padding: 8px 12px;
  background-color: var(--el-bg-color);
}

.permission-tree-inner {
  background: transparent;
}

.permission-tree-inner :deep(.el-tree-node__content) {
  height: auto;
  min-height: 30px;
  align-items: flex-start;
  padding-top: 2px;
  padding-bottom: 2px;
}

.permission-tree-inner :deep(.el-tree-node__expand-icon) {
  margin-top: 5px;
}

.permission-node {
  display: flex;
  flex-direction: column;
  gap: 2px;
  width: 100%;
  padding: 2px 0;
}

.permission-node-checkbox {
  height: 28px;
}

.permission-points {
  display: flex;
  flex-wrap: wrap;
  gap: 4px 16px;
  padding-left: 24px;
}

.permission-point-checkbox {
  height: 26px;
  margin-right: 0;
}

.permission-point-checkbox :deep(.el-checkbox__label) {
  font-size: 13px;
  color: var(--el-text-color-regular);
}

.permission-footer {
  display: flex;
  align-items: center;
  justify-content: flex-end;
  margin-top: 8px;
}

.permission-summary {
  font-size: 13px;
  color: var(--el-text-color-secondary);
}

@media (max-width: 900px) {
  .permission-toolbar {
    flex-direction: column;
    align-items: stretch;
  }

  .permission-search {
    width: 100%;
  }

  .permission-actions {
    margin-left: 0;
  }
}
</style>
