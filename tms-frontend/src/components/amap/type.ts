/**
 * 高德地图组件（LightMap）相关类型定义
 */

/** 路线规划出行方式 */
export type NaviType = 'car' | 'bus' | 'walk'

/** 组件模式：选址 / 路线规划 */
export type AmapMode = 'picker' | 'navi'

/**
 * 选址组件回传的位置信息
 */
export interface PickerResult {
  /** 坐标，格式 "经度,纬度" */
  location: string
  /** 详细地址（手动定位时该字段缺失） */
  address?: string
  /** POI 名称 */
  name?: string
}

/**
 * 选址组件配置参数
 * 对应 https://m.amap.com/picker/ 的 URL 参数
 */
export interface PickerOptions {
  /** 搜索关键词，最多 3 个，英文逗号分隔；缺省默认「写字楼,小区,学校」 */
  keywords?: string
  /** 缩放级别，范围 3-18，默认 15 */
  zoom?: number
  /** 中心点坐标 "经度,纬度"（小数点后不超过 6 位），为空时默认 HTML5 定位 */
  center?: string
  /** 搜索半径（米），范围 (1, 50000)，默认 1000 */
  radius?: number
  /** 检索结果条数，范围 1-50，默认 20 */
  total?: number
}

/**
 * 路线规划配置参数
 * 对应 https://m.amap.com/navi/ 的 URL 参数
 */
export interface NaviOptions {
  /** 起点坐标 "经度,纬度"，为空时默认 HTML5 定位（部分手机不支持，建议必填） */
  start?: string
  /** 终点坐标 "经度,纬度" */
  dest: string
  /** 终点名称（最多 8 个字，超过部分不显示） */
  destName: string
  /** 出行方式：car（驾车）/ bus（公交）/ walk（步行） */
  naviBy?: NaviType
}
