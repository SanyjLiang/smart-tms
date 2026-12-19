import axios from 'axios'
import { useUserStore } from '@/stores/user'

export type AssetId = string | number
export interface AssetRecord {
  [key: string]: unknown
}
export interface AssetOption {
  value: AssetId
  label: string
}
export interface AssetAttachment {
  fileKey: string
  fileName: string
  fileUrl?: string
}

interface AssetResponse<T> {
  code: number
  ok?: boolean
  msg?: string
  message?: string
  data: T
}

const assetHttp = axios.create({ timeout: 15000 })

export async function requestAsset<T>(
  path: string,
  data?: unknown,
  service: 'asset' | 'admin' = 'asset'
) {
  const token = useUserStore().getToken
  const prefix = service === 'asset' ? '/fixed-asset-api' : '/fixed-asset-admin-api'
  const headers = token ? { Authorization: `Bearer ${token}`, 'x-access-token': token } : undefined
  try {
    const result = await assetHttp.request<AssetResponse<T>>({
      url: prefix + path,
      method: data === undefined ? 'GET' : 'POST',
      data,
      headers,
      // Reference workflow actions use GET. Avoid cached results for repeated requests.
      params: data === undefined ? { _: Date.now() } : undefined
    })
    const body = result.data
    if ((body?.code === 0 || body?.code === 10000) && body.ok !== false) return body.data
    throw new Error(body?.msg || body?.message || '固定资产服务返回了无效响应')
  } catch (error) {
    if (axios.isAxiosError<AssetResponse<T>>(error)) {
      const body = error.response?.data
      throw new Error(
        body?.msg ||
          body?.message ||
          (error.response?.status === 401
            ? '固定资产服务登录已失效，请重新登录'
            : '无法连接固定资产服务，请检查网关配置')
      )
    }
    throw error
  }
}

interface ReferencePage<T> {
  list?: T[]
  rows?: T[]
  total: number | string
}

export async function queryAssetPage(
  path: string,
  filters: AssetRecord,
  pageIndex = 1,
  pageSize = 10
) {
  const page = await requestAsset<ReferencePage<AssetRecord>>(path, {
    ...filters,
    pageNum: pageIndex,
    pageSize
  })
  const total = Number(page?.total)
  if (page?.total == null || !Number.isSafeInteger(total) || total < 0)
    throw new Error('列表分页数据无效')
  return { rows: page.list ?? page.rows ?? [], total, pageIndex, pageSize }
}

export interface CategoryNode {
  value: AssetId
  label: string
  children?: CategoryNode[]
}

export const categoryTree = () =>
  requestAsset<CategoryNode[]>('/category/tree', { categoryType: 1 })

export function categoryOptions(
  nodes: CategoryNode[],
  parent = '',
  excluded?: AssetId
): AssetOption[] {
  return (nodes ?? []).flatMap((node) => {
    if (String(node.value) === String(excluded)) return []
    const label = parent ? `${parent} / ${node.label}` : node.label
    return [{ value: node.value, label }, ...categoryOptions(node.children ?? [], label, excluded)]
  })
}

export async function locationOptions() {
  const rows =
    await requestAsset<{ locationId: AssetId; locationName: string; disabledFlag?: boolean }[]>(
      '/location/query/list'
    )
  return (rows ?? [])
    .filter((row) => !row.disabledFlag)
    .map((row) => ({ value: row.locationId, label: row.locationName }))
}

export async function departmentOptions(enterpriseId: AssetId) {
  const rows = await requestAsset<{ departmentId: AssetId; name: string }[]>(
    `/department/listByEnterprise/${encodeURIComponent(enterpriseId)}`,
    undefined,
    'admin'
  )
  return (rows ?? []).map((row) => ({ value: row.departmentId, label: row.name }))
}

export async function employeeOptions(
  enterpriseId: AssetId,
  departmentId?: AssetId,
  keyword?: string
) {
  const page = await requestAsset<ReferencePage<{ employeeId: AssetId; actualName: string }>>(
    '/employee/query',
    {
      enterpriseId,
      departmentId,
      keyword,
      pageNum: 1,
      pageSize: 30,
      disabledFlag: false
    },
    'admin'
  )
  return (page?.list ?? page?.rows ?? []).map((row) => ({
    value: row.employeeId,
    label: row.actualName
  }))
}

export async function assetDictionary(code: string) {
  const rows = await requestAsset<{ valueCode: string; valueName: string }[]>(
    `/support/dict/value/list/${encodeURIComponent(code)}`,
    undefined,
    'admin'
  )
  return (rows ?? []).map((row) => ({ value: row.valueCode, label: row.valueName }))
}

export async function uploadAssetAttachment(file: File) {
  const form = new FormData()
  form.append('file', file)
  form.append('folder', '17')
  const attachment = await requestAsset<AssetAttachment>('/support/file/upload', form, 'admin')
  if (!attachment?.fileKey) throw new Error('上传服务未返回附件标识')
  return attachment
}

export function rowId(row: AssetRecord, key: string): AssetId {
  const id = row[key]
  if (typeof id === 'string' && id.trim()) return id
  if (typeof id === 'number' && Number.isSafeInteger(id)) return id
  throw new Error('服务未返回有效的记录标识')
}

export function assetPath(prefix: string, id: AssetId) {
  return `${prefix}/${encodeURIComponent(id)}`
}
