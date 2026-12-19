<template>
  <div class="amap-lightmap" :style="{ width, height }">
    <!-- 选址组件：iframe 内嵌 + postMessage 回传 -->
    <iframe
      v-if="mode === 'picker'"
      ref="pickerIframeRef"
      :src="pickerUrl"
      class="amap-lightmap__iframe"
      title="高德地图选址"
      frameborder="0"
      scrolling="no"
      @load="handlePickerLoad"
    />

    <!-- 路线规划：iframe 内嵌（embed 为 true 时） -->
    <iframe
      v-else-if="mode === 'navi' && embed"
      ref="naviIframeRef"
      :src="naviUrl"
      class="amap-lightmap__iframe"
      title="高德地图路线规划"
      frameborder="0"
      scrolling="no"
    />

    <!-- 路线规划（非内嵌）：通过作用域插槽由父组件自定义触发方式 -->
    <slot v-else-if="mode === 'navi'" :open-navi="openNavi" :navi-url="naviUrl" />
  </div>
</template>

<script setup lang="ts">
import { computed, onBeforeUnmount, onMounted, ref } from 'vue'
import type { AmapMode, NaviOptions, PickerOptions, PickerResult } from './type'

/**
 * 高德地图组件（LightMap）
 * 集成「选址」与「路线规划」两类能力：
 * - picker：通过 iframe 内嵌 https://m.amap.com/picker/，用户选点后经 postMessage 回传位置
 * - navi：通过 https://m.amap.com/navi/ 进行路线规划，可 iframe 内嵌或新窗口打开
 */
const props = withDefaults(
  defineProps<{
    /** 组件模式：picker（选址）/ navi（路线规划） */
    mode?: AmapMode
    /** 高德 Key（优先于环境变量 VITE_AMAP_KEY） */
    amapKey?: string
    /** 高德安全密钥（优先于环境变量 VITE_AMAP_JSCODE） */
    amapJscode?: string
    /** 容器宽度 */
    width?: string
    /** 容器高度 */
    height?: string
    /** 选址组件配置 */
    pickerOptions?: PickerOptions
    /** 路线规划配置 */
    naviOptions?: NaviOptions
    /** 路线规划是否内嵌 iframe（false 时通过插槽/方法打开） */
    embed?: boolean
  }>(),
  {
    mode: 'picker',
    width: '100%',
    height: '400px',
    embed: false
  }
)

const emit = defineEmits<{
  /** 选址完成，回传用户选择的位置信息 */
  (e: 'select', result: PickerResult): void
  /** 缺少 Key / 安全密钥或初始化失败 */
  (e: 'error', message: string): void
}>()

// 官方组件地址
const PICKER_URL = 'https://m.amap.com/picker/'
const NAVI_URL = 'https://m.amap.com/navi/'
const AMAP_ORIGIN = 'https://m.amap.com'

const pickerIframeRef = ref<HTMLIFrameElement>()
const naviIframeRef = ref<HTMLIFrameElement>()

// 解析 Key：优先 props，其次环境变量
const resolvedKey = computed(() => props.amapKey || import.meta.env.VITE_AMAP_KEY || '')
const resolvedJscode = computed(() => props.amapJscode || import.meta.env.VITE_AMAP_JSCODE || '')

/** 组装 URL 查询参数（忽略 undefined / 空值） */
function buildUrl(base: string, params: Record<string, string | number | undefined>): string {
  const query = Object.entries(params)
    .filter(([, value]) => value !== undefined && value !== null && value !== '')
    .map(([key, value]) => `${key}=${encodeURIComponent(String(value))}`)
    .join('&')
  return query ? `${base}?${query}` : base
}

/** 选址组件 URL */
const pickerUrl = computed(() =>
  buildUrl(PICKER_URL, {
    keywords: props.pickerOptions?.keywords,
    zoom: props.pickerOptions?.zoom,
    center: props.pickerOptions?.center,
    radius: props.pickerOptions?.radius,
    total: props.pickerOptions?.total,
    key: resolvedKey.value,
    jscode: resolvedJscode.value
  })
)

/** 路线规划 URL */
const naviUrl = computed(() =>
  buildUrl(NAVI_URL, {
    start: props.naviOptions?.start,
    dest: props.naviOptions?.dest,
    destName: props.naviOptions?.destName,
    naviBy: props.naviOptions?.naviBy,
    key: resolvedKey.value,
    jscode: resolvedJscode.value
  })
)

/** 校验 Key / 安全密钥是否配置，缺失时发出 error 事件 */
function assertAuth() {
  if (!resolvedKey.value) {
    emit('error', '缺少高德地图 Key，请通过 amapKey 属性或 VITE_AMAP_KEY 环境变量配置')
    return false
  }
  if (!resolvedJscode.value) {
    emit('error', '缺少高德地图安全密钥，请通过 amapJscode 属性或 VITE_AMAP_JSCODE 环境变量配置')
    return false
  }
  return true
}

/** iframe 加载完成后向选址组件发送握手消息，触发其回传位置 */
function handlePickerLoad() {
  const iframe = pickerIframeRef.value
  if (!iframe?.contentWindow) return
  iframe.contentWindow.postMessage('hello', AMAP_ORIGIN)
}

/** 监听选址组件通过 postMessage 回传的位置信息 */
function handleMessage(event: MessageEvent) {
  // 校验消息来源，避免其他页面/iframe 消息干扰
  if (event.origin !== AMAP_ORIGIN) return
  if (pickerIframeRef.value && event.source !== pickerIframeRef.value.contentWindow) return

  const data = event.data as PickerResult
  if (!data || typeof data !== 'object' || !data.location) return
  emit('select', data)
}

/** 在新窗口打开路线规划（默认新标签页） */
function openNavi(target: string = '_blank') {
  if (!assertAuth()) return
  if (!naviUrl.value) return
  window.open(naviUrl.value, target)
}

/** 获取选址组件 URL */
function getPickerUrl() {
  return pickerUrl.value
}

/** 获取路线规划 URL */
function getNaviUrl() {
  return naviUrl.value
}

onMounted(() => {
  if (props.mode === 'picker') {
    if (assertAuth()) {
      window.addEventListener('message', handleMessage)
    }
  }
})

onBeforeUnmount(() => {
  window.removeEventListener('message', handleMessage)
})

defineExpose({
  openNavi,
  getPickerUrl,
  getNaviUrl
})
</script>

<style scoped>
.amap-lightmap {
  position: relative;
  overflow: hidden;
}

.amap-lightmap__iframe {
  display: block;
  width: 100%;
  height: 100%;
  border: 0;
}
</style>
