/**
 * 指标趋势方向
 */
export type TrendType = 'up' | 'down'

/**
 * 顶部核心指标卡片数据模型（用于 StatCard）
 */
export interface StatCardItem {
  /** 指标名称 */
  label: string
  /** 目标值 */
  value: number
  /** 动画展示值（从 0 增长到 value） */
  displayValue: number
  /** 单位（如 %） */
  unit: string
  /** 趋势文案（如 12%） */
  trendValue: string
  /** 趋势类型 */
  trendType: TrendType
  /** Element Plus 图标组件 */
  icon: any
  /** 图标/主色 */
  color: string
  /** 图标背景色 */
  bgColor: string
}

/**
 * 底部资源监控数据模型（用于 ResourceMonitor）
 */
export interface ResourceItem {
  /** 资源名称（CPU/内存/磁盘/网络等） */
  name: string
  /** 目标百分比（0-100） */
  percentage: number
  /** 动画展示值（从 0 增长到 percentage） */
  displayValue: number
  /** 展示颜色 */
  color: string
  /** Element Plus 图标组件 */
  icon: any
}

/**
 * 系统动态条目数据模型（用于 SystemTimeline）
 */
export interface Activity {
  /** 标题 */
  title: string
  /** 内容描述 */
  content: string
  /** 时间文案 */
  time: string
  /** 时间轴类型 */
  type: 'primary' | 'success' | 'warning' | 'danger' | 'info'
  /** 自定义颜色 */
  color: string
}

/**
 * 常用功能入口数据模型（用于 FeatureGrid）
 */
export interface FeatureItem {
  /** 功能名称 */
  name: string
  /** 功能描述 */
  desc: string
  /** Element Plus 图标组件 */
  icon: any
  /** 图标背景色 */
  bgColor: string
  /** 预留路由路径（当前为纯展示模式不跳转） */
  path: string
}

/**
 * 统计卡片外观样式（用于 StatCard）
 * - default：白底卡片，浅色图标底块 + 趋势标签（历史默认样式）
 * - gradient：实色渐变卡片，白色图标与大号白色数字（原型图 01 的数字概览样式）
 */
export type StatCardVariant = 'default' | 'gradient'

/**
 * 快捷入口图标形状（用于 FeatureGrid）
 * - square：方形图标（默认，保持历史样式）
 * - circle：圆形图标（原型图 01 的我的应用样式）
 */
export type FeatureShape = 'square' | 'circle'

/**
 * 二维码条目数据模型（用于 QrCodeCard）
 */
export interface QrCodeItem {
  /** 说明文字，如「移动端」「微信号」 */
  label: string
  /** 二维码图片地址，为空时展示占位框 */
  src?: string
  /** 图片说明 */
  alt?: string
}
