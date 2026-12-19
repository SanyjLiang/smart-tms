/**
 * 本地演示数据表
 *
 * 业务页面在「后端接口就绪前」需要可点、可增删改查，这里用 localStorage 承载一张表：
 * - 仅开发环境写入示例数据，生产环境不会凭空造数据；
 * - 统一读写入口，后续把 `*-data.ts` 换成接口调用即可，页面不用改。
 *
 * TODO 后端接口就绪后：各模块 `*-data.ts` 改为调用 `@/apis/{module}`，删除本文件。
 */

/** 本地表读写能力 */
export interface LocalTable<T> {
  /** 读取全部数据 */
  all: () => T[]
  /** 覆盖写入全部数据 */
  replace: (rows: T[]) => void
  /** 新增一条 */
  insert: (row: T) => void
  /** 按主键更新一条 */
  update: (row: T, key: keyof T) => void
  /** 按主键批量删除 */
  remove: (ids: string[], key: keyof T) => void
  /** 恢复为示例数据 */
  reset: () => void
}

/**
 * 创建本地表
 * @param storageKey localStorage 键名
 * @param seed 示例数据构造函数（仅开发环境首次读取时写入）
 */
export function createLocalTable<T>(storageKey: string, seed: () => T[]): LocalTable<T> {
  const read = (): T[] | null => {
    const raw = localStorage.getItem(storageKey)
    if (!raw) return null
    try {
      const parsed = JSON.parse(raw)
      return Array.isArray(parsed) ? (parsed as T[]) : null
    } catch {
      return null
    }
  }
  const write = (rows: T[]) => localStorage.setItem(storageKey, JSON.stringify(rows))

  const ensure = (): T[] => {
    const stored = read()
    if (stored) return stored
    const initial = import.meta.env.DEV ? seed() : []
    if (initial.length) write(initial)
    return initial
  }

  return {
    all: ensure,
    replace: write,
    insert(row) {
      write([...ensure(), row])
    },
    update(row, key) {
      write(ensure().map((item) => (item[key] === row[key] ? row : item)))
    },
    remove(ids, key) {
      const targets = new Set(ids.map(String))
      write(ensure().filter((item) => !targets.has(String(item[key]))))
    },
    reset() {
      write(import.meta.env.DEV ? seed() : [])
    }
  }
}

/**
 * 分页切片
 * @param rows 已过滤的全量数据
 * @param pageIndex 页码（从 1 开始）
 * @param pageSize 每页条数
 */
export function slicePage<T>(rows: T[], pageIndex = 1, pageSize = 10) {
  const start = Math.max(0, (pageIndex - 1) * pageSize)
  return { rows: rows.slice(start, start + pageSize), total: rows.length }
}

/**
 * 生成业务单号：前缀 + 时间 + 随机尾部
 * @param prefix 单号前缀，如 DD / YD
 */
export function createNo(prefix: string) {
  const now = new Date()
  const pad = (value: number, size = 2) => String(value).padStart(size, '0')
  const stamp =
    String(now.getFullYear()) +
    pad(now.getMonth() + 1) +
    pad(now.getDate()) +
    pad(now.getHours()) +
    pad(now.getMinutes()) +
    pad(now.getSeconds())
  const random = String(Math.floor(Math.random() * 900) + 100)
  return `${prefix}${stamp}${random}`
}

/**
 * 当前时间，格式 YYYY-MM-DD HH:mm:ss
 */
export function nowText() {
  const now = new Date()
  const pad = (value: number) => String(value).padStart(2, '0')
  return `${now.getFullYear()}-${pad(now.getMonth() + 1)}-${pad(now.getDate())} ${pad(now.getHours())}:${pad(now.getMinutes())}:${pad(now.getSeconds())}`
}
