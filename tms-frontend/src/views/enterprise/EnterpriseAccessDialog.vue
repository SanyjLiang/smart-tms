<template>
  <el-dialog v-model="visible" :title="title" width="min(780px, 95vw)" :close-on-click-modal="!saving" destroy-on-close>
    <el-alert v-if="error" :title="error" type="error" :closable="false">
      <el-button link type="primary" @click="load">重试</el-button>
    </el-alert>
    <div v-else v-loading="loading" class="access-content">
      <PermissionTree v-if="mode === 'permission' && !loading" v-model="checked" :tree-data="tree" :show-save="false" />
      <DataScopeEditor v-if="mode === 'roleScope' && !loading" v-model="scope" :scope-list="scopeOptions"
        :show-save="false" :show-refresh="false" />
      <template v-if="mode === 'roleEmployees' && !loading">
        <el-select v-model="assigned" multiple filterable clearable placeholder="选择员工" aria-label="选择员工">
          <el-option v-for="item in employees" :key="String(item.employeeId)" :label="item.actualName + ' · ' + item.loginName"
            :value="String(item.employeeId)" />
        </el-select>
      </template>
    </div>
    <template #footer>
      <el-button :disabled="saving" @click="visible = false">关闭</el-button>
      <el-button :loading="saving" :disabled="loading || !!error" type="primary" @click="save">保存</el-button>
    </template>
  </el-dialog>
</template>

<script setup lang="ts">
import { computed, ref } from 'vue'
import { ElMessage } from 'element-plus'
import PermissionTree from '@/components/business/permission-tree/PermissionTree.vue'
import DataScopeEditor from '@/components/business/data-scope-editor/DataScopeEditor.vue'
import type { DataScopeOption, DataScopeValue } from '@/components/business/data-scope-editor/type'
import { businessPage, enterpriseMock, enterpriseRequest, organization, recordUrl, roles, sameId } from '@/apis/enterprise'
import type { EnterpriseId, EnterpriseRow } from '@/apis/enterprise'
import { auxiliary, resolveRolePermissions } from './service'
import { mockList, mockSave, setMockList } from './mock'

type Mode = 'permission' | 'roleScope' | 'roleEmployees'
const mode = ref<Mode>('permission')
const visible = ref(false)
const saving = ref(false)
const error = ref('')
const loading = ref(false)
const role = ref(false)
const target = ref<EnterpriseRow>()
const checked = ref<EnterpriseId[]>([])
const tree = ref<EnterpriseRow[]>([])
const scopeOptions = ref<DataScopeOption[]>([])
const scope = ref<DataScopeValue[]>([])
const employees = ref<EnterpriseRow[]>([])
const assigned = ref<string[]>([])
const initial = ref<string[]>([])
const title = computed(() => ({
  permission: role.value ? '功能权限' : '员工权限', roleScope: '数据范围', roleEmployees: '角色员工'
})[mode.value] + ' · ' + (target.value?.roleName ?? target.value?.actualName ?? ''))
const id = computed(() => role.value ? target.value?.roleId : target.value?.employeeId)
const permissionUrl = computed(() => role.value ? roles + '/menu-permissions' : organization + '/employee-permissions')

async function load() {
  loading.value = true
  error.value = ''
  try {
    if (mode.value === 'permission') {
      tree.value = []
      checked.value = []
      if (enterpriseMock) {
        tree.value = await auxiliary('menus')
        checked.value = mockList('rolePermissions').find((row) => row.key === (role.value ? 'role:' : 'employee:') + id.value)?.menuIdList ?? []
      } else {
        const data = await enterpriseRequest<EnterpriseRow>('get', recordUrl(permissionUrl.value, id.value))
        if (role.value) {
          const permissions = await resolveRolePermissions(data)
          tree.value = permissions.menus
          checked.value = permissions.selected
        } else {
          tree.value = data.menuTreeList ?? []
          checked.value = data.selectedMenuId ?? []
        }
      }
    } else if (mode.value === 'roleScope') {
      if (enterpriseMock) {
        scopeOptions.value = [
          { dataScopeType: 1, dataScopeTypeName: '运单', viewTypeList: [{ viewType: 1, viewTypeName: '本部门' }, { viewType: 2, viewTypeName: '全部' }] }
        ]
        scope.value = mockList('roleScopes').find((row) => sameId(row.roleId, id.value))?.dataScopeItemList ?? []
      } else {
        const [options, choices] = await Promise.all([
          enterpriseRequest<DataScopeOption[]>('get', roles + '/data-scopes/options'),
          enterpriseRequest<DataScopeValue[]>('get', recordUrl(roles + '/data-scopes', id.value))
        ])
        scopeOptions.value = options ?? []
        scope.value = choices ?? []
      }
    } else {
      employees.value = await auxiliary('employees')
      if (enterpriseMock) {
        initial.value = employees.value.filter((item) => item.roleIdList?.some((roleId: EnterpriseId) => sameId(roleId, id.value)))
          .map((item) => String(item.employeeId))
      } else {
        const found: string[] = []
        for (let pageIndex = 1; ; pageIndex++) {
          const page = businessPage(await enterpriseRequest('get', roles + '/employees', undefined, {
            roleId: id.value, pageIndex, pageSize: 100
          }))
          if (!page.rows.length) break
          found.push(...page.rows.map((item) => String(item.employeeId)))
          if (found.length >= page.total) break
        }
        initial.value = found
      }
      assigned.value = [...initial.value]
    }
  } catch (cause) {
    error.value = cause instanceof Error ? cause.message : '权限数据加载失败'
  } finally {
    loading.value = false
  }
}

async function save() {
  if (saving.value || loading.value || error.value) return
  saving.value = true
  try {
    if (mode.value === 'permission') {
      if (enterpriseMock) {
        const key = (role.value ? 'role:' : 'employee:') + id.value
        const stored = mockList('rolePermissions')
        setMockList('rolePermissions', [...stored.filter((record) => record.key !== key), { key, menuIdList: [...checked.value] }])
      } else {
        await enterpriseRequest('put', permissionUrl.value, { [role.value ? 'roleId' : 'employeeId']: id.value, menuIdList: checked.value })
      }
    } else if (mode.value === 'roleScope') {
      const payload = { roleId: id.value, dataScopeItemList: scope.value.map(({ dataScopeType, viewType }) => ({ dataScopeType, viewType })) }
      if (enterpriseMock) {
        const exists = mockList('roleScopes').some((row) => sameId(row.roleId, id.value))
        mockSave('roleScopes', 'roleId', payload, exists)
      } else await enterpriseRequest('put', roles + '/data-scopes', payload)
    } else {
      const add = assigned.value.filter((employee) => !initial.value.includes(employee))
      const remove = initial.value.filter((employee) => !assigned.value.includes(employee))
      if (enterpriseMock) {
        const allRoles = mockList('roles')
        const rows = employees.value.map((employee) => {
          const roleIdList = (employee.roleIdList ?? []).filter((roleId: EnterpriseId) => !sameId(roleId, id.value))
          if (assigned.value.includes(String(employee.employeeId))) roleIdList.push(id.value)
          return { ...employee, roleIdList, roleNameList: allRoles.filter((item) => roleIdList.some((roleId: EnterpriseId) => sameId(roleId, item.roleId))).map((item) => item.roleName) }
        })
        setMockList('organization', rows)
      } else {
        if (add.length) {
          await enterpriseRequest('post', roles + '/employees', { roleId: id.value, employeeIds: add })
          initial.value = [...initial.value, ...add]
        }
        if (remove.length) {
          await enterpriseRequest('delete', roles + '/employees', { roleId: id.value, employeeIds: remove })
          initial.value = initial.value.filter((item) => !remove.includes(item))
        }
      }
    }
    ElMessage.success('已保存')
    visible.value = false
  } catch (cause) {
    ElMessage.error(cause instanceof Error ? cause.message : '保存失败')
  } finally {
    saving.value = false
  }
}

function open(type: Mode, row: EnterpriseRow, isRole: boolean) {
  if (loading.value || saving.value) return
  role.value = isRole
  target.value = row
  mode.value = type
  visible.value = true
  void load()
}
defineExpose({ open })
</script>

<style scoped>
.access-content { min-height: 100px; }
</style>
