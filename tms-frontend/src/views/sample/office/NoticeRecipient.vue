<template>
  <section class="demo-page">
    <el-card shadow="never" class="notice-card">
      <template #header>
        <section class="card-header">
          <section>
            <h3 class="card-title">公告接收范围</h3>
            <p class="card-subtitle">
              支持在“员工”和“部门”之间切换选择，确认后回填到公告表单
            </p>
          </section>
          <section class="card-actions">
            <el-button @click="handleClear">清空</el-button>
            <el-button type="primary" icon="IconPlus" @click="handleOpen">
              选择接收范围
            </el-button>
          </section>
        </section>
      </template>

      <section class="notice-body">
        <section class="notice-summary">
          <span class="summary-label">已选范围</span>
          <el-tag type="info">{{ selectedRecipients.length }} 项</el-tag>
        </section>

        <section v-if="selectedRecipients.length" class="selected-tags">
          <el-tag
            v-for="item in selectedRecipients"
            :key="`${item.dataType}_${item.dataId}`"
            :type="item.dataType === dataTypeMap.employee ? 'success' : 'primary'"
            closable
            @close="handleRemove(item)"
          >
            {{ item.dataType === dataTypeMap.employee ? '员工' : '部门' }}：{{ item.dataName }}
          </el-tag>
        </section>
        <el-empty v-else description="暂未选择接收范围" :image-size="72" />

        <el-alert
          class="notice-tip"
          type="info"
          :closable="false"
          title="演示说明"
          description="点击“选择接收范围”打开 RecipientPicker；在员工/部门页签中点击右侧添加图标，确认后回填。"
        />
      </section>
    </el-card>

    <recipient-picker
      ref="pickerRef"
      v-model="selectedRecipients"
      title="选择公告接收范围"
      :department-tree="departmentTree"
      :employee-list="employeeList"
      :height="360"
      @confirm="handleConfirm"
    />
  </section>
</template>

<script setup lang="ts">
import { onMounted, ref } from 'vue'
import { useRoute } from 'vue-router'
import { ElMessage } from 'element-plus'
import RecipientPicker from '@/components/business/recipient-picker/RecipientPicker.vue'
import type {
  RecipientEmployee,
  RecipientItem,
  RecipientTreeNode
} from '@/components/business/recipient-picker/type'

// 类型映射
const dataTypeMap = { employee: 1, department: 2 }

// 部门树
const departmentTree: RecipientTreeNode[] = [
  {
    departmentId: 1,
    name: '零壹科技',
    children: [
      {
        departmentId: 11,
        name: '产品研发部',
        children: [
          { departmentId: 111, name: '前端组' },
          { departmentId: 112, name: '后端组' }
        ]
      },
      {
        departmentId: 12,
        name: '运营中心',
        children: [
          { departmentId: 121, name: '客户成功组' },
          { departmentId: 122, name: '市场组' }
        ]
      },
      { departmentId: 13, name: '财务部' }
    ]
  }
]

// 员工列表
const employeeList: RecipientEmployee[] = [
  { employeeId: 1, actualName: '张三', departmentId: 111 },
  { employeeId: 2, actualName: '李四', departmentId: 112 },
  { employeeId: 3, actualName: '王五', departmentId: 11 },
  { employeeId: 4, actualName: '赵六', departmentId: 121 },
  { employeeId: 5, actualName: '孙七', departmentId: 13 },
  { employeeId: 6, actualName: '周八', departmentId: 122 }
]

// 路由参数，用于演示页直达弹窗
const route = useRoute()
// 选择器实例
const pickerRef = ref()
// 已选接收范围
const selectedRecipients = ref<RecipientItem[]>([])

/**
 * 打开选择器
 */
function handleOpen() {
  pickerRef.value?.openDialog()
}

/**
 * 清空已选
 */
function handleClear() {
  selectedRecipients.value = []
  pickerRef.value?.clear()
  ElMessage.success('已清空接收范围')
}

/**
 * 移除单个已选项
 * @param target 目标项
 */
function handleRemove(target: RecipientItem) {
  selectedRecipients.value = selectedRecipients.value.filter(
    (item) => !(item.dataType === target.dataType && item.dataId === target.dataId)
  )
}

/**
 * 确认选择
 * @param items 已选项
 */
function handleConfirm(items: RecipientItem[]) {
  ElMessage.success(`已选择 ${items.length} 个接收对象`)
}

onMounted(() => {
  if (route.query.open === '1') {
    handleOpen()
  }
})

defineOptions({ name: 'OfficeNoticeRecipient' })
</script>

<style scoped>
.demo-page {
  width: 100%;
  height: 100%;
}

.notice-card {
  max-width: 980px;
}

.card-header {
  display: flex;
  flex-direction: row;
  align-items: center;
  justify-content: space-between;
  gap: 16px;
}

.card-title {
  margin: 0;
  font-size: 16px;
  font-weight: 600;
  color: var(--el-text-color-primary);
}

.card-subtitle {
  margin: 4px 0 0;
  font-size: 13px;
  color: var(--el-text-color-secondary);
}

.card-actions {
  display: flex;
  align-items: center;
  gap: 8px;
}

.notice-body {
  display: flex;
  flex-direction: column;
  gap: 12px;
}

.notice-summary {
  display: flex;
  flex-direction: row;
  align-items: center;
  gap: 8px;
}

.summary-label {
  font-size: 14px;
  font-weight: 600;
  color: var(--el-text-color-primary);
}

.selected-tags {
  display: flex;
  flex-wrap: wrap;
  gap: 8px;
}

.notice-tip {
  margin-top: 8px;
}
</style>
