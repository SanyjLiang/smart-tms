<template>
  <section class="demo-page">
    <tree-list-layout
      v-model="selectedRoleId"
      height="640px"
      tree-title="角色列表"
      node-key="roleId"
      :tree-data="roleTree"
      :field-names="{ label: 'roleName', children: 'children' }"
      :show-refresh="false"
      :show-search="false"
    >
      <template #header="{ selectedNode }">
        <section class="role-header">
          <section>
            <h3 class="role-title">{{ selectedNode?.roleName || '角色授权' }}</h3>
            <p class="role-subtitle">
              {{ selectedNode?.systemFlag ? '系统内置角色，不可删除' : '自定义角色' }}
            </p>
          </section>
        </section>
      </template>

      <template #default>
        <el-tabs v-model="activeTab" class="role-tabs">
          <el-tab-pane label="功能权限" name="permission">
            <permission-tree
              v-model="checkedMenuKeys"
              height="460px"
              :tree-data="menuTree"
              @save="handleSavePermission"
            />
          </el-tab-pane>
          <el-tab-pane label="数据范围" name="dataScope">
            <data-scope-editor
              v-model="dataScopeValues"
              :scope-list="dataScopeList"
              :max-height="560"
              require-all
              @save="handleSaveDataScope"
            />
          </el-tab-pane>
        </el-tabs>
      </template>
    </tree-list-layout>
  </section>
</template>

<script setup lang="ts">
import { ref, watch } from 'vue'
import { useRoute } from 'vue-router'
import { ElMessage } from 'element-plus'
import TreeListLayout from '@/components/business/tree-list-layout/TreeListLayout.vue'
import PermissionTree from '@/components/business/permission-tree/PermissionTree.vue'
import DataScopeEditor from '@/components/business/data-scope-editor/DataScopeEditor.vue'
import type { PermissionKey, PermissionNode } from '@/components/business/permission-tree/type'
import type {
  DataScopeOption,
  DataScopeValue
} from '@/components/business/data-scope-editor/type'

/** 角色数据 */
interface RoleItem {
  roleId: number
  roleName: string
  roleCode: string
  systemFlag?: boolean
  children?: RoleItem[]
}

// 角色列表
const roleTree: RoleItem[] = [
  { roleId: 1, roleName: '超级管理员', roleCode: 'SUPER_ADMIN', systemFlag: true },
  { roleId: 2, roleName: '运营主管', roleCode: 'OPS_MANAGER' },
  { roleId: 3, roleName: '财务专员', roleCode: 'FINANCE_STAFF' }
]

// 菜单权限树
const menuTree: PermissionNode[] = [
  {
    menuId: 1,
    menuName: '企业办公',
    menuType: 1,
    parentId: 0,
    children: [
      {
        menuId: 11,
        menuName: '组织架构',
        menuType: 2,
        parentId: 1,
        children: [
          { menuId: 111, menuName: '新增部门', menuType: 3, parentId: 11 },
          { menuId: 112, menuName: '编辑员工', menuType: 3, parentId: 11 },
          { menuId: 113, menuName: '调整部门', menuType: 3, parentId: 11 }
        ]
      },
      {
        menuId: 12,
        menuName: '角色管理',
        menuType: 2,
        parentId: 1,
        children: [
          { menuId: 121, menuName: '新增角色', menuType: 3, parentId: 12 },
          { menuId: 122, menuName: '角色授权', menuType: 3, parentId: 12 },
          { menuId: 123, menuName: '数据范围配置', menuType: 3, parentId: 12 }
        ]
      },
      {
        menuId: 13,
        menuName: '通知公告',
        menuType: 2,
        parentId: 1,
        children: [
          { menuId: 131, menuName: '发布公告', menuType: 3, parentId: 13 },
          { menuId: 132, menuName: '阅读记录', menuType: 3, parentId: 13 }
        ]
      }
    ]
  },
  {
    menuId: 2,
    menuName: '费用管理',
    menuType: 1,
    parentId: 0,
    children: [
      {
        menuId: 21,
        menuName: '费用审批',
        menuType: 2,
        parentId: 2,
        children: [
          { menuId: 211, menuName: '审核费用', menuType: 3, parentId: 21 },
          { menuId: 212, menuName: '批量审核', menuType: 3, parentId: 21 },
          { menuId: 213, menuName: '导出费用', menuType: 3, parentId: 21 }
        ]
      }
    ]
  }
]

// 数据范围可选配置
const dataScopeList: DataScopeOption[] = [
  {
    dataScopeType: 1,
    dataScopeTypeName: '运单',
    dataScopeTypeDesc: '控制运单列表、运单详情的查看范围',
    viewTypeList: [
      { viewType: 1, viewTypeName: '本人' },
      { viewType: 2, viewTypeName: '本部门' },
      { viewType: 3, viewTypeName: '本部门及下级' },
      { viewType: 4, viewTypeName: '全部' }
    ]
  },
  {
    dataScopeType: 2,
    dataScopeTypeName: '费用单',
    dataScopeTypeDesc: '控制费用申请、费用审批的查看范围',
    viewTypeList: [
      { viewType: 1, viewTypeName: '本人' },
      { viewType: 2, viewTypeName: '本部门' },
      { viewType: 3, viewTypeName: '本部门及下级' },
      { viewType: 4, viewTypeName: '全部' }
    ]
  },
  {
    dataScopeType: 3,
    dataScopeTypeName: '报销单',
    dataScopeTypeDesc: '控制报销单及明细的查看范围',
    viewTypeList: [
      { viewType: 1, viewTypeName: '本人' },
      { viewType: 2, viewTypeName: '本部门' },
      { viewType: 3, viewTypeName: '本部门及下级' },
      { viewType: 4, viewTypeName: '全部' }
    ]
  }
]

// 当前角色
const selectedRoleId = ref<number | null>(1)
// 当前页签
const route = useRoute()
const activeTab = ref(route.query.tab === 'dataScope' ? 'dataScope' : 'permission')
// 当前角色已选功能权限
const checkedMenuKeys = ref<PermissionKey[]>([])
// 当前角色数据范围
const dataScopeValues = ref<DataScopeValue[]>([])

/**
 * 收集权限树所有主键
 * @param nodes 权限树
 * @returns 主键数组
 */
function collectMenuKeys(nodes: PermissionNode[]): PermissionKey[] {
  const keys: PermissionKey[] = []
  const visit = (list: PermissionNode[]) => {
    list.forEach((node) => {
      keys.push(node.menuId)
      if (node.children) {
        visit(node.children)
      }
    })
  }
  visit(nodes)
  return keys
}

const allMenuKeys = collectMenuKeys(menuTree)

// 角色功能权限模拟数据
const rolePermissions: Record<number, PermissionKey[]> = {
  1: [...allMenuKeys],
  2: [1, 11, 111, 112, 113, 13, 131, 2, 21, 211, 212],
  3: [1, 13, 131, 2, 21, 211, 213]
}

// 角色数据范围模拟数据
const roleDataScopes: Record<number, DataScopeValue[]> = {
  1: [
    { dataScopeType: 1, viewType: 4 },
    { dataScopeType: 2, viewType: 4 },
    { dataScopeType: 3, viewType: 4 }
  ],
  2: [
    { dataScopeType: 1, viewType: 3 },
    { dataScopeType: 2, viewType: 2 },
    { dataScopeType: 3, viewType: 2 }
  ],
  3: [
    { dataScopeType: 1, viewType: 1 },
    { dataScopeType: 2, viewType: 1 },
    { dataScopeType: 3, viewType: 2 }
  ]
}

/**
 * 同步当前角色的权限配置
 */
function syncRoleConfig() {
  if (selectedRoleId.value === null) {
    checkedMenuKeys.value = []
    dataScopeValues.value = []
    return
  }
  checkedMenuKeys.value = [...(rolePermissions[selectedRoleId.value] || [])]
  dataScopeValues.value = (roleDataScopes[selectedRoleId.value] || []).map((item) => ({
    ...item
  }))
}

/**
 * 保存功能权限
 * @param keys 已选权限
 */
function handleSavePermission(keys: PermissionKey[]) {
  if (selectedRoleId.value === null) {
    return
  }
  rolePermissions[selectedRoleId.value] = [...keys]
  ElMessage.success(`已保存 ${keys.length} 项功能权限`)
}

/**
 * 保存数据范围
 * @param values 数据范围配置
 */
function handleSaveDataScope(values: DataScopeValue[]) {
  if (selectedRoleId.value === null) {
    return
  }
  roleDataScopes[selectedRoleId.value] = values.map((item) => ({ ...item }))
  ElMessage.success('数据范围保存成功')
}

watch(selectedRoleId, syncRoleConfig, { immediate: true })

defineOptions({ name: 'OfficeRolePermission' })
</script>

<style scoped>
.demo-page {
  width: 100%;
  height: 100%;
}

.role-header {
  display: flex;
  flex-direction: row;
  align-items: center;
  justify-content: space-between;
  width: 100%;
}

.role-title {
  margin: 0;
  font-size: 15px;
  font-weight: 600;
  color: var(--el-text-color-primary);
}

.role-subtitle {
  margin: 2px 0 0;
  font-size: 12px;
  color: var(--el-text-color-secondary);
}

.role-tabs {
  width: 100%;
}
</style>
