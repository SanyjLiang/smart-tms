import { useHttp } from '@/plugins/http'
import type { JsonVO } from '@/apis/type'

export interface AreaRow {
  areaCode: number
  parentCode: number
  areaName: string
  fullName: string
  depth: number
  childCount: number
  hasChildren?: boolean
}

export type AreaDraft = Pick<AreaRow, 'areaCode' | 'parentCode' | 'areaName' | 'fullName'>
const base = '/sysmanager/area'

function unwrap<T>(res: JsonVO<T>): T {
  if (res.code !== 10000 || res.data == null) throw new Error(res.message || '地区服务未返回数据')
  return res.data
}

export async function listAreaNodes(parentCode: number) {
  const rows = unwrap(
    await useHttp().get<AreaRow[]>(base + '/query-area-name-list', { parentCode })
  )
  if (!Array.isArray(rows)) throw new Error('地区目录数据格式异常')
  return rows
}

export async function listAreasPage(
  parentCode: number,
  areaName = '',
  pageIndex = 1,
  pageSize = 15
) {
  const page = unwrap(
    await useHttp().get<{ rows: AreaRow[]; total: number }>(base + '/query-area-list', {
      parentCode,
      areaName: areaName.trim() || undefined,
      pageIndex,
      pageSize
    })
  )
  if (!Array.isArray(page.rows)) throw new Error('地区列表数据格式异常')
  return { rows: page.rows, total: Number(page.total) }
}

export async function saveArea(draft: AreaDraft, editing: boolean) {
  const { areaCode, parentCode } = draft
  if (!Number.isInteger(areaCode) || areaCode < 1 || areaCode > 4294967295)
    throw new Error('地区编码须为 1 至 4294967295 的整数')
  const data = { areaCode, areaName: draft.areaName.trim(), fullName: draft.fullName.trim() }
  if (!data.areaName || !data.fullName) throw new Error('请填写地区名称和全称')
  const http = useHttp()
  return unwrap(
    editing
      ? await http.put<number>(base + '/modify-area', data)
      : await http.post<number>(base + '/add-area', { ...data, parentCode })
  )
}

export async function removeArea(row: AreaRow) {
  if (row.childCount > 0 || row.hasChildren) throw new Error('请先处理下级地区')
  return unwrap(await useHttp().delete<number>(base + '/delete-area/' + row.areaCode))
}
