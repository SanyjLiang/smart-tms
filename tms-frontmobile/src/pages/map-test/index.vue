<script setup lang="ts">
/**
 * H5 地图能力验证页。
 *
 * 该页面用于验证中心准心、地址解析、手动画布、实例方法和地址选择器的
 * 关键行为，不作为正式业务页面。定位测试需要浏览器授权。
 */
import type {
  AmapErrorPayload,
  AmapMarker,
  AmapMarkerTapEvent,
  AmapPoint,
  AmapPolyline,
  AmapReadyPayload,
  AmapRegionChangeEvent,
  AmapViewInstance,
} from '@/composables/types/amap'
import { useAmapGeocoder } from '@/composables/useAmapGeocoder'

definePage({
  name: 'map-test',
  style: {
    navigationBarTitleText: '高德地图 H5 测试',
    titleNView: false,
  },
})

const mapRef = ref<AmapViewInstance>()

/** 页面调试状态：地图就绪情况、中心坐标、地址和缩放级别。 */
const status = ref('等待地图 ready 事件')
const centerText = ref('--')
const addressText = ref('等待地址解析')
const currentScale = ref(14)
const nextMarkerId = ref(10)
const selectedText = ref('--')
let addressRequestId = 0
const { reverseGeocode } = useAmapGeocoder()

/** 初始化三个用于验证覆盖物和视野变化的标记。 */
const markers = ref<AmapMarker[]>([
  {
    id: 1,
    latitude: 39.908722,
    longitude: 116.397499,
    title: '天安门',
    iconPath: '/static/logo.png',
    width: 30,
    height: 30,
    callout: {
      content: '天安门',
      display: 'ALWAYS',
      padding: 5,
      borderRadius: 6,
    },
  },
  {
    id: 2,
    latitude: 39.916345,
    longitude: 116.397155,
    title: '故宫博物院',
    iconPath: '/static/logo.png',
    width: 30,
    height: 30,
  },
  {
    id: 3,
    latitude: 39.905067,
    longitude: 116.401093,
    title: '国家博物馆',
    iconPath: '/static/logo.png',
    width: 30,
    height: 30,
  },
])

const polyline = computed<AmapPolyline[]>(() => [
  {
    points: markers.value.map(({ latitude, longitude }) => ({ latitude, longitude })),
    color: 'var(--wot-primary-6)',
    width: 6,
    arrowLine: true,
  },
])

function handleReady(payload: AmapReadyPayload) {
  status.value = `地图已就绪：${payload.mapId}`
  void readCenter()
}

/** 点击标记仅更新调试信息，不参与中心选点。 */
function handleMarkerTap(event: AmapMarkerTapEvent) {
  status.value = `点击标记：${event.marker?.title || event.markerId}`
}

/** 拖动/缩放结束后同步中心坐标与地址。 */
function handleRegionChange(event: AmapRegionChangeEvent) {
  if (event.scale !== undefined)
    currentScale.value = event.scale

  if (event.type === 'end') {
    const location = event.centerLocation
    if (location) {
      centerText.value = `${location.latitude.toFixed(6)}, ${location.longitude.toFixed(6)}`
      void updateAddress(location)
    }
  }
}

function handleError(payload: AmapErrorPayload) {
  status.value = `错误：${payload.message}`
}

async function locate() {
  if (!mapRef.value)
    return

  status.value = '正在请求浏览器定位权限…'
  try {
    const location = await mapRef.value.locate()
    centerText.value = `${location.latitude.toFixed(6)}, ${location.longitude.toFixed(6)}`
    await updateAddress(location)
    status.value = '定位成功'
  }
  catch (error) {
    status.value = `定位失败：${getErrorMessage(error)}`
  }
}

async function readCenter() {
  if (!mapRef.value)
    return

  try {
    const location = await mapRef.value.getCenterLocation()
    centerText.value = `${location.latitude.toFixed(6)}, ${location.longitude.toFixed(6)}`
    await updateAddress(location)
    status.value = '已读取地图中心点'
  }
  catch (error) {
    status.value = `读取失败：${getErrorMessage(error)}`
  }
}

function reset() {
  mapRef.value?.resetView()
  status.value = '已恢复初始视野'
}

async function addMarker() {
  if (!mapRef.value)
    return

  let target: AmapPoint
  try {
    target = await mapRef.value.getCenterLocation()
  }
  catch (error) {
    status.value = `获取当前中心失败：${getErrorMessage(error)}`
    return
  }

  const id = nextMarkerId.value++
  const marker: AmapMarker = {
    id,
    latitude: target.latitude,
    longitude: target.longitude,
    title: `测试标记 ${id}`,
    iconPath: '/static/logo.png',
    width: 30,
    height: 30,
  }

  markers.value = [...markers.value, marker]
  centerText.value = `${target.latitude.toFixed(6)}, ${target.longitude.toFixed(6)}`
  selectedText.value = centerText.value
  status.value = `已在中心准心位置添加标记 ${id}`
  void updateAddress(target)
}

/** 主动展示全部标记，验证 fitPoints 方法。 */
async function fitAll() {
  if (!mapRef.value)
    return

  try {
    const points = markers.value.map(({ latitude, longitude }) => ({ latitude, longitude }))
    await mapRef.value.fitPoints(points)
    status.value = '已展示全部标记'
  }
  catch (error) {
    status.value = `全览失败：${getErrorMessage(error)}`
  }
}

/** 反向地址解析带请求序号，避免快速拖动时旧请求覆盖新地址。 */
async function updateAddress(point: AmapPoint) {
  const requestId = ++addressRequestId
  addressText.value = '地址解析中…'

  try {
    const address = await reverseGeocode(point)
    if (requestId === addressRequestId)
      addressText.value = address.formattedAddress
  }
  catch (error) {
    if (requestId === addressRequestId)
      addressText.value = `地址解析失败：${getErrorMessage(error)}`
  }
}

function getErrorMessage(error: unknown) {
  return error instanceof Error ? error.message : '未知错误'
}
</script>

<template>
  <view class="map-test-page">
    <view class="map-test-page__header">
      <view class="map-test-page__eyebrow">
        H5 MAP VERIFY
      </view>
      <view class="map-test-page__title">
        高德地图组件测试
      </view>
      <view class="map-test-page__desc">
        点击地图不会选点。拖动地图，把中心准心对准目标，再点击“添加标记”。
      </view>
    </view>

    <amap-view
      ref="mapRef"
      :height="460"
      :latitude="39.90923"
      :longitude="116.397428"
      :scale="14"
      :markers="markers"
      :polyline="polyline"
      :auto-fit="false"
      :show-controls="false"
      selectable
      @ready="handleReady"
      @markertap="handleMarkerTap"
      @regionchange="handleRegionChange"
      @error="handleError"
    />

    <view class="map-test-page__section-title">
      实例操作
    </view>
    <view class="map-test-page__actions">
      <wd-button size="small" @click="locate">
        定位
      </wd-button>
      <wd-button size="small" variant="plain" @click="readCenter">
        读取中心
      </wd-button>
      <wd-button size="small" variant="plain" @click="fitAll">
        全部标记
      </wd-button>
      <wd-button size="small" variant="plain" @click="addMarker">
        添加标记
      </wd-button>
      <wd-button size="small" variant="plain" @click="reset">
        复位
      </wd-button>
    </view>

    <view class="map-test-page__section-title">
      调试信息
    </view>
    <wd-cell-group border custom-class="map-test-page__status">
      <wd-cell title="状态" :value="status" />
      <wd-cell title="中心坐标" :value="centerText" />
      <wd-cell title="中心地址" :value="addressText" />
      <wd-cell title="标记中心坐标" :value="selectedText" />
      <wd-cell title="缩放级别" :value="String(currentScale)" />
      <wd-cell title="标记数量" :value="String(markers.length)" />
    </wd-cell-group>

    <view class="map-test-page__tip">
      如果底图空白，优先检查高德 Web Key、安全密钥以及当前域名白名单。
    </view>
  </view>
</template>

<style scoped>
.map-test-page {
  min-height: 100vh;
  padding: 18px 12px 32px;
  box-sizing: border-box;
  background:
    radial-gradient(260px 180px at 90% 0%, rgba(14, 165, 233, 0.14), transparent 70%),
    linear-gradient(180deg, #f8fbff 0%, #f3f6fa 100%);
}

.dark .map-test-page {
  background:
    radial-gradient(260px 180px at 90% 0%, rgba(59, 130, 246, 0.16), transparent 70%),
    linear-gradient(180deg, #111827 0%, #18181b 100%);
}

.map-test-page__header {
  padding: 6px 4px 16px;
}

.map-test-page__eyebrow {
  color: var(--wot-primary-6);
  font-size: 11px;
  font-weight: 700;
  letter-spacing: 0.14em;
}

.dark .map-test-page__eyebrow {
  color: #93c5fd;
}

.map-test-page__title {
  margin-top: 6px;
  color: var(--wot-text-main);
  font-size: 24px;
  font-weight: 800;
  line-height: 1.25;
}

.dark .map-test-page__title {
  color: rgba(255, 255, 255, 0.94);
}

.map-test-page__desc {
  max-width: 620px;
  margin-top: 8px;
  color: var(--wot-text-auxiliary);
  font-size: 13px;
  line-height: 1.7;
}

.dark .map-test-page__desc {
  color: rgba(255, 255, 255, 0.62);
}

.map-test-page__section-title {
  margin: 20px 2px 8px;
  color: var(--wot-text-secondary);
  font-size: 13px;
  font-weight: 700;
}

.dark .map-test-page__section-title {
  color: rgba(255, 255, 255, 0.76);
}

.map-test-page__actions {
  display: flex;
  flex-wrap: wrap;
  gap: 8px;
  padding: 12px;
  border: 1px solid rgba(15, 23, 42, 0.07);
  border-radius: 14px;
  background: rgba(255, 255, 255, 0.9);
}

.dark .map-test-page__actions {
  border-color: rgba(255, 255, 255, 0.1);
  background: rgba(255, 255, 255, 0.06);
}

.map-test-page__status {
  overflow: hidden;
  border-radius: 14px;
}

.map-test-page__tip {
  margin-top: 14px;
  padding: 12px 14px;
  border-radius: 12px;
  background: rgba(37, 99, 235, 0.07);
  color: rgba(37, 99, 235, 0.82);
  font-size: 12px;
  line-height: 1.6;
}

.dark .map-test-page__tip {
  background: rgba(59, 130, 246, 0.12);
  color: rgba(191, 219, 254, 0.86);
}
</style>
