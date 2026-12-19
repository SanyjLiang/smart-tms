/**
 * 高德地图组件的公共类型定义。
 *
 * 包含坐标、覆盖物、事件载荷、地址选择器和 AmapView 的公开 API 类型。
 */
import type { StyleValue } from 'vue'

/**
 * 地图经纬度坐标。
 *
 * 高德地图使用 GCJ-02；来自 WGS84 的数据应先转换后再传入组件。
 */
export interface AmapPoint {
  /** 纬度，范围 -90 至 90。 */
  latitude: number
  /** 经度，范围 -180 至 180。 */
  longitude: number
}

/** `uni.getLocation` 返回的定位信息，坐标已转换为 GCJ-02。 */
export interface AmapLocation extends AmapPoint {
  /** 定位精度，单位米。 */
  accuracy?: number
  /** 海拔，单位米。 */
  altitude?: number
  /** 水平定位精度，单位米。 */
  horizontalAccuracy?: number
  /** 移动速度，单位米/秒。 */
  speed?: number
  /** 垂直定位精度，单位米。 */
  verticalAccuracy?: number
}

/** 高德反向地理编码返回的结构化地址信息。 */
export interface AmapAddress {
  /** 城市名称。 */
  city?: string
  /** 区县名称。 */
  district?: string
  /** 高德格式化后的完整地址。 */
  formattedAddress: string
  /** 省级行政区名称。 */
  province?: string
  /** 街道名称。 */
  street?: string
  /** 门牌号。 */
  streetNumber?: string
  /** 乡镇或街道行政区名称。 */
  township?: string
}

/** 地址选择器确认后的最终结果。 */
export interface AmapSelectedLocation extends AmapPoint {
  /** 高德返回的格式化地址。 */
  address: string
}

/** 地图 Marker 的气泡配置。 */
export interface AmapCallout {
  /** 气泡背景色。 */
  bgColor?: string
  /** 气泡圆角半径，单位 px。 */
  borderRadius?: number
  /** 气泡文字颜色。 */
  color?: string
  /** 气泡展示文本。 */
  content?: string
  /** 展示策略：始终展示或点击后展示。 */
  display?: 'ALWAYS' | 'BYCLICK'
  /** 气泡文字字号。 */
  fontSize?: number
  /** 气泡内边距。 */
  padding?: number
  /** 气泡文本对齐方式。 */
  textAlign?: 'center' | 'left' | 'right'
  /** 平台特有的扩展字段。 */
  [key: string]: unknown
}

/** 地图 Marker 的文字标签配置。 */
export interface AmapLabel {
  /** 标签水平方向的锚点偏移。 */
  anchorX?: number
  /** 标签垂直方向的锚点偏移。 */
  anchorY?: number
  /** 标签背景色。 */
  bgColor?: string
  /** 标签边框颜色。 */
  borderColor?: string
  /** 标签圆角半径。 */
  borderRadius?: number
  /** 标签边框宽度。 */
  borderWidth?: number
  /** 标签文字颜色。 */
  color?: string
  /** 标签展示文本。 */
  content?: string
  /** 标签字号。 */
  fontSize?: number
  /** 标签内边距。 */
  padding?: number
  /** 标签文本对齐方式。 */
  textAlign?: 'center' | 'left' | 'right'
  /** 平台特有的扩展字段。 */
  [key: string]: unknown
}

/**
 * 地图标记点。
 *
 * `iconPath` 在小程序端通常是必填项；远程图片也会受地图 Key 和资源域名策略影响。
 */
export interface AmapMarker extends AmapPoint {
  /** Marker 唯一 ID，用于事件回查和更新。 */
  id: number
  /** Marker 透明度，范围 0 至 1。 */
  alpha?: number | string
  /** Marker 图标锚点，`x/y` 通常取值 0 至 1。 */
  anchor?: { x: number, y: number }
  /** 点击 Marker 后显示的气泡。 */
  callout?: AmapCallout
  /** 平台支持的自定义 Callout 配置。 */
  customCallout?: Record<string, unknown>
  /** 图标显示高度。 */
  height?: number | string
  /** Marker 图标路径，小程序端通常必填。 */
  iconPath: string
  /** 是否参与点聚合。 */
  joinCluster?: boolean
  /** Marker 常驻文字标签。 */
  label?: AmapLabel
  /** Marker 旋转角度。 */
  rotate?: number | string
  /** Marker 标题。 */
  title?: string
  /** 图标显示宽度。 */
  width?: number | string
  /** Marker 图层顺序。 */
  zIndex?: number
  /** 平台特有字段。 */
  [key: string]: unknown
}

/** 地图折线配置。 */
export interface AmapPolyline {
  /** 折线经过的坐标点。 */
  points: AmapPoint[]
  /** 是否显示方向箭头。 */
  arrowLine?: boolean
  /** 折线边框颜色。 */
  borderColor?: string
  /** 折线边框宽度。 */
  borderWidth?: number
  /** 折线颜色。 */
  color?: string
  /** 是否显示虚线。 */
  dottedLine?: boolean
  /** 折线层级。 */
  level?: number
  /** 折线宽度。 */
  width?: number
  /** 平台特有字段。 */
  [key: string]: unknown
}

/** 地图多边形配置。 */
export interface AmapPolygon {
  /** 多边形顶点坐标。 */
  points: AmapPoint[]
  /** 多边形填充色。 */
  fillColor?: string
  /** 多边形描边色。 */
  strokeColor?: string
  /** 多边形描边宽度。 */
  strokeWidth?: number
  /** 图层顺序。 */
  zIndex?: number
  /** 平台特有字段。 */
  [key: string]: unknown
}

/** 地图圆形覆盖物配置。 */
export interface AmapCircle extends AmapPoint {
  /** 圆的半径，单位米。 */
  radius: number
  /** 圆形描边颜色。 */
  color?: string
  /** 圆形填充颜色。 */
  fillColor?: string
  /** 描边宽度。 */
  strokeWidth?: number
  /** 平台特有字段。 */
  [key: string]: unknown
}

/** 原生地图控件的相对位置和尺寸。 */
export interface AmapControlPosition {
  /** 控件高度。 */
  height?: number
  /** 距离地图左侧的距离。 */
  left?: number
  /** 距离地图顶部的距离。 */
  top?: number
  /** 控件宽度。 */
  width?: number
}

/** 原生地图控件配置。 */
export interface AmapControl {
  /** 控件唯一 ID。 */
  id: number
  /** 控件图标路径。 */
  iconPath: string
  /** 控件位置和尺寸。 */
  position: AmapControlPosition
  /** 控件是否可点击。 */
  clickable?: boolean
  /** 平台特有字段。 */
  [key: string]: unknown
}

/** 当前地图视野范围。 */
export interface AmapRegion {
  /** 视野东北角坐标。 */
  northeast: AmapPoint
  /** 视野西南角坐标。 */
  southwest: AmapPoint
}

/** 点击 Marker 气泡的事件载荷。 */
export interface AmapCalloutTapEvent {
  /** 气泡 ID。 */
  calloutId?: number
  /** 平台返回的原始 detail。 */
  detail: Record<string, unknown>
  /** 点击位置纬度。 */
  latitude?: number
  /** 点击位置经度。 */
  longitude?: number
  /** 关联的 Marker。 */
  marker?: AmapMarker
  /** 关联 Marker ID。 */
  markerId?: number
  /** 平台原始事件对象。 */
  originalEvent: unknown
}

/** 点击原生地图控件的事件载荷。 */
export interface AmapControlTapEvent {
  /** 被点击的控件配置。 */
  control?: AmapControl
  /** 被点击控件 ID。 */
  controlId: number
  /** 平台返回的原始 detail。 */
  detail: Record<string, unknown>
  /** 平台原始事件对象。 */
  originalEvent: unknown
}

/** 组件内部捕获并对外抛出的统一错误载荷。 */
export interface AmapErrorPayload {
  /** 原始错误对象。 */
  error: unknown
  /** 可直接展示的错误文案。 */
  message: string
}

/** 点击 Marker 标签的事件载荷。 */
export interface AmapLabelTapEvent {
  /** 平台返回的原始 detail。 */
  detail: Record<string, unknown>
  /** 标签位置纬度。 */
  latitude?: number
  /** 标签位置经度。 */
  longitude?: number
  /** 关联 Marker。 */
  marker?: AmapMarker
  /** 关联 Marker ID。 */
  markerId?: number
  /** 平台原始事件对象。 */
  originalEvent: unknown
}

/** 不包含具体业务字段的通用地图事件。 */
export interface AmapMapEvent {
  /** 平台返回的原始 detail。 */
  detail: Record<string, unknown>
  /** 平台原始事件对象。 */
  originalEvent: unknown
}

/** 点击 Marker 的事件载荷。 */
export interface AmapMarkerTapEvent {
  /** 平台返回的原始 detail。 */
  detail: Record<string, unknown>
  /** Marker 纬度。 */
  latitude?: number
  /** Marker 经度。 */
  longitude?: number
  /** 根据 ID 从 markers 中回查的 Marker。 */
  marker?: AmapMarker
  /** 被点击 Marker ID。 */
  markerId: number
  /** 平台原始事件对象。 */
  originalEvent: unknown
}

/** `moveAlong` 轨迹回放参数。 */
export interface AmapMoveAlongOptions {
  /** 是否根据路径方向自动旋转 Marker。 */
  autoRotate?: boolean
  /** 动画总时长，单位毫秒。 */
  duration: number
  /** 需要移动的 Marker ID。 */
  markerId: number
  /** 动画路径。 */
  path: AmapPoint[]
}

/** 拉起地图 App 导航的参数。 */
export interface AmapOpenMapAppOptions {
  /** 目的地名称。 */
  destination: string
  /** 目的地纬度。 */
  latitude: number
  /** 目的地经度。 */
  longitude: number
}

/** 地图首次就绪事件的数据。 */
export interface AmapReadyPayload {
  /** 已创建的地图上下文。 */
  context: UniNamespace.MapContext
  /** 当前地图实例 ID。 */
  mapId: string
}

/** 地图拖动、缩放或倾斜状态变化事件。 */
export interface AmapRegionChangeEvent {
  /** 变化原因，例如 gesture、drag、scale。 */
  causedBy?: string
  /** 变化结束时的中心点。 */
  centerLocation?: AmapPoint
  /** 平台返回的原始 detail。 */
  detail: Record<string, unknown>
  /** 平台原始事件对象。 */
  originalEvent: unknown
  /** 当前缩放级别。 */
  scale?: number
  /** 变化阶段，例如 begin、end。 */
  type?: string
}

/** 通过中心准心确认选点时返回的事件。 */
export interface AmapSelectEvent {
  /** 已确认的中心坐标。 */
  point: AmapPoint
  /** 当前选点来源，固定为中心准心。 */
  source: 'center'
}

/** `AmapLocationPicker` 支持的公开属性。 */
export interface AmapLocationPickerProps {
  /** 取消按钮文案。 */
  cancelText?: string
  /** 确认按钮文案。 */
  confirmText?: string
  /** 地图显示高度。 */
  height?: number | string
  /** 内嵌或底部弹窗模式。 */
  mode?: 'embedded' | 'popup'
  /** 已确认的地址和坐标。 */
  modelValue?: AmapSelectedLocation | null
  /** 是否显示底部取消和确认按钮。 */
  showActions?: boolean
  /** 选择器标题。 */
  title?: string
  /** 弹窗模式的显隐状态。 */
  visible?: boolean
}

/** Marker 平移动画参数。 */
export interface AmapTranslateMarkerOptions {
  /** 动画结束回调。 */
  animationEnd?: (event: unknown) => void
  /** 是否根据路径方向自动旋转。 */
  autoRotate?: boolean
  /** 目标坐标。 */
  destination: AmapPoint
  /** 动画时长，单位毫秒。 */
  duration?: number
  /** 需要移动的 Marker ID。 */
  markerId: number
  /** 是否在平移的同时旋转。 */
  moveWithRotate?: boolean
  /** 目标旋转角度。 */
  rotate?: number
}

/** 低层 `AmapView` 暴露的完整属性集合。 */
export interface AmapViewProps {
  /** 是否自动将 includePoints 纳入视野。 */
  autoFit?: boolean
  /** 地图首次就绪后是否自动定位。 */
  autoLocate?: boolean
  /** 圆形覆盖物。 */
  circles?: AmapCircle[]
  /** 原生地图控件。 */
  controls?: AmapControl[]
  /** 组件根节点附加类名。 */
  customClass?: string
  /** 组件根节点附加样式。 */
  customStyle?: StyleValue
  /** 是否启用 3D 地图。 */
  enable3D?: boolean
  /** 是否显示楼块。 */
  enableBuilding?: boolean
  /** 是否允许地图俯视。 */
  enableOverlooking?: boolean
  /** 是否显示 POI。 */
  enablePoi?: boolean
  /** 是否允许旋转地图。 */
  enableRotate?: boolean
  /** 是否显示卫星图层。 */
  enableSatellite?: boolean
  /** 是否允许拖动地图。 */
  enableScroll?: boolean
  /** 是否显示实时路况。 */
  enableTraffic?: boolean
  /** 是否允许缩放地图。 */
  enableZoom?: boolean
  /** 视野适配时四周留白，顺序为上、右、下、左。 */
  fitPadding?: number[]
  /** 地图画布高度。 */
  height?: number | string
  /** 地图实例 ID；为空时自动生成。 */
  id?: string
  /** 需要纳入视野的坐标点。 */
  includePoints?: AmapPoint[]
  /** 初始中心纬度。 */
  latitude?: number | string
  /** 地图个性化图层样式。 */
  layerStyle?: number
  /** H5 地图需要额外加载的 libraries。 */
  libraries?: string[]
  /** 定位是否启用高精度模式。 */
  locateHighAccuracy?: boolean
  /** 初始中心经度。 */
  longitude?: number | string
  /** Marker 标记集合。 */
  markers?: AmapMarker[]
  /** 最大缩放级别。 */
  maxScale?: number
  /** 最小缩放级别。 */
  minScale?: number
  /** 中心选点结果。 */
  modelValue?: AmapPoint | null
  /** 多边形覆盖物。 */
  polygons?: AmapPolygon[]
  /** 折线覆盖物。 */
  polyline?: AmapPolyline[]
  /** 地图初始旋转角度。 */
  rotate?: number
  /** 初始缩放级别。 */
  scale?: number | string
  /** 是否开启中心准心选点模式。 */
  selectable?: boolean
  /** 是否显示指南针。 */
  showCompass?: boolean
  /** 是否显示组件内置工具栏。 */
  showControls?: boolean
  /** 是否显示当前位置。 */
  showLocation?: boolean
  /** 是否显示比例尺。 */
  showScale?: boolean
  /** 地图倾斜角度。 */
  skew?: number
  /** 小程序地图服务 subkey。 */
  subkey?: string
}

/** `defineExpose` 暴露给父组件的地图实例能力。 */
export interface AmapViewInstance {
  /** 批量添加 Marker，可选择先清空已有 Marker。 */
  addMarkers: (markers: AmapMarker[], clear?: boolean) => Promise<AmapMapResult>
  /** 调整视野以包含全部坐标点。 */
  fitPoints: (points?: AmapPoint[], padding?: number[]) => Promise<AmapMapResult>
  /** 获取当前地图中心坐标。 */
  getCenterLocation: () => Promise<AmapPoint>
  /** 获取 uni-app 地图上下文。 */
  getMapContext: () => UniNamespace.MapContext | null
  /** 获取当前地图视野范围。 */
  getRegion: () => Promise<AmapRegion>
  /** 获取当前地图缩放级别。 */
  getScale: () => Promise<{ scale: number }>
  /** 获取当前设备定位并移动地图中心。 */
  locate: () => Promise<AmapLocation>
  /** 让指定 Marker 沿路径移动。 */
  moveAlong: (options: AmapMoveAlongOptions) => Promise<AmapMapResult>
  /** 将地图移动到指定点或当前位置。 */
  moveToLocation: (location?: AmapPoint) => Promise<AmapMapResult>
  /** 拉起地图 App 进行导航。 */
  openMapApp: (options: AmapOpenMapAppOptions) => Promise<AmapMapResult>
  /** 重新创建地图上下文。 */
  refreshContext: () => UniNamespace.MapContext | null
  /** 按 ID 移除 Marker。 */
  removeMarkers: (markerIds: Array<number | string>) => Promise<AmapMapResult>
  /** 恢复组件初始中心和缩放。 */
  resetView: () => void
  /** 读取并提交当前地图中心作为选点结果。 */
  selectCenter: () => Promise<AmapPoint>
  /** 设置地图中心和可选缩放级别。 */
  setCenter: (point: AmapPoint, options?: { scale?: number }) => AmapPoint
  /** 设置地图中心偏移量。 */
  setCenterOffset: (offset: number[]) => Promise<AmapMapResult>
  /** 以动画平移指定 Marker。 */
  translateMarker: (options: AmapTranslateMarkerOptions) => Promise<AmapMapResult>
  /** 放大一级并返回新缩放值。 */
  zoomIn: () => number
  /** 缩小一级并返回新缩放值。 */
  zoomOut: () => number
}

/** 地图上下文异步操作的通用返回结果。 */
export interface AmapMapResult {
  /** 平台操作结果信息。 */
  errMsg?: string
  /** 平台特有的扩展返回字段。 */
  [key: string]: unknown
}
