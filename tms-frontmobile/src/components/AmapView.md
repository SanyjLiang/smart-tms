# AmapView 高德地图组件

基于 uni-app 原生 `<map>` 封装的地图组件，支持标记、折线、多边形、圆、原生控件、视野适配、定位、缩放、复位、地图上下文方法和常用地图事件。

组件本身不依赖额外地图 npm 包。H5 和 App 使用高德地图时，需要配置高德 Key。

> `AmapView` 是低层地图画布。需要“地址搜索 + 当前位置 + 中心准心 + 确认地址 + 内嵌/弹窗模式”时，优先使用 [AmapLocationPicker.md](./AmapLocationPicker.md)。

## 基础用法

```vue
<script setup lang="ts">
import type { AmapMarker, AmapMarkerTapEvent } from '@/composables/types/amap'

const center = {
  latitude: 39.90923,
  longitude: 116.397428,
}

const markers: AmapMarker[] = [
  {
    id: 1,
    ...center,
    title: '天安门',
    iconPath: 'https://webapi.amap.com/theme/v1.3/markers/n/mark_b.png',
    width: 28,
    height: 36,
    callout: {
      content: '天安门',
      display: 'ALWAYS',
      padding: 6,
      borderRadius: 6,
    },
  },
]

function handleMarkerTap(event: AmapMarkerTapEvent) {
  console.log(event.markerId, event.marker)
}
</script>

<template>
  <amap-view
    :latitude="center.latitude"
    :longitude="center.longitude"
    :markers="markers"
    :height="420"
    @markertap="handleMarkerTap"
  />
</template>
```

`iconPath` 在小程序端通常是必填项。建议使用 PNG 图片，并按实际图片比例设置 `width` 和 `height`。

## 通过 ref 调用方法

```vue
<script setup lang="ts">
import type { AmapViewInstance } from '@/composables/types/amap'

const point = {
  latitude: 31.230416,
  longitude: 121.473701,
}

const mapRef = ref<AmapViewInstance>()

async function focusShanghai() {
  mapRef.value?.setCenter(point, { scale: 16 })

  const context = mapRef.value?.getMapContext()
  console.log('原生地图上下文', context)
}

async function fitRoute() {
  await mapRef.value?.fitPoints([
    { latitude: 31.230416, longitude: 121.473701 },
    { latitude: 31.235, longitude: 121.48 },
  ])
}
</script>

<template>
  <view>
    <amap-view ref="mapRef" :height="360" />
    <wd-button @click="focusShanghai">
      聚焦上海
    </wd-button>
    <wd-button @click="fitRoute">
      查看全览
    </wd-button>
  </view>
</template>
```

## 中心准心选点

```vue
<script setup lang="ts">
import type { AmapPoint, AmapSelectEvent } from '@/composables/types/amap'

const selectedPoint = ref<AmapPoint | null>(null)

function handleSelect(event: AmapSelectEvent) {
  console.log('选点方式：', event.source)
  console.log('经纬度：', event.point)
}
</script>

<template>
  <amap-view
    v-model="selectedPoint"
    selectable
    :height="420"
    @select="handleSelect"
  />
</template>
```

开启 `selectable` 后，地图中心会显示固定准心：

- 点击地图只触发 `tap` / `click` 事件，不会自动选点或生成标记。
- 拖动地图，把中心准心对准目标，再调用实例方法 `selectCenter()`。
- `selectCenter()` 会读取当前地图中心，更新 `modelValue` 并触发 `select` 事件。
- 业务侧也可以直接调用 `getCenterLocation()`，在确认标记时读取中心坐标。
- 选点模式会自动关闭地图旋转、倾斜和 3D，避免中心准心与实际坐标产生偏差。

`AmapView` 只负责返回中心坐标，不包含地址搜索、反向地理编码和弹窗确认流程。完整地址选择请使用 `AmapLocationPicker`。

## Props

| 参数 | 类型 | 默认值 | 说明 |
| --- | --- | --- | --- |
| id | string | 自动生成 | 地图实例 ID，同一页面内必须唯一 |
| latitude / longitude | number \| string | 39.90923 / 116.397428 | 地图中心坐标，GCJ-02 |
| scale | number \| string | 14 | 当前缩放级别 |
| minScale / maxScale | number | 3 / 20 | 缩放范围 |
| markers | AmapMarker[] | [] | 标记点 |
| polyline | AmapPolyline[] | [] | 折线 |
| polygons | AmapPolygon[] | [] | 多边形 |
| circles | AmapCircle[] | [] | 圆 |
| controls | AmapControl[] | [] | 原生地图控件 |
| libraries | string[] | [] | H5 地图加载时附加的 libraries 参数 |
| includePoints | AmapPoint[] | [] | 自动适配视野的坐标点 |
| autoFit | boolean | true | 是否自动将 `includePoints` 纳入视野 |
| fitPadding | number[] | [36, 36, 72, 36] | 视野适配边距，顺序为上、右、下、左 |
| showLocation | boolean | true | 是否显示当前位置 |
| showControls | boolean | true | 是否显示组件底部工具栏 |
| height | number \| string | 360 | 地图区域高度；数字按 px 处理 |
| autoLocate | boolean | false | 地图就绪后是否自动定位 |
| locateHighAccuracy | boolean | true | 是否使用高精度定位 |
| selectable | boolean | false | 是否开启选点模式并显示中心准心 |
| modelValue | AmapPoint \| null | null | 已选坐标，可配合 `v-model` 使用 |
| showCompass / showScale | boolean | false / false | 是否显示指南针和比例尺 |
| enableZoom / enableScroll / enableRotate | boolean | true | 是否允许缩放、拖动和旋转 |
| enableOverlooking / enableSatellite / enableTraffic / enablePoi / enableBuilding / enable3D | boolean | false / false / false / true / false / false | 地图能力开关 |
| subkey / layerStyle | string / number | '' / 1 | 透传给原生地图组件 |
| customClass / customStyle | string / StyleValue | '' / '' | 组件根节点类名与样式 |

未声明的属性会继续透传给原生 `<map>`，可用于接入特定平台支持的额外属性。

### autoFit 注意事项

`autoFit` 默认为 `true`。如果动态新增标记且 `includePoints` 同时变化，地图可能立即重新居中和缩放。地址选择或需要保持当前视野的场景应设置 `:auto-fit="false"`，再由业务主动调用 `fitPoints()`。

## Events

| 事件 | 参数 | 说明 |
| --- | --- | --- |
| ready | `{ context, mapId }` | 地图首次就绪 |
| updated | `{ detail, originalEvent }` | 地图触发 updated |
| markertap | AmapMarkerTapEvent | 点击标记 |
| callouttap / labeltap | AmapCalloutTapEvent / AmapLabelTapEvent | 点击气泡或标签 |
| controltap | AmapControlTapEvent | 点击原生控件 |
| regionchange | AmapRegionChangeEvent | 地图视野变化 |
| tap / click | AmapMapEvent | 点击地图 |
| anchorpointtap / poitap | AmapMapEvent | 点击锚点或 POI |
| locationchange | AmapLocation | 定位成功 |
| select | AmapSelectEvent | 调用 `selectCenter()` 后触发 |
| centerchange | `{ latitude, longitude, scale }` | `setCenter`、定位或复位后触发 |
| error | `{ error, message }` | 初始化、定位或地图操作失败 |
| update:modelValue | AmapPoint \| null | 选点坐标更新 |
| update:latitude / update:longitude / update:scale | number | 配合 `v-model` 使用 |

## 实例方法

| 方法 | 说明 |
| --- | --- |
| getMapContext() | 获取 `UniNamespace.MapContext`，用于调用平台扩展能力 |
| refreshContext() | 重新创建地图上下文 |
| setCenter(point, options?) | 设置地图中心，可同时设置缩放级别 |
| resetView() | 恢复初始中心和缩放级别 |
| selectCenter() | 选择地图中心点并更新 `modelValue` |
| zoomIn() / zoomOut() | 放大或缩小一级 |
| locate() | 获取 GCJ-02 定位并移动地图中心 |
| getCenterLocation() | 获取当前地图中心 |
| moveToLocation(location?) | 移动到指定点或当前位置 |
| fitPoints(points?, padding?) | 调整视野展示全部坐标 |
| getRegion() / getScale() | 获取地图视野或缩放级别 |
| addMarkers(markers, clear?) | 添加标记 |
| removeMarkers(markerIds) | 移除标记 |
| translateMarker(options) | 带动画移动标记 |
| moveAlong(options) | 沿路径移动标记，可用于轨迹回放 |
| openMapApp(options) | 拉起地图 App 导航 |
| setCenterOffset(offset) | 设置地图中心偏移 |

## Slots

| 名称 | 说明 |
| --- | --- |
| default | 渲染在地图内部，可用于 `cover-view` 覆盖层 |
| toolbar-extra | 追加到内置地图工具栏 |
| footer | 渲染在地图与工具栏下方 |

在 App 或小程序端，地图默认插槽中的内容需要使用 `cover-view` 等受支持的原生覆盖组件。

## 高德配置

项目已经接入 `@uni-helper/vite-plugin-uni-manifest`，地图配置从环境变量读取。`.env` 已包含下面的空变量模板，将真实值填写到 `.env.local` 即可：

```dotenv
VITE_AMAP_H5_KEY=
VITE_AMAP_H5_SECURITY_CODE=
VITE_AMAP_ANDROID_KEY=
VITE_AMAP_IOS_KEY=
VITE_AMAP_SERVICE_HOST=
```

`manifest.config.ts` 会自动将 Web Key 写入 H5 地图配置，将 Android/iOS Key 写入 App 地图和高德定位配置。`.env` 只保存空变量名；`.env.local` 已被 Git 忽略，适合保存真实密钥。Vite 会使用 `.env.local` 的同名值覆盖 `.env`，CI/CD 也可以直接注入同名环境变量。

`src/manifest.json` 由根目录 `manifest.config.ts` 在开发和构建时覆盖生成。由于当前 uni-app CLI 会在加载 Vite 插件之前读取此文件，仓库中必须保留一份有效文件；不要把它当作业务配置手写修改。

项目已补充 Android 的精确/粗略定位权限，以及 iOS 的位置用途说明。

修改 App 原生地图模块后，需要重新制作自定义基座或重新云打包。

## 坐标与端差异

- 原生 `<map>` 使用 GCJ-02 坐标；WGS84 数据需要先转换，否则会出现偏移。
- H5 和 App 可以配置高德底图。
- 微信小程序原生 `<map>` 的底图由平台提供。如果必须使用高德底图，需要使用 WebView 方案。
- H5 的高级图层、热力图、复杂自定义覆盖物等能力超出原生 `<map>` 的跨端属性范围，应调用 `getMapContext()` 做平台扩展，或在 H5 中单独接入高德 JS API。
