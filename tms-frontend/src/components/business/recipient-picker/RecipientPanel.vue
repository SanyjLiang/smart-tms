<template>
  <section class="recipient-panel">
    <el-tabs v-model="activeTab" class="recipient-tabs">
      <!-- 选择员工 -->
      <el-tab-pane :label="employeeTabText" name="employee">
        <section v-loading="loading" class="recipient-split">
          <section class="recipient-tree-panel">
            <el-input
              v-if="showSearch"
              v-model="keyword"
              class="recipient-search"
              placeholder="请输入员工或部门名称"
              :prefix-icon="Search"
              clearable
            />
            <el-scrollbar :style="{ height: heightStyle }">
              <el-tree
                v-if="employeeTree.length"
                ref="employeeTreeRef"
                :data="employeeTree"
                node-key="__nodeKey"
                :props="treeProps"
                :filter-node-method="filterMethod"
                default-expand-all
                :expand-on-click-node="false"
              >
                <template #default="{ data }">
                  <div class="recipient-node" :class="{ 'is-selected': isSelected(data) }">
                    <el-icon class="recipient-node-icon">
                      <User v-if="data.__recipientType === 'employee'" />
                      <OfficeBuilding v-else />
                    </el-icon>
                    <span class="recipient-node-label">{{ data.__label }}</span>
                    <el-button
                      v-if="canAdd(data)"
                      link
                      :type="isSelected(data) ? 'success' : 'primary'"
                      :disabled="disabled || isSelected(data)"
                      class="recipient-add-btn"
                      @click.stop="handleAdd(data)"
                    >
                      <el-icon>
                        <CircleCheckFilled v-if="isSelected(data)" />
                        <Plus v-else />
                      </el-icon>
                    </el-button>
                  </div>
                </template>
              </el-tree>
              <el-empty v-else :description="emptyText" :image-size="56" />
            </el-scrollbar>
          </section>

          <section class="recipient-selected-panel">
            <header class="recipient-selected-header">
              <span class="recipient-selected-title">{{ selectedTitle }}</span>
              <el-tag size="small" type="info">{{ selected.length }}</el-tag>
              <el-button
                link
                type="danger"
                size="small"
                :disabled="disabled || selected.length === 0"
                @click="emit('clear')"
              >
                清空
              </el-button>
            </header>
            <el-scrollbar :style="{ height: heightStyle }">
              <div v-if="selected.length" class="recipient-selected-list">
                <div
                  v-for="(item, index) in selected"
                  :key="`${item.dataType}_${item.dataId}`"
                  class="recipient-selected-item"
                >
                  <el-tag size="small" :type="tagType(item)">{{ typeLabel(item) }}</el-tag>
                  <span class="recipient-selected-name">{{ item.dataName }}</span>
                  <el-button
                    link
                    type="danger"
                    size="small"
                    :disabled="disabled"
                    @click="emit('remove', index)"
                  >
                    <el-icon><Close /></el-icon>
                  </el-button>
                </div>
              </div>
              <el-empty v-else :description="emptyText" :image-size="56" />
            </el-scrollbar>
          </section>
        </section>
      </el-tab-pane>

      <!-- 选择部门 -->
      <el-tab-pane :label="departmentTabText" name="department">
        <section v-loading="loading" class="recipient-split">
          <section class="recipient-tree-panel">
            <el-input
              v-if="showSearch"
              v-model="keyword"
              class="recipient-search"
              placeholder="请输入部门名称"
              :prefix-icon="Search"
              clearable
            />
            <el-scrollbar :style="{ height: heightStyle }">
              <el-tree
                v-if="departmentTree.length"
                ref="departmentTreeRef"
                :data="departmentTree"
                node-key="__nodeKey"
                :props="treeProps"
                :filter-node-method="filterMethod"
                default-expand-all
                :expand-on-click-node="false"
              >
                <template #default="{ data }">
                  <div class="recipient-node" :class="{ 'is-selected': isSelected(data) }">
                    <el-icon class="recipient-node-icon"><OfficeBuilding /></el-icon>
                    <span class="recipient-node-label">{{ data.__label }}</span>
                    <el-button
                      v-if="canAdd(data)"
                      link
                      :type="isSelected(data) ? 'success' : 'primary'"
                      :disabled="disabled || isSelected(data)"
                      class="recipient-add-btn"
                      @click.stop="handleAdd(data)"
                    >
                      <el-icon>
                        <CircleCheckFilled v-if="isSelected(data)" />
                        <Plus v-else />
                      </el-icon>
                    </el-button>
                  </div>
                </template>
              </el-tree>
              <el-empty v-else :description="emptyText" :image-size="56" />
            </el-scrollbar>
          </section>

          <section class="recipient-selected-panel">
            <header class="recipient-selected-header">
              <span class="recipient-selected-title">{{ selectedTitle }}</span>
              <el-tag size="small" type="info">{{ selected.length }}</el-tag>
              <el-button
                link
                type="danger"
                size="small"
                :disabled="disabled || selected.length === 0"
                @click="emit('clear')"
              >
                清空
              </el-button>
            </header>
            <el-scrollbar :style="{ height: heightStyle }">
              <div v-if="selected.length" class="recipient-selected-list">
                <div
                  v-for="(item, index) in selected"
                  :key="`${item.dataType}_${item.dataId}`"
                  class="recipient-selected-item"
                >
                  <el-tag size="small" :type="tagType(item)">{{ typeLabel(item) }}</el-tag>
                  <span class="recipient-selected-name">{{ item.dataName }}</span>
                  <el-button
                    link
                    type="danger"
                    size="small"
                    :disabled="disabled"
                    @click="emit('remove', index)"
                  >
                    <el-icon><Close /></el-icon>
                  </el-button>
                </div>
              </div>
              <el-empty v-else :description="emptyText" :image-size="56" />
            </el-scrollbar>
          </section>
        </section>
      </el-tab-pane>
    </el-tabs>
  </section>
</template>

<script setup lang="ts">
import { computed, ref, watch } from 'vue'
import type { TreeInstance } from 'element-plus'
import { Search } from '@element-plus/icons-vue'
import { CircleCheckFilled, Close, OfficeBuilding, Plus, User } from '@element-plus/icons-vue'
import { toKey } from '../shared'
import type {
  RecipientDataTypeMap,
  RecipientFieldNames,
  RecipientItem,
  RecipientTreeNode,
  RecipientType
} from './type'

/** 接收范围面板属性 */
interface RecipientPanelProps {
  /** 员工页签树 */
  employeeTree?: RecipientTreeNode[]
  /** 部门页签树 */
  departmentTree?: RecipientTreeNode[]
  /** 已选列表 */
  selected?: RecipientItem[]
  /** 加载状态 */
  loading?: boolean
  /** 是否显示搜索 */
  showSearch?: boolean
  /** 是否禁用 */
  disabled?: boolean
  /** 面板高度 */
  height?: string | number
  /** 员工页签文字 */
  employeeTabText?: string
  /** 部门页签文字 */
  departmentTabText?: string
  /** 已选面板标题 */
  selectedTitle?: string
  /** 空数据文案 */
  emptyText?: string
  /** 字段映射 */
  fieldNames?: RecipientFieldNames
  /** 类型枚举映射 */
  dataTypeMap?: RecipientDataTypeMap
}

const props = withDefaults(defineProps<RecipientPanelProps>(), {
  employeeTree: () => [],
  departmentTree: () => [],
  selected: () => [],
  loading: false,
  showSearch: true,
  disabled: false,
  height: 420,
  employeeTabText: '选择员工',
  departmentTabText: '选择部门',
  selectedTitle: '已选范围',
  emptyText: '暂无数据',
  fieldNames: () => ({
    departmentId: 'departmentId',
    departmentLabel: 'name',
    departmentChildren: 'children',
    employeeId: 'employeeId',
    employeeLabel: 'actualName',
    employeeDepartmentId: 'departmentId'
  }),
  dataTypeMap: () => ({ employee: 1, department: 2 })
})

const emit = defineEmits<{
  /** 添加节点 */
  (event: 'add', node: RecipientTreeNode, type: RecipientType): void
  /** 移除已选项 */
  (event: 'remove', index: number): void
  /** 清空已选项 */
  (event: 'clear'): void
}>()

// 当前页签
const activeTab = ref('employee')
// 搜索关键字
const keyword = ref('')
// 员工树实例
const employeeTreeRef = ref<TreeInstance>()
// 部门树实例
const departmentTreeRef = ref<TreeInstance>()

// 树字段映射
const treeProps = { label: '__label', children: 'children' }
// 高度样式
const heightStyle = computed(() =>
  typeof props.height === 'number' ? `${props.height}px` : props.height
)

/**
 * 获取节点类型
 * @param node 树节点
 * @returns 节点类型
 */
function nodeType(node: RecipientTreeNode): RecipientType {
  return node.__recipientType === 'employee' ? 'employee' : 'department'
}

/**
 * 获取节点对应的类型枚举值
 * @param node 树节点
 * @returns 类型枚举值
 */
function nodeDataType(node: RecipientTreeNode): number {
  return nodeType(node) === 'employee' ? props.dataTypeMap.employee : props.dataTypeMap.department
}

/**
 * 判断节点是否已选
 * @param node 树节点
 * @returns 是否已选
 */
function isSelected(node: RecipientTreeNode): boolean {
  return props.selected.some(
    (item) =>
      item.dataType === nodeDataType(node) &&
      toKey(item.dataId) === toKey(node.__recipientId)
  )
}

/**
 * 判断当前页签下节点是否可添加
 * @param node 树节点
 * @returns 是否可添加
 */
function canAdd(node: RecipientTreeNode): boolean {
  return nodeType(node) === activeTab.value
}

/**
 * 添加节点
 * @param node 树节点
 */
function handleAdd(node: RecipientTreeNode) {
  if (props.disabled || !canAdd(node) || isSelected(node)) {
    return
  }
  emit('add', node, nodeType(node))
}

/**
 * 获取已选项类型文字
 * @param item 已选项
 * @returns 类型文字
 */
function typeLabel(item: RecipientItem): string {
  return item.dataType === props.dataTypeMap.employee ? '员工' : '部门'
}

/**
 * 获取已选项标签类型
 * @param item 已选项
 * @returns 标签类型
 */
function tagType(item: RecipientItem): 'success' | 'primary' {
  return item.dataType === props.dataTypeMap.employee ? 'success' : 'primary'
}

/**
 * 过滤树
 * @param value 关键字
 * @param data 节点数据
 * @returns 是否匹配
 */
function filterMethod(value: string, data: RecipientTreeNode): boolean {
  if (!value) {
    return true
  }
  return String(data.__label ?? '')
    .toLowerCase()
    .includes(value.toLowerCase())
}

/**
 * 监听搜索关键字
 */
watch(keyword, (value) => {
  employeeTreeRef.value?.filter(value)
  departmentTreeRef.value?.filter(value)
})

/**
 * 暴露方法
 */
defineExpose({
  /** 设置当前页签 */
  setActiveTab(tab: RecipientType) {
    activeTab.value = tab
  },
  /** 按关键字过滤 */
  filter(value: string) {
    keyword.value = value
  }
})

defineOptions({ name: 'RecipientPanel' })
</script>

<style scoped>
.recipient-panel {
  width: 100%;
}

.recipient-split {
  display: flex;
  flex-direction: row;
  gap: 12px;
  min-height: 0;
}

.recipient-tree-panel,
.recipient-selected-panel {
  border: 1px solid var(--el-border-color-lighter);
  border-radius: 6px;
  box-sizing: border-box;
  min-width: 0;
  overflow: hidden;
}

.recipient-tree-panel {
  flex: 1 1 auto;
  padding: 10px;
}

.recipient-selected-panel {
  display: flex;
  flex-direction: column;
  flex: 0 0 300px;
  padding: 10px;
}

.recipient-search {
  margin-bottom: 8px;
}

.recipient-node {
  display: flex;
  flex-direction: row;
  align-items: center;
  gap: 6px;
  width: 100%;
  min-height: 30px;
  padding-right: 4px;
}

.recipient-node-icon {
  flex: 0 0 auto;
  color: var(--el-text-color-secondary);
}

.recipient-node-label {
  flex: 1;
  overflow: hidden;
  text-overflow: ellipsis;
  white-space: nowrap;
}

.recipient-node.is-selected .recipient-node-label {
  color: var(--el-color-primary);
}

.recipient-add-btn {
  flex: 0 0 auto;
  padding: 0;
  height: 24px;
}

.recipient-selected-header {
  display: flex;
  flex-direction: row;
  align-items: center;
  gap: 8px;
  padding-bottom: 8px;
  border-bottom: 1px solid var(--el-border-color-lighter);
  margin-bottom: 8px;
}

.recipient-selected-title {
  flex: 1;
  font-size: 14px;
  font-weight: 600;
  color: var(--el-text-color-primary);
}

.recipient-selected-list {
  display: flex;
  flex-direction: column;
  gap: 4px;
}

.recipient-selected-item {
  display: flex;
  flex-direction: row;
  align-items: center;
  gap: 8px;
  min-height: 30px;
  padding: 0 4px;
  border-radius: 4px;
}

.recipient-selected-item:hover {
  background-color: var(--el-fill-color-light);
}

.recipient-selected-name {
  flex: 1;
  overflow: hidden;
  text-overflow: ellipsis;
  white-space: nowrap;
  font-size: 13px;
}

@media (max-width: 900px) {
  .recipient-split {
    flex-direction: column;
  }

  .recipient-selected-panel {
    flex-basis: auto;
  }
}
</style>
