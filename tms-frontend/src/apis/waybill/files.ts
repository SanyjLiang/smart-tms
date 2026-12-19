import { useHttp } from '@/plugins/http'
import { MOCK_BUSINESS_ENABLED } from '@/mocks'

/**
 * 文件访问地址查询
 *
 * 移动端上传后可能只保存 `fileId`（c7 `/file/upload` 返回 fileId/fileName/fileSize），
 * 也可能保存 `fileKey`（j2 文件服务的存储 Key）。PC 端需要再调用 `/file/query-url`
 * 换取可访问的下载地址，才能回显图片和磅单：
 * - 纯数字按 `fileId` 查询（c7，返回 `{ fileId, url, expireTime }`）；
 * - 其他字符串按 `fileKey` 查询（j2，返回 URL 字符串）。
 */

interface FileUrlVO {
  /** 文件主键 */
  fileId?: number
  /** 相对下载地址，如 /file/download/123 */
  url?: string
  /** 过期时间 */
  expireTime?: number
}

/** 兼容 c7 的对象结构与 j2 的字符串结构 */
type FileUrlResult = FileUrlVO | string

/** 已查询过的地址缓存，避免同一附件重复请求 */
const cache = new Map<string, Promise<string | undefined>>()

/** 拼接接口网关前缀，兼容相对路径和完整域名两种 VITE_API_URL */
function withApiBase(url: string) {
  if (/^https?:\/\//i.test(url)) return url
  const base = String(import.meta.env.VITE_API_URL ?? '').replace(/\/+$/, '')
  if (!base) return url
  if (/^https?:\/\//i.test(base)) {
    return `${base}${url.startsWith('/') ? '' : '/'}${url}`
  }
  return `${base}${url.startsWith('/') ? '' : '/'}${url}`
}

/** 判断附件标识是否可以当作 fileId 查询 */
export function isFileId(value?: string | number) {
  return value != null && /^\d+$/.test(String(value).trim())
}

/**
 * 根据 fileId / fileKey 查询文件访问地址。
 * 空标识、本地 Mock 模式或接口失败时返回 undefined，由调用方降级展示。
 */
export async function queryFileUrl(fileIdOrKey: string | number): Promise<string | undefined> {
  if (MOCK_BUSINESS_ENABLED) return undefined
  const key = String(fileIdOrKey).trim()
  if (!key) return undefined
  if (!cache.has(key)) {
    cache.set(
      key,
      (async () => {
        try {
          const http = useHttp()
          const params = isFileId(key) ? { fileId: Number(key) } : { fileKey: key }
          const res = await http.get<FileUrlResult>('/file/query-url', params, {
            showLoading: false
          })
          const url = typeof res.data === 'string' ? res.data : res.data?.url
          return url ? withApiBase(url) : undefined
        } catch {
          cache.delete(key)
          return undefined
        }
      })()
    )
  }
  return cache.get(key)
}
