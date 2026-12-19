import { createLocalTable, createNo, nowText, slicePage } from '@/utils/local-store'

/**
 * 文件管理（t_file）
 *
 * 后端目前只有附件上传 / 下载相关的零散接口，统一文件中心（列表、分类、
 * 批量删除）尚未下发，这里用本地表承载。接口就绪后替换本文件函数即可。
 */

export type FolderType = 1 | 2

export interface FileRow {
  fileId: number
  /** 1 通用文件 2 货主相关文件（t_file.folder_type） */
  folderType: FolderType
  fileName: string
  fileSize: number
  /** 存储键（t_file.file_key） */
  fileKey: string
  fileType: string
  /** 可访问地址，空表示只有存储键、需后端签名下载 */
  url: string
  creatorName: string
  remark: string
  createTime: string
  updateTime: string
}

export interface FileQuery {
  keyword?: string
  folderType?: FolderType | 'all'
  /** 文件类别：图片 / PDF / 表格 / 文档 / 压缩包 / 其他 */
  fileType?: string
  dateRange?: string[]
  [key: string]: unknown
}

export interface FileDraft {
  fileName: string
  fileSize: number
  folderType: FolderType
  fileType?: string
  url?: string
  remark?: string
}

export const FOLDER_TYPE_OPTIONS = [
  { value: 1, label: '通用文件' },
  { value: 2, label: '货主相关' }
]

export const FILE_TYPE_OPTIONS = [
  { value: '图片', label: '图片' },
  { value: 'PDF', label: 'PDF' },
  { value: '表格', label: '表格' },
  { value: '文档', label: '文档' },
  { value: '压缩包', label: '压缩包' },
  { value: '其他', label: '其他' }
]

export function folderTypeText(value: number) {
  return FOLDER_TYPE_OPTIONS.find((item) => item.value === value)?.label ?? '未知'
}

/** 按扩展名推断文件类别，与后端 t_file.file_type 对应 */
export function fileCategoryOf(fileName: string, mime = '') {
  const ext = fileName.split('.').pop()?.toLowerCase() ?? ''
  if (mime.startsWith('image/') || ['png', 'jpg', 'jpeg', 'gif', 'webp', 'bmp', 'svg'].includes(ext)) return '图片'
  if (mime === 'application/pdf' || ext === 'pdf') return 'PDF'
  if (['xls', 'xlsx', 'csv'].includes(ext)) return '表格'
  if (['zip', 'rar', '7z', 'gz', 'tar'].includes(ext)) return '压缩包'
  if (['doc', 'docx', 'txt', 'md', 'ppt', 'pptx'].includes(ext)) return '文档'
  return '其他'
}

/** 字节数转可读大小 */
export function formatFileSize(size = 0) {
  if (!size) return '0 B'
  const units = ['B', 'KB', 'MB', 'GB', 'TB']
  let value = size
  let index = 0
  while (value >= 1024 && index < units.length - 1) {
    value /= 1024
    index += 1
  }
  return `${value.toFixed(index === 0 ? 0 : 1)} ${units[index]}`
}

const SEED_TIME = '2026-01-01 09:30:00'

const image = (title: string, color: string) =>
  `data:image/svg+xml;charset=utf-8,${encodeURIComponent(
    `<svg xmlns="http://www.w3.org/2000/svg" width="480" height="280"><rect width="480" height="280" fill="${color}"/><text x="50%" y="52%" font-size="28" fill="#ffffff" text-anchor="middle" font-family="sans-serif">${title}</text></svg>`
  )}`

const fileSeed = (): FileRow[] => [
  {
    fileId: 1,
    folderType: 1,
    fileName: '道路运输经营许可证.png',
    fileSize: 386_240,
    fileKey: 'FILE-20260105-001',
    fileType: '图片',
    url: image('道路运输经营许可证', '#2563eb'),
    creatorName: 'admin',
    remark: '公司资质，证照到期前提醒',
    createTime: SEED_TIME,
    updateTime: SEED_TIME
  },
  {
    fileId: 2,
    folderType: 1,
    fileName: '车辆行驶证-川GS1022.jpg',
    fileSize: 512_800,
    fileKey: 'FILE-20260105-002',
    fileType: '图片',
    url: image('车辆行驶证 川GS1022', '#0f766e'),
    creatorName: 'admin',
    remark: '',
    createTime: SEED_TIME,
    updateTime: SEED_TIME
  },
  {
    fileId: 3,
    folderType: 2,
    fileName: '成都锦程物流-运输合同.pdf',
    fileSize: 1_248_000,
    fileKey: 'FILE-20260106-003',
    fileType: 'PDF',
    url: '',
    creatorName: 'kefu',
    remark: '货主合同扫描件',
    createTime: SEED_TIME,
    updateTime: SEED_TIME
  },
  {
    fileId: 4,
    folderType: 2,
    fileName: '12月运费结算清单.xlsx',
    fileSize: 96_400,
    fileKey: 'FILE-20260106-004',
    fileType: '表格',
    url: '',
    creatorName: 'caiwu',
    remark: '月度对账附件',
    createTime: SEED_TIME,
    updateTime: SEED_TIME
  },
  {
    fileId: 5,
    folderType: 1,
    fileName: '司机入职资料.zip',
    fileSize: 8_908_800,
    fileKey: 'FILE-20260107-005',
    fileType: '压缩包',
    url: '',
    creatorName: 'diaodu',
    remark: '',
    createTime: SEED_TIME,
    updateTime: SEED_TIME
  },
  {
    fileId: 6,
    folderType: 1,
    fileName: '系统操作手册.docx',
    fileSize: 224_300,
    fileKey: 'FILE-20260107-006',
    fileType: '文档',
    url: '',
    creatorName: 'admin',
    remark: '内部培训资料',
    createTime: SEED_TIME,
    updateTime: SEED_TIME
  }
]

const files = createLocalTable<FileRow>('tms:system:file:v1', fileSeed)

function nextFileId() {
  return files.all().reduce((max, row) => Math.max(max, row.fileId), 0) + 1
}

/** 文件列表（按创建时间倒序，支持分类、文件夹、关键字、时间范围过滤） */
export async function listFilesPage(query: FileQuery, pageIndex = 1, pageSize = 15) {
  const keyword = String(query.keyword ?? '').trim()
  const folderType = query.folderType
  const fileType = String(query.fileType ?? '').trim()
  const [start, end] = query.dateRange ?? []
  const rows = files
    .all()
    .filter((row) => folderType === undefined || folderType === 'all' || row.folderType === Number(folderType))
    .filter((row) => !fileType || row.fileType === fileType)
    .filter(
      (row) =>
        !keyword ||
        row.fileName.includes(keyword) ||
        row.fileKey.includes(keyword) ||
        row.creatorName.includes(keyword)
    )
    .filter((row) => {
      if (!start || !end) return true
      const date = row.createTime.slice(0, 10)
      return date >= String(start) && date <= String(end)
    })
    .sort((a, b) => b.createTime.localeCompare(a.createTime) || b.fileId - a.fileId)
  return slicePage(rows, pageIndex, pageSize)
}

/** 新增文件（上传成功后登记） */
export function createFile(draft: FileDraft) {
  const fileName = String(draft.fileName ?? '').trim()
  if (!fileName) throw new Error('文件名不能为空')
  const now = nowText()
  const row: FileRow = {
    fileId: nextFileId(),
    folderType: draft.folderType,
    fileName,
    fileSize: Number(draft.fileSize ?? 0),
    fileKey: createNo('FILE'),
    fileType: draft.fileType || fileCategoryOf(fileName),
    url: String(draft.url ?? ''),
    creatorName: 'admin',
    remark: String(draft.remark ?? ''),
    createTime: now,
    updateTime: now
  }
  files.insert(row)
  return row
}

/** 重命名 / 修改备注与所属文件夹 */
export function updateFile(fileId: number, patch: Partial<Pick<FileRow, 'fileName' | 'folderType' | 'remark'>>) {
  const current = files.all().find((row) => row.fileId === fileId)
  if (!current) throw new Error('文件不存在或已被删除')
  const fileName = String(patch.fileName ?? current.fileName).trim()
  if (!fileName) throw new Error('文件名不能为空')
  const next: FileRow = {
    ...current,
    fileName,
    folderType: patch.folderType ?? current.folderType,
    remark: patch.remark ?? current.remark,
    fileType: fileCategoryOf(fileName, current.fileType === '图片' ? 'image/*' : ''),
    updateTime: nowText()
  }
  files.update(next, 'fileId')
  return next
}

/** 批量删除 */
export function removeFiles(fileIds: number[]) {
  if (!fileIds.length) return 0
  files.remove(fileIds.map(String), 'fileId')
  return fileIds.length
}

/** 概览统计 */
export function fileStats() {
  const list = files.all()
  const totalSize = list.reduce((sum, row) => sum + row.fileSize, 0)
  return {
    total: list.length,
    totalSize,
    image: list.filter((row) => row.fileType === '图片').length,
    document: list.filter((row) => ['PDF', '表格', '文档'].includes(row.fileType)).length,
    folderGeneral: list.filter((row) => row.folderType === 1).length,
    folderShipper: list.filter((row) => row.folderType === 2).length
  }
}

/** 恢复示例数据 */
export function resetFileData() {
  files.reset()
  return files.all().length
}
