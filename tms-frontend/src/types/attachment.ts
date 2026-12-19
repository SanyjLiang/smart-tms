/**
 * 通用附件/文件信息
 * 由附件下载、预览、上传等组件共用，业务侧可直接扩展
 */
export interface AttachmentFile {
  /** 文件唯一标识（后端返回的 id 或前端生成的 uid） */
  id?: string
  /** 文件名，包含扩展名 */
  name: string
  /** 可访问的文件地址 */
  url: string
  /** MIME 类型，如 image/png、application/pdf */
  type?: string
  /** 文件大小，单位字节 */
  size?: number
  /** 上传状态，仅上传场景使用 */
  status?: 'success' | 'uploading' | 'fail'
}
