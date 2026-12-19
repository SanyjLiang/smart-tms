import { getEnterprise } from '@/apis/login'
import { MOCK_BUSINESS_ENABLED } from '@/mocks'
import { DataUpType, useHttp } from '@/plugins/http'
import { useUserStore } from '@/stores/user'

export type EnterpriseId = string | number
export type EnterpriseRow = Record<string, any>
export type EnterpriseMethod = 'get' | 'post' | 'put' | 'delete'

export const organization = '/enterprise-office/organization'
export const roles = '/enterprise-office/role'
export const menus = '/system-settings/menus'
export const enterpriseFilePath = '/sysmanager/file'

export function parseEnterpriseResponse(data: unknown) {
  if (typeof data !== 'string' || !data.trim()) return data
  if (!/^[\[{]/.test(data.trimStart())) return data
  // IDs are returned as strings by some services, and as JSON integers by others.
  return JSON.parse(data.replace(/"(?:[^"\\]|\\.)*"|-?(?:0|[1-9]\d*)(?:\.\d+)?(?:e[+-]?\d+)?/gi, (token) =>
    /^-?\d+$/.test(token) && !Number.isSafeInteger(Number(token)) ? JSON.stringify(token) : token
  ))
}

function servicePath(path: string) {
  if (/^\/(?:flow|notice|pic|costapply|performance\/sales-target|enterprise\/(?:baseinfo|bank|invoice|businesssetting|flowconfig))(?:\/|$)/.test(path)) return '/j4-bizoffice' + path
  if (/^\/(?:system-config|dd|t-dict-value|enterprise|file)(?:\/|$)/.test(path)) return '/sysmanager' + path
  if (/^\/(?:changelog|login-log|operate-log)(?:\/|$)/.test(path)) return '/syslog' + path
  return path
}

export async function enterpriseRequest<T>(
  method: EnterpriseMethod, url: string, payload?: unknown, params?: EnterpriseRow
): Promise<T> {
  const { data, code, message } = await useHttp().request<T>(method, servicePath(url), {
    data: payload, params, upType: method === 'get' ? DataUpType.form : DataUpType.json,
    paramsSerializer: { indexes: null },
    transformResponse: [parseEnterpriseResponse],
    additionalSuccessCodes: [0, 200]
  })
  if (![0, 200, 10000].includes(code) || data === false) throw new Error(message || '请求失败')
  return data as T
}

export function businessPage(input: unknown): { rows: EnterpriseRow[]; total: number } {
  if (Array.isArray(input)) return { rows: input, total: input.length }
  if (input && typeof input === 'object') {
    const page = input as EnterpriseRow
    const rows = page.rows ?? page.list ?? page.records
    if (Array.isArray(rows)) return { rows, total: Number(page.total ?? rows.length) }
    if (rows == null && (page.total === 0 || page.total === '0')) return { rows: [], total: 0 }
  }
  throw new Error('服务返回的列表格式不正确')
}

export function recordUrl(base: string, id: unknown) {
  if (id === undefined || id === null || id === '') throw new Error('缺少记录编号')
  return base + '/' + encodeURIComponent(String(id))
}

export function sameId(a: unknown, b: unknown) {
  return a != null && b != null && String(a) === String(b)
}

export async function currentEnterpriseId(): Promise<EnterpriseId> {
  const id = useUserStore().getUser?.enterpriseId ?? (await getEnterprise())?.enterpriseId
  if (id == null) throw new Error('当前账号没有可用的企业编号')
  return id
}

export function plainText(value: unknown): string {
  if (typeof value !== 'string') return ''
  if (!/<[a-z!/]/i.test(value)) return value
  const parsed = new DOMParser().parseFromString(value, 'text/html')
  parsed.querySelectorAll('script, style, template').forEach((node) => node.remove())
  parsed.querySelectorAll('p, div, br, li, tr, h1, h2, h3').forEach((node) => node.append('\n'))
  return parsed.body.textContent?.trim() ?? ''
}

export function escapedHtml(value: string): string {
  const container = document.createElement('div')
  container.textContent = value
  return container.innerHTML.replace(/\r?\n/g, '<br>')
}

export { MOCK_BUSINESS_ENABLED as enterpriseMock }
