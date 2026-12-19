import type {
  AssetAttachment,
  AssetId,
  AssetOption,
  AssetRecord,
  CategoryNode
} from '@/apis/fixed-asset'
import type { AssetField } from './modules'

export function categoryRows(
  nodes: CategoryNode[],
  parentName?: string,
  parentId?: AssetId
): AssetRecord[] {
  return (nodes ?? []).flatMap((node) => [
    { categoryId: node.value, categoryName: node.label, parentName, parentId },
    ...categoryRows(node.children ?? [], node.label, node.value)
  ])
}

export function assetText(key: string, value: unknown, options?: AssetOption[]): string {
  if (value === undefined || value === null || value === '') return '—'
  if (key === 'completeFlag')
    return [true, 1, 'true', '1'].includes(value as AssetId) ? '已完成' : '未完成'
  if (key === 'disabledFlag')
    return [true, 1, 'true', '1'].includes(value as AssetId) ? '已禁用' : '已启用'
  if (Array.isArray(value)) {
    const values = value.map(
      (item) => item?.valueName ?? item?.actualName ?? item?.fileName ?? item?.valueCode ?? item
    )
    return values.length ? values.join('、') : '—'
  }
  const label = options?.find((item) => String(item.value) === String(value))?.label
  return label ?? String(value).replace(/^(\d{4}-\d{2}-\d{2})T/, '$1 ')
}

export function initialFields(fields: AssetField[], row?: AssetRecord): AssetRecord {
  return Object.fromEntries(
    fields.map((field) => {
      const value = row?.[field.key]
      const initial =
        Array.isArray(value) && field.source && !field.multiple ? value[0]?.valueCode : value
      if (initial != null && (field.kind === 'date' || field.kind === 'datetime')) {
        return [
          field.key,
          field.kind === 'date' ? String(initial).slice(0, 10) : String(initial).replace('T', ' ')
        ]
      }
      if (field.kind === 'number' && initial != null) return [field.key, Number(initial)]
      return [field.key, initial ?? field.defaultValue]
    })
  )
}

export function validatedFields(fields: AssetField[], form: AssetRecord) {
  const data: AssetRecord = {}
  for (const field of fields) {
    const raw = form[field.key]
    const value = typeof raw === 'string' ? raw.trim() : raw
    const empty = value == null || value === '' || (Array.isArray(value) && value.length === 0)
    if (empty && field.required) throw new Error(`请填写或选择${field.label}`)
    if (
      field.kind === 'number' &&
      !empty &&
      (typeof value !== 'number' ||
        !Number.isFinite(value) ||
        value < 0 ||
        (field.max != null && value > field.max))
    ) {
      throw new Error(`${field.label}超出允许范围`)
    }
    if (
      !empty ||
      (field.kind === 'files' && Array.isArray(raw)) ||
      (raw === '' &&
        (field.kind === 'textarea' || (!field.kind && !field.source && !field.options)))
    ) {
      data[field.key] = value
    }
  }
  return data
}

export function savedAttachments(value: unknown): AssetAttachment[] {
  if (!Array.isArray(value)) return []
  return value.filter(
    (file): file is AssetAttachment =>
      typeof file?.fileKey === 'string' && typeof file.fileName === 'string'
  )
}

export function attachmentUrl(url?: string) {
  if (!url || !/^(https?:\/\/|\/[^/])/i.test(url)) return undefined
  try {
    const target = new URL(url, window.location.origin)
    return ['http:', 'https:'].includes(target.protocol) ? target.href : undefined
  } catch {
    return undefined
  }
}
