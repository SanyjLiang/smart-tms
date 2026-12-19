<template>
  <section class="tree-list-layout" :style="{ height: heightStyle }">
    <!-- 左侧树 -->
    <aside
      v-show="!collapsed"
      v-loading="loading"
      class="tree-panel"
      :style="{ width: treeWidthStyle }"
    >
      <header class="panel-header">
        <slot name="tree-header" :selected-node="selectedNode" :selected-key="currentKey">
          <h3 class="panel-title">{{ treeTitle }}</h3>
        </slot>
        <section class="panel-actions">
          <slot name="tree-extra" :selected-node="selectedNode" :selected-key="currentKey"></slot>
          <el-button
            v-if="showRefresh"
            link
            type="primary"
            icon="IconReset"
            title="刷新树"
            @click="emit('refresh')"
          />
          <el-button
            v-if="collapsible"
            link
            type="primary"
            icon="IconFold"
            title="收起树"
            @click="toggleCollapse"
          />
        </section>
      </header>

      <el-input
        v-if="showSearch"
        v-model="keyword"
        class="tree-search"
        :placeholder="searchPlaceholder"
        :prefix-icon="Search"
        clearable
      />

      <el-scrollbar class="tree-scroll">
        <el-tree
          v-if="hasTreeData"
          ref="treeRef"
          class="layout-tree"
          :data="treeData"
          :node-key="nodeKey"
          :props="treeProps"
          :current-node-key="currentKey ?? undefined"
          :default-expand-all="defaultExpandAll"
          :filter-node-method="filterMethod"
          :expand-on-click-node="false"
          highlight-current
          @node-click="handleNodeClick"
        >
          <template #default="{ node, data }">
            <slot name="tree-node" :node="node" :data="data">
              <span class="tree-node-label">{{ data[fieldNames.label || 'name'] }}</span>
            </slot>
          </template>
        </el-tree>
        <el-empty
          v-else
          class="tree-empty"
          :description="emptyText || treeEmptyText"
          :image-size="64"
        />
      </el-scrollbar>
    </aside>

    <!-- 右侧内容 -->
    <main class="content-panel">
      <header v-if="title || $slots.header" class="content-header">
        <slot name="header" :selected-node="selectedNode" :selected-key="currentKey">
          <h3 class="content-title">{{ title }}</h3>
        </slot>
      </header>

      <section class="content-body">
        <el-button
          v-if="collapsible && collapsed"
          class="expand-tree-btn"
          link
          type="primary"
          icon="IconExpand"
          @click="toggleCollapse"
        >
          展开树
        </el-button>
        <slot :selected-node="selectedNode" :selected-key="currentKey"></slot>
      </section>

      <footer v-if="$slots.footer" class="content-footer">
        <slot name="footer" :selected-node="selectedNode" :selected-key="currentKey"></slot>
      </footer>
    </main>
  </section>
</template>

<script setup lang="ts">
import { computed, nextTick, ref, watch } from 'vue'
import type { TreeInstance } from 'element-plus'
import { Search } from '@element-plus/icons-vue'
import { findTreeNode, isAvailableKey, toKey } from '../shared'
import type { TreeListKey, TreeListNode, TreeListLayoutProps } from './type'

/**
 * 组件属性
 */
const props = withDefaults(defineProps<TreeListLayoutProps>(), {
  treeData: () => [],
  nodeKey: 'id',
  fieldNames: () => ({ label: 'name', children: 'children', disabled: 'disabled' }),
  treeTitle: '组织架构',
  treeWidth: 260,
  height: '100%',
  showSearch: true,
  searchPlaceholder: '请输入关键字',
  showRefresh: true,
  loading: false,
  defaultExpandAll: true,
  autoSelectFirst: true,
  modelValue: null,
  defaultSelectedKey: null,
  emptyText: '暂无数据',
  treeEmptyText: '暂无数据',
  collapsible: true,
  defaultCollapsed: false
})

/**
 * 组件事件
 */
const emit = defineEmits<{
  /** 选中节点主键变化 */
  (event: 'update:modelValue', key: TreeListKey | null): void
  /** 点击树节点 */
  (event: 'node-click', node: TreeListNode, key: TreeListKey | null): void
  /** 搜索关键字变化 */
  (event: 'search', keyword: string): void
  /** 点击刷新 */
  (event: 'refresh'): void
  /** 左侧树折叠状态变化 */
  (event: 'collapse-change', collapsed: boolean): void
}>()

// el-tree 实例
const treeRef = ref<TreeInstance>()
// 搜索关键字
const keyword = ref('')
// 当前选中主键
const currentKey = ref<TreeListKey | null>(props.modelValue ?? props.defaultSelectedKey ?? null)
// 左侧树是否折叠
const collapsed = ref(props.defaultCollapsed)

// 子节点字段
const childrenKey = computed(() => props.fieldNames.children || 'children')
// 禁用字段
const disabledKey = computed(() => props.fieldNames.disabled || 'disabled')
// 树是否有数据
const hasTreeData = computed(() => (props.treeData?.length || 0) > 0)
// 高度样式
const heightStyle = computed(() =>
  typeof props.height === 'number' ? `${props.height}px` : props.height
)
// 树宽度样式
const treeWidthStyle = computed(() =>
  typeof props.treeWidth === 'number' ? `${props.treeWidth}px` : props.treeWidth
)
// el-tree 字段映射
const treeProps = computed(() => ({
  label: props.fieldNames.label || 'name',
  children: props.fieldNames.children || 'children',
  disabled: props.fieldNames.disabled || 'disabled'
}))

/**
 * 当前选中的节点数据
 */
const selectedNode = computed<TreeListNode | null>(() => {
  if (!isAvailableKey(currentKey.value)) {
    return null
  }
  return (
    findTreeNode(props.treeData, childrenKey.value, (node) =>
      isSameKey(node[props.nodeKey], currentKey.value)
    ) ?? null
  )
})

/**
 * 判断两个主键是否相同
 * @param a 主键一
 * @param b 主键二
 * @returns 是否相同
 */
function isSameKey(a: unknown, b: unknown): boolean {
  return toKey(a) === toKey(b)
}

/**
 * 查找第一个可用节点
 * @returns 第一个可用节点
 */
function findFirstNode(): TreeListNode | undefined {
  return findTreeNode(
    props.treeData,
    childrenKey.value,
    (node) => !node[disabledKey.value] && isAvailableKey(node[props.nodeKey])
  )
}

/**
 * 选中指定主键
 * @param key 主键
 * @param notify 是否向外通知
 */
function selectKey(key: TreeListKey | null, notify = true) {
  currentKey.value = key
  nextTick(() => {
    treeRef.value?.setCurrentKey(key ?? undefined)
  })
  if (notify) {
    emit('update:modelValue', key)
  }
}

/**
 * 点击树节点
 * @param data 节点数据
 */
function handleNodeClick(data: TreeListNode) {
  if (data[disabledKey.value]) {
    return
  }
  const key = data[props.nodeKey] as TreeListKey
  selectKey(key)
  emit('node-click', data, key)
}

/**
 * 处理搜索
 * @param value 关键字
 */
function handleFilter(value: string) {
  treeRef.value?.filter(value)
  emit('search', value)
}

/**
 * 默认过滤方法
 * @param value 关键字
 * @param data 节点数据
 * @returns 是否匹配
 */
function filterMethod(value: string, data: TreeListNode): boolean {
  if (props.filterNode) {
    return props.filterNode(value, data)
  }
  if (!value) {
    return true
  }
  const label = String(data[props.fieldNames.label || 'name'] ?? '')
  return label.toLowerCase().includes(value.toLowerCase())
}

/**
 * 折叠/展开左侧树
 */
function toggleCollapse() {
  collapsed.value = !collapsed.value
  emit('collapse-change', collapsed.value)
}

/**
 * 数据或选中主键变化时同步树状态
 */
function syncTreeState() {
  nextTick(() => {
    if (!hasTreeData.value) {
      currentKey.value = null
      return
    }
    const exists = isAvailableKey(currentKey.value)
      ? findTreeNode(props.treeData, childrenKey.value, (node) =>
          isSameKey(node[props.nodeKey], currentKey.value)
        )
      : undefined
    if (!exists && props.autoSelectFirst) {
      const first = findFirstNode()
      if (first) {
        selectKey(first[props.nodeKey] as TreeListKey)
        return
      }
    }
    if (exists) {
      treeRef.value?.setCurrentKey(currentKey.value ?? undefined)
    }
    treeRef.value?.filter(keyword.value)
  })
}

// 监听搜索关键字
watch(keyword, (value) => handleFilter(value))
// 监听外部选中值
watch(
  () => props.modelValue,
  (value) => {
    const next = value ?? null
    if (!isSameKey(next, currentKey.value)) {
      currentKey.value = next
      nextTick(() => treeRef.value?.setCurrentKey(next ?? undefined))
    }
  }
)
// 监听树数据变化
watch(
  () => props.treeData,
  () => syncTreeState(),
  { deep: true }
)
// 初始化
syncTreeState()

/**
 * 暴露方法
 */
defineExpose({
  getSelectedKey() {
    return currentKey.value
  },
  getSelectedNode() {
    return selectedNode.value
  },
  setSelectedKey(key: TreeListKey | null) {
    selectKey(key)
  },
  filter(value: string) {
    keyword.value = value
  },
  getTreeInstance() {
    return treeRef.value
  }
})

// 供模板使用
defineOptions({ name: 'TreeListLayout' })
</script>

<style scoped>
.tree-list-layout {
  display: flex;
  flex-direction: row;
  gap: 12px;
  width: 100%;
  min-height: 0;
  box-sizing: border-box;
}

.tree-panel,
.content-panel {
  background-color: var(--el-bg-color);
  border: 1px solid var(--el-border-color-lighter);
  border-radius: 6px;
  box-sizing: border-box;
  min-height: 0;
}

.tree-panel {
  display: flex;
  flex-direction: column;
  flex: 0 0 auto;
  padding: 12px;
  overflow: hidden;
}

.content-panel {
  display: flex;
  flex-direction: column;
  flex: 1 1 auto;
  min-width: 0;
  overflow: hidden;
}

.panel-header,
.content-header {
  display: flex;
  flex-direction: row;
  align-items: center;
  justify-content: space-between;
  gap: 8px;
  margin-bottom: 10px;
}

.panel-title,
.content-title {
  margin: 0;
  font-size: 15px;
  font-weight: 600;
  color: var(--el-text-color-primary);
}

.panel-actions {
  display: flex;
  align-items: center;
  gap: 4px;
}

.tree-search {
  margin-bottom: 10px;
}

.tree-scroll {
  flex: 1;
  min-height: 0;
}

.layout-tree {
  padding-right: 4px;
  background: transparent;
}

.tree-node-label {
  display: inline-block;
  max-width: 100%;
  overflow: hidden;
  text-overflow: ellipsis;
  white-space: nowrap;
}

.tree-empty {
  padding-top: 24px;
}

.content-body {
  flex: 1;
  min-height: 0;
  overflow: auto;
}

.expand-tree-btn {
  margin-bottom: 8px;
}

.content-footer {
  flex: 0 0 auto;
  padding-top: 8px;
  border-top: 1px solid var(--el-border-color-lighter);
}

@media (max-width: 1200px) {
  .tree-panel {
    width: 220px !important;
  }
}
</style>
