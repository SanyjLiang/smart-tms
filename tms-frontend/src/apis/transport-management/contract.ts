import type { PageDTO, PageQuery } from '@/apis/type'
import type { EmployeeVO } from '@/apis/order/type'
import { listDrivers, listFleets } from '@/apis/affairs'
import { getShipperOptions } from '@/apis/shipper'
import { useHttp } from '@/plugins/http'
import { transportPage, transportRequest } from '.'

type Id = number | string
export interface ContractRow {
  contractId: Id
  contractCode?: string
  contractName: string
  signerType?: string
  signType: number
  contractType: number
  contractTypeName?: string
  responsibleUserName?: string
  orderNo?: string
  waybillNumber?: string
  contractFile?: { fileId: Id; fileName: string; fileKey?: string }[]
  expirationDate: string
  status: number
  createUserName?: string
  createTime?: string
  remark?: string
}

export interface ContractForm {
  contractName: string
  contractType: number
  signType: number
  expirationDate: string
  contractCode?: string
  responsibleUserId?: Id
  templateId?: Id
  signerType?: string
  signerBelongId?: Id
  contractFile?: string
  remark?: string
}

export type ContractFilters = {
  keywords?: string
  status?: number
  contractType?: number
  createTime?: [string, string]
}

export const queryContracts = (params: ContractFilters & PageQuery) =>
  transportPage(
    useHttp().get<PageDTO<ContractRow>>('/j9-transport/contract/query-list', params, {
      paramsSerializer: { indexes: null }
    }),
    '查询合同失败'
  )

export async function contractTypes() {
  const rows = await transportRequest(
    useHttp().get<{ contractTypeId: Id; name?: string; contractTypeName?: string }[]>(
      '/business-material/contract-type/query-names'
    ),
    '读取合同类型失败'
  )
  return (rows ?? []).map((row) => ({
    value: Number(row.contractTypeId),
    label: row.name ?? row.contractTypeName ?? String(row.contractTypeId)
  }))
}

export async function contractTemplates() {
  const rows = await transportRequest(
    useHttp().get<{ templateId: Id; templateName: string }[]>(
      '/business-material/contract-template/query-names'
    ),
    '读取合同模板失败'
  )
  return (rows ?? []).map((row) => ({ value: row.templateId, label: row.templateName }))
}

export async function contractEmployees({ keyword }: { keyword?: string } = {}) {
  const page = await transportRequest(
    useHttp().get<PageDTO<EmployeeVO>>('/enterprise-office/organization/employees/query', {
      keyword,
      pageIndex: 1,
      pageSize: 50
    }),
    '读取合同负责人失败'
  )
  return (page?.rows ?? []).map((row) => ({ id: row.employeeId, name: row.actualName }))
}

export async function contractSigners(type: string, keyword?: string) {
  if (type === '3') {
    const rows = await getShipperOptions({ keyword, limit: 20 })
    return rows.map((row) => ({ id: row.shipperId, name: row.shipperName }))
  }
  const paging = { pageIndex: 1, pageSize: 200 }
  const search = keyword?.trim() || undefined
  const rows =
    type === '1'
      ? (await listDrivers({ ...paging, keyWords: search })).rows.map((row) => ({
          id: row.id,
          name: String(row.driverName ?? '')
        }))
      : (await listFleets({ ...paging, keyword: search })).rows.map((row) => ({
          id: row.id,
          name: String(row.fleetName ?? '')
        }))
  return rows.filter((row) => row.id && row.name)
}

export function saveContract(form: ContractForm, id?: Id) {
  const http = useHttp()
  return id === undefined
    ? transportRequest(http.post('/j9-transport/contract/add', form), '新增合同失败')
    : transportRequest(http.put('/j9-transport/contract/update', { ...form, contractId: id }), '更新合同失败')
}

export const revokeContract = (id: Id) =>
  transportRequest(useHttp().put(`/j9-transport/contract/update-status/${id}`, {}), '作废合同失败')

export async function uploadContract(file: File) {
  const result = await transportRequest(
    useHttp().postWithFile<{ fileKey: string }>('/file/upload', {
      file,
      folderType: 7,
      fileType: file.name.split('.').pop()?.toLowerCase()
    }),
    '上传合同附件失败'
  )
  if (!result?.fileKey) throw new Error('上传服务未返回附件路径')
  return result.fileKey
}

export async function downloadContract(row: ContractRow) {
  const response = await useHttp().getFile(
    `/j9-transport/contract/get-contract-file/${row.contractId}`,
    undefined,
    {
      responseType: 'blob'
    }
  )
  const file: Blob = response.data
  if (file.type.includes('json')) {
    const result = JSON.parse(await file.text()) as { message?: string }
    throw new Error(result.message || '下载合同失败')
  }
  const anchor = document.createElement('a')
  const url = URL.createObjectURL(file)
  anchor.href = url
  anchor.download = row.contractFile?.[0]?.fileName || row.contractCode || '合同附件'
  anchor.click()
  window.setTimeout(() => URL.revokeObjectURL(url), 1000)
}
