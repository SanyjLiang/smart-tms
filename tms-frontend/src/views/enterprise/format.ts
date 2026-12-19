import { plainText, sameId } from '@/apis/enterprise'
import type { Field } from './definitions'

export function displayValue(field: Field, value: unknown): string {
  if (field.options) {
    const found = field.options.find((item) => sameId(item.value, value) ||
      (typeof item.value === 'boolean' && (value === 0 || value === 1) && item.value === Boolean(value)))
    if (found) return found.label
  }
  if (typeof value === 'boolean' || (field.type === 'switch' && (value === 0 || value === 1))) return value ? '是' : '否'
  if (Array.isArray(value)) return value.map((item) => typeof item === 'object' && item
    ? String(item.fileName ?? item.name ?? item.fileKey ?? '附件') : String(item)).join('、') || '—'
  if (value == null || value === '') return '—'
  if (typeof value !== 'string') return String(value)
  if (field.type === 'date') return value.slice(0, 10)
  if (field.type === 'datetime' || /Time$/.test(field.key)) return value.replace('T', ' ').slice(0, 19)
  return plainText(value)
}
