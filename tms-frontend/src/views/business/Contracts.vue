<template>
  <ListPage
    ref="list"
    title="合同管理"
    table-id="contracts"
    row-key="contractId"
    :user-id="user.user?.id"
    :columns="columns"
    :fields="fields"
    :defaults="defaults"
    :load="load"
  >
    <template #actions>
      <el-button type="primary" @click="openEditor()">新建合同</el-button>
    </template>
    <template #cell="{ row, column }">
      <StatusTag v-if="column.prop === 'status'" :value="row.status" :options="statuses" />
      <template v-else-if="column.prop === 'signType'">{{
        text(signTypes, row.signType)
      }}</template>
      <template v-else-if="column.prop === 'signerType'">{{
        text(signerTypes, row.signerType)
      }}</template>
      <template v-else-if="column.prop === 'actions'">
        <el-button link type="primary" @click="detail = row as ContractRow">详情</el-button>
        <el-button
          v-if="Number(row.status) !== 2"
          link
          type="primary"
          :disabled="revoking !== undefined"
          @click="openEditor(row as ContractRow)"
          >编辑</el-button
        >
        <el-button
          v-if="row.contractFile?.length"
          link
          type="primary"
          :disabled="downloading !== undefined"
          @click="download(row as ContractRow)"
          >下载</el-button
        >
        <el-button
          v-if="Number(row.status) === 0"
          link
          type="danger"
          :disabled="revoking !== undefined"
          @click="revoke(row as ContractRow)"
          >作废</el-button
        >
      </template>
      <template v-else>{{ row[column.prop] ?? '—' }}</template>
    </template>
  </ListPage>

  <el-drawer
    :model-value="Boolean(detail)"
    title="合同详情"
    size="min(620px, 95vw)"
    @close="detail = undefined"
  >
    <el-descriptions v-if="detail" :column="1" border>
      <el-descriptions-item
        v-for="column in detailColumns"
        :key="column.prop"
        :label="column.label"
      >
        <template v-if="column.prop === 'status'">{{ text(statuses, detail.status) }}</template>
        <template v-else-if="column.prop === 'signType'">{{
          text(signTypes, detail.signType)
        }}</template>
        <template v-else-if="column.prop === 'signerType'">{{
          text(signerTypes, detail.signerType)
        }}</template>
        <template v-else>{{ detail[column.prop as keyof ContractRow] ?? '—' }}</template>
      </el-descriptions-item>
      <el-descriptions-item label="合同附件">
        <el-button
          v-if="detail.contractFile?.length"
          link
          type="primary"
          :loading="downloading === detail.contractId"
          @click="download(detail)"
          >{{ detail.contractFile[0]?.fileName || '下载附件' }}</el-button
        >
        <span v-else>—</span>
      </el-descriptions-item>
    </el-descriptions>
  </el-drawer>

  <ContractDialog
    v-if="showEditor"
    :row="editing"
    :types="types"
    @close="showEditor = false"
    @saved="onSaved"
  />
</template>

<script setup lang="ts">
import { computed, onMounted, ref } from 'vue'
import { ElMessage, ElMessageBox } from 'element-plus'
import ListPage from '@/components/listpage/ListPage.vue'
import StatusTag from '@/components/listpage/StatusTag.vue'
import type { ListColumn, ListQuery, StatusOption } from '@/components/listpage/type'
import type { MyFormItemAttr } from '@/components/myform/type'
import {
  contractTypes,
  downloadContract,
  queryContracts,
  revokeContract,
  type ContractFilters,
  type ContractRow
} from '@/apis/transport-management/contract'
import { useUserStore } from '@/stores/user'
import ContractDialog from './ContractDialog.vue'

const user = useUserStore()
const list = ref<{ refresh: () => Promise<void> }>()
const detail = ref<ContractRow>()
const editing = ref<ContractRow>()
const showEditor = ref(false)
const downloading = ref<ContractRow['contractId']>()
const revoking = ref<ContractRow['contractId']>()
const types = ref<Awaited<ReturnType<typeof contractTypes>>>([])
const defaults = (): ContractFilters => ({})
const signTypes = [
  { value: 1, label: '线上签约' },
  { value: 2, label: '线下签约' }
]
const signerTypes = [
  { value: 1, label: '司机' },
  { value: 2, label: '车队' },
  { value: 3, label: '货主' }
]
const statuses: StatusOption[] = [
  { value: 0, label: '待签署', color: '#9a5c0e' },
  { value: 1, label: '已签署', color: '#277749' },
  { value: 2, label: '已作废', color: '#72757c' }
]
const fields = computed<MyFormItemAttr[]>(() => [
  {
    prop: 'keywords',
    label: '关键字',
    type: 'input',
    fprops: { clearable: true, placeholder: '合同编号、名称或订单号' }
  },
  {
    prop: 'status',
    label: '合同状态',
    type: 'select',
    fprops: { options: statuses, clearable: true }
  },
  {
    prop: 'contractType',
    label: '合同类型',
    type: 'select',
    fprops: { options: types.value, clearable: true }
  },
  {
    prop: 'createTime',
    label: '创建时间',
    type: 'date',
    fprops: { type: 'daterange', 'value-format': 'YYYY-MM-DD' }
  }
])
const columns: ListColumn[] = [
  { prop: 'contractCode', label: '合同编号', 'min-width': 135 },
  { prop: 'contractName', label: '合同名称', 'min-width': 150, 'show-overflow-tooltip': true },
  { prop: 'signType', label: '合同形式', width: '100' },
  { prop: 'signerType', label: '签署人类型', width: '110' },
  { prop: 'contractTypeName', label: '合同类型', 'min-width': 130 },
  { prop: 'responsibleUserName', label: '负责人', width: '110' },
  { prop: 'orderNo', label: '关联订单', 'min-width': 145 },
  { prop: 'waybillNumber', label: '关联运单', 'min-width': 145 },
  { prop: 'expirationDate', label: '有效期', width: '120' },
  { prop: 'status', label: '合同状态', width: '105' },
  { prop: 'createUserName', label: '创建人', width: '110' },
  { prop: 'createTime', label: '创建时间', width: '180' },
  { prop: 'actions', label: '操作', width: '210', fixed: 'right' }
]
const detailColumns = [
  ...columns.filter(({ prop }) => prop !== 'actions'),
  { prop: 'remark', label: '备注' }
]

function text(options: StatusOption[], value: unknown) {
  return options.find((item) => item.value === Number(value))?.label ?? (value || '—')
}

function load({ filters, pageIndex = 1, pageSize = 10 }: ListQuery<ContractFilters>) {
  return queryContracts({
    pageIndex,
    pageSize,
    keywords: filters.keywords?.trim() || undefined,
    status: typeof filters.status === 'number' ? filters.status : undefined,
    contractType: filters.contractType || undefined,
    createTime: filters.createTime?.length === 2 ? filters.createTime : undefined
  })
}

onMounted(async () => {
  try {
    types.value = await contractTypes()
  } catch (error) {
    ElMessage.error((error as Error).message)
  }
})

function openEditor(row?: ContractRow) {
  editing.value = row
  showEditor.value = true
}

function onSaved() {
  showEditor.value = false
  void list.value?.refresh()
}

async function download(row: ContractRow) {
  if (downloading.value !== undefined) return
  downloading.value = row.contractId
  try {
    await downloadContract(row)
  } catch (error) {
    ElMessage.error((error as Error).message)
  } finally {
    downloading.value = undefined
  }
}

async function revoke(row: ContractRow) {
  if (revoking.value !== undefined) return
  revoking.value = row.contractId
  try {
    await ElMessageBox.confirm(`确定作废合同「${row.contractName}」？`, '作废合同', {
      type: 'warning'
    })
    await revokeContract(row.contractId)
    ElMessage.success('合同已作废')
    void list.value?.refresh()
  } catch (error) {
    if (error !== 'cancel' && error !== 'close') ElMessage.error((error as Error).message)
  } finally {
    revoking.value = undefined
  }
}
</script>
