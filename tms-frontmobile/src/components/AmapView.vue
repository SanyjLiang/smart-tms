<script lang="ts" setup>
/**
 * 低层地图画布组件。
 *
 * 职责：
 * - 包装 uni-app 原生 `<map>`，统一常用属性和事件；
 * - 暴露地图上下文、视野、定位、标记和覆盖物操作；
 * - 提供中心准心选点模式；
 * - 将各平台不一致的地图事件整理为稳定类型。
 *
 * 地址搜索、反向地理编码和弹窗交互属于 AmapPickerPanel / AmapLocationPicker 的职责。
 */
import type {
  AmapCalloutTapEvent,
  AmapControlTapEvent,
  AmapErrorPayload,
  AmapLabelTapEvent,
  AmapLocation,
  AmapMapEvent,
  AmapMapResult,
  AmapMarker,
  AmapMarkerTapEvent,
  AmapMoveAlongOptions,
  AmapOpenMapAppOptions,
  AmapPoint,
  AmapReadyPayload,
  AmapRegion,
  AmapRegionChangeEvent,
  AmapSelectEvent,
  AmapTranslateMarkerOptions,
  AmapViewProps,
} from '@/composables/types/amap'

/**
 * 地图公开属性默认值。
 *
 * 默认中心为天安门；业务通常应显式传入实际中心坐标。
 */
const props = withDefaults(defineProps<AmapViewProps>(), {
  autoFit: true,
  autoLocate: false,
  circles: () => [],
  controls: () => [],
  customClass: '',
  customStyle: '',
  enable3D: false,
  enableBuilding: false,
  enableOverlooking: false,
  enablePoi: true,
  enableRotate: true,
  enableSatellite: false,
  enableScroll: true,
  enableTraffic: false,
  enableZoom: true,
  fitPadding: () => [36, 36, 72, 36],
  height: 360,
  id: '',
  includePoints: () => [],
  latitude: 39.90923,
  layerStyle: 1,
  libraries: () => [],
  locateHighAccuracy: true,
  longitude: 116.397428,
  markers: () => [],
  maxScale: 20,
  minScale: 3,
  modelValue: null,
  polygons: () => [],
  polyline: () => [],
  rotate: 0,
  scale: 14,
  selectable: false,
  showCompass: false,
  showControls: true,
  showLocation: true,
  showScale: false,
  skew: 0,
  subkey: '',
})

/** 将原生地图事件和组件实例操作统一向父组件抛出。 */
const emit = defineEmits<{
  'anchorpointtap': [event: AmapMapEvent]
  'callouttap': [event: AmapCalloutTapEvent]
  'centerchange': [event: AmapPoint & { scale: number }]
  'click': [event: AmapMapEvent]
  'controltap': [event: AmapControlTapEvent]
  'error': [event: AmapErrorPayload]
  'labeltap': [event: AmapLabelTapEvent]
  'locationchange': [location: AmapLocation]
  'markertap': [event: AmapMarkerTapEvent]
  'poitap': [event: AmapMapEvent]
  'ready': [payload: AmapReadyPayload]
  'regionchange': [event: AmapRegionChangeEvent]
  'select': [event: AmapSelectEvent]
  'tap': [event: AmapMapEvent]
  'update:latitude': [value: number]
  'update:longitude': [value: number]
  'update:modelValue': [point: AmapPoint | null]
  'update:scale': [value: number]
  'updated': [event: AmapMapEvent]
}>()

/** 组件级自增序号，用于生成默认地图 ID。 */
let mapViewSeed = 0

/** 当前组件实例，用于创建绑定到该组件的地图上下文。 */
const componentInstance = getCurrentInstance()
/** 自动生成的地图 ID，保证同页面多实例不冲突。 */
const generatedMapId = `amap-view-${++mapViewSeed}`
/** 最终使用的地图 ID：优先采用外部传入值。 */
const mapId = computed(() => props.id || generatedMapId)

/** UniNamespace 地图上下文。 */
const mapContext = ref<UniNamespace.MapContext | null>(null)
/** 地图是否已完成首次初始化。 */
const mapReady = ref(false)
/** 是否正在请求设备定位。 */
const locating = ref(false)
/** 是否正在读取并提交中心选点。 */
const selecting = ref(false)
/** 最近一次地图错误文案。 */
const errorMessage = ref('')
/** 当前地图中心纬度。 */
const currentLatitude = ref(toFiniteNumber(props.latitude, 39.90923))
/** 当前地图中心经度。 */
const currentLongitude = ref(toFiniteNumber(props.longitude, 116.397428))
/** 当前地图缩放级别。 */
const currentScale = ref(normalizeScale(props.scale))

/** 小程序端未触发 updated 时的 ready 兜底定时器。 */
let readyFallbackTimer: ReturnType<typeof setTimeout> | undefined

/** 将 number 高度转换为 CSS px，字符串高度原样透传。 */
const stageHeight = computed(() => {
  return typeof props.height === 'number' ? `${props.height}px` : props.height
})

/** `autoFit=false` 时阻止 includePoints 触发的自动视野重算。 */
const effectiveIncludePoints = computed(() => {
  return props.autoFit ? props.includePoints : []
})

/** Marker 数组的 Volar 类型适配层。 */
const mapMarkers = computed(() => props.markers as unknown as never[])

/** 折线数组的 Volar 类型适配层。 */
const mapPolyline = computed(() => props.polyline as unknown as never[])

/** 工具栏状态文案。 */
const statusText = computed(() => {
  if (locating.value)
    return '正在获取当前位置…'
  if (errorMessage.value)
    return errorMessage.value
  if (!mapReady.value)
    return '地图加载中…'
  return ''
})

/** 是否在地图未就绪或定位过程中展示 loading。 */
const showLoading = computed(() => locating.value || !mapReady.value)

/** 父组件修改纬度时同步本地中心。 */
watch(() => props.latitude, (value) => {
  currentLatitude.value = toFiniteNumber(value, currentLatitude.value)
})

/** 父组件修改经度时同步本地中心。 */
watch(() => props.longitude, (value) => {
  currentLongitude.value = toFiniteNumber(value, currentLongitude.value)
})

/** 父组件修改缩放时同步本地缩放。 */
watch(() => props.scale, (value) => {
  currentScale.value = normalizeScale(value)
})

/** 缩放范围变化时重新约束当前缩放。 */
watch([() => props.minScale, () => props.maxScale], () => {
  currentScale.value = normalizeScale(currentScale.value)
})

/** 外部强制修改 mapId 时重建上下文。 */
watch(mapId, async () => {
  mapReady.value = false
  await nextTick()
  refreshContext()
})

/** 初始化地图上下文，并设置 ready 兜底定时器。 */
onMounted(async () => {
  await nextTick()
  refreshContext()

  // 部分小程序端不会触发 updated，保留一次兜底初始化。
  readyFallbackTimer = setTimeout(markReady, 800)
})

/** 卸载时清理定时器和上下文引用。 */
onBeforeUnmount(() => {
  // 清理兜底定时器和上下文引用，避免定时器在地图卸载后继续发射 ready。
  if (readyFallbackTimer !== undefined)
    clearTimeout(readyFallbackTimer)
  mapContext.value = null
})

/**
 * 获取地图上下文。页面或组件卸载前调用均有效。
 */
function getMapContext() {
  return mapContext.value
}

/**
 * 重新创建地图上下文，适用于地图组件被重新渲染后的场景。
 */
function refreshContext() {
  try {
    mapContext.value = uni.createMapContext(mapId.value, componentInstance?.proxy)
  }
  catch (error) {
    mapContext.value = null
    reportError(error, '地图上下文初始化失败')
  }
  return mapContext.value
}

/**
 * 更新地图中心点，并同步 v-model 相关事件。
 */
function setCenter(point: AmapPoint, options: { scale?: number } = {}) {
  if (!isValidPoint(point))
    throw reportError(new Error('经纬度参数不合法'), '地图中心点更新失败')

  currentLatitude.value = point.latitude
  currentLongitude.value = point.longitude
  emit('update:latitude', point.latitude)
  emit('update:longitude', point.longitude)

  if (options.scale !== undefined)
    currentScale.value = normalizeScale(options.scale)
  emit('update:scale', currentScale.value)
  emit('centerchange', {
    latitude: currentLatitude.value,
    longitude: currentLongitude.value,
    scale: currentScale.value,
  })

  return {
    latitude: currentLatitude.value,
    longitude: currentLongitude.value,
  }
}

/**
 * 恢复到组件初始中心和缩放级别。
 */
function resetView() {
  errorMessage.value = ''
  setCenter({
    latitude: toFiniteNumber(props.latitude, currentLatitude.value),
    longitude: toFiniteNumber(props.longitude, currentLongitude.value),
  }, {
    scale: toFiniteNumber(props.scale, currentScale.value),
  })
}

/** 在 minScale/maxScale 范围内更新缩放并同步 v-model。 */
function zoomTo(scale: number) {
  currentScale.value = normalizeScale(scale)
  emit('update:scale', currentScale.value)
  return currentScale.value
}

/** 放大一级。 */
function zoomIn() {
  return zoomTo(currentScale.value + 1)
}

/** 缩小一级。 */
function zoomOut() {
  return zoomTo(currentScale.value - 1)
}

/**
 * 获取当前定位并将地图移动到定位点。
 */
async function locate() {
  if (locating.value)
    throw new Error('正在定位中，请稍候')

  locating.value = true
  errorMessage.value = ''

  try {
    const result = await new Promise<UniNamespace.GetLocationSuccess>((resolve, reject) => {
      uni.getLocation({
        type: 'gcj02',
        isHighAccuracy: props.locateHighAccuracy,
        highAccuracyExpireTime: props.locateHighAccuracy ? 4000 : undefined,
        success: resolve,
        fail: reject,
      })
    })

    const location: AmapLocation = {
      accuracy: result.accuracy,
      altitude: result.altitude,
      horizontalAccuracy: result.horizontalAccuracy,
      latitude: toFiniteNumber(result.latitude, currentLatitude.value),
      longitude: toFiniteNumber(result.longitude, currentLongitude.value),
      speed: result.speed,
      verticalAccuracy: result.verticalAccuracy,
    }

    setCenter(location)
    emit('locationchange', location)
    return location
  }
  catch (error) {
    throw reportError(error, '定位失败，请检查定位权限')
  }
  finally {
    locating.value = false
  }
}

/**
 * 获取地图当前中心。
 *
 * 返回值用于地址选择、定位和业务坐标展示，始终为 GCJ-02。
 */
async function getCenterLocation() {
  const result = await runMapOperation('获取地图中心点失败', () => {
    return invokeMapMethod<AmapPoint>('getCenterLocation')
  })

  return {
    latitude: toFiniteNumber(result.latitude, currentLatitude.value),
    longitude: toFiniteNumber(result.longitude, currentLongitude.value),
  }
}

/** 移动到指定点；未传坐标时由平台决定是否移动到当前位置。 */
async function moveToLocation(location?: AmapPoint) {
  if (location) {
    if (!isValidPoint(location))
      throw reportError(new Error('经纬度参数不合法'), '地图移动失败')
    setCenter(location)
  }

  return runMapOperation('地图移动失败', () => {
    return invokeMapMethod<AmapMapResult>('moveToLocation', location ?? {})
  })
}

/** 调整视野以包含全部有效坐标点。 */
async function fitPoints(points = props.includePoints, padding = props.fitPadding) {
  const validPoints = points.filter(isValidPoint)
  if (!validPoints.length)
    throw reportError(new Error('至少需要一个有效坐标点'), '视野适配失败')

  return runMapOperation('视野适配失败', () => {
    return invokeMapMethod<AmapMapResult>('includePoints', {
      points: validPoints,
      padding,
    })
  })
}

/** 获取当前地图视野范围。 */
async function getRegion() {
  return runMapOperation('获取地图视野失败', () => {
    return invokeMapMethod<AmapRegion>('getRegion')
  })
}

/** 获取当前地图缩放级别。 */
async function getScale() {
  return runMapOperation('获取地图缩放级别失败', () => {
    return invokeMapMethod<{ scale: number }>('getScale')
  })
}

/**
 * 将中心坐标写入 v-model，并触发 select 事件。
 *
 * 点击地图本身不会调用此方法，只有业务主动确认中心时才会提交。
 */
function commitSelection(point: AmapPoint) {
  if (!isValidPoint(point))
    throw reportError(new Error('选点坐标不合法'), '选点失败')

  const selectedPoint = {
    latitude: Number(point.latitude),
    longitude: Number(point.longitude),
  }
  emit('update:modelValue', selectedPoint)
  emit('select', {
    point: selectedPoint,
    source: 'center',
  })
  return selectedPoint
}

/** 读取当前地图中心并提交为选点结果。 */
async function selectCenter() {
  if (!props.selectable)
    throw new Error('请先开启 selectable')
  if (selecting.value)
    throw new Error('正在选点中，请稍候')

  selecting.value = true
  try {
    const point = await getCenterLocation()
    return commitSelection(point)
  }
  finally {
    selecting.value = false
  }
}

/** 地图上下文封装：以下方法统一把平台回调转换为 Promise。 */
async function addMarkers(markers: AmapMarker[], clear = false) {
  return runMapOperation('添加标记失败', () => {
    return invokeMapMethod<AmapMapResult>('addMarkers', {
      markers,
      clear,
    })
  })
}

/** 按 Marker ID 批量移除标记。 */
async function removeMarkers(markerIds: Array<number | string>) {
  return runMapOperation('移除标记失败', () => {
    return invokeMapMethod<AmapMapResult>('removeMarkers', { markerIds })
  })
}

/** 使用平台动画平移指定 Marker。 */
async function translateMarker(options: AmapTranslateMarkerOptions) {
  return runMapOperation('移动标记失败', () => {
    return invokeMapMethod<AmapMapResult>('translateMarker', options)
  })
}

/** 让 Marker 沿路径连续移动，可用于轨迹回放。 */
async function moveAlong(options: AmapMoveAlongOptions) {
  return runMapOperation('轨迹移动失败', () => {
    return invokeMapMethod<AmapMapResult>('moveAlong', options)
  })
}

/** 拉起高德/系统地图 App 进行导航。 */
async function openMapApp(options: AmapOpenMapAppOptions) {
  return runMapOperation('打开导航失败', () => {
    return invokeMapMethod<AmapMapResult>('openMapApp', options)
  })
}

/** 设置地图中心偏移，offset 为 [水平, 垂直] 屏幕比例。 */
async function setCenterOffset(offset: number[]) {
  if (offset.length !== 2)
    throw reportError(new Error('offset 必须包含两个数值'), '地图偏移设置失败')

  return runMapOperation('地图偏移设置失败', () => {
    return invokeMapMethod<AmapMapResult>('setCenterOffset', { offset })
  })
}

/**
 * 调用 UniNamespace.MapContext 方法并包装为 Promise。
 *
 * 部分平台不实现全部上下文方法，因此调用前会动态检查方法是否存在。
 */
async function invokeMapMethod<T>(methodName: string, options: object = {}) {
  return new Promise<T>((resolve, reject) => {
    const context = mapContext.value || refreshContext()
    if (!context) {
      reject(new Error('地图上下文尚未初始化'))
      return
    }

    const contextRecord = context as unknown as Record<string, unknown>
    const method = contextRecord[methodName]
    if (typeof method !== 'function') {
      reject(new Error(`${methodName} 在当前端不受支持`))
      return
    }

    const callable = method as (options: Record<string, unknown>) => void
    callable.call(context, {
      ...options,
      success: (result: T) => resolve(result),
      fail: (error: unknown) => reject(toError(error, '地图操作失败')),
    })
  })
}

/**
 * 执行地图操作，并将底层错误统一转换为组件 error 事件。
 */
async function runMapOperation<T>(fallbackMessage: string, operation: () => Promise<T>) {
  try {
    return await operation()
  }
  catch (error) {
    throw reportError(error, fallbackMessage)
  }
}

/** 处理原生 map 的 updated 事件，并在首次触发时完成 ready 初始化。 */
function handleMapUpdated(event: unknown) {
  markReady()
  emit('updated', createMapEvent(event))
}

/**
 * 标记地图首次可用状态。
 *
 * 小程序端不一定触发 updated，因此生命周期中保留了 800ms 兜底定时器。
 */
function markReady() {
  if (mapReady.value)
    return
  if (readyFallbackTimer !== undefined) {
    clearTimeout(readyFallbackTimer)
    readyFallbackTimer = undefined
  }

  const context = mapContext.value || refreshContext()
  if (!context)
    return

  mapReady.value = true
  errorMessage.value = ''
  emit('ready', {
    context,
    mapId: mapId.value,
  })

  if (props.autoLocate)
    void locate().catch(() => undefined)
}

/** 将平台 Marker 点击详情补齐为组件稳定事件结构。 */
function handleMarkerTap(event: unknown) {
  const detail = getEventDetail(event)
  const markerId = toFiniteNumber(detail.markerId, 0)
  const marker = props.markers.find(item => item.id === markerId)

  emit('markertap', {
    detail,
    latitude: optionalNumber(detail.latitude),
    longitude: optionalNumber(detail.longitude),
    marker,
    markerId,
    originalEvent: event,
  })
}

/** Marker 标签点击。 */
function handleLabelTap(event: unknown) {
  const detail = getEventDetail(event)
  const markerId = optionalNumber(detail.markerId)

  emit('labeltap', {
    detail,
    latitude: optionalNumber(detail.latitude),
    longitude: optionalNumber(detail.longitude),
    marker: markerId === undefined ? undefined : props.markers.find(item => item.id === markerId),
    markerId,
    originalEvent: event,
  })
}

/** Marker 气泡点击。 */
function handleCalloutTap(event: unknown) {
  const detail = getEventDetail(event)
  const markerId = optionalNumber(detail.markerId)

  emit('callouttap', {
    calloutId: optionalNumber(detail.calloutId),
    detail,
    latitude: optionalNumber(detail.latitude),
    longitude: optionalNumber(detail.longitude),
    marker: markerId === undefined ? undefined : props.markers.find(item => item.id === markerId),
    markerId,
    originalEvent: event,
  })
}

/** 原生地图控件点击。 */
function handleControlTap(event: unknown) {
  const detail = getEventDetail(event)
  const controlId = toFiniteNumber(detail.controlId, 0)

  emit('controltap', {
    control: props.controls.find(item => item.id === controlId),
    controlId,
    detail,
    originalEvent: event,
  })
}

/**
 * 统一处理视野变化。
 *
 * 缩放结束时同步 update:scale；centerLocation 由支持该字段的平台直接提供。
 */
function handleRegionChange(event: unknown) {
  const detail = getEventDetail(event)
  const centerLocation = getPoint(detail.centerLocation)
  const scale = optionalNumber(detail.scale)

  if (detail.type === 'end' && scale !== undefined) {
    currentScale.value = normalizeScale(scale)
    emit('update:scale', currentScale.value)
  }

  emit('regionchange', {
    causedBy: typeof detail.causedBy === 'string' ? detail.causedBy : undefined,
    centerLocation,
    detail,
    originalEvent: event,
    scale: scale === undefined ? currentScale.value : normalizeScale(scale),
    type: typeof detail.type === 'string' ? detail.type : undefined,
  })
}

/** 点击地图本身。selectable 模式下不会在此处自动提交选点。 */
function handleMapTap(event: unknown) {
  emit('tap', createMapEvent(event))
}

/** 部分平台会同时提供 tap 和 click，两者分别透传。 */
function handleMapClick(event: unknown) {
  emit('click', createMapEvent(event))
}

/** 小程序平台可能提供的锚点/POI 点击事件。 */
function handleAnchorPointTap(event: unknown) {
  emit('anchorpointtap', createMapEvent(event))
}

/** 小程序 POI 点击事件。 */
function handlePoiTap(event: unknown) {
  emit('poitap', createMapEvent(event))
}

/** 地图容器或 SDK 报错，转为组件统一的 error 载荷。 */
function handleMapError(event: unknown) {
  const detail = getEventDetail(event)
  const message = String(detail.errMsg || detail.message || '地图加载失败')
  errorMessage.value = message
  emit('error', { error: event, message })
}

/** 底部定位按钮：内部捕获异常，错误已经通过 error 事件抛出。 */
function handleLocateClick() {
  void locate().catch(() => undefined)
}

/** 中心准心确认按钮。 */
function handleSelectCenterClick() {
  void selectCenter().catch(() => undefined)
}

/** 将缩放值限制在组件允许范围内。 */
function normalizeScale(value: unknown) {
  const scale = toFiniteNumber(value, 14)
  return Math.min(Math.max(scale, props.minScale), props.maxScale)
}

/** 安全数值转换；NaN 和 Infinity 回退到指定值。 */
function toFiniteNumber(value: unknown, fallback: number) {
  const number = Number(value)
  return Number.isFinite(number) ? number : fallback
}

/** 可缺省数值转换，非法值返回 undefined。 */
function optionalNumber(value: unknown) {
  const number = Number(value)
  return Number.isFinite(number) ? number : undefined
}

/** 运行时校验经纬度对象，防止把非法坐标传给地图上下文。 */
function isValidPoint(point: unknown): point is AmapPoint {
  if (!point || typeof point !== 'object')
    return false

  const value = point as Partial<AmapPoint>
  return Number.isFinite(Number(value.latitude))
    && Number.isFinite(Number(value.longitude))
}

/** 规范化坐标点，确保上下游拿到 number 而非平台字符串。 */
function getPoint(value: unknown) {
  if (!isValidPoint(value))
    return undefined

  return {
    latitude: Number(value.latitude),
    longitude: Number(value.longitude),
  }
}

/**
 * 提取 uni-app 事件 detail。
 *
 * 不同平台和事件类型可能直接返回对象或包在 detail 中，此方法兼容两种形式。
 */
function getEventDetail(event: unknown) {
  if (!event || typeof event !== 'object')
    return {}

  const eventRecord = event as Record<string, unknown>
  const detail = eventRecord.detail
  if (detail && typeof detail === 'object')
    return detail as Record<string, unknown>

  return eventRecord
}

/** 创建通用地图事件载荷。 */
function createMapEvent(event: unknown): AmapMapEvent {
  return {
    detail: getEventDetail(event),
    originalEvent: event,
  }
}

/** 将字符串、Error 或平台 errMsg 转为标准 Error。 */
function toError(error: unknown, fallbackMessage: string) {
  if (error instanceof Error)
    return error

  if (error && typeof error === 'object' && 'errMsg' in error) {
    const errMsg = (error as { errMsg?: unknown }).errMsg
    if (errMsg)
      return new Error(String(errMsg))
  }

  return new Error(typeof error === 'string' ? error : fallbackMessage)
}

/** 统一记录错误状态并触发父组件的 error 事件。 */
function reportError(error: unknown, fallbackMessage: string) {
  const message = toError(error, fallbackMessage).message
  errorMessage.value = message
  emit('error', { error, message })
  return new Error(message)
}

/** 向父组件暴露地图实例能力，类型约束见 AmapViewInstance。 */
defineExpose({
  addMarkers,
  fitPoints,
  getCenterLocation,
  getMapContext,
  getRegion,
  getScale,
  locate,
  moveAlong,
  moveToLocation,
  openMapApp,
  refreshContext,
  removeMarkers,
  resetView,
  selectCenter,
  setCenter,
  setCenterOffset,
  translateMarker,
  zoomIn,
  zoomOut,
})
</script>

<script lang="ts">
/** uni-app 自定义组件隔离与全局 class 配置。 */
export default {
  inheritAttrs: false,
  options: {
    addGlobalClass: true,
    styleIsolation: 'shared',
    virtualHost: true,
  },
}
</script>

<template>
  <view class="amap-view" :class="customClass" :style="customStyle">
    <view class="amap-view__stage" :style="{ height: stageHeight }">
      <!-- 原生地图：显式属性覆盖 $attrs，保证 v-model 和核心能力优先 -->
      <map
        v-bind="$attrs"
        :id="mapId"
        class="amap-view__map"
        :latitude="currentLatitude"
        :longitude="currentLongitude"
        :scale="currentScale"
        :min-scale="minScale"
        :max-scale="maxScale"
        :markers="mapMarkers"
        :polyline="mapPolyline"
        :polygons="polygons"
        :circles="circles"
        :controls="controls"
        :include-points="effectiveIncludePoints"
        :show-location="showLocation"
        :show-compass="showCompass"
        :show-scale="showScale"
        :enable-zoom="enableZoom"
        :enable-scroll="enableScroll"
        :enable-rotate="selectable ? false : enableRotate"
        :enable-overlooking="selectable ? false : enableOverlooking"
        :enable-satellite="enableSatellite"
        :enable-traffic="enableTraffic"
        :enable-poi="enablePoi"
        :enable-building="enableBuilding"
        :enable-3d="selectable ? false : enable3D"
        :rotate="selectable ? 0 : rotate"
        :skew="selectable ? 0 : skew"
        :subkey="subkey"
        :layer-style="layerStyle"
        @updated="handleMapUpdated"
        @markertap="handleMarkerTap"
        @labeltap="handleLabelTap"
        @callouttap="handleCalloutTap"
        @controltap="handleControlTap"
        @regionchange="handleRegionChange"
        @tap="handleMapTap"
        @click="handleMapClick"
        @anchorpointtap="handleAnchorPointTap"
        @poitap="handlePoiTap"
        @error="handleMapError"
      >
        <slot />
      </map>
      <!-- selectable 模式的固定中心准心，准心底部锚点代表地图中心 -->
      <cover-view v-if="selectable" class="amap-view__center-pin">
        <cover-view class="amap-view__center-pin-head" />
        <cover-view class="amap-view__center-pin-stem" />
        <cover-view class="amap-view__center-pin-shadow" />
      </cover-view>
    </view>

    <!-- 默认工具栏：定位、中心选点、复位、缩放和业务扩展插槽 -->
    <view v-if="showControls" class="amap-view__toolbar">
      <view v-if="statusText" class="amap-view__status">
        <wd-loading v-if="showLoading" size="14px" />
        <text>{{ statusText }}</text>
      </view>

      <view class="amap-view__actions">
        <wd-button
          size="small"
          variant="plain"
          :loading="locating"
          custom-class="amap-view__tool"
          @click="handleLocateClick"
        >
          定位
        </wd-button>
        <wd-button
          v-if="selectable"
          size="small"
          variant="plain"
          :loading="selecting"
          :disabled="!mapReady"
          custom-class="amap-view__tool"
          @click="handleSelectCenterClick"
        >
          选点
        </wd-button>
        <wd-button
          size="small"
          variant="plain"
          :disabled="!mapReady"
          custom-class="amap-view__tool"
          @click="resetView"
        >
          复位
        </wd-button>
        <wd-button
          size="small"
          variant="plain"
          :disabled="!mapReady"
          custom-class="amap-view__tool"
          @click="zoomOut"
        >
          −
        </wd-button>
        <wd-button
          size="small"
          variant="plain"
          :disabled="!mapReady"
          custom-class="amap-view__tool"
          @click="zoomIn"
        >
          +
        </wd-button>
        <slot name="toolbar-extra" />
      </view>
    </view>

    <!-- 地图与工具栏下方的业务扩展区域 -->
    <slot name="footer" />
  </view>
</template>

<style lang="scss" scoped>
/* 外层卡片与固定尺寸画布 */
.amap-view {
  width: 100%;
  box-sizing: border-box;
  overflow: hidden;
  border: 1px solid var(--wot-border-light);
  border-radius: 16px;
  background: #fff;
  box-shadow: 0 12px 30px rgba(29, 31, 41, 0.06);
}

.amap-view__stage {
  position: relative;
  width: 100%;
  overflow: hidden;
  background: #eef2f7;
}

.amap-view__map {
  width: 100%;
  height: 100%;
}

/* 地图中心准心的视觉覆盖层 */
.amap-view__center-pin {
  position: absolute;
  left: 50%;
  top: 50%;
  z-index: 3;
  width: 34px;
  height: 48px;
  transform: translate(-50%, -100%);
  pointer-events: none;
}

.amap-view__center-pin-head {
  position: absolute;
  left: 7px;
  top: 0;
  width: 20px;
  height: 20px;
  box-sizing: border-box;
  border: 3px solid #fff;
  border-radius: 50%;
  background: var(--wot-primary-6);
  box-shadow: 0 4px 12px rgba(37, 99, 235, 0.36);
}

.amap-view__center-pin-stem {
  position: absolute;
  left: 16px;
  top: 18px;
  width: 2px;
  height: 22px;
  background: var(--wot-primary-6);
}

.amap-view__center-pin-shadow {
  position: absolute;
  left: 8px;
  bottom: 0;
  width: 18px;
  height: 6px;
  border-radius: 50%;
  background: var(--wot-text-placeholder);
  transform: scaleX(1.2);
}

/* 内置操作工具栏 */
.amap-view__toolbar {
  display: flex;
  flex-direction: column;
  gap: 8px;
  padding: 10px 12px;
  border-top: 1px solid var(--wot-border-light);
  background: rgba(255, 255, 255, 0.96);
}

.amap-view__status {
  display: flex;
  align-items: center;
  gap: 6px;
  min-height: 20px;
  color: var(--wot-text-secondary);
  font-size: 12px;
  line-height: 20px;
}

.amap-view__actions {
  display: flex;
  flex-wrap: wrap;
  align-items: center;
  gap: 6px;
}

:deep(.amap-view__tool) {
  min-width: 48px;
  height: 32px;
  padding: 0 10px;
  border-radius: 10px;
  font-size: 12px;
}

/* 暗色主题 */
.dark .amap-view {
  border-color: rgba(255, 255, 255, 0.1);
  background: rgba(255, 255, 255, 0.06);
  box-shadow: 0 12px 30px rgba(0, 0, 0, 0.24);
}

.dark .amap-view__stage {
  background: rgba(255, 255, 255, 0.04);
}

.dark .amap-view__toolbar {
  border-top-color: rgba(255, 255, 255, 0.08);
  background: rgba(24, 24, 27, 0.96);
}

.dark .amap-view__status {
  color: rgba(255, 255, 255, 0.64);
}
</style>
