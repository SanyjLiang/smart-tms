import type { FileInfoDTO, FileVO } from './types'
import { fileApiPaths } from '@/api/core/endpoint-probe'
import { useOidcClient } from '@/composables/auth/useOidcClient'
import { useUserStore } from '@/store/userStore'
import { mapFileInfo } from './adapters'

const BASE_URL = (import.meta.env.VITE_API_BASE_URL as string) || ''

/**
 * 文件上传地址（C8：`POST /app/common/file/upload`；历史：`POST /common/file/upload`）。
 *
 * 必须是函数而不是常量：路径要跟随「后端是否已切到 C8」在运行时决定。
 *
 * multipart 字段：
 * - `file`：二进制，单文件 ≤ 50MB；
 * - `folder`：整数 1~20，上传目录（默认 1）；
 * - `fileName`：可选，≤ 100 字符。
 *
 * 返回只保证 `fileKey`（服务端不保存访问地址），
 * 展示时必须再走文件 url 接口，不能把 fileKey 直接塞 `<image :src>`。
 */
export function uploadAction(): string {
  return `${BASE_URL}${fileApiPaths().upload}`
}

/**
 * 上传目录（前端语义名）。
 *
 * c5 只给了 `folder` 1~20 的数值范围，没有给枚举；这里按业务分组映射，
 * 联调确认后只需要改 `UPLOAD_FOLDER_CODE` 这一张表。
 */
export const UPLOAD_FOLDER = {
  /** 运单装卸货凭证 */
  WAYBILL: 'waybill',
  /** 费用上报凭证 */
  EXPENSE: 'expense',
  /** 意见反馈 */
  FEEDBACK: 'feedback',
  BANK: 'bank',
} as const

export type UploadFolder = (typeof UPLOAD_FOLDER)[keyof typeof UPLOAD_FOLDER]

/** 业务目录 → c5 `folder` 数值（联调前先用 1/2/3 占位，集中在这里改） */
export const UPLOAD_FOLDER_CODE: Record<string, number> = {
  [UPLOAD_FOLDER.WAYBILL]: 1,
  [UPLOAD_FOLDER.EXPENSE]: 2,
  [UPLOAD_FOLDER.FEEDBACK]: 3,
  [UPLOAD_FOLDER.BANK]: 4,
}

export function uploadFolderCode(folder?: string | number): number {
  if (typeof folder === 'number' && Number.isFinite(folder))
    return Math.min(20, Math.max(1, Math.trunc(folder)))
  return UPLOAD_FOLDER_CODE[String(folder ?? UPLOAD_FOLDER.WAYBILL)] ?? 1
}

/** 上传附加表单字段（`uni.uploadFile` 的 formData）：只发 c5 认的 folder + fileName */
export function buildUploadFormData(
  folderType: string = UPLOAD_FOLDER.WAYBILL,
  fileName = '',
): Record<string, string> {
  const formData: Record<string, string> = { folder: String(uploadFolderCode(folderType)) }
  const name = String(fileName || '').slice(0, 100)
  if (name)
    formData.fileName = name
  return formData
}

/**
 * 上传鉴权头。
 *
 * `uni.uploadFile` 不经过 alova 的 beforeRequest，需要在这里补 Authorization，
 * 逻辑与 `src/api/core/instance` 保持一致：OIDC 优先，其次短信登录 token。
 */
export function buildUploadHeader(): Record<string, string> {
  const header: Record<string, string> = {}

  const oidc = useOidcClient()
  const accessToken = oidc.accessToken.value
  const userStore = useUserStore()
  if (userStore.loginMode === 'oidc' && accessToken) {
    header.Authorization = `Bearer ${accessToken}`
    return header
  }

  if (userStore.loginMode === 'sms' && userStore.token) {
    const head = (userStore.tokenHead || 'Bearer').trim()
    header.Authorization = `${head} ${userStore.token}`
  }
  return header
}

/** 从任意形态的上传响应里取 fileKey：信封 → data → 对象/字符串，逐层降级 */
function pickKey(raw: any): string {
  if (!raw)
    return ''
  if (typeof raw === 'string') {
    const text = raw.trim()
    if (!text)
      return ''
    // 字符串可能是 JSON（有些网关把 body 再包一层字符串）
    if ((text.startsWith('{') && text.endsWith('}')) || (text.startsWith('[') && text.endsWith(']'))) {
      try {
        return pickKey(JSON.parse(text))
      }
      catch {
        return ''
      }
    }
    return text
  }
  if (typeof raw !== 'object')
    return ''
  if (raw.data !== undefined && raw.data !== null)
    return pickKey(raw.data)
  return String(raw.fileKey ?? raw.file_key ?? raw.key ?? raw.url ?? raw.fileUrl ?? raw.file_path ?? '')
}

/**
 * 把上传接口返回体解析成 FileVO。
 *
 * c5 只保证 `file_key`，且不同网关可能返回：
 * - 标准信封 `{code,message,data:{fileKey}}`；
 * - 裸 data 对象；
 * - 纯字符串（fileKey）；
 * - `{code,message,data:`"group1/xx.jpg"`}`。
 *
 * 解析失败抛出可读错误，交给瓦片显示「上传失败 + 重试」，不能静默当成功。
 */
export function resolveUploadFile(response: unknown, fallbackName = ''): FileVO {
  let raw: any = response
  if (typeof raw === 'string') {
    const text = raw.trim()
    if (!text)
      throw new Error('上传返回为空')
    if (text.startsWith('{')) {
      try {
        raw = JSON.parse(text)
      }
      catch {
        throw new Error('上传返回不是合法 JSON')
      }
    }
  }
  if (raw && typeof raw === 'object' && 'code' in raw && raw.code !== undefined && raw.code !== null) {
    const code = Number(raw.code)
    if (Number.isFinite(code) && code !== 10000)
      throw new Error(String(raw.message || raw.msg || '上传失败'))
    raw = raw.data ?? raw
  }
  const fileKey = pickKey(raw)
  if (!fileKey)
    throw new Error('上传返回缺少 fileKey')

  const dto = (raw && typeof raw === 'object' ? raw : {}) as Partial<FileInfoDTO>
  const mapped = mapFileInfo({
    fileId: dto.fileId ?? '',
    fileName: dto.fileName,
    fileSize: dto.fileSize,
    fileKey,
    fileType: dto.fileType,
    url: dto.url ?? (raw as any)?.url,
  })
  return {
    ...mapped,
    fileKey,
    fileName: mapped.fileName || fallbackName || fileKey.split('/').pop() || '',
    fileUrl: mapped.fileUrl || (raw as any)?.fileUrl || undefined,
  }
}

/**
 * 图片展示地址：`GET /common/file/url?fileKey=`（C8：`/app/common/file/query-by-key`）。
 *
 * - mock / 本地临时图（data:、blob:、http、/ 开头）直接用；
 * - 服务端 key 先拼文件 url 接口，避免 `<image>` 拿到 key 显示裂图；
 * - 后端若直接给了 url（fileUrl）优先用。
 */
export function previewUrl(file?: FileVO | null): string {
  if (!file)
    return ''
  const key = String(file.fileKey || '')
  if (/^(?:https?:\/\/|data:|blob:|file:|\/)/.test(key))
    return key
  if (file.fileUrl)
    return file.fileUrl
  if (!key)
    return ''
  return `${BASE_URL}${fileApiPaths().url}?fileKey=${encodeURIComponent(key)}`
}

/** 兼容旧命名：组件里一直叫 fileUrl() */
export function fileUrl(file?: FileVO | null): string {
  return previewUrl(file)
}

/** 文件下载：`GET /common/file/download?fileKey=`（二进制，可带 Authorization） */
export function fileDownloadUrl(file?: FileVO | string | null): string {
  const key = typeof file === 'string' ? file : file?.fileKey
  if (!key)
    return ''
  return `${BASE_URL}${fileApiPaths().download}?fileKey=${encodeURIComponent(key)}`
}

/** 文件访问地址换取：`GET /common/file/url?fileKey=` */
export function fileAccessUrl(fileKey: string): string {
  return `${BASE_URL}${fileApiPaths().url}?fileKey=${encodeURIComponent(String(fileKey))}`
}
