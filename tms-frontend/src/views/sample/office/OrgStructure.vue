<template>
  <section class="demo-page">
    <tree-list-layout
      v-model="selectedDepartmentId"
      height="640px"
      tree-title="组织架构"
      node-key="departmentId"
      :tree-data="departmentTree"
      :field-names="{ label: 'name', children: 'children' }"
      :show-refresh="false"
    >
      <template #header="{ selectedNode }">
        <section class="org-header">
          <h3 class="org-title">{{ selectedNode?.name || '部门人员' }}</h3>
          <el-button type="primary" icon="IconPlus" @click="handleAddEmployee">
            新增成员
          </el-button>
        </section>
      </template>

      <template #default>
        <section class="org-content">
          <my-search
            :model="searchData"
            :items="searchItems"
            formtitle="人员查询"
            @model-change="handleSearchModelChange"
            @do-search="handleSearch"
          />
          <my-table
            tabtitle="部门人员"
            :istabpage="false"
            :tabattr="{ 'row-key': 'employeeId' }"
            :tabdatacolumns="columns"
            :tabdata="pageData"
          >
            <template #customercell="{ prop, row }">
              <el-tag v-if="prop === 'status'" :type="row.status === 1 ? 'success' : 'info'">
                {{ row.status === 1 ? '在职' : '离职' }}
              </el-tag>
              <span v-else-if="prop === 'departmentName'">{{ departmentName(row.departmentId) }}</span>
              <span v-else>{{ row[prop] }}</span>
            </template>
          </my-table>
        </section>
      </template>
    </tree-list-layout>
  </section>
</template>

<script setup lang="ts">
import { computed, reactive, ref } from 'vue'
import { ElMessage } from 'element-plus'
import TreeListLayout from '@/components/business/tree-list-layout/TreeListLayout.vue'
import MySearch from '@/components/mysearch/MySearch.vue'
import MyTable from '@/components/mytable/MyTable.vue'
import { createPageDTO, type MyTableColumn } from '@/components/mytable/type'
import type { MyFormItemAttr } from '@/components/myform/type'

/** 部门节点 */
interface DepartmentNode {
  departmentId: number
  name: string
  children?: DepartmentNode[]
}

/** 员工数据 */
interface EmployeeItem {
  employeeId: number
  actualName: string
  phone: string
  roleName: string
  departmentId: number
  status: number
}

// 部门树
const departmentTree: DepartmentNode[] = [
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

// 员工数据
const employeeList: EmployeeItem[] = [
  {
    employeeId: 1,
    actualName: '张三',
    phone: '13800000001',
    roleName: '前端工程师',
    departmentId: 111,
    status: 1
  },
  {
    employeeId: 2,
    actualName: '李四',
    phone: '13800000002',
    roleName: '后端工程师',
    departmentId: 112,
    status: 1
  },
  {
    employeeId: 3,
    actualName: '王五',
    phone: '13800000003',
    roleName: '产品经理',
    departmentId: 11,
    status: 1
  },
  {
    employeeId: 4,
    actualName: '赵六',
    phone: '13800000004',
    roleName: '客户成功',
    departmentId: 121,
    status: 1
  },
  {
    employeeId: 5,
    actualName: '孙七',
    phone: '13800000005',
    roleName: '财务主管',
    departmentId: 13,
    status: 1
  },
  {
    employeeId: 6,
    actualName: '周八',
    phone: '13800000006',
    roleName: '市场专员',
    departmentId: 122,
    status: 0
  }
]

// 当前选中部门
const selectedDepartmentId = ref<number | null>(1)
// 搜索数据
const searchData = reactive({ keyword: '' })
// 搜索项
const searchItems: MyFormItemAttr[] = [
  {
    type: 'input',
    prop: 'keyword',
    label: '关键字',
    fprops: {
      placeholder: '姓名 / 手机号',
      clearable: true
    }
  }
]

// 表格列
const columns: MyTableColumn[] = [
  { prop: 'actualName', label: '姓名', width: '120px' },
  { prop: 'phone', label: '手机号', width: '160px' },
  { prop: 'roleName', label: '岗位', width: '160px' },
  { prop: 'departmentName', label: '所属部门', 'min-width': 180 },
  { prop: 'status', label: '状态', width: '100px' }
]

/**
 * 查找部门节点
 * @param nodes 部门树
 * @param id 部门 ID
 * @returns 部门节点
 */
function findDepartment(
  nodes: DepartmentNode[],
  id: number
): DepartmentNode | undefined {
  for (const node of nodes) {
    if (node.departmentId === id) {
      return node
    }
    if (node.children) {
      const find = findDepartment(node.children, id)
      if (find) {
        return find
      }
    }
  }
  return undefined
}

/**
 * 收集部门及其子部门 ID
 * @param node 部门节点
 * @param result 结果集合
 * @returns 部门 ID 集合
 */
function collectDepartmentIds(node: DepartmentNode, result: number[] = []): number[] {
  result.push(node.departmentId)
  node.children?.forEach((child) => collectDepartmentIds(child, result))
  return result
}

// 当前部门范围
const selectedDepartmentIds = computed(() => {
  if (selectedDepartmentId.value === null) {
    return []
  }
  const node = findDepartment(departmentTree, selectedDepartmentId.value)
  return node ? collectDepartmentIds(node) : []
})

// 部门名称
function departmentName(id: number): string {
  return findDepartment(departmentTree, id)?.name || '-'
}

// 过滤后的员工
const filteredEmployees = computed(() => {
  const keyword = searchData.keyword.trim().toLowerCase()
  return employeeList.filter((employee) => {
    const inDepartment =
      selectedDepartmentIds.value.length === 0 ||
      selectedDepartmentIds.value.includes(employee.departmentId)
    if (!inDepartment) {
      return false
    }
    if (!keyword) {
      return true
    }
    return (
      employee.actualName.toLowerCase().includes(keyword) ||
      employee.phone.includes(keyword)
    )
  })
})

// 表格数据
const pageData = computed(() =>
  createPageDTO<EmployeeItem>({
    pageIndex: 1,
    pageSize: 10,
    total: filteredEmployees.value.length,
    rows: filteredEmployees.value
  })
)

/**
 * 搜索条件变化
 * @param prop 字段名
 * @param value 字段值
 */
function handleSearchModelChange(prop: string, value: any) {
  ;(searchData as Record<string, any>)[prop] = value
}

/**
 * 执行搜索
 */
function handleSearch() {
  ElMessage.success(`已按关键字“${searchData.keyword || '全部'}”查询`)
}

/**
 * 新增成员
 */
function handleAddEmployee() {
  ElMessage.info('演示环境：将打开新增成员表单')
}

defineOptions({ name: 'OfficeOrgStructure' })
</script>

<style scoped>
.demo-page {
  width: 100%;
  height: 100%;
}

.org-header {
  display: flex;
  flex-direction: row;
  align-items: center;
  justify-content: space-between;
  gap: 12px;
  width: 100%;
}

.org-title {
  margin: 0;
  font-size: 15px;
  font-weight: 600;
  color: var(--el-text-color-primary);
}

.org-content {
  display: flex;
  flex-direction: column;
  gap: 12px;
}
</style>
