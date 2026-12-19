import type { AttachmentFile } from '@/types/attachment'

/** 上传后的文件对象，id 和 url 必填，字段定义见 @/types/attachment */
export interface FileItem extends AttachmentFile {
  id: string
  url: string
}
