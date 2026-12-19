/**
 * 货主模块常量与展示转换
 */

/** 货主类型 */
export const SHIPPER_NATURE_MAP: Record<number, string> = {
  0: '企业',
  1: '个人'
}

/** 校验状态 */
export const VERIFY_FLAG_MAP: Record<number, string> = {
  0: '待校验',
  1: '已校验'
}

/** 审核状态 */
export const AUDIT_STATUS_MAP: Record<number, string> = {
  1: '待审核',
  2: '审核通过',
  3: '审核驳回'
}

/** 标签 */
export const SHIPPER_TAG_MAP: Record<number, string> = {
  1: '重点客户',
  2: '普通客户',
  3: '潜在客户'
}

/** 等级 */
export const SHIPPER_GRADE_MAP: Record<number, string> = {
  1: 'A',
  2: 'B',
  3: 'C'
}

/** 业务关系 */
export const SHIPPER_TYPE_MAP: Record<number, string> = {
  0: '客户',
  1: '工厂'
}

/** 审核状态对应的标签颜色 */
export type ShipperTagType = 'primary' | 'success' | 'warning' | 'info' | 'danger'

/** 审核状态标签颜色 */
export const AUDIT_STATUS_TAG_TYPE_MAP: Record<number, ShipperTagType> = {
  1: 'warning',
  2: 'success',
  3: 'danger'
}

/** 货主类型下拉选项（P1 筛选用） */
export const SHIPPER_NATURE_OPTIONS = Object.entries(SHIPPER_NATURE_MAP).map(([value, label]) => ({
  value: Number(value),
  label
}))

/** 审核状态下拉选项（P1 筛选用） */
export const AUDIT_STATUS_OPTIONS = Object.entries(AUDIT_STATUS_MAP).map(([value, label]) => ({
  value: Number(value),
  label
}))

/** 标签下拉选项 */
export const SHIPPER_TAG_OPTIONS = Object.entries(SHIPPER_TAG_MAP).map(([value, label]) => ({
  value: Number(value),
  label
}))

/** 等级下拉选项 */
export const SHIPPER_GRADE_OPTIONS = Object.entries(SHIPPER_GRADE_MAP).map(([value, label]) => ({
  value: Number(value),
  label
}))

/** 业务关系下拉选项 */
export const SHIPPER_TYPE_OPTIONS = Object.entries(SHIPPER_TYPE_MAP).map(([value, label]) => ({
  value: Number(value),
  label
}))

/** 校验状态下拉选项 */
export const VERIFY_FLAG_OPTIONS = Object.entries(VERIFY_FLAG_MAP).map(([value, label]) => ({
  value: Number(value),
  label
}))

/**
 * 获取货主类型文本
 * @param value 货主类型值
 */
export function getShipperNatureText(value?: number | null): string {
  if (value === undefined || value === null) return '-'
  return SHIPPER_NATURE_MAP[value] ?? '-'
}

/**
 * 获取校验状态文本
 * @param value 校验状态值
 */
export function getVerifyFlagText(value?: number | null): string {
  if (value === undefined || value === null) return '-'
  return VERIFY_FLAG_MAP[value] ?? '-'
}

/**
 * 获取审核状态文本
 * @param value 审核状态值
 */
export function getAuditStatusText(value?: number | null): string {
  if (value === undefined || value === null) return '-'
  return AUDIT_STATUS_MAP[value] ?? '-'
}

/**
 * 获取标签文本
 */
export function getShipperTagText(value?: number | null): string {
  if (value === undefined || value === null) return '-'
  return SHIPPER_TAG_MAP[value] ?? '-'
}

/**
 * 获取等级文本
 */
export function getShipperGradeText(value?: number | null): string {
  if (value === undefined || value === null) return '-'
  return SHIPPER_GRADE_MAP[value] ?? '-'
}

/**
 * 获取业务关系文本
 */
export function getShipperTypeText(value?: number | null): string {
  if (value === undefined || value === null) return '-'
  return SHIPPER_TYPE_MAP[value] ?? '-'
}

/**
 * 获取审核状态标签颜色
 * @param value 审核状态值
 */
export function getAuditStatusTagType(value?: number | null): ShipperTagType {
  if (value === undefined || value === null) return 'info'
  return AUDIT_STATUS_TAG_TYPE_MAP[value] ?? 'info'
}
