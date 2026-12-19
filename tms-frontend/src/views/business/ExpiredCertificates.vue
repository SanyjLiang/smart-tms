<template>
  <ListPage
    title="到期证件"
    table-id="expired-certificates"
    row-key="id"
    :user-id="user.user?.id"
    :columns="columns"
    :fields="fields"
    :defaults="defaults"
    :load="load"
  >
    <template #actions>
      <el-button type="primary" :loading="loadingSettings" @click="openSettings"
        >提醒设置</el-button
      >
    </template>
    <template #cell="{ row, column }">
      <template v-if="column.prop === 'moduleType'">{{ label(modules, row.moduleType) }}</template>
      <template v-else-if="column.prop === 'type'">{{ label(certificates, row.type) }}</template>
      <StatusTag v-else-if="column.prop === 'status'" :value="row.status" :options="statuses" />
      <template v-else>{{ row[column.prop] ?? '—' }}</template>
    </template>
  </ListPage>

  <el-dialog
    v-model="showSettings"
    title="证件到期提醒设置"
    width="min(550px, 95vw)"
    :close-on-click-modal="false"
    :close-on-press-escape="!saving"
    :show-close="!saving"
  >
    <el-form label-width="160px" :disabled="saving" @submit.prevent>
      <el-form-item
        v-for="item in settings"
        :key="item.type"
        :label="label(certificates, item.type)"
      >
        <el-input-number v-model="item.days" :min="0" :max="365" :precision="0" />
        <span class="unit">天</span>
      </el-form-item>
    </el-form>
    <template #footer>
      <el-button :disabled="saving" @click="showSettings = false">取消</el-button>
      <el-button type="primary" :loading="saving" @click="save">保存提醒设置</el-button>
    </template>
  </el-dialog>
</template>

<script setup lang="ts">
import { ref } from 'vue'
import { ElMessage } from 'element-plus'
import ListPage from '@/components/listpage/ListPage.vue'
import StatusTag from '@/components/listpage/StatusTag.vue'
import type { ListColumn, ListQuery, StatusOption } from '@/components/listpage/type'
import type { MyFormItemAttr } from '@/components/myform/type'
import {
  loadReminders,
  queryCertificates,
  saveReminders,
  type CertificateFilters
} from '@/apis/transport-management'
import { useUserStore } from '@/stores/user'

type Filters = Omit<CertificateFilters, 'startDate' | 'endDate'> & { dates?: [string, string] }
const user = useUserStore()
const loadingSettings = ref(false)
const showSettings = ref(false)
const saving = ref(false)
const settings = ref<{ type: number; days: number | undefined }[]>([])
const defaults = (): Filters => ({})
const modules = ['司机', '货主', '车辆', '挂车'].map((label, index) => ({
  value: index + 1,
  label
}))
const certificates = [
  '身份证',
  '驾驶证',
  '车辆行驶证',
  '从业资格证',
  '挂车行驶证',
  '货主合同',
  '司机合同',
  '商业险',
  '交强险',
  '道路运输许可证',
  '挂靠企业道运证'
].map((label, index) => ({ value: index + 1, label }))
const statuses: StatusOption[] = [
  { value: 0, label: '已到期', color: '#c93535' },
  ...[3, 7, 15, 30].map((value) => ({ value, label: `${value}天内到期`, color: '#9a5c0e' })),
  { value: 99, label: '未到期', color: '#277749' }
]
const fields: MyFormItemAttr[] = [
  {
    prop: 'searchWord',
    label: '关键字',
    type: 'input',
    fprops: { clearable: true, maxlength: 50, placeholder: '业务名称或备注' }
  },
  {
    prop: 'moduleType',
    label: '所属模块',
    type: 'select',
    fprops: { options: modules, clearable: true }
  },
  {
    prop: 'type',
    label: '证件类型',
    type: 'select',
    fprops: { options: certificates, clearable: true }
  },
  {
    prop: 'status',
    label: '到期状态',
    type: 'select',
    fprops: { options: statuses, clearable: true }
  },
  {
    prop: 'dates',
    label: '到期时间',
    type: 'date',
    fprops: { type: 'daterange', 'value-format': 'YYYY-MM-DD' }
  }
]
const columns: ListColumn[] = [
  { prop: 'moduleType', label: '所属模块', width: '110' },
  { prop: 'moduleName', label: '业务名称', 'min-width': 150 },
  { prop: 'type', label: '证件类型', 'min-width': 150 },
  { prop: 'status', label: '到期状态', width: '120' },
  { prop: 'expiredTime', label: '到期日期', width: '125' },
  { prop: 'remark', label: '备注', 'min-width': 180, 'show-overflow-tooltip': true },
  { prop: 'createTime', label: '创建时间', width: '175' },
  { prop: 'updateTime', label: '更新时间', width: '175' }
]

function label(options: StatusOption[], value: number) {
  return options.find((item) => item.value === Number(value))?.label ?? '—'
}

function load({ filters, pageIndex = 1, pageSize = 10 }: ListQuery<Filters>) {
  return queryCertificates({
    pageIndex,
    pageSize,
    searchWord: filters.searchWord?.trim() || undefined,
    moduleType: filters.moduleType || undefined,
    type: filters.type || undefined,
    status: typeof filters.status === 'number' ? filters.status : undefined,
    startDate: filters.dates?.[0],
    endDate: filters.dates?.[1]
  })
}

async function openSettings() {
  if (loadingSettings.value) return
  loadingSettings.value = true
  try {
    const result = await loadReminders()
    const daysByType = new Map(result.map(({ type, days }) => [type, days]))
    settings.value = certificates.map(({ value: type }) => ({
      type,
      days: daysByType.get(type) ?? 3
    }))
    showSettings.value = true
  } catch (error) {
    ElMessage.error((error as Error).message)
  } finally {
    loadingSettings.value = false
  }
}

async function save() {
  if (saving.value) return
  saving.value = true
  try {
    const payload = settings.value.map(({ type, days }) => {
      if (days === undefined || !Number.isInteger(days) || days < 0 || days > 365) {
        throw new Error(`${label(certificates, type)}的提醒天数须为 0 至 365 的整数`)
      }
      return { type, days }
    })
    await saveReminders(payload)
    showSettings.value = false
    ElMessage.success('提醒设置已保存')
  } catch (error) {
    ElMessage.error((error as Error).message)
  } finally {
    saving.value = false
  }
}
</script>

<style scoped>
.unit {
  margin-left: 8px;
}
</style>
