<template>
  <ListPage
    ref="listRef"
    table-id="fleet-list"
    :user-id="user.user?.id"
    title="车队管理"
    row-key="id"
    :fields="fields"
    :columns="columns"
    :tabs="AUDIT_TABS"
    :defaults="defaults"
    :load="load"
    selectable
  >
    <template #actions="{ selected }">
      <el-button type="primary" :icon="Plus" @click="openCreate">新增车队</el-button>
      <el-button
        type="danger"
        plain
        :disabled="!selected.length"
        @click="removeFleets((selected as FleetRow[]).map((row) => row.id))"
      >
        删除
      </el-button>
    </template>
    <template #cell="{ row, column }">
      <StatusTag
        v-if="column.prop === 'auditStatus'"
        :value="row.auditStatus"
        :options="AUDIT_OPTIONS"
      />
      <span v-else-if="column.prop === 'counts'" class="counts">
        <el-tag size="small" effect="plain">{{ driverCount(row.id) }} 司机</el-tag>
        <el-tag size="small" effect="plain" type="success">{{ vehicleCount(row.id) }} 车</el-tag>
      </span>
      <span v-else-if="column.prop === '__ops__'" class="row-actions">
        <el-button link type="primary" @click="openDetail(row as FleetRow)">查看/绑定</el-button>
        <el-button link type="primary" @click="openEdit(row as FleetRow)">编辑</el-button>
        <el-button link type="danger" @click="removeFleets([row.id])">删除</el-button>
      </span>
      <template v-else>{{ row[column.prop] ?? '—' }}</template>
    </template>
  </ListPage>

  <!-- 新增 / 编辑车队 -->
  <MyFormDialog ref="formDialogRef" :="formDialogProps" @confirm="onSubmit" />

  <!-- 详情 + 三类绑定 -->
  <el-drawer
    v-model="detailVisible"
    :title="current ? `${current.fleetName} · 车队详情` : '车队详情'"
    size="820px"
  >
    <template v-if="current">
      <el-descriptions :column="2" border size="small">
        <el-descriptions-item label="速记码">{{
          current.shorthandCode || '—'
        }}</el-descriptions-item>
        <el-descriptions-item label="车队名称">{{ current.fleetName }}</el-descriptions-item>
        <el-descriptions-item label="车队长">{{ current.captainName }}</el-descriptions-item>
        <el-descriptions-item label="联系方式">{{ current.captainPhone }}</el-descriptions-item>
        <el-descriptions-item label="身份证号">{{
          current.captainIdCard || '—'
        }}</el-descriptions-item>
        <el-descriptions-item label="负责人">{{ current.managerName || '—' }}</el-descriptions-item>
        <el-descriptions-item label="注册地址" :span="2">{{
          current.registerArea || '—'
        }}</el-descriptions-item>
        <el-descriptions-item label="审核状态">
          <StatusTag :value="current.auditStatus" :options="AUDIT_OPTIONS" />
        </el-descriptions-item>
        <el-descriptions-item label="创建时间">{{ current.createTime }}</el-descriptions-item>
        <el-descriptions-item label="备注" :span="2">{{
          current.remark || '—'
        }}</el-descriptions-item>
      </el-descriptions>

      <el-tabs v-model="activeTab" class="bind-tabs">
        <el-tab-pane :label="`司机绑定 (${bindDrivers.length})`" name="driver">
          <div class="bind-bar">
            <el-select
              v-model="driverToBind"
              filterable
              placeholder="选择司机"
              style="width: 260px"
            >
              <el-option
                v-for="item in availableDrivers"
                :key="item.id"
                :label="`${item.driverName}（${item.telephone}）`"
                :value="item.id"
              />
            </el-select>
            <el-button type="primary" :disabled="!driverToBind" @click="bindDriver"
              >绑定司机</el-button
            >
          </div>
          <el-table :data="bindDrivers" size="small" border>
            <el-table-column prop="driverName" label="司机姓名" min-width="110" />
            <el-table-column prop="telephone" label="手机号" min-width="130" />
            <el-table-column prop="idCardNo" label="身份证号" min-width="180" />
            <el-table-column prop="bindTime" label="绑定时间" min-width="170" />
            <el-table-column label="操作" width="90">
              <template #default="{ row }">
                <el-button link type="danger" @click="unbind('driver', row.id)">解绑</el-button>
              </template>
            </el-table-column>
          </el-table>
        </el-tab-pane>

        <el-tab-pane :label="`车辆绑定 (${bindVehicles.length})`" name="vehicle">
          <div class="bind-bar">
            <el-select
              v-model="vehicleToBind"
              filterable
              placeholder="选择车辆"
              style="width: 260px"
            >
              <el-option
                v-for="item in availableVehicles"
                :key="item.id"
                :label="`${item.vehicleNumber}（${item.driverName || '未指派'}）`"
                :value="item.id"
              />
            </el-select>
            <el-button type="primary" :disabled="!vehicleToBind" @click="bindVehicle"
              >绑定车辆</el-button
            >
          </div>
          <el-table :data="bindVehicles" size="small" border>
            <el-table-column prop="vehicleNumber" label="车牌号" min-width="130" />
            <el-table-column prop="driverName" label="关联司机" min-width="110" />
            <el-table-column prop="bindTime" label="绑定时间" min-width="170" />
            <el-table-column label="操作" width="90">
              <template #default="{ row }">
                <el-button link type="danger" @click="unbind('vehicle', row.id)">解绑</el-button>
              </template>
            </el-table-column>
          </el-table>
        </el-tab-pane>

        <el-tab-pane :label="`银行卡 (${bindBanks.length})`" name="bank">
          <div class="bind-bar">
            <el-button type="primary" :icon="Plus" @click="openBankForm">新增银行卡</el-button>
          </div>
          <el-table :data="bindBanks" size="small" border>
            <el-table-column label="银行" min-width="110">
              <template #default="{ row }">{{ bankTypeText(row.bankType) }}</template>
            </el-table-column>
            <el-table-column prop="accountName" label="开户名" min-width="140" />
            <el-table-column prop="bankAccount" label="银行账号" min-width="200" />
            <el-table-column prop="bankBranchName" label="支行名称" min-width="200" />
            <el-table-column label="默认" width="70">
              <template #default="{ row }">
                <el-tag v-if="row.defaultFlag === 1" size="small" type="success">默认</el-tag>
                <span v-else>—</span>
              </template>
            </el-table-column>
            <el-table-column label="操作" width="120">
              <template #default="{ row }">
                <el-button
                  v-if="row.defaultFlag !== 1"
                  link
                  type="primary"
                  @click="setDefaultBank(row.id)"
                >
                  设为默认
                </el-button>
                <el-button link type="danger" @click="unbind('bank', row.id)">删除</el-button>
              </template>
            </el-table-column>
          </el-table>
        </el-tab-pane>
      </el-tabs>
    </template>

    <template #footer>
      <el-button @click="detailVisible = false">关闭</el-button>
      <el-button v-if="current" type="primary" @click="openEdit(current)">编辑车队</el-button>
    </template>
  </el-drawer>

  <!-- 新增银行卡 -->
  <MyFormDialog ref="bankDialogRef" :="bankDialogProps" @confirm="saveBank" />
</template>

<script setup lang="ts">
import { computed, reactive, ref } from 'vue'
import { ElMessage, ElMessageBox } from 'element-plus'
import { Plus } from '@element-plus/icons-vue'
import ListPage from '@/components/listpage/ListPage.vue'
import StatusTag from '@/components/listpage/StatusTag.vue'
import MyFormDialog from '@/components/mydialog/MyFormDialog.vue'
import type { MyFormDialogProps } from '@/components/mydialog/type'
import type { ListColumn, ListQuery } from '@/components/listpage/type'
import type { MyFormItemAttr } from '@/components/myform/type'
import { useUserStore } from '@/stores/user'
import { createNo, nowText, slicePage } from '@/utils/local-store'
import {
  AUDIT_OPTIONS,
  AUDIT_TABS,
  driverTable,
  vehicleTable
} from '@/views/business/entity-configs'
import {
  AFFAIRS_REAL_API,
  addFleetDrivers,
  addFleetVehicles,
  deleteFleets,
  getFleetDetail,
  listDrivers,
  listFleetDrivers,
  listFleetVehicles,
  listFleets,
  listVehicles,
  removeFleetDriver,
  removeFleetVehicles,
  saveFleet
} from '@/apis/affairs'
import {
  BANK_TYPE_OPTIONS,
  bankTypeText,
  fleetBankTable,
  fleetDriverTable,
  fleetTable,
  fleetVehicleTable,
  type FleetDriverRow,
  type FleetRow,
  type FleetVehicleRow
} from './fleet-data'

/**
 * 车队管理
 *
 * 列表 + 新增/编辑（车队基础信息）+ 详情抽屉里的三类绑定：
 * 司机绑定、车辆绑定、银行卡（可设默认）。
 * 配置驱动的那 20 个基础资料页由 `views/business/EntityListPage.vue` 承载，
 * 车队因为多出绑定关系，单独实现。
 */

type Row = Record<string, any>
const REAL_AFFAIRS = AFFAIRS_REAL_API

const user = useUserStore()

/** 列表实例 */
const listRef = ref<{ refresh: () => Promise<void> }>()
const formDialogRef = ref<{ open: (data?: Row) => Promise<void>; done: () => void }>()
const bankDialogRef = ref<{ open: (data?: Row) => Promise<void>; done: () => void }>()

const editingId = ref('')
const current = ref<FleetRow>()
const detailVisible = ref(false)
const activeTab = ref('driver')
const remoteDrivers = ref<FleetDriverRow[]>([])
const remoteVehicles = ref<FleetVehicleRow[]>([])
const driverChoices = ref<Row[]>([])
const vehicleChoices = ref<Row[]>([])

/** 搜索字段 */
const fields: MyFormItemAttr[] = [
  {
    type: 'input',
    prop: 'keyword',
    label: '关键字',
    fprops: { placeholder: '车队名称 / 车队长 / 速记码', clearable: true }
  }
]
const defaults = () => ({ keyword: '' })

/** 表格列 */
const columns: ListColumn[] = [
  { prop: 'fleetName', label: '车队名称', 'min-width': 160, fixed: 'left' },
  { prop: 'shorthandCode', label: '速记码', width: '100' },
  { prop: 'captainName', label: '车队长', width: '110' },
  { prop: 'captainPhone', label: '联系方式', 'min-width': 130 },
  { prop: 'managerName', label: '负责人', width: '110' },
  { prop: 'registerArea', label: '注册地址', 'min-width': 180 },
  { prop: 'counts', label: '绑定', width: '160' },
  { prop: 'auditStatus', label: '审核状态', width: '110' },
  { prop: 'createUserName', label: '创建人', width: '110' },
  { prop: 'createTime', label: '创建时间', 'min-width': 170 },
  { prop: '__ops__', label: '操作', width: '190', fixed: 'right' }
]

/* ---------------------------- 车队表单 ---------------------------- */

const formDialogProps = reactive<MyFormDialogProps<Row>>({
  title: '新增车队',
  width: '720px',
  columns: 2,
  submitText: '保存',
  data: {},
  formattr: { 'label-width': '100px' },
  formitemdata: [],
  rules: {}
})

const fleetFormItems: MyFormItemAttr[] = [
  { type: 'input', prop: 'shorthandCode', label: '速记码', fprops: { placeholder: '如 HYSD' } },
  {
    type: 'input',
    prop: 'fleetName',
    label: '车队名称',
    required: true,
    fprops: { placeholder: '请输入车队名称' }
  },
  {
    type: 'input',
    prop: 'captainName',
    label: '车队长',
    required: true,
    fprops: { placeholder: '请输入车队长姓名' }
  },
  {
    type: 'input',
    prop: 'captainPhone',
    label: '联系方式',
    required: true,
    fprops: { placeholder: '请输入手机号', maxlength: 11 }
  },
  {
    type: 'input',
    prop: 'captainIdCard',
    label: '身份证号',
    fprops: { placeholder: '请输入身份证号' }
  },
  { type: 'input', prop: 'managerName', label: '负责人', fprops: { placeholder: '请输入负责人' } },
  {
    type: 'input',
    prop: 'registerArea',
    label: '注册地址',
    fprops: { placeholder: '如 浙江省杭州市余杭区' }
  },
  { type: 'textarea', prop: 'remark', label: '备注', fprops: { rows: 2 } }
]

const fleetRules = {
  fleetName: [{ required: true, message: '请输入车队名称', trigger: 'blur' }],
  captainName: [{ required: true, message: '请输入车队长姓名', trigger: 'blur' }],
  captainPhone: [{ required: true, message: '请输入联系方式', trigger: 'blur' }]
}

/* ---------------------------- 列表 ---------------------------- */

function driverCount(fleetId: string) {
  if (REAL_AFFAIRS) {
    return current.value?.id === fleetId ? remoteDrivers.value.length : '—'
  }
  return fleetDriverTable.all().filter((item) => item.fleetId === fleetId).length
}
function vehicleCount(fleetId: string) {
  if (REAL_AFFAIRS) {
    return current.value?.id === fleetId ? remoteVehicles.value.length : '—'
  }
  return fleetVehicleTable.all().filter((item) => item.fleetId === fleetId).length
}

/** 列表加载 */
const load = async (query: ListQuery<Row>) => {
  if (REAL_AFFAIRS) {
    const page = await listFleets({
      pageIndex: query.pageIndex ?? 1,
      pageSize: query.pageSize ?? 10,
      keyword: String(query.filters.keyword ?? '').trim() || undefined,
      auditStatus: query.status === 'all' ? undefined : query.status
    })
    return { rows: page.rows as FleetRow[], total: page.total }
  }
  const keyword = String(query.filters.keyword ?? '')
    .trim()
    .toLowerCase()
  const rows = fleetTable
    .all()
    .map((row) => ({ ...row, createUserName: row.createUserName ?? '零运' }))
    .filter((row) => {
      if (query.status && query.status !== 'all' && row.auditStatus !== query.status) return false
      if (!keyword) return true
      return [row.fleetName, row.captainName, row.shorthandCode, row.captainPhone].some((value) =>
        String(value ?? '')
          .toLowerCase()
          .includes(keyword)
      )
    })
    .sort((a, b) => String(b.createTime).localeCompare(String(a.createTime)))
  return slicePage(rows, query.pageIndex, query.pageSize)
}

/* ---------------------------- 增删改 ---------------------------- */

function openCreate() {
  editingId.value = ''
  formDialogProps.title = '新增车队'
  formDialogProps.formitemdata = fleetFormItems
  formDialogProps.rules = fleetRules
  formDialogRef.value?.open({
    shorthandCode: '',
    fleetName: '',
    captainName: '',
    captainPhone: '',
    captainIdCard: '',
    managerName: '',
    registerArea: '',
    remark: ''
  })
}

function openEdit(row: FleetRow) {
  editingId.value = row.id
  formDialogProps.title = '编辑车队'
  formDialogProps.formitemdata = fleetFormItems
  formDialogProps.rules = fleetRules
  formDialogRef.value?.open({ ...row })
}

async function onSubmit(data: Row) {
  formDialogProps.loading = true
  try {
    if (REAL_AFFAIRS) {
      await saveFleet(data, editingId.value || undefined)
      ElMessage.success(editingId.value ? '修改成功' : '新增成功，等待审核')
      formDialogRef.value?.done()
      await listRef.value?.refresh()
      return
    }
    if (editingId.value) {
      const currentRow = fleetTable.all().find((row) => row.id === editingId.value)
      if (!currentRow) throw new Error('车队不存在或已被删除')
      fleetTable.update({ ...currentRow, ...(data as Partial<FleetRow>), id: currentRow.id }, 'id')
    } else {
      fleetTable.insert({
        ...(data as Omit<FleetRow, 'id' | 'auditStatus' | 'createTime'>),
        id: createNo('FT'),
        auditStatus: 1,
        createTime: nowText()
      })
    }
    ElMessage.success(editingId.value ? '修改成功' : '新增成功，等待审核')
    formDialogRef.value?.done()
    await listRef.value?.refresh()
  } catch (error) {
    ElMessage.error(error instanceof Error ? error.message : '保存失败')
  } finally {
    formDialogProps.loading = false
  }
}

async function removeFleets(ids: string[]) {
  if (!ids.length) return
  try {
    await ElMessageBox.confirm(
      `删除车队会同时解除其下的司机/车辆/银行卡绑定（共 ${ids.length} 个车队），确认继续？`,
      '提示',
      { confirmButtonText: '确认删除', cancelButtonText: '取消', type: 'warning' }
    )
  } catch {
    return
  }
  // 删除失败在这里消化，别让异常冒到根 ErrorBoundary（否则整页变「页面出错了」）
  try {
    if (REAL_AFFAIRS) {
      await deleteFleets(ids)
    } else {
      const set = new Set(ids)
      fleetTable.remove(ids, 'id')
      fleetDriverTable.replace(fleetDriverTable.all().filter((row) => !set.has(row.fleetId)))
      fleetVehicleTable.replace(fleetVehicleTable.all().filter((row) => !set.has(row.fleetId)))
      fleetBankTable.replace(fleetBankTable.all().filter((row) => !set.has(row.fleetId)))
    }
  } catch (error) {
    const cause = error as { data?: { message?: string }; message?: string } | undefined
    ElMessage.error(cause?.data?.message || cause?.message || '删除车队失败')
    return
  }
  ElMessage.success('删除成功')
  await listRef.value?.refresh()
}

/* ---------------------------- 详情与绑定 ---------------------------- */

const bindDrivers = computed(() =>
  REAL_AFFAIRS
    ? remoteDrivers.value
    : current.value
      ? fleetDriverTable.all().filter((row) => row.fleetId === current.value!.id)
      : []
)
const bindVehicles = computed(() =>
  REAL_AFFAIRS
    ? remoteVehicles.value
    : current.value
      ? fleetVehicleTable.all().filter((row) => row.fleetId === current.value!.id)
      : []
)
const bindBanks = computed(() =>
  current.value ? fleetBankTable.all().filter((row) => row.fleetId === current.value!.id) : []
)

/** 可选司机：排除已绑定当前车队的 */
const availableDrivers = computed(() => {
  const bound = new Set(bindDrivers.value.map((row) => row.driverId))
  return (REAL_AFFAIRS ? driverChoices.value : driverTable.all()).filter(
    (row) => !bound.has(String(row.driverId ?? row.id))
  )
})

/** 可选车辆：排除已绑定当前车队的 */
const availableVehicles = computed(() => {
  const bound = new Set(bindVehicles.value.map((row) => String(row.vehicleId ?? row.vehicleNumber)))
  return (REAL_AFFAIRS ? vehicleChoices.value : vehicleTable.all()).filter(
    (row) => !bound.has(String(row.vehicleId ?? row.id))
  )
})

const driverToBind = ref('')
const vehicleToBind = ref('')

async function openDetail(row: FleetRow) {
  current.value = { ...row }
  activeTab.value = 'driver'
  driverToBind.value = ''
  vehicleToBind.value = ''
  detailVisible.value = true
  if (!REAL_AFFAIRS) return
  try {
    const [detail, drivers, vehicles, driverOptions, vehicleOptions] = await Promise.all([
      getFleetDetail(row.id),
      listFleetDrivers(row.id),
      listFleetVehicles(row.id),
      listDrivers({ pageIndex: 1, pageSize: 200, auditStatus: 2 }),
      listVehicles({ pageIndex: 1, pageSize: 200, enterpriseIdList: [], vehicleType: '' })
    ])
    current.value = { ...current.value, ...(detail as FleetRow), id: row.id }
    remoteDrivers.value = drivers.rows as FleetDriverRow[]
    remoteVehicles.value = vehicles.rows as FleetVehicleRow[]
    driverChoices.value = driverOptions.rows
    vehicleChoices.value = vehicleOptions.rows
  } catch (error) {
    ElMessage.error(error instanceof Error ? error.message : '车队详情加载失败')
  }
}

async function bindDriver() {
  if (!current.value || !driverToBind.value) return
  if (REAL_AFFAIRS) {
    try {
      await addFleetDrivers(current.value.id, [driverToBind.value])
      remoteDrivers.value = (await listFleetDrivers(current.value.id)).rows as FleetDriverRow[]
      driverToBind.value = ''
      ElMessage.success('绑定成功')
    } catch (error) {
      ElMessage.error(error instanceof Error ? error.message : '绑定失败')
    }
    return
  }
  const target = driverTable.all().find((row) => String(row.id) === driverToBind.value)
  if (!target) return
  fleetDriverTable.insert({
    id: createNo('FD'),
    fleetId: current.value.id,
    driverId: String(target.id),
    driverName: String(target.driverName ?? ''),
    telephone: String(target.telephone ?? ''),
    idCardNo: String(target.idCardNo ?? ''),
    bindTime: nowText()
  })
  driverToBind.value = ''
  ElMessage.success('绑定成功')
}

async function bindVehicle() {
  if (!current.value || !vehicleToBind.value) return
  if (REAL_AFFAIRS) {
    try {
      await addFleetVehicles(current.value.id, [vehicleToBind.value])
      remoteVehicles.value = (await listFleetVehicles(current.value.id)).rows as FleetVehicleRow[]
      vehicleToBind.value = ''
      ElMessage.success('绑定成功')
    } catch (error) {
      ElMessage.error(error instanceof Error ? error.message : '绑定失败')
    }
    return
  }
  const target = vehicleTable.all().find((row) => String(row.id) === vehicleToBind.value)
  if (!target) return
  fleetVehicleTable.insert({
    id: createNo('FV'),
    fleetId: current.value.id,
    vehicleNumber: String(target.vehicleNumber ?? ''),
    driverName: String(target.driverName ?? ''),
    bindTime: nowText()
  })
  vehicleToBind.value = ''
  ElMessage.success('绑定成功')
}

async function unbind(type: 'driver' | 'vehicle' | 'bank', id: string) {
  if (REAL_AFFAIRS && current.value && type === 'driver') {
    try {
      await removeFleetDriver(id)
      remoteDrivers.value = (await listFleetDrivers(current.value.id)).rows as FleetDriverRow[]
      ElMessage.success('已解除绑定')
    } catch (error) {
      ElMessage.error(error instanceof Error ? error.message : '解绑失败')
    }
    return
  }
  if (REAL_AFFAIRS && current.value && type === 'vehicle') {
    const target = remoteVehicles.value.find((row) => row.id === id)
    try {
      if (!target?.vehicleId) throw new Error('车辆绑定信息不完整')
      await removeFleetVehicles(current.value.id, [target.vehicleId])
      remoteVehicles.value = (await listFleetVehicles(current.value.id)).rows as FleetVehicleRow[]
      ElMessage.success('已解除绑定')
    } catch (error) {
      ElMessage.error(error instanceof Error ? error.message : '解绑失败')
    }
    return
  }
  if (type === 'driver') fleetDriverTable.remove([id], 'id')
  if (type === 'vehicle') fleetVehicleTable.remove([id], 'id')
  if (type === 'bank') {
    const target = fleetBankTable.all().find((row) => row.id === id)
    fleetBankTable.remove([id], 'id')
    // 删掉默认卡后，把剩下的第一张补成默认，避免出现「没有默认卡」
    if (target?.defaultFlag === 1) {
      const rest = fleetBankTable.all().filter((row) => row.fleetId === target.fleetId)
      const first = rest[0]
      if (first) fleetBankTable.update({ ...first, defaultFlag: 1 }, 'id')
    }
  }
  ElMessage.success('已解除绑定')
}

function setDefaultBank(id: string) {
  const target = fleetBankTable.all().find((row) => row.id === id)
  if (!target) return
  fleetBankTable.replace(
    fleetBankTable
      .all()
      .map((row) =>
        row.fleetId === target.fleetId ? { ...row, defaultFlag: row.id === id ? 1 : 0 } : row
      )
  )
  ElMessage.success('已设为默认')
}

/* ---------------------------- 银行卡表单 ---------------------------- */

const bankDialogProps = reactive<MyFormDialogProps<Row>>({
  title: '新增银行卡',
  width: '620px',
  columns: 2,
  submitText: '保存',
  data: {},
  formattr: { 'label-width': '100px' },
  formitemdata: [],
  rules: {}
})

const bankFormItems: MyFormItemAttr[] = [
  {
    type: 'select',
    prop: 'bankType',
    label: '银行类型',
    required: true,
    fprops: { options: BANK_TYPE_OPTIONS }
  },
  {
    type: 'input',
    prop: 'accountName',
    label: '开户名',
    required: true,
    fprops: { placeholder: '请输入开户名' }
  },
  {
    type: 'input',
    prop: 'bankAccount',
    label: '银行账号',
    required: true,
    fprops: { placeholder: '请输入银行账号', maxlength: 32 }
  },
  {
    type: 'input',
    prop: 'bankBranchName',
    label: '支行名称',
    fprops: { placeholder: '请输入支行名称' },
    span: 2
  }
]

const bankRules = {
  bankType: [{ required: true, message: '请选择银行类型', trigger: 'change' }],
  accountName: [{ required: true, message: '请输入开户名', trigger: 'blur' }],
  bankAccount: [{ required: true, message: '请输入银行账号', trigger: 'blur' }]
}

function openBankForm() {
  bankDialogProps.title = '新增银行卡'
  bankDialogProps.formitemdata = bankFormItems
  bankDialogProps.rules = bankRules
  bankDialogRef.value?.open({
    bankType: 1,
    accountName: current.value?.fleetName ?? '',
    bankAccount: '',
    bankBranchName: ''
  })
}

async function saveBank(data: Row) {
  if (!current.value) return
  bankDialogProps.loading = true
  try {
    const exist = bindBanks.value
    fleetBankTable.insert({
      id: createNo('FB'),
      fleetId: current.value.id,
      bankType: Number(data.bankType ?? 1),
      accountName: String(data.accountName ?? ''),
      bankAccount: String(data.bankAccount ?? ''),
      bankBranchName: String(data.bankBranchName ?? ''),
      defaultFlag: exist.length ? 0 : 1,
      bindTime: nowText()
    })
    ElMessage.success('保存成功')
    bankDialogRef.value?.done()
  } catch (error) {
    ElMessage.error(error instanceof Error ? error.message : '保存失败')
  } finally {
    bankDialogProps.loading = false
  }
}
</script>

<style scoped>
.row-actions {
  display: inline-flex;
  gap: 4px;
}
.counts {
  display: inline-flex;
  gap: 6px;
}
.bind-tabs {
  margin-top: 16px;
}
.bind-bar {
  display: flex;
  gap: 12px;
  margin-bottom: 12px;
}
</style>
