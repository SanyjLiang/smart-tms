import { computed, shallowRef } from 'vue'

/**
 * 表格跨页选择逻辑
 * 用 Map 按唯一键保存选中行，翻页后不会丢失；取消选择后不会被旧数据“复活”
 * @param rowKey 唯一键字段，默认 id
 */
export function useTableSelect<T extends Record<string, any>>(rowKey = 'id') {
  /** 已选行，key 为 rowKey 对应值；使用 shallowRef + 整体替换保证响应式可靠 */
  const selectedMap = shallowRef<Map<any, any>>(new Map())

  /** 提交一次变更 */
  function commit(next: Map<any, any>) {
    selectedMap.value = next
  }

  /** 已选行数组 */
  const selectedRows = computed(() => Array.from(selectedMap.value.values()) as T[])

  /** 已选主键数组 */
  const selectedKeys = computed(() => Array.from(selectedMap.value.keys()))

  /** 已选数量 */
  const selectedCount = computed(() => selectedMap.value.size)

  /**
   * 选中一行
   * @param row 行数据
   */
  function select(row: T) {
    if (!row) return
    const key = row[rowKey]
    if (key === undefined || key === null) return
    const next = new Map(selectedMap.value)
    next.set(key, row)
    commit(next)
  }

  /**
   * 取消选中一行
   * @param row 行数据或主键
   */
  function unselect(row: T | any) {
    const key = typeof row === 'object' && row !== null ? row[rowKey] : row
    if (!selectedMap.value.has(key)) return
    const next = new Map(selectedMap.value)
    next.delete(key)
    commit(next)
  }

  /**
   * 切换选中状态
   * @param row 行数据
   * @param selected 是否选中
   */
  function toggle(row: T, selected: boolean) {
    if (selected) select(row)
    else unselect(row)
  }

  /**
   * 批量设置选中项（用于打开弹窗时回显）
   * @param rows 行数据
   * @param keys 只有主键时使用，仅记录 key
   */
  function setSelected(rows: T[] = [], keys: any[] = []) {
    const next = new Map<any, any>()
    rows.forEach((row) => {
      if (row && row[rowKey] !== undefined && row[rowKey] !== null) next.set(row[rowKey], row)
    })
    keys.forEach((key) => {
      if (key === undefined || key === null || key === '') return
      if (!next.has(key)) next.set(key, { [rowKey]: key })
    })
    commit(next)
  }

  /** 清空选择 */
  function clear() {
    commit(new Map())
  }

  return {
    selectedMap,
    selectedRows,
    selectedKeys,
    selectedCount,
    select,
    unselect,
    toggle,
    setSelected,
    clear
  }
}
