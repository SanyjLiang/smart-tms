import type { FormOption } from './types'

/**
 * 首版表单的选项兜底。
 *
 * c2 的 `/dict/values` 需要 keyCode，而 OpenAPI 没有给出具体 keyCode；
 * 联调前先用本地选项，后续接入字典时只替换这里。
 */

export const PLATE_COLOR_OPTIONS: FormOption[] = [
  { label: '蓝色', value: '蓝色' },
  { label: '黄色', value: '黄色' },
  { label: '绿色', value: '绿色' },
  { label: '白色', value: '白色' },
  { label: '黑色', value: '黑色' },
]

export const VEHICLE_TYPE_OPTIONS: FormOption[] = [
  { label: '重型半挂牵引车', value: '重型半挂牵引车' },
  { label: '中型厢式货车', value: '中型厢式货车' },
  { label: '轻型货车', value: '轻型货车' },
  { label: '重型自卸货车', value: '重型自卸货车' },
  { label: '重型仓栅式货车', value: '重型仓栅式货车' },
  { label: '挂车', value: '挂车' },
]

export const ENERGY_TYPE_OPTIONS: FormOption[] = [
  { label: '柴油', value: '柴油' },
  { label: '汽油', value: '汽油' },
  { label: '纯电动', value: '纯电动' },
  { label: '混动', value: '混动' },
  { label: '天然气', value: '天然气' },
]

export const NATURE_OPTIONS: FormOption[] = [
  { label: '货运', value: '货运' },
  { label: '专项作业', value: '专项作业' },
  { label: '其他', value: '其他' },
]

/** 绑定挂车首版用固定车牌；真实数据源是 `/data-selection/bracket/query-all` */
export const TRAILER_OPTIONS: FormOption[] = [
  { label: '晋A12345挂', value: '晋A12345挂' },
  { label: '晋A67890挂', value: '晋A67890挂' },
  { label: '豫C12345挂', value: '豫C12345挂' },
]
