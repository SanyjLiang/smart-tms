import {
  currentEnterpriseId, enterpriseMock, enterpriseRequest, parseEnterpriseResponse, sameId
} from '@/apis/enterprise'
import type { EnterpriseId } from '@/apis/enterprise'
import { mockList, mockSave } from './mock'

const endpoint = '/enterprise/flowconfig'

export interface FlowTemplate {
  flowId: EnterpriseId
  flowName: string
  flowType: number
}

export interface FlowTaskConfig {
  handlerType?: number
  configIdList?: EnterpriseId[]
  serviceName?: string
}

export interface FlowTask {
  taskId?: EnterpriseId
  taskName: string
  taskType: number
  taskDesc?: string
  taskListener?: string
  operateCode?: string
  parentId: string
  taskConfig?: FlowTaskConfig
}

export interface FlowDetail extends FlowTemplate {
  taskList: FlowTask[]
}

type FlowDetailResponse = FlowTemplate & {
  taskList: (Omit<FlowTask, 'taskConfig'> & { taskConfig?: FlowTaskConfig | string })[]
}

export async function checkFlowEnterprise(enterpriseId: EnterpriseId) {
  if (!enterpriseMock && !sameId(await currentEnterpriseId(), enterpriseId)) {
    throw new Error('J4 仅支持查看和修改当前登录企业的流程配置')
  }
}

export async function listFlowTemplates() {
  return enterpriseMock
    ? mockList('flowConfigs').map(({ flowId, flowName, flowType }) => ({ flowId, flowName, flowType }))
    : enterpriseRequest<FlowTemplate[]>('get', endpoint + '/query-flow-list')
}

export async function loadFlow(flowId: EnterpriseId): Promise<FlowDetail> {
  const rows = enterpriseMock
    ? mockList('flowConfigs') as FlowDetailResponse[]
    : await enterpriseRequest<FlowDetailResponse[]>('get', endpoint + '/query-flow-detail', undefined, { flowId })
  const flow = rows?.find((row) => sameId(row.flowId, flowId))
  if (!flow || !Array.isArray(flow.taskList)) throw new Error('未取得当前流程配置')
  return {
    ...flow,
    taskList: flow.taskList.map((task) => {
      const config = parseEnterpriseResponse(task.taskConfig) as FlowTaskConfig | undefined
      if (config != null && (typeof config !== 'object' || Array.isArray(config))) {
        throw new Error('节点配置格式有误')
      }
      return {
        taskId: task.taskId,
        taskName: task.taskName,
        taskType: task.taskType,
        taskDesc: task.taskDesc,
        taskListener: task.taskListener,
        operateCode: task.operateCode,
        parentId: task.parentId || '0',
        taskConfig: config?.handlerType == null ? undefined : {
          ...config,
          configIdList: config.configIdList?.map(String)
        }
      }
    })
  }
}

export function hasParentLinks(flow: FlowDetail) {
  return flow.taskList.some((task) => task.parentId !== '0' && task.parentId !== '')
}

export async function saveFlow(enterpriseId: EnterpriseId, flow: FlowDetail, expected: string) {
  if (enterpriseMock) {
    let nextId = Date.now()
    const taskList = flow.taskList.map((task) => ({ ...task, taskId: task.taskId ?? String(nextId++) }))
    mockSave('flowConfigs', 'flowId', { ...flow, taskList }, true)
    return
  }
  await checkFlowEnterprise(enterpriseId)
  // The J4 save contract replaces all task IDs and leaves parent IDs as submitted.
  if (hasParentLinks(flow)) throw new Error('后端暂无法安全保存带上下级关系的节点')
  const current = await loadFlow(flow.flowId)
  if (hasParentLinks(current) || JSON.stringify(current) !== expected) {
    throw new Error('流程配置已变化，请重新加载后再编辑')
  }
  await enterpriseRequest('put', endpoint + '/modify-flow-config', flow)
}
