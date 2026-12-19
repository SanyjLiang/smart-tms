<template>
  <ListPage
    ref="list"
    title="运输路线"
    table-id="transport-routes"
    row-key="transportRouteId"
    :user-id="user.user?.id"
    :columns="columns"
    :fields="fields"
    :defaults="defaults"
    :load="load"
  >
    <template #actions>
      <el-button type="primary" :loading="opening" @click="open()">新增路线</el-button>
    </template>
    <template #cell="{ row, column }">
      <template v-if="column.prop === 'transportRouteType'">
        {{
          TRANSPORT_TYPE_OPTIONS.find(({ value }) => value === Number(row.transportRouteType))
            ?.label ?? '—'
        }}
      </template>
      <el-tag
        v-else-if="column.prop === 'disabledFlag'"
        :type="row.disabledFlag ? 'info' : 'success'"
      >
        {{ row.disabledFlag ? '已禁用' : '已启用' }}
      </el-tag>
      <template v-else-if="column.prop === 'actions'">
        <el-button link type="primary" :disabled="opening" @click="open(row.transportRouteId, true)"
          >详情</el-button
        >
        <el-button link type="primary" :disabled="opening" @click="open(row.transportRouteId)"
          >编辑</el-button
        >
      </template>
      <template v-else>{{ row[column.prop] ?? '—' }}</template>
    </template>
  </ListPage>

  <TransportRouteDialog
    v-if="editor"
    :key="editorKey"
    :initial="editor"
    :read-only="readOnly"
    @close="editor = undefined"
    @saved="onSaved"
  />
</template>

<script setup lang="ts">
import { ref } from 'vue'
import { ElMessage } from 'element-plus'
import ListPage from '@/components/listpage/ListPage.vue'
import type { ListColumn, ListQuery } from '@/components/listpage/type'
import type { MyFormItemAttr } from '@/components/myform/type'
import { TRANSPORT_TYPE, TRANSPORT_TYPE_OPTIONS } from '@/apis/order/constants'
import {
  loadRoute,
  queryRoutes,
  type RouteDetail,
  type RouteForm,
  type RouteFilters
} from '@/apis/transport-management'
import { useUserStore } from '@/stores/user'
import TransportRouteDialog from './TransportRouteDialog.vue'

type Filters = Omit<RouteFilters, 'createTimeStart' | 'createTimeEnd' | 'disabledFlag'> & {
  dates?: [string, string]
  enabled?: number
}

const user = useUserStore()
const list = ref<{ refresh: () => Promise<void> }>()
const editor = ref<RouteForm & { transportRouteId?: RouteDetail['transportRouteId'] }>()
const editorKey = ref(0)
const opening = ref(false)
const readOnly = ref(false)
const defaults = (): Filters => ({})
const fields: MyFormItemAttr[] = [
  {
    prop: 'keyword',
    label: '关键字',
    type: 'input',
    fprops: { clearable: true, placeholder: '路线名称或创建人' }
  },
  {
    prop: 'routeType',
    label: '运输类型',
    type: 'select',
    fprops: { options: TRANSPORT_TYPE_OPTIONS, clearable: true }
  },
  {
    prop: 'enabled',
    label: '状态',
    type: 'select',
    fprops: {
      options: [
        { value: 1, label: '已启用' },
        { value: 0, label: '已禁用' }
      ],
      clearable: true
    }
  },
  {
    prop: 'dates',
    label: '创建时间',
    type: 'date',
    fprops: { type: 'daterange', 'value-format': 'YYYY-MM-DD' }
  }
]
const columns: ListColumn[] = [
  { prop: 'transportRouteName', label: '路线名称', 'min-width': 150 },
  { prop: 'transportRouteType', label: '运输类型', width: '120' },
  { prop: 'pickupAddress', label: '提箱地点', 'min-width': 160, 'show-overflow-tooltip': true },
  { prop: 'loadingAddress', label: '装货地点', 'min-width': 160, 'show-overflow-tooltip': true },
  { prop: 'unloadingAddress', label: '卸货地点', 'min-width': 160, 'show-overflow-tooltip': true },
  { prop: 'returnAddress', label: '还箱地点', 'min-width': 160, 'show-overflow-tooltip': true },
  { prop: 'mileage', label: '里程（km）', width: '110' },
  { prop: 'disabledFlag', label: '状态', width: '90' },
  { prop: 'createUserName', label: '创建人', width: '110' },
  { prop: 'createTime', label: '创建时间', width: '180' },
  { prop: 'actions', label: '操作', width: '125', fixed: 'right' }
]

function load({ filters, pageIndex = 1, pageSize = 10 }: ListQuery<Filters>) {
  return queryRoutes({
    pageIndex,
    pageSize,
    keyword: filters.keyword?.trim() || undefined,
    routeType: filters.routeType || undefined,
    disabledFlag: typeof filters.enabled === 'number' ? filters.enabled === 0 : undefined,
    createTimeStart: filters.dates?.[0],
    createTimeEnd: filters.dates?.[1]
  })
}

async function open(id?: RouteDetail['transportRouteId'], view = false) {
  if (opening.value) return
  opening.value = true
  try {
    editor.value =
      id === undefined
        ? {
            transportRouteName: '',
            transportRouteType: TRANSPORT_TYPE.GENERAL,
            disabledFlag: false,
            pathList: [{ type: 2 }, { type: 3 }]
          }
        : await loadRoute(id)
    if (!editor.value) throw new Error('未找到该运输路线')
    readOnly.value = view
    editorKey.value++
  } catch (error) {
    ElMessage.error((error as Error).message)
  } finally {
    opening.value = false
  }
}

function onSaved() {
  editor.value = undefined
  void list.value?.refresh()
}
</script>
