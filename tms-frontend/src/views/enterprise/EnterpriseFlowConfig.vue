<template>
  <section class="flow-config">
    <div class="flow-toolbar">
      <el-select v-model="selected" filterable placeholder="请选择流程" aria-label="审批流程"
        :disabled="loadingTemplates || saving" @change="openFlow">
        <el-option v-for="item in templates" :key="String(item.flowId)"
          :label="item.flowName" :value="String(item.flowId)" />
      </el-select>
      <el-button :loading="loading" :disabled="loadingTemplates || saving" @click="reload">重新加载</el-button>
    </div>
    <el-alert v-if="error" :title="error" type="error" :closable="false" />
    <el-empty v-else-if="!loadingTemplates && !templates.length" description="暂无可配置流程" />
    <div v-loading="loading" class="flow-list">
      <template v-if="flow">
        <el-alert v-if="parentLinksBlocked" type="warning" :closable="false"
          title="后端覆盖保存会重新生成节点编号，现有上下级关系暂时只能查看。" />
        <el-table :data="flow.taskList" empty-text="当前流程尚未配置节点">
          <el-table-column type="index" label="顺序" width="72" />
          <el-table-column prop="taskName" label="节点名称" min-width="130" />
          <el-table-column label="节点类型" width="110">
            <template #default="{ row }">{{ taskTypes.find((type) => type.value === row.taskType)?.label ?? row.taskType }}</template>
          </el-table-column>
          <el-table-column prop="taskDesc" label="节点说明" min-width="140" />
          <el-table-column label="操作" min-width="200">
            <template #default="{ $index }">
              <el-button link type="primary" :disabled="saving" @click="editTask($index)">
                {{ parentLinksBlocked ? '查看' : '编辑' }}
              </el-button>
              <el-button link :disabled="parentLinksBlocked || saving || $index === 0" @click="moveTask($index, -1)">上移</el-button>
              <el-button link :disabled="parentLinksBlocked || saving || $index === flow.taskList.length - 1"
                @click="moveTask($index, 1)">下移</el-button>
              <el-button link type="danger" :disabled="parentLinksBlocked || saving"
                @click="flow.taskList.splice($index, 1)">移除</el-button>
            </template>
          </el-table-column>
        </el-table>
        <div class="flow-toolbar">
          <el-button :disabled="parentLinksBlocked || saving" @click="editTask()">新增节点</el-button>
          <el-button type="primary" :loading="saving" :disabled="parentLinksBlocked || !dirty"
            @click="persist">保存流程配置</el-button>
        </div>
      </template>
    </div>
    <el-dialog v-model="editorOpen" :title="parentLinksBlocked ? '查看节点' : '编辑节点'"
      width="min(600px, 95vw)" append-to-body>
      <el-form v-if="draft" :disabled="parentLinksBlocked" label-width="112px" @submit.prevent>
        <el-form-item label="节点名称" required>
          <el-input v-model="draft.taskName" aria-label="节点名称" />
        </el-form-item>
        <el-form-item label="节点类型" required>
          <el-select v-model="draft.taskType" aria-label="节点类型">
            <el-option v-for="item in taskTypes" :key="item.value" v-bind="item" />
          </el-select>
        </el-form-item>
        <el-form-item label="节点说明"><el-input v-model="draft.taskDesc" type="textarea" aria-label="节点说明" /></el-form-item>
        <el-form-item label="上级节点 ID">
          <el-input :model-value="draft.parentId" readonly aria-label="上级节点 ID" />
        </el-form-item>
        <el-form-item label="处理人类型">
          <el-select v-model="handler" clearable aria-label="处理人类型" @change="resetHandler">
            <el-option v-for="item in handlerTypes" :key="item.value" v-bind="item" />
          </el-select>
        </el-form-item>
        <el-form-item v-if="lookupKind" label="处理人范围" required>
          <el-select v-model="selectedIds" multiple filterable allow-create default-first-option
            placeholder="选择人员、角色或部门，也可输入编号" aria-label="处理人范围"
            @visible-change="loadHandlerOptions">
            <el-option v-for="item in handlerOptions" :key="item.value" v-bind="item" />
          </el-select>
        </el-form-item>
        <el-form-item v-if="handler === 6" label="服务标识" required>
          <el-input v-model="serviceName" aria-label="服务标识" />
        </el-form-item>
        <el-form-item label="任务监听器"><el-input v-model="draft.taskListener" aria-label="任务监听器" /></el-form-item>
        <el-form-item label="操作代码"><el-input v-model="draft.operateCode" aria-label="操作代码" /></el-form-item>
      </el-form>
      <template #footer>
        <el-button @click="editorOpen = false">{{ parentLinksBlocked ? '关闭' : '取消' }}</el-button>
        <el-button v-if="!parentLinksBlocked" type="primary" @click="applyTask">确定</el-button>
      </template>
    </el-dialog>
  </section>
</template>

<script setup lang="ts">
import { computed, onMounted, ref } from 'vue'
import { ElMessage, ElMessageBox } from 'element-plus'
import { enterpriseMock } from '@/apis/enterprise'
import type { EnterpriseId } from '@/apis/enterprise'
import { auxiliary, flatTree } from './service'
import { checkFlowEnterprise, hasParentLinks, listFlowTemplates, loadFlow, saveFlow } from './flow-config'
import type { FlowDetail, FlowTask, FlowTemplate } from './flow-config'

const props = defineProps<{ enterpriseId: EnterpriseId }>()
const taskTypes = [
  { value: 1, label: '开始' }, { value: 2, label: '审核' },
  { value: 3, label: '网关' }, { value: 4, label: '抄送' }
]
const handlerTypes = [
  { value: 0, label: '所有人' }, { value: 1, label: '指定人员' },
  { value: 2, label: '指定角色' }, { value: 3, label: '指定部门' },
  { value: 4, label: '发起人部门主管' }, { value: 5, label: '发起人自己' },
  { value: 6, label: '自定义服务' }
]
const templates = ref<FlowTemplate[]>([])
const selected = ref('')
const flow = ref<FlowDetail>()
const snapshot = ref('')
const loadingTemplates = ref(false)
const loading = ref(false)
const saving = ref(false)
const error = ref('')
const parentLinksBlocked = ref(false)
const dirty = computed(() => !!flow.value && JSON.stringify(flow.value) !== snapshot.value)
let requestVersion = 0

const editorOpen = ref(false)
const draft = ref<FlowTask>()
const editIndex = ref(-1)
const handler = ref<number>()
const selectedIds = ref<string[]>([])
const serviceName = ref('')
const lookupKind = computed(() => ({ 1: 'employees', 2: 'roles', 3: 'departments' } as const)[handler.value as 1 | 2 | 3])
const choices = ref<Partial<Record<'employees' | 'roles' | 'departments', { label: string; value: string }[]>>>({})
const handlerOptions = computed(() => {
  const options = lookupKind.value ? choices.value[lookupKind.value] ?? [] : []
  return [...options, ...selectedIds.value.filter((id) => !options.some((item) => item.value === id))
    .map((id) => ({ value: id, label: id }))]
})

function failure(cause: unknown, fallback: string) {
  return cause instanceof Error ? cause.message : fallback
}

async function fetchTemplates() {
  loadingTemplates.value = true
  error.value = ''
  try {
    await checkFlowEnterprise(props.enterpriseId)
    templates.value = await listFlowTemplates()
    const first = templates.value[0]
    if (first) await fetchFlow(String(first.flowId))
  } catch (cause) {
    error.value = failure(cause, '流程列表加载失败')
  } finally {
    loadingTemplates.value = false
  }
}

async function fetchFlow(id: string) {
  const version = ++requestVersion
  selected.value = id
  flow.value = undefined
  loading.value = true
  error.value = ''
  try {
    const result = await loadFlow(id)
    if (version === requestVersion) {
      flow.value = result
      snapshot.value = JSON.stringify(result)
      parentLinksBlocked.value = !enterpriseMock && hasParentLinks(result)
    }
  } catch (cause) {
    if (version === requestVersion) error.value = failure(cause, '流程详情加载失败')
  } finally {
    if (version === requestVersion) loading.value = false
  }
}

async function openFlow(id: string) {
  if (dirty.value) {
    try {
      await ElMessageBox.confirm('当前流程有未保存的修改，是否放弃？', '切换流程', { type: 'warning' })
    } catch {
      selected.value = String(flow.value?.flowId ?? '')
      return
    }
  }
  await fetchFlow(id)
}

function reload() {
  if (selected.value) void openFlow(selected.value)
  else void fetchTemplates()
}

function editTask(index = -1) {
  const task = flow.value?.taskList[index]
  draft.value = task ? { ...task } : { taskName: '', taskType: 2, parentId: '0' }
  editIndex.value = index
  handler.value = task?.taskConfig?.handlerType
  selectedIds.value = task?.taskConfig?.configIdList?.map(String) ?? []
  serviceName.value = task?.taskConfig?.serviceName ?? ''
  editorOpen.value = true
}

function resetHandler(value: unknown) {
  if (typeof value !== 'number') handler.value = undefined
  selectedIds.value = []
  serviceName.value = ''
}

async function loadHandlerOptions(open: boolean) {
  const kind = lookupKind.value
  if (!open || !kind || choices.value[kind]) return
  try {
    const key = { employees: 'employeeId', roles: 'roleId', departments: 'departmentId' }[kind]
    const label = { employees: 'actualName', roles: 'roleName', departments: 'name' }[kind]
    choices.value[kind] = flatTree(await auxiliary(kind)).filter((row) => row[key] != null)
      .map((row) => ({ value: String(row[key]), label: String(row[label] ?? row[key]) }))
  } catch (cause) {
    ElMessage.warning(failure(cause, '处理人选项加载失败，可手工输入编号'))
  }
}

function applyTask() {
  const node = draft.value
  const current = flow.value
  if (!node || !current || parentLinksBlocked.value) return
  const taskName = node.taskName.trim()
  if (!taskName) return ElMessage.warning('请填写节点名称')
  const ids = [...new Set(selectedIds.value.map((id) => id.trim()))]
  if (lookupKind.value && (!ids.length || ids.some((id) => !/^[1-9]\d{0,18}$/.test(id)))) {
    return ElMessage.warning('请选择处理人范围或输入有效编号')
  }
  const service = serviceName.value.trim()
  if (handler.value === 6 && !service) return ElMessage.warning('请填写服务标识')
  const task: FlowTask = {
    ...node, taskName,
    taskConfig: handler.value == null ? undefined : {
      handlerType: handler.value,
      configIdList: lookupKind.value ? ids : undefined,
      serviceName: handler.value === 6 ? service : undefined
    }
  }
  if (editIndex.value < 0) current.taskList.push(task)
  else current.taskList.splice(editIndex.value, 1, task)
  editorOpen.value = false
}

function moveTask(index: number, delta: number) {
  const tasks = flow.value?.taskList
  if (!tasks) return
  const [task] = tasks.splice(index, 1)
  if (task) tasks.splice(index + delta, 0, task)
}

async function persist() {
  const current = flow.value
  if (!current || saving.value || parentLinksBlocked.value || !dirty.value) return
  saving.value = true
  try {
    if (!current.taskList.length) {
      try {
        await ElMessageBox.confirm('清空当前流程的全部节点？', '保存流程配置', { type: 'warning' })
      } catch {
        return
      }
    }
    await saveFlow(props.enterpriseId, current, snapshot.value)
    ElMessage.success('流程配置已保存')
    await fetchFlow(String(current.flowId))
  } catch (cause) {
    ElMessage.error(failure(cause, '流程配置保存失败'))
  } finally {
    saving.value = false
  }
}

onMounted(fetchTemplates)
</script>

<style scoped>
.flow-config, .flow-list { display: grid; gap: 12px; }
.flow-toolbar { display: flex; align-items: center; flex-wrap: wrap; gap: 12px; }
.flow-toolbar .el-select { width: min(300px, 100%); }
</style>
