<template>
  <section v-loading="loading" class="data-scope-editor">
    <!-- 工具栏 -->
    <header v-if="showToolbar || showTitle" class="scope-toolbar">
      <slot name="header" :value="currentValue" :save="handleSave" :refresh="handleRefresh">
        <h3 v-if="showTitle" class="scope-title">{{ title }}</h3>
      </slot>
      <section v-if="showToolbar" class="scope-actions">
        <slot
          name="toolbar"
          :value="currentValue"
          :save="handleSave"
          :refresh="handleRefresh"
          :reset="handleReset"
        >
          <el-button v-if="showRefresh" size="small" :disabled="disabled" @click="handleRefresh">
            {{ refreshText }}
          </el-button>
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

    <!-- 数据范围表格 -->
    <el-table
      v-if="hasScopeData"
      class="scope-table"
      :data="scopeList"
      :row-key="getRowKey"
      :max-height="maxHeight"
      border
    >
      <el-table-column label="业务单据" width="160">
        <template #default="{ row }">
          <span class="scope-name">{{ row[typeNameKey] }}</span>
        </template>
      </el-table-column>

      <el-table-column label="查看数据范围" min-width="320">
        <template #default="{ row }">
          <el-radio-group
            class="scope-radio-group"
            :model-value="getRowValue(row)"
            :disabled="disabled"
            @change="(value: unknown) => setRowValue(row, value as DataScopeKey)"
          >
            <el-radio
              v-for="view in getViewList(row)"
              :key="view[viewValueKey]"
              class="scope-radio"
              :value="view[viewValueKey]"
            >
              {{ view[viewLabelKey] }}
            </el-radio>
          </el-radio-group>
        </template>
      </el-table-column>

      <el-table-column label="说明" min-width="220">
        <template #default="{ row }">
          <span class="scope-desc">{{ row[descKey] || '-' }}</span>
        </template>
      </el-table-column>
    </el-table>

    <el-empty v-else :description="emptyText" :image-size="64" />

    <!-- 底部统计 -->
    <footer class="scope-footer">
      <slot name="footer" :value="currentValue" :validation="validation">
        <span class="scope-summary">
          已配置 {{ hasScopeData ? currentValue.length : 0 }} / {{ scopeList.length }} 项
        </span>
      </slot>
    </footer>
  </section>
</template>

<script setup lang="ts">
import { computed, reactive, watch } from 'vue'
import { ElMessage } from 'element-plus'
import { isAvailableKey, toKey } from '../shared'
import type {
  DataScopeEditorProps,
  DataScopeKey,
  DataScopeValidationResult,
  DataScopeValue,
  DataScopeViewOption
} from './type'

/**
 * 组件属性
 */
const props = withDefaults(defineProps<DataScopeEditorProps>(), {
  modelValue: () => [],
  scopeList: () => [],
  fieldNames: () => ({
    type: 'dataScopeType',
    typeName: 'dataScopeTypeName',
    desc: 'dataScopeTypeDesc',
    viewList: 'viewTypeList',
    viewValue: 'viewType',
    viewLabel: 'viewTypeName'
  }),
  disabled: false,
  loading: false,
  showToolbar: true,
  showTitle: false,
  title: '数据范围配置',
  requireAll: false,
  showRefresh: true,
  showSave: true,
  saveText: '保存',
  refreshText: '刷新',
  emptyText: '暂无数据范围配置',
  maxHeight: undefined
})

/**
 * 组件事件
 */
const emit = defineEmits<{
  /** 配置值变化 */
  (event: 'update:modelValue', value: DataScopeValue[]): void
  /** 配置值变化 */
  (event: 'change', value: DataScopeValue[]): void
  /** 点击保存 */
  (event: 'save', value: DataScopeValue[]): void
  /** 点击刷新 */
  (event: 'refresh'): void
}>()

// 本地配置，key 为业务单据类型
const localValues = reactive<Record<string, DataScopeKey>>({})

// 字段名
const typeKey = computed(() => props.fieldNames.type || 'dataScopeType')
const typeNameKey = computed(() => props.fieldNames.typeName || 'dataScopeTypeName')
const descKey = computed(() => props.fieldNames.desc || 'dataScopeTypeDesc')
const viewListKey = computed(() => props.fieldNames.viewList || 'viewTypeList')
const viewValueKey = computed(() => props.fieldNames.viewValue || 'viewType')
const viewLabelKey = computed(() => props.fieldNames.viewLabel || 'viewTypeName')

// 是否有配置数据
const hasScopeData = computed(() => (props.scopeList?.length || 0) > 0)

/**
 * 当前配置值
 */
const currentValue = computed<DataScopeValue[]>(() => {
  const result: DataScopeValue[] = []
  props.scopeList.forEach((row) => {
    const dataScopeType = row[typeKey.value] as DataScopeKey
    const viewType = localValues[toKey(dataScopeType)]
    if (isAvailableKey(dataScopeType) && isAvailableKey(viewType)) {
      result.push({ dataScopeType, viewType })
    }
  })
  return result
})

/**
 * 校验结果
 */
const validation = computed<DataScopeValidationResult>(() => {
  const missing = props.scopeList
    .filter((row) => !isAvailableKey(localValues[toKey(row[typeKey.value])]))
    .map((row) => row[typeKey.value] as DataScopeKey)
  return {
    valid: missing.length === 0,
    missing
  }
})

/**
 * 获取表格行主键
 * @param row 数据范围配置
 * @returns 行主键
 */
function getRowKey(row: Record<string, any>): string {
  return toKey(row[typeKey.value])
}

/**
 * 获取某行可选的数据范围
 * @param row 数据范围配置
 * @returns 可选范围数组
 */
function getViewList(row: Record<string, any>): DataScopeViewOption[] {
  const list = row[viewListKey.value]
  return Array.isArray(list) ? (list as DataScopeViewOption[]) : []
}

/**
 * 获取某行当前选中的范围值
 * @param row 数据范围配置
 * @returns 当前范围值
 */
function getRowValue(row: Record<string, any>): DataScopeKey | undefined {
  return localValues[toKey(row[typeKey.value])]
}

/**
 * 设置某行选中的范围值
 * @param row 数据范围配置
 * @param value 范围值
 */
function setRowValue(row: Record<string, any>, value: DataScopeKey) {
  if (props.disabled) {
    return
  }
  localValues[toKey(row[typeKey.value])] = value
  emitChange()
}

/**
 * 发出变化事件
 */
function emitChange() {
  emit('update:modelValue', currentValue.value)
  emit('change', currentValue.value)
}

/**
 * 用外部值重置本地状态
 * @param values 外部值
 */
function resetFromModel(values: DataScopeValue[]) {
  Object.keys(localValues).forEach((key) => delete localValues[key])
  ;(values || []).forEach((item) => {
    if (isAvailableKey(item.dataScopeType) && isAvailableKey(item.viewType)) {
      localValues[toKey(item.dataScopeType)] = item.viewType
    }
  })
}

/**
 * 判断两个配置数组是否一致
 * @param a 配置数组一
 * @param b 配置数组二
 * @returns 是否一致
 */
function isSameValueList(a: DataScopeValue[], b: DataScopeValue[]): boolean {
  const left = a
    .filter((item) => isAvailableKey(item.dataScopeType) && isAvailableKey(item.viewType))
    .map((item) => `${toKey(item.dataScopeType)}:${toKey(item.viewType)}`)
    .sort()
  const right = b
    .filter((item) => isAvailableKey(item.dataScopeType) && isAvailableKey(item.viewType))
    .map((item) => `${toKey(item.dataScopeType)}:${toKey(item.viewType)}`)
    .sort()
  return left.length === right.length && left.every((value, index) => value === right[index])
}

/**
 * 校验是否全部已配置
 * @returns 校验结果
 */
function validate(): DataScopeValidationResult {
  return validation.value
}

/**
 * 保存
 */
function handleSave() {
  if (props.disabled) {
    return
  }
  if (props.requireAll && !validation.value.valid) {
    ElMessage.warning('请为所有业务单据选择数据范围')
    return
  }
  emit('save', currentValue.value)
}

/**
 * 刷新
 */
function handleRefresh() {
  if (props.disabled) {
    return
  }
  emit('refresh')
}

/**
 * 清空
 */
function handleReset() {
  if (props.disabled) {
    return
  }
  Object.keys(localValues).forEach((key) => delete localValues[key])
  emitChange()
}

/**
 * 监听外部值变化
 */
watch(
  () => props.modelValue,
  (value) => {
    if (!isSameValueList(value || [], currentValue.value)) {
      resetFromModel(value || [])
    }
  },
  { deep: true, immediate: true }
)

/**
 * 监听配置项变化
 */
watch(
  () => props.scopeList,
  () => {
    resetFromModel(props.modelValue || [])
  },
  { deep: true }
)

/**
 * 暴露方法
 */
defineExpose({
  getValue() {
    return currentValue.value
  },
  setValue(values: DataScopeValue[]) {
    resetFromModel(values)
    emitChange()
  },
  reset() {
    handleReset()
  },
  validate
})

defineOptions({ name: 'DataScopeEditor' })
</script>

<style scoped>
.data-scope-editor {
  width: 100%;
}

.scope-toolbar {
  display: flex;
  flex-direction: row;
  align-items: center;
  justify-content: space-between;
  gap: 12px;
  margin-bottom: 10px;
}

.scope-title {
  margin: 0;
  font-size: 15px;
  font-weight: 600;
  color: var(--el-text-color-primary);
}

.scope-actions {
  display: flex;
  align-items: center;
  gap: 6px;
  margin-left: auto;
}

.scope-table {
  width: 100%;
}

.scope-name {
  font-weight: 500;
  color: var(--el-text-color-primary);
}

.scope-radio-group {
  display: flex;
  flex-direction: column;
  gap: 2px;
}

.scope-radio {
  height: 28px;
  margin-right: 0;
}

.scope-desc {
  color: var(--el-text-color-secondary);
  line-height: 1.6;
}

.scope-footer {
  display: flex;
  align-items: center;
  justify-content: flex-end;
  margin-top: 8px;
}

.scope-summary {
  font-size: 13px;
  color: var(--el-text-color-secondary);
}
</style>
