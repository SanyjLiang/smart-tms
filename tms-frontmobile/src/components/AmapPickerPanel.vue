<script lang="ts" setup>
/**
 * 地址选择器的核心面板。
 *
 * 该组件负责中心准心地图、地址搜索、当前位置、反向地址解析以及确认/取消流程。
 * 它不直接依赖弹窗，因此可被 AmapLocationPicker 以 embedded 或 popup 模式复用。
 */
import type {
  AmapAddress,
  AmapLocationPickerProps,
  AmapPoint,
  AmapReadyPayload,
  AmapRegionChangeEvent,
  AmapSelectedLocation,
  AmapViewInstance,
} from '@/composables/types/amap'
import { useAmapGeocoder } from '@/composables/useAmapGeocoder'

/** 地址选择面板属性；默认值尽量保证独立使用时即可工作。 */
const props = withDefaults(defineProps<AmapLocationPickerProps>(), {
  cancelText: '取消',
  confirmText: '确定',
  height: 360,
  mode: 'embedded',
  modelValue: null,
  showActions: true,
  title: '选择位置',
  visible: false,
})

/** 地址变化、取消、确认及 v-model 更新事件。 */
const emit = defineEmits<{
  'addresschange': [address: AmapAddress]
  'cancel': []
  'confirm': [location: AmapSelectedLocation]
  'update:modelValue': [location: AmapSelectedLocation]
}>()

/** Wot UI Search 的确认事件只携带当前输入值。 */
interface SearchEvent {
  /** 用户输入并提交的搜索词。 */
  value?: string
}

/** 中心准心地图实例。 */
const mapRef = ref<AmapViewInstance>()

/** 当前地图中心；拖动、搜索和定位都会更新此值。 */
const currentPoint = ref<AmapPoint>({
  latitude: props.modelValue?.latitude ?? 39.90923,
  longitude: props.modelValue?.longitude ?? 116.397428,
})

/** AmapView 首次渲染中心；后续变化由 setCenter 控制，避免 props 回弹。 */
const initialPoint = { ...currentPoint.value }

/** 地址卡展示文案。 */
const address = ref(props.modelValue?.address || '正在解析当前中心地址…')
/** 地址卡中的格式化坐标。 */
const coordinatesText = computed(() => formatCoordinates(currentPoint.value))
/** 地址搜索输入框内容。 */
const searchKeyword = ref('')
/** 是否正在确认最终地址。 */
const confirming = ref(false)
/** 是否正在请求当前位置。 */
const locating = ref(false)
/** 反向地理编码请求序号，用于丢弃过期响应。 */
let addressRequestId = 0
/** 地理编码加载状态、正向查询和反向查询方法。 */
const { geocode, loading: addressLoading, reverseGeocode } = useAmapGeocoder()

/**
 * 地图首次就绪后恢复已保存坐标，并解析当前中心地址。
 * 这里通过实例方法定位，确保地图实际中心与地址卡一致。
 */
function handleReady(_payload: AmapReadyPayload) {
  if (props.modelValue) {
    mapRef.value?.setCenter({
      latitude: props.modelValue.latitude,
      longitude: props.modelValue.longitude,
    }, { scale: 16 })
  }
  void refreshCenter()
}

/** 仅在拖动/缩放结束后读取中心，避免手势过程中频繁触发地理编码。 */
function handleRegionChange(event: AmapRegionChangeEvent) {
  if (event.type !== 'end')
    return
  void refreshCenter(event.centerLocation)
}

/**
 * 同步地图当前中心。
 *
 * 优先使用 regionchange 携带的 centerLocation；部分平台不携带时回退到
 * `getCenterLocation()`。
 */
async function refreshCenter(location?: AmapPoint) {
  try {
    const point = location || await mapRef.value?.getCenterLocation()
    if (!point)
      return
    currentPoint.value = {
      latitude: Number(point.latitude),
      longitude: Number(point.longitude),
    }
    await refreshAddress(currentPoint.value)
  }
  catch {
    address.value = '地址解析失败，请重新拖动地图'
  }
}

/** 反向解析中心地址，并通过请求序号丢弃过期的异步结果。 */
async function refreshAddress(point: AmapPoint) {
  const requestId = ++addressRequestId
  address.value = '正在解析当前中心地址…'

  try {
    const result = await reverseGeocode(point)
    if (requestId !== addressRequestId)
      return
    address.value = result.formattedAddress
    emit('addresschange', result)
  }
  catch (error) {
    if (requestId === addressRequestId)
      address.value = error instanceof Error ? error.message : '地址解析失败'
  }
}

/**
 * 将用户输入的地址移动到地图中心。
 *
 * 搜索只改变组件内部预选状态，不直接更新 modelValue；最终结果仍需用户确认。
 */
async function handleSearch(event: SearchEvent) {
  const keyword = String(event.value || searchKeyword.value).trim()
  if (!keyword) {
    address.value = '请输入要搜索的地址'
    return
  }

  searchKeyword.value = keyword
  try {
    const location = await geocode(keyword)
    currentPoint.value = {
      latitude: location.latitude,
      longitude: location.longitude,
    }
    address.value = location.address
    emit('addresschange', { formattedAddress: location.address })
    mapRef.value?.setCenter(location, { scale: 16 })
  }
  catch (error) {
    address.value = error instanceof Error ? error.message : '地址搜索失败'
  }
}

/** 供输入框右侧“搜索”文字调用。 */
function submitSearch() {
  void handleSearch({ value: searchKeyword.value })
}

/**
 * 请求当前位置并解析地址。
 *
 * 浏览器定位需要权限；定位完成后清空旧搜索词，避免地址和搜索内容不一致。
 */
async function locateCurrent() {
  if (locating.value)
    return

  locating.value = true
  try {
    const location = await mapRef.value?.locate()
    if (!location)
      throw new Error('当前位置获取失败')
    currentPoint.value = location
    searchKeyword.value = ''
    await refreshAddress(location)
  }
  catch (error) {
    address.value = error instanceof Error ? error.message : '当前位置获取失败'
  }
  finally {
    locating.value = false
  }
}

/**
 * 确认当前中心。
 *
 * 确认时会重新读取坐标和地址，避免使用拖动防抖期间遗留的旧地址。
 */
async function confirm() {
  if (confirming.value)
    return

  confirming.value = true
  try {
    const point = await mapRef.value?.getCenterLocation()
    if (!point)
      throw new Error('地图尚未就绪')
    const result = await reverseGeocode(point)
    const location: AmapSelectedLocation = {
      address: result.formattedAddress,
      latitude: Number(point.latitude),
      longitude: Number(point.longitude),
    }
    currentPoint.value = location
    address.value = location.address
    emit('addresschange', result)
    emit('update:modelValue', location)
    emit('confirm', location)
  }
  catch (error) {
    address.value = error instanceof Error ? error.message : '地址确认失败'
  }
  finally {
    confirming.value = false
  }
}

/** 统一地址卡中的坐标格式，保留 6 位小数。 */
function formatCoordinates(point: AmapPoint) {
  return `${Number(point.latitude).toFixed(6)}, ${Number(point.longitude).toFixed(6)}`
}
</script>

<template>
  <view class="amap-picker-panel" :class="{ 'is-popup': mode === 'popup' }">
    <!-- 标题与关闭入口 -->
    <view class="amap-picker-panel__header">
      <view>
        <view class="amap-picker-panel__title">
          {{ title }}
        </view>
        <view class="amap-picker-panel__subtitle">
          拖动地图，让中心准心对准目标位置
        </view>
      </view>
      <view class="amap-picker-panel__close" @click="emit('cancel')">
        <wd-icon name="close" size="18px" />
      </view>
    </view>

    <!-- 地址搜索与当前位置 -->
    <view class="amap-picker-panel__tools">
      <wd-search
        v-model="searchKeyword"
        placeholder="输入地址或地标"
        hide-cancel
        custom-class="amap-picker-panel__search"
        @search="handleSearch"
      >
        <template #input-suffix>
          <view class="amap-picker-panel__search-submit" @click="submitSearch">
            搜索
          </view>
        </template>
      </wd-search>
      <wd-button
        type="primary"
        size="small"
        variant="soft"
        icon="location"
        :loading="locating"
        custom-class="amap-picker-panel__locate"
        @click="locateCurrent"
      >
        使用当前位置
      </wd-button>
    </view>

    <!-- 当前中心地址与坐标 -->
    <view class="amap-picker-panel__address">
      <view class="amap-picker-panel__address-icon">
        <wd-icon name="location" size="18px" />
      </view>
      <view class="amap-picker-panel__address-content">
        <view class="amap-picker-panel__address-text">
          {{ address }}
        </view>
        <view class="amap-picker-panel__coordinates">
          {{ coordinatesText }}
        </view>
      </view>
      <wd-loading v-if="addressLoading" size="16px" />
    </view>

    <!-- 中心准心地图，选择和确认都只使用地图当前中心 -->
    <amap-view
      ref="mapRef"
      :height="height"
      :latitude="initialPoint.latitude"
      :longitude="initialPoint.longitude"
      :scale="props.modelValue ? 16 : 15"
      :auto-fit="false"
      :show-controls="false"
      :show-location="false"
      selectable
      @ready="handleReady"
      @regionchange="handleRegionChange"
    />

    <!-- 取消与确认操作 -->
    <view v-if="showActions" class="amap-picker-panel__actions">
      <wd-button size="large" variant="plain" custom-class="amap-picker-panel__action" @click="emit('cancel')">
        {{ cancelText }}
      </wd-button>
      <wd-button
        type="primary"
        size="large"
        :loading="confirming"
        custom-class="amap-picker-panel__action"
        @click="confirm"
      >
        {{ confirmText }}
      </wd-button>
    </view>
  </view>
</template>

<style lang="scss" scoped>
/* 面板、弹窗和暗色主题基础样式 */
.amap-picker-panel {
  width: 100%;
  padding: 16px;
  box-sizing: border-box;
  background: #fff;
}

.amap-picker-panel.is-popup {
  max-height: 88vh;
  overflow-y: auto;
  border-radius: 18px 18px 0 0;
}

.dark .amap-picker-panel {
  background: #18181b;
}

/* 标题、说明和关闭按钮 */
.amap-picker-panel__header {
  display: flex;
  align-items: flex-start;
  justify-content: space-between;
  gap: 12px;
  padding: 2px 2px 12px;
}

.amap-picker-panel__title {
  color: var(--wot-text-main);
  font-size: 19px;
  font-weight: 750;
  line-height: 1.3;
}

.dark .amap-picker-panel__title {
  color: rgba(255, 255, 255, 0.94);
}

.amap-picker-panel__subtitle {
  margin-top: 5px;
  color: var(--wot-text-auxiliary);
  font-size: 12px;
  line-height: 1.5;
}

.dark .amap-picker-panel__subtitle {
  color: rgba(255, 255, 255, 0.56);
}

.amap-picker-panel__close {
  display: flex;
  align-items: center;
  justify-content: center;
  width: 32px;
  height: 32px;
  flex: none;
  border-radius: 50%;
  background: var(--wot-border-light);
  color: var(--wot-text-secondary);
}

.dark .amap-picker-panel__close {
  background: rgba(255, 255, 255, 0.08);
  color: rgba(255, 255, 255, 0.66);
}

/* 地址与坐标信息卡 */
.amap-picker-panel__address {
  display: flex;
  align-items: center;
  gap: 10px;
  margin-bottom: 12px;
  padding: 12px;
  border: 1px solid var(--wot-primary-1);
  border-radius: 12px;
  background: rgba(37, 99, 235, 0.06);
}

/* 搜索工具区：宽屏双列，窄屏在媒体查询中改为单列 */
.amap-picker-panel__tools {
  display: grid;
  grid-template-columns: minmax(0, 1fr) auto;
  align-items: center;
  gap: 8px;
  margin-bottom: 12px;
}

:deep(.amap-picker-panel__search) {
  width: auto;
  min-width: 0;
  padding: 0;
  box-sizing: border-box;
  background: transparent;
}

:deep(.amap-picker-panel__search .wd-search__block) {
  width: 100%;
  margin-right: 0;
}

:deep(.amap-picker-panel__search .wd-search__placeholder-txt),
:deep(.amap-picker-panel__search .uni-input-placeholder) {
  overflow: hidden;
  text-overflow: ellipsis;
  white-space: nowrap;
}

.amap-picker-panel__search-submit {
  flex: none;
  padding: 0 4px 0 8px;
  color: var(--wot-primary-6);
  font-size: 12px;
  font-weight: 650;
  white-space: nowrap;
}

:deep(.amap-picker-panel__locate) {
  height: 36px !important;
  line-height: 36px;
  padding: 0 12px;
  border-radius: 10px;
  font-size: 12px;
  white-space: nowrap;
}

.dark .amap-picker-panel__address {
  border-color: rgba(147, 197, 253, 0.16);
  background: rgba(59, 130, 246, 0.1);
}

.amap-picker-panel__address-icon {
  display: flex;
  align-items: center;
  justify-content: center;
  width: 34px;
  height: 34px;
  flex: none;
  border-radius: 10px;
  background: var(--wot-primary-6);
  color: #fff;
}

.amap-picker-panel__address-content {
  min-width: 0;
  flex: 1;
}

.amap-picker-panel__address-text {
  color: var(--wot-text-main);
  font-size: 13px;
  font-weight: 650;
  line-height: 1.5;
}

.dark .amap-picker-panel__address-text {
  color: rgba(255, 255, 255, 0.88);
}

.amap-picker-panel__coordinates {
  margin-top: 3px;
  color: var(--wot-text-auxiliary);
  font-size: 11px;
}

.dark .amap-picker-panel__coordinates {
  color: rgba(255, 255, 255, 0.46);
}

/* 底部操作区；弹窗内使用 sticky 保持确认按钮可见 */
.amap-picker-panel__actions {
  display: flex;
  gap: 10px;
  padding-top: 14px;
}

.amap-picker-panel.is-popup .amap-picker-panel__actions {
  position: sticky;
  bottom: 0;
  z-index: 5;
  padding-bottom: max(14px, env(safe-area-inset-bottom));
  background: #fff;
  box-shadow: 0 -8px 20px rgba(29, 31, 41, 0.06);
}

.dark .amap-picker-panel.is-popup .amap-picker-panel__actions {
  background: #18181b;
  box-shadow: 0 -8px 20px rgba(0, 0, 0, 0.24);
}

/* 取消与确认按钮等宽 */
:deep(.amap-picker-panel__action) {
  flex: 1;
}

/* 移动端布局：工具单列、按钮增高、地图压缩并避免横向溢出 */
@media (max-width: 640px) {
  .amap-picker-panel {
    padding: 14px;
  }

  .amap-picker-panel__tools {
    grid-template-columns: minmax(0, 1fr);
  }

  :deep(.amap-picker-panel__search) {
    width: 100%;
  }

  :deep(.amap-picker-panel__locate) {
    width: 100%;
    height: 40px !important;
    line-height: 40px;
  }

  .amap-picker-panel.is-popup :deep(.amap-view__stage) {
    height: 250px !important;
  }
}
</style>
