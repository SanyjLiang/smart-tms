import type { WaybillAttachments, WaybillFile } from './type'

export const voucherAttachmentFields = [
  { key: 'attachment', label: '凭证图片' },
  { key: 'sceneAttachment', label: '人车合影' },
  { key: 'poundListAttachment', label: '磅单' }
] as const

export function isFileUrl(value: string) {
  return /^(?:https?:\/\/|\/(?!\/))/i.test(value) && !value.includes('\\')
}

export function normalizeAttachments(value?: WaybillAttachments): WaybillFile[] {
  if (!value) return []
  if (Array.isArray(value)) {
    return value.flatMap((item) => {
      if (typeof item === 'string') return normalizeAttachments(item)
      if (!item || typeof item !== 'object') return []
      const key = item.fileKey ?? item.fileId
      const url = item.fileUrl ?? item.url ?? key
      const fileUrl = url && isFileUrl(String(url)) ? String(url) : undefined
      return key || item.fileName || fileUrl
        ? [{ ...item, fileKey: key == null ? undefined : String(key), fileUrl }]
        : []
    })
  }
  const text = value.trim()
  if (!text) return []
  if (text.startsWith('[') || text.startsWith('{')) {
    try {
      const parsed = JSON.parse(text)
      return normalizeAttachments(Array.isArray(parsed) ? parsed : [parsed])
    } catch {
      return []
    }
  }
  return text
    .split(',')
    .map((item) => item.trim())
    .filter(Boolean)
    .map((item) => (isFileUrl(item) ? { fileUrl: item } : { fileKey: item }))
}

export function attachmentName(file: WaybillFile) {
  return file.fileName || file.fileKey || file.fileUrl?.split('?')[0]?.split('/').pop() || '附件'
}
