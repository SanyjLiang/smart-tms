<template>
  <div class="enterprise-page">
    <header class="page-heading">
      <h2>{{ module.title }}</h2>
      <el-space wrap>
        <el-button v-if="kind === 'messages'" :loading="busy" @click="readMessages()">全部已读</el-button>
        <el-button v-if="kind === 'help'" @click="router.push('/help-doc/user-view')">阅读帮助</el-button>
        <el-button v-if="module.create" type="primary" :disabled="busy"
          @click="openEditor()">{{ kind === 'notices' ? '发布公告' : kind === 'expenses' ? '申请费用' : '新增' }}</el-button>
      </el-space>
    </header>

    <el-alert v-if="expenseReviewNotice" :title="expenseReviewNotice" type="warning"
      @close="expenseReviewNotice = ''" />

    <TreeListLayout v-if="treeKind" v-model="selectedTree" :tree-title="treeKind === 'departments' ? '部门' : '文档目录'"
      :tree-data="tree" :node-key="treeId" :auto-select-first="false" height="auto" @refresh="loadAuxiliary(treeKind).catch(fail)">
      <template #default>
        <div class="tree-actions">
          <el-button size="small" @click="selectedTree = null">全部</el-button>
          <el-button size="small" @click="editTree()">新增{{ treeKind === 'departments' ? '部门' : '目录' }}</el-button>
          <el-button v-if="currentTree" size="small" @click="editTree(currentTree)">编辑</el-button>
          <el-button v-if="currentTree" size="small" type="danger" plain @click="deleteTree()">删除</el-button>
        </div>
        <EnterpriseTable ref="table" :key="kind" :kind="kind" :context="context" :notice-types="lookup.noticeTypes"
          :busy="busy" @view="openDetail" @edit="openEditor" @remove="deleteRow" @action="handleAction" />
      </template>
    </TreeListLayout>
    <EnterpriseTable v-else ref="table" :key="kind" :kind="kind" :context="context"
      :notice-types="lookup.noticeTypes" :busy="busy" @view="openDetail" @edit="openEditor"
      @remove="deleteRow" @action="handleAction" @batch-review="openBatchReview" />

    <el-dialog v-model="formOpen" :title="formTitle" width="min(760px, 95vw)" :close-on-click-modal="!busy" destroy-on-close>
      <el-alert v-if="lookupError" :title="lookupError" type="error" :closable="false" />
      <el-form v-loading="preparing" label-width="135px" @submit.prevent>
        <el-form-item v-for="item in formFields" :key="item.key" :label="item.label" :required="item.required">
          <EnterpriseField v-model="form[item.key]" :field="item">
            <el-select v-if="selectorOptions(item.key)" v-model="form[item.key]" filterable clearable
              :multiple="item.key === 'roleIdList'" :aria-label="item.label" :placeholder="item.label">
              <el-option v-for="option in selectorOptions(item.key)" :key="option.value"
                :label="option.label" :value="option.value" />
            </el-select>
            <template v-else-if="item.key === 'visibleRangeList'">
              <el-button :loading="recipientLoading" @click="openRecipientPicker">选择部门和员工</el-button>
              <span class="field-summary">{{ (form.visibleRangeList ?? []).map((entry: EnterpriseRow) => entry.dataName).join('、') || '尚未选择' }}</span>
            </template>
            <div v-else-if="item.key === 'itemList'" class="expense-items">
              <div v-for="(line, i) in form.itemList" :key="i" class="expense-line">
                <el-input v-model="line.applyItemName" placeholder="费用项目" aria-label="费用项目" />
                <el-input-number v-model="line.applyAmount" :precision="2" :min="0.01" aria-label="金额" />
                <el-input v-model="line.remark" placeholder="备注" aria-label="明细备注" />
                <el-button :disabled="form.itemList.length === 1" @click="form.itemList.splice(i, 1)">移除</el-button>
              </div>
              <el-button @click="form.itemList.push({ applyItemName: '', applyAmount: undefined, remark: '' })">添加费用明细</el-button>
            </div>
            <EnterpriseFiles v-else-if="item.key === 'imgKey' || item.key === 'enterpriseLogo' || item.key === 'businessLicense'"
              v-model="form[item.key]" :label="item.label" :folder="1" accept="image/*" />
            <EnterpriseFiles v-else-if="item.key === 'appFile'" v-model="form[item.key]" :label="item.label"
              :folder="19" encoding="objects" accept=".apk,.ipa" />
            <EnterpriseFiles v-else-if="item.key === 'attachment'" v-model="form[item.key]" :label="item.label"
              :folder="kind === 'help' ? 12 : 8" :encoding="kind === 'help' ? 'objects' : 'keys'" multiple />
          </EnterpriseField>
        </el-form-item>
      </el-form>
      <RecipientPicker v-if="kind === 'notices' && formOpen" ref="recipient" v-model="form.visibleRangeList"
        :department-tree="lookup.departments" :employee-list="lookup.employees" :immediate="false" />
      <template #footer>
        <el-button :disabled="busy" @click="formOpen = false">取消</el-button>
        <el-button :loading="busy" :disabled="preparing || !!lookupError" type="primary" @click="submitForm">
          {{ kind === 'notices' && !editing ? '发布' : '保存' }}
        </el-button>
      </template>
    </el-dialog>

    <el-dialog v-model="detailOpen" :title="module.title + '详情'" width="min(820px, 95vw)" destroy-on-close>
      <DetailPanel :loading="detailLoading" :error="detailError" :empty="!detail" @retry="retryDetail">
        <EnterpriseRecord v-if="detail" :record="detail" :fields="detailFields" />
        <div v-if="kind === 'approvals' && detail" class="detail-actions">
          <ApprovalTimeline :tasks="approvalTasks" :show-actions="false" />
          <el-space wrap>
            <el-button v-if="pendingApproval && activeQueryType === 1" type="primary" :disabled="busy"
              @click="auditDialog?.openDialog()">审核</el-button>
            <el-button v-if="pendingApproval && activeQueryType === 3" type="danger" plain @click="cancelApproval">撤销审批</el-button>
          </el-space>
          <template v-if="detail.currentTaskId">
            <el-input v-model="comment" type="textarea" :maxlength="500" show-word-limit placeholder="填写评论" aria-label="审批评论" />
            <el-button :loading="busy" :disabled="!comment.trim()" @click="addComment">发布评论</el-button>
          </template>
        </div>
        <template v-if="kind === 'expenses' && detail">
          <h3>费用明细</h3>
          <el-table :data="detail.itemList ?? []" border>
            <el-table-column prop="applyItemName" label="费用项目" />
            <el-table-column prop="applyAmount" label="金额（元）" />
            <el-table-column prop="remark" label="备注" />
          </el-table>
          <h3>审核记录</h3>
          <el-table :data="detail.logList ?? []" border>
            <el-table-column prop="userName" label="操作人" />
            <el-table-column prop="operateType" label="操作" />
            <el-table-column prop="createTime" label="操作时间" />
            <el-table-column prop="remark" label="备注" />
          </el-table>
        </template>
      </DetailPanel>
    </el-dialog>

    <el-dialog v-model="dictionaryOpen" :title="dictionary ? dictionary.keyName + ' · 字典项' : '字典项'"
      width="min(850px, 95vw)" destroy-on-close>
      <EnterpriseTable v-if="dictionary" ref="dictionaryTable" kind="dictionaryValues" :context="{ dictKeyId: dictionary.dictKeyId }"
        :busy="busy" @view="openDictionaryValue" @edit="openDictionaryValue" @remove="deleteDictionaryValue" />
      <el-button class="tree-actions" type="primary" @click="openDictionaryValue()">新增字典项</el-button>
    </el-dialog>

    <el-dialog v-model="dictionaryEditOpen" :title="dictionaryValue ? '编辑字典项' : '新增字典项'"
      width="min(560px, 95vw)" destroy-on-close>
      <el-form label-width="110px" @submit.prevent>
        <el-form-item v-for="item in enterpriseModules.dictionaryValues.fields" :key="item.key" :label="item.label" :required="item.required">
          <EnterpriseField v-model="dictionaryForm[item.key]" :field="item" />
        </el-form-item>
      </el-form>
      <template #footer>
        <el-button :disabled="busy" @click="dictionaryEditOpen = false">取消</el-button>
        <el-button type="primary" :loading="busy" @click="saveDictionaryValue">保存</el-button>
      </template>
    </el-dialog>

    <el-dialog v-model="treeEditOpen" :title="treeEditing ? '编辑' + treeLabel : '新增' + treeLabel" width="min(560px, 95vw)">
      <el-form label-width="100px" @submit.prevent>
        <el-form-item label="名称" required><el-input v-model="treeForm.name" aria-label="名称" /></el-form-item>
        <el-form-item label="上级">
          <el-select v-model="treeForm.parentId" filterable aria-label="上级">
            <el-option label="顶级" value="0" />
            <el-option v-for="item in treeParents" :key="item.value" :label="item.label" :value="item.value" />
          </el-select>
        </el-form-item>
        <el-form-item label="排序"><el-input-number v-model="treeForm.sort" :min="0" :precision="0" aria-label="排序" /></el-form-item>
        <el-form-item v-if="treeKind === 'departments'" label="负责人">
          <el-select v-model="treeForm.managerId" clearable filterable aria-label="负责人">
            <el-option v-for="item in employees" :key="String(item.employeeId)" :label="item.actualName" :value="String(item.employeeId)" />
          </el-select>
        </el-form-item>
      </el-form>
      <template #footer>
        <el-button @click="treeEditOpen = false">取消</el-button>
        <el-button type="primary" :loading="busy" @click="saveTree">保存</el-button>
      </template>
    </el-dialog>

    <EnterpriseAccessDialog ref="access" />
    <AuditDialog ref="auditDialog" :results="auditResults" :submit-handler="auditApproval" />
  </div>
</template>

<script setup lang="ts">
import { computed, ref, reactive, watch } from 'vue'
import { useRouter } from 'vue-router'
import { ElMessage, ElMessageBox } from 'element-plus'
import DetailPanel from '@/components/detail/DetailPanel.vue'
import TreeListLayout from '@/components/business/tree-list-layout/TreeListLayout.vue'
import RecipientPicker from '@/components/business/recipient-picker/RecipientPicker.vue'
import AuditDialog from '@/components/business/audit-dialog/AuditDialog.vue'
import ApprovalTimeline from '@/components/business/approval-timeline/ApprovalTimeline.vue'
import type { AuditPayload } from '@/components/business/audit-dialog/type'
import { enterpriseMock, enterpriseRequest, organization, recordUrl, sameId, plainText } from '@/apis/enterprise'
import type { EnterpriseRow } from '@/apis/enterprise'
import EnterpriseAccessDialog from './EnterpriseAccessDialog.vue'
import EnterpriseFiles from './EnterpriseFiles.vue'
import EnterpriseField from './EnterpriseField.vue'
import EnterpriseTable from './EnterpriseTable.vue'
import EnterpriseRecord from './EnterpriseRecord.vue'
import { enterpriseModules, type Field, type Module, type ModuleKey } from './definitions'
import { auxiliary, flatTree, getModuleDetail, removeModule, saveModule } from './service'
import { mockList, mockSave, mockRemove, setMockList } from './mock'
import { isPendingApproval, submitApprovalReview, submitExpenseReview } from './review'
import { useNoticeStore } from '@/stores/notice'

type Auxiliary = Parameters<typeof auxiliary>[0]
const props = defineProps<{ kind: ModuleKey; fixedContext?: EnterpriseRow }>()
const router = useRouter()
const noticeStore = useNoticeStore()
const module = computed<Module>(() => enterpriseModules[props.kind])
const table = ref<InstanceType<typeof EnterpriseTable>>()
const dictionaryTable = ref<InstanceType<typeof EnterpriseTable>>()
const recipient = ref<InstanceType<typeof RecipientPicker>>()
const recipientLoading = ref(false)
const auditDialog = ref<InstanceType<typeof AuditDialog>>()
const batchApprovalRows = ref<EnterpriseRow[]>([])
const expenseReviewNotice = ref('')
const access = ref<InstanceType<typeof EnterpriseAccessDialog>>()
const busy = ref(false)
const preparing = ref(false)
const lookup = reactive<Partial<Record<Auxiliary, EnterpriseRow[]>>>({})
const lookupError = ref('')
const selectedTree = ref<string | number | null>(null)
const treeKind = computed(() => props.kind === 'organization' ? 'departments' : props.kind === 'help' ? 'catalogs' : undefined)
const treeId = computed(() => treeKind.value === 'departments' ? 'departmentId' : 'helpDocCatalogId')
const treeLabel = computed(() => treeKind.value === 'departments' ? '部门' : '目录')
const tree = computed(() => (treeKind.value ? lookup[treeKind.value] ?? [] : []))
const currentTree = computed(() => flatTree(tree.value).find((node) => sameId(node[treeId.value], selectedTree.value)))
const context = computed(() => ({
  ...props.fixedContext,
  ...(treeKind.value && selectedTree.value != null ? { [treeId.value]: selectedTree.value } : {})
}))
const employees = computed(() => lookup.employees ?? [])
const formOpen = ref(false)
const editing = ref<EnterpriseRow>()
const form = ref<EnterpriseRow>({})
const formTitle = computed(() => editing.value ? '编辑' + module.value.title
  : props.kind === 'notices' ? '发布公告' : props.kind === 'expenses' ? '申请办公费用' : '新增' + module.value.title)
const formFields = computed(() => module.value.fields?.filter((item) =>
  (!editing.value || !item.createOnly) && !(props.kind === 'enterprises' && editing.value && item.key === 'platformFlag') &&
  (item.key !== 'visibleRangeList' || !form.value.allVisibleFlag) &&
  (item.key !== 'publishTime' || form.value.scheduledPublishFlag)
) ?? [])
const detailOpen = ref(false)
const detailLoading = ref(false)
const detailError = ref('')
const detail = ref<EnterpriseRow>()
const detailRow = ref<EnterpriseRow>()
const detailFields = computed(() => module.value.detailFields ?? [
  ...module.value.columns, ...(module.value.fields ?? []).filter((item) =>
    !item.createOnly && !module.value.columns.some((col) => col.key === item.key) &&
    !['itemList', 'visibleRangeList', 'roleIdList'].includes(item.key))
])
const comment = ref('')
const activeQueryType = ref(1)
const pendingApproval = computed(() => isPendingApproval(detail.value?.auditStatus))
const auditResults = [{ label: '通过', value: 3 }, { label: '驳回', value: 4, requireRemark: true }]
const approvalTasks = computed(() => (detail.value?.auditRecordList ?? []).map((item: EnterpriseRow) => ({
  ...item, taskId: item.instanceTaskId, handlerNames: item.handlerName, finishTime: item.handleTime
})))
const dictionaryOpen = ref(false)
const dictionary = ref<EnterpriseRow>()
const dictionaryEditOpen = ref(false)
const dictionaryValue = ref<EnterpriseRow>()
const dictionaryForm = ref<EnterpriseRow>({})
const treeEditOpen = ref(false)
const treeEditing = ref<EnterpriseRow>()
const treeForm = ref<EnterpriseRow>({})
let editorVersion = 0
let detailVersion = 0

function fail(cause: unknown) {
  ElMessage.error(cause instanceof Error ? cause.message : '操作失败')
}

async function loadAuxiliary(key: Auxiliary) {
  lookup[key] = await auxiliary(key)
}

function requiredLookups(): Auxiliary[] {
  switch (props.kind) {
    case 'organization': return ['departments', 'roles']
    case 'expenses': return ['departments', 'employees']
    case 'salesTargets': return ['employees']
    case 'menus': return ['menus']
    case 'notices': return ['noticeTypes']
    case 'help': return ['catalogs']
    default: return []
  }
}

function selectorOptions(key: string) {
  const map = {
    departmentId: ['departments', 'departmentId', 'name'],
    applyUserId: ['employees', 'employeeId', 'actualName'],
    employeeId: ['employees', 'employeeId', 'actualName'],
    roleIdList: ['roles', 'roleId', 'roleName'],
    parentId: ['menus', 'menuId', 'menuName'],
    contextMenuId: ['menus', 'menuId', 'menuName'],
    noticeTypeId: ['noticeTypes', 'noticeTypeId', 'noticeTypeName'],
    helpDocCatalogId: ['catalogs', 'helpDocCatalogId', 'name']
  } as const
  if (!(key in map)) return undefined
  const [source, id, label] = map[key as keyof typeof map]
  let rows = flatTree(lookup[source] ?? [])
  if (source === 'menus' && editing.value) {
    const edited = rows.find((row) => sameId(row.menuId, editing.value?.menuId))
    const excluded = key === 'parentId' && edited ? flatTree([edited]) : edited ? [edited] : []
    rows = rows.filter((row) => !excluded.some((entry) => sameId(row.menuId, entry.menuId)))
  }
  const options = rows.map((row) => ({ value: String(row[id]), label: String(row[label] ?? row.name ?? row[id]) }))
  return key === 'parentId' ? [{ value: '0', label: '顶级菜单' }, ...options] : options
}

function initialize(fields: Field[], data: EnterpriseRow = {}) {
  return Object.fromEntries(fields.map((item) => {
    let value = data[item.key] ?? item.initial
    if (item.key === 'contentText' && value == null) value = plainText(data.contentHtml)
    if (item.key === 'roleIdList') value = (value ?? []).map(String)
    if (item.type === 'custom' && selectorOptions(item.key) && !Array.isArray(value) && value != null) value = String(value)
    if (item.type === 'switch' && typeof value === 'number') value = value !== 0
    if (item.type === 'select') value = item.options?.find((choice) => sameId(choice.value, value))?.value ?? value
    if (item.type === 'number' && typeof value === 'string') value = Number(value)
    if (item.type === 'date' && typeof value === 'string') value = value.slice(0, 10)
    if (item.type === 'datetime' && typeof value === 'string') value = value.replace('T', ' ').slice(0, 19)
    return [item.key, value]
  }))
}

async function openRecipientPicker() {
  if (recipientLoading.value) return
  const current = editorVersion
  recipientLoading.value = true
  try {
    await Promise.all([
      lookup.departments ?? loadAuxiliary('departments'),
      lookup.employees ?? loadAuxiliary('employees')
    ])
    if (current === editorVersion && formOpen.value && !form.value.allVisibleFlag) {
      recipient.value?.openDialog(form.value.visibleRangeList)
    }
  } catch {
    if (current === editorVersion && formOpen.value && !form.value.allVisibleFlag) {
      ElMessage.error('接收范围加载失败，请稍后重试')
    }
  } finally {
    recipientLoading.value = false
  }
}

async function openEditor(row?: EnterpriseRow) {

  const current = ++editorVersion
  lookupError.value = ''
  editing.value = row
  preparing.value = true
  formOpen.value = true
  try {
    const [data] = await Promise.all([
      row ? getModuleDetail(props.kind, row) : Promise.resolve({ ...context.value }),
      Promise.all(requiredLookups().map(loadAuxiliary))
    ])
    if (current !== editorVersion) return
    editing.value = row ? data : undefined
    form.value = initialize(module.value.fields ?? [], data)
    if (props.kind === 'expenses') form.value.itemList = [{ applyItemName: '', applyAmount: undefined, remark: '' }]
  } catch (cause) {
    if (current === editorVersion) lookupError.value = cause instanceof Error ? cause.message : '表单数据加载失败'
  } finally {
    if (current === editorVersion) preparing.value = false
  }
}

function validated(fields: Field[], data: EnterpriseRow) {
  for (const item of fields) {
    const value = data[item.key]
    if (item.required && (value == null || String(value).trim() === '')) {
      ElMessage.warning('请填写' + item.label)
      return false
    }
    if (item.key === 'attachment' && props.kind === 'notices' && Array.isArray(value))
      data[item.key] = value.map((line) => String(line).trim()).filter(Boolean)
  }
  return true
}

async function run(task: () => Promise<void>, success = '操作成功') {
  if (busy.value) return
  busy.value = true
  try {
    await task()
    if (success) ElMessage.success(success)
  } catch (cause) {
    fail(cause)
  } finally {
    busy.value = false
  }
}

async function confirm(text: string) {
  try {
    await ElMessageBox.confirm(text, '确认操作', { type: 'warning', confirmButtonText: '确认', cancelButtonText: '取消' })
    return true
  } catch {
    return false
  }
}

async function submitForm() {
  if (!validated(formFields.value, form.value)) return
  const data = { ...form.value }
  if (props.kind === 'salesTargets') {
    if (!Number.isInteger(data.year) || data.year < 2000 || data.year > 2100) {
      ElMessage.warning('年份须在 2000 至 2100 之间')
      return
    }
    const target = String(data.target).trim()
    if (!/^\d{1,8}(?:\.\d{1,2})?$/.test(target) || Number(target) <= 0) {
      ElMessage.warning('目标金额须大于零，最多 8 位整数和 2 位小数')
      return
    }
    if (String(data.remark ?? '').length > 255) {
      ElMessage.warning('备注不能超过 255 个字符')
      return
    }
    data.target = target
  }
  if (props.kind === 'notices') {
    if ((!data.allVisibleFlag && !data.visibleRangeList?.length) || (data.scheduledPublishFlag && !data.publishTime)) {
      ElMessage.warning(!data.allVisibleFlag && !data.visibleRangeList?.length ? '请选择接收范围' : '请选择定时发布时间')
      return
    }
  }
  if (props.kind === 'banners' && data.startTime && data.endTime && data.endTime <= data.startTime) {
    ElMessage.warning('结束时间须晚于开始时间')
    return
  }
  if (props.kind === 'expenses') {
    if (data.itemList.some((line: EnterpriseRow) => !line.applyItemName.trim() || !(Number(line.applyAmount) > 0))) {
      ElMessage.warning('请填写费用项目和大于零的金额')
      return
    }
    data.itemList = data.itemList.map((line: EnterpriseRow) => ({ ...line, applyItemName: line.applyItemName.trim() }))
  }
  await run(async () => {
    const related: EnterpriseRow = { ...props.fixedContext }
    if (props.kind === 'expenses') {
      related.departmentName = flatTree(lookup.departments ?? []).find((row) => sameId(row.departmentId, data.departmentId))?.name
      if (enterpriseMock) {
        related.deptName = related.departmentName
        related.applyUserName = employees.value.find((row) => sameId(row.employeeId, data.applyUserId))?.actualName
      }
    }
    await saveModule(props.kind, data, editing.value, related)
    formOpen.value = false
    await table.value?.load()
    if (props.kind === 'notices') void noticeStore.loadNotices(true)
  }, '已保存')
}

async function openDetail(row: EnterpriseRow, filters?: EnterpriseRow) {
  if (props.kind === 'enterprises') {
    await router.push({ path: '/business/oa/enterprise/enterprise-detail', query: { enterpriseId: String(row.enterpriseId) } })
    return
  }
  detailRow.value = row
  if (filters) activeQueryType.value = Number(filters.queryType ?? 1)
  detailOpen.value = true
  detailError.value = ''
  detail.value = undefined
  detailLoading.value = true
  comment.value = ''
  const ticket = ++detailVersion
  try {
    if (props.kind === 'messages' && !row.readFlag) {
      await readMessages(row)
    }
    const result = await getModuleDetail(props.kind, row)
    if (ticket !== detailVersion) return
    detail.value = result
    if (props.kind === 'employeeNotices') void table.value?.load()
  } catch (cause) {
    if (ticket === detailVersion) detailError.value = cause instanceof Error ? cause.message : '详情加载失败'
  } finally {
    if (ticket === detailVersion) detailLoading.value = false
  }
}

function retryDetail() {
  if (detailRow.value) void openDetail(detailRow.value)
}

async function deleteRow(row: EnterpriseRow) {
  if (await confirm(props.kind === 'dictionaries' ? '删除该字典类型及其字典项？' : '删除此记录？')) {
    await run(async () => {
      await removeModule(props.kind, row)
      await table.value?.load()
      if (props.kind === 'notices') void noticeStore.loadNotices(true)
    }, '已删除')
  }
}

async function readMessages(row?: EnterpriseRow) {
  await run(async () => {
    if (row) await noticeStore.markRead(String(row.msgId))
    else await noticeStore.markAllRead()
    await table.value?.load()
  }, '')
}

async function handleAction(action: string, row: EnterpriseRow) {
  if (action === 'dictionary') {
    dictionary.value = row
    dictionaryOpen.value = true
    return
  }
  if (['permission', 'roleScope', 'roleEmployees'].includes(action)) {
    access.value?.open(action as 'permission' | 'roleScope' | 'roleEmployees', row, props.kind === 'roles')
    return
  }
  if (action === 'approve' || action === 'reject') {
    await reviewExpenses([row], action)
    return
  }
  if (!await confirm(action === 'reset' ? '确认重置员工密码？' : '确认切换当前启用状态？')) return
  await run(async () => {
    if (action === 'bannerToggle') {
      const data = { picId: row.picId, enableFlag: !row.enableFlag }
      if (enterpriseMock) mockSave('banners', 'picId', data, true)
      else await enterpriseRequest('put', '/pic/modify-enable', data)
    } else if (action === 'employeeToggle' || action === 'reset') {
      const base = recordUrl(organization + '/employees', row.employeeId)
      if (enterpriseMock && action === 'employeeToggle')
        mockSave('organization', 'employeeId', { employeeId: row.employeeId, disabledFlag: !row.disabledFlag }, true)
      else if (!enterpriseMock) {
        if (action === 'reset') {
          const password = await enterpriseRequest<string>('put', base + '/password/reset')
          if (password) await ElMessageBox.alert(password, '重置后的登录密码', { confirmButtonText: '关闭' })
        }
        else await enterpriseRequest('put', base + '/status')
      }
    } else if (action === 'enterpriseToggle') {
      const data = { disabledFlag: Number(row.disabledFlag) === 1 ? 0 : 1 }
      if (enterpriseMock) mockSave('enterprises', 'enterpriseId', { ...data, enterpriseId: row.enterpriseId }, true)
      else await enterpriseRequest('put', recordUrl('/enterprise', row.enterpriseId) + '/status', data)
    }
    await table.value?.load()
  })
}

function openBatchReview(action: 'audit' | 'approve' | 'reject', rows: EnterpriseRow[]) {
  if (busy.value || !rows.length) return
  if (action === 'audit') {
    batchApprovalRows.value = rows
    auditDialog.value?.openDialog({ mode: 'batch', count: rows.length })
  } else {
    void reviewExpenses(rows, action)
  }
}

async function reviewExpenses(rows: EnterpriseRow[], action: 'approve' | 'reject') {
  const label = action === 'approve' ? '通过' : '驳回'
  if (busy.value || !await confirm(`确认${label}选中的 ${rows.length} 条费用申请？`)) return
  await run(async () => {
    expenseReviewNotice.value = ''
    try {
      const { succeeded, failed } = await submitExpenseReview(rows, action)
      if (failed.length) {
        expenseReviewNotice.value = `成功 ${succeeded} 条，失败 ${failed.length} 条。失败单据：${failed.join('、')}`
      } else {
        ElMessage.success(`已${label} ${succeeded} 条费用申请`)
      }
    } finally {
      await table.value?.load()
    }
  }, '')
}

async function auditApproval(payload: AuditPayload) {
  if (busy.value) throw new Error('已有操作正在处理，请稍候')
  const batch = payload.mode === 'batch'
  const rows = batch ? batchApprovalRows.value : detailRow.value ? [detailRow.value] : []
  if (!rows.length) throw new Error('请选择待审核单据')
  busy.value = true
  try {
    const details = await Promise.all(rows.map((row) => getModuleDetail('approvals', row)))
    await submitApprovalReview(details, Number(payload.auditStatus), payload.auditRemark)
    if (batch) batchApprovalRows.value = []
  } finally {
    await table.value?.load()
    if (!batch && detailOpen.value && detailRow.value) await openDetail(detailRow.value)
    busy.value = false
  }
}

async function cancelApproval() {
  const item = detail.value
  if (!item || !await confirm('撤销当前审批？')) return
  await run(async () => {
    if (enterpriseMock) mockSave('approvals', 'id', { id: item.id, auditStatus: '撤销', currentTaskId: null }, true)
    else await enterpriseRequest('put', recordUrl('/flow/instance', item.id) + '/cancel')
    await table.value?.load()
    if (detailRow.value) await openDetail(detailRow.value)
  }, '审批已撤销')
}

async function addComment() {
  const item = detail.value
  const content = comment.value.trim()
  if (!item?.currentTaskId || !content) return
  await run(async () => {
    if (enterpriseMock) {
      const records = [...(item.auditRecordList ?? [])]
      const current = records.find((entry: EnterpriseRow) => sameId(entry.instanceTaskId, item.currentTaskId))
      const entry = { content, userName: '管理员', createTime: new Date().toLocaleString('sv-SE') }
      if (current) current.commentList = [...(current.commentList ?? []), entry]
      else records.push({ instanceTaskId: item.currentTaskId, taskName: '当前任务', commentList: [entry] })
      mockSave('approvals', 'id', { id: item.id, auditRecordList: records }, true)
    } else await enterpriseRequest('post', '/flow/instance/comment', { instanceId: item.id, currentTaskId: item.currentTaskId, content })
    if (detailRow.value) await openDetail(detailRow.value)
  }, '评论已发布')
}

function openDictionaryValue(row?: EnterpriseRow) {
  dictionaryValue.value = row
  dictionaryForm.value = initialize(enterpriseModules.dictionaryValues.fields, row)
  dictionaryEditOpen.value = true
}

async function saveDictionaryValue() {
  if (!dictionary.value || !validated(enterpriseModules.dictionaryValues.fields, dictionaryForm.value)) return
  await run(async () => {
    await saveModule('dictionaryValues', dictionaryForm.value, dictionaryValue.value, { dictKeyId: dictionary.value?.dictKeyId })
    dictionaryEditOpen.value = false
    await dictionaryTable.value?.load()
    await table.value?.load()
  }, '字典项已保存')
}

async function deleteDictionaryValue(row: EnterpriseRow) {
  if (await confirm('删除该字典项？')) await run(async () => {
    await removeModule('dictionaryValues', { ...row, dictKeyId: dictionary.value?.dictKeyId })
    await dictionaryTable.value?.load()
    await table.value?.load()
  }, '字典项已删除')
}

const treeParents = computed(() => {
  const excluded = treeEditing.value ? flatTree([treeEditing.value]) : []
  return flatTree(tree.value).filter((item) => !excluded.some((node) => sameId(node[treeId.value], item[treeId.value])))
    .map((item) => ({ label: item.name, value: String(item[treeId.value]) }))
})

function editTree(node?: EnterpriseRow) {
  treeEditing.value = node
  treeForm.value = { name: node?.name ?? '', parentId: String(node?.parentId ?? selectedTree.value ?? '0'),
    sort: node?.sort ?? 0, managerId: node?.managerId == null ? undefined : String(node.managerId) }
  treeEditOpen.value = true
  if (treeKind.value === 'departments') void loadAuxiliary('employees').catch(fail)
}

async function saveTree() {
  const kind = treeKind.value
  const node = treeEditing.value
  if (!kind || !treeForm.value.name?.trim()) {
    ElMessage.warning('请输入名称')
    return
  }
  const id = treeId.value
  const data: EnterpriseRow = { ...treeForm.value, name: treeForm.value.name.trim() }
  if (node) data[id] = node[id]
  if (kind === 'catalogs') delete data.managerId
  await run(async () => {
    if (enterpriseMock) mockSave(kind, id, data, !!node)
    else if (kind === 'departments') await enterpriseRequest(node ? 'put' : 'post', organization + '/departments', data)
    else await enterpriseRequest('post', '/support/helpDoc/helpDocCatalog/' + (node ? 'update' : 'add'), data)
    await loadAuxiliary(kind)
    treeEditOpen.value = false
  }, '已保存')
}

async function deleteTree() {
  const kind = treeKind.value
  const node = currentTree.value
  if (!kind || !node || !await confirm('删除当前' + treeLabel.value + '？')) return
  await run(async () => {
    const id = node[treeId.value]
    if (node.children?.length) throw new Error('请先移除下级节点')
    if (enterpriseMock) {
      const linked = kind === 'departments' ? mockList('organization') : mockList('help')
      if (linked.some((item) => sameId(item[treeId.value], id))) throw new Error('请先移走此节点下的记录')
      mockRemove(kind, treeId.value, id)
    } else {
      const base = kind === 'departments' ? organization + '/departments' : '/support/helpDoc/helpDocCatalog/delete'
      await enterpriseRequest(kind === 'departments' ? 'delete' : 'get', recordUrl(base, id))
    }
    selectedTree.value = null
    await loadAuxiliary(kind)
  }, '已删除')
}

watch(() => props.kind, () => {
  editorVersion++
  detailVersion++
  formOpen.value = detailOpen.value = treeEditOpen.value = dictionaryOpen.value = false
  auditDialog.value?.closeDialog()
  batchApprovalRows.value = []
  expenseReviewNotice.value = ''
  selectedTree.value = null
  if (treeKind.value) void loadAuxiliary(treeKind.value).catch(fail)
  if (['notices', 'employeeNotices'].includes(props.kind)) void loadAuxiliary('noticeTypes').catch(fail)
}, { immediate: true })
</script>

<style scoped>
.enterprise-page { padding: 18px; display: grid; gap: 14px; }
.page-heading { display: flex; justify-content: space-between; align-items: center; gap: 12px; flex-wrap: wrap; }
.page-heading h2 { margin: 0; font-size: 20px; }
.tree-actions { margin: 8px 0 12px; }
.expense-items, .detail-actions { display: grid; gap: 10px; width: 100%; }
.expense-line { display: grid; grid-template-columns: minmax(120px, 1fr) 130px minmax(120px, 1fr) auto; gap: 8px; }
.field-summary { margin-left: 10px; }
.detail-actions { margin-top: 16px; }
@media (max-width: 720px) {
  .expense-line { grid-template-columns: 1fr 1fr; }
}
</style>
