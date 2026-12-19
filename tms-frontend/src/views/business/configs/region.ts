import regionJson from './china-regions.json'

/**
 * 省市区数据（堆场 / 报关行表单用）
 *
 * 后端的 `province/city/district` 存的是**行政区划编码**，`provinceName/cityName/districtName`
 * 存的是名称，两套都必须非空，所以前端不能只让用户填一段文字。
 *
 * 数据来自 china-area-data 5.0.1（国家统计局行政区划，2023 版），
 * 已预生成为 `china-regions.json`，运行时不联网。
 * 结构：省(34) → 市 → 区县(3397)，节点形如 `{ value: '330106', label: '西湖区' }`。
 */
export interface RegionNode {
  value: string
  label: string
  children?: RegionNode[]
}

export const REGION_OPTIONS = regionJson as RegionNode[]

/** 级联选择器属性：返回完整路径 [省, 市, 区]，只能选到末级 */
export const REGION_CASCADER_PROPS = { emitPath: true, checkStrictly: false }

export interface RegionNames {
  province: string
  provinceName: string
  city: string
  cityName: string
  district: string
  districtName: string
}

/** 把 [省, 市, 区] 编码翻译成后端要的 6 个字段 */
export function regionNamesOf(codes: unknown): RegionNames {
  const path = Array.isArray(codes) ? codes.map((code) => String(code ?? '')) : []
  const province = REGION_OPTIONS.find((item) => item.value === path[0])
  const city = province?.children?.find((item) => item.value === path[1])
  const district = city?.children?.find((item) => item.value === path[2])
  return {
    province: path[0] ?? '',
    provinceName: province?.label ?? '',
    city: path[1] ?? '',
    cityName: city?.label ?? '',
    district: path[2] ?? '',
    districtName: district?.label ?? ''
  }
}

/** 从一行数据还原级联路径（编辑回显用） */
export function regionPathOf(row: Record<string, any>): string[] {
  return [row.province, row.city, row.district].filter((code) => code !== undefined && code !== '') as string[]
}

/** 列表里展示的「省 / 市 / 区」文本 */
export function regionTextOf(row: Record<string, any>): string {
  const names = [row.provinceName, row.cityName, row.districtName].filter(Boolean)
  return names.length ? names.join(' / ') : ''
}
