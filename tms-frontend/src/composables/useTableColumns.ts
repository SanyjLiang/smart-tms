import { computed, ref, watch } from 'vue'
import type { ListColumn } from '@/components/listpage/type'

interface Preference {
  prop: string
  visible: boolean
}
function merge(columns: ListColumn[], stored: unknown): Preference[] {
  const remaining = new Set(columns.map((col) => col.prop))
  const result: Preference[] = []
  if (Array.isArray(stored)) {
    for (const entry of stored) {
      if (entry && typeof entry.visible === 'boolean' && remaining.delete(entry.prop))
        result.push({ prop: entry.prop, visible: entry.visible })
    }
  }
  remaining.forEach((prop) => result.push({ prop, visible: true }))
  if (result.length && !result.some((entry) => entry.visible)) result[0]!.visible = true
  return result
}

export function useTableColumns(
  columns: () => ListColumn[],
  tableId: () => string,
  userId: () => string | undefined
) {
  const prefs = ref<Preference[]>([])
  const key = computed(() =>
    userId() ? JSON.stringify(['tms:list-columns:v1', userId(), tableId()]) : ''
  )
  watch(
    [userId, tableId],
    () => {
      let stored: unknown
      try {
        if (key.value) stored = JSON.parse(localStorage.getItem(key.value) || 'null')
      } catch {
        /* 存储不可用时使用默认列 */
      }
      prefs.value = merge(columns(), stored)
    },
    { immediate: true }
  )
  // 同一张表更新列定义时，以当前会话的选择为准，即使未启用持久化。
  watch(
    () => columns().map((column) => column.prop),
    () => {
      prefs.value = merge(columns(), prefs.value)
    }
  )
  const entries = computed(() =>
    prefs.value.flatMap((p) => {
      const column = columns().find((c) => c.prop === p.prop)
      return column ? [{ ...p, column }] : []
    })
  )
  function save(next: Preference[]) {
    prefs.value = next
    try {
      if (key.value) localStorage.setItem(key.value, JSON.stringify(next))
    } catch {
      /* 本次会话仍可使用 */
    }
  }
  function toggle(prop: string) {
    const next = prefs.value.map((p) => (p.prop === prop ? { ...p, visible: !p.visible } : p))
    if (next.some((p) => p.visible)) save(next)
  }
  function move(prop: string, step: -1 | 1) {
    const next = [...prefs.value],
      i = next.findIndex((p) => p.prop === prop),
      j = i + step
    if (i < 0 || j < 0 || j >= next.length) return
    ;[next[i], next[j]] = [next[j]!, next[i]!]
    save(next)
  }
  return {
    entries,
    visible: computed(() => entries.value.filter((p) => p.visible).map((p) => p.column)),
    toggle,
    move,
    restore: () => save(merge(columns(), null))
  }
}
