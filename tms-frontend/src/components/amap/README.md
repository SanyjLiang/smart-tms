# AmapLightMap 高德地图组件

基于高德地图「地图组件（LightMap）」封装的 Vue3 组件，通过标签/URL 方式集成**选址**与**路线规划**两类能力，无需引入高德 JS API SDK。

官方文档：
- 概述：https://lbs.amap.com/api/lightmap/summary
- 入门指南：https://lbs.amap.com/api/lightmap/gettingstarted

## 📋 功能特性

- ✅ 选址组件：iframe 内嵌，用户选点后经 postMessage 回传位置信息
- ✅ 路线规划：支持驾车 / 公交 / 步行，可新窗口打开或 iframe 内嵌
- ✅ TypeScript 类型支持
- ✅ 高德 Key / 安全密钥支持 Props 传入或环境变量配置
- ✅ 可选参数自动过滤，空值不拼接

## 🚀 环境准备

在 `.env` 中配置高德 Key 与安全密钥（对应控制台「JavaScript API」产品）：

```env
VITE_AMAP_KEY=你的Key
VITE_AMAP_JSCODE=你的安全密钥
```

也可以不配置环境变量，直接通过组件属性 `amap-key` / `amap-jscode` 传入（属性优先级更高）。

## 📖 API 文档

### Props 属性

| 属性名 | 类型 | 默认值 | 说明 |
|--------|------|--------|------|
| mode | `'picker' \| 'navi'` | `'picker'` | 组件模式：选址 / 路线规划 |
| amapKey | `string` | 环境变量 | 高德 Key，优先级高于 `VITE_AMAP_KEY` |
| amapJscode | `string` | 环境变量 | 高德安全密钥，优先级高于 `VITE_AMAP_JSCODE` |
| width | `string` | `'100%'` | 容器宽度 |
| height | `string` | `'400px'` | 容器高度 |
| pickerOptions | `PickerOptions` | - | 选址组件配置（仅 picker 模式） |
| naviOptions | `NaviOptions` | - | 路线规划配置（仅 navi 模式） |
| embed | `boolean` | `false` | 路线规划是否内嵌 iframe（false 时通过插槽/方法打开） |

### PickerOptions 选址配置

| 字段 | 类型 | 说明 |
|------|------|------|
| keywords | `string` | 搜索关键词，最多 3 个，英文逗号分隔；缺省「写字楼,小区,学校」 |
| zoom | `number` | 缩放级别，范围 3-18，默认 15 |
| center | `string` | 中心点坐标 `"经度,纬度"`，为空时默认 HTML5 定位 |
| radius | `number` | 搜索半径（米），默认 1000 |
| total | `number` | 检索结果条数，范围 1-50，默认 20 |

### NaviOptions 路线规划配置

| 字段 | 类型 | 说明 |
|------|------|------|
| start | `string` | 起点坐标 `"经度,纬度"`，为空时默认 HTML5 定位 |
| dest | `string` | 终点坐标 `"经度,纬度"`（必填） |
| destName | `string` | 终点名称，最多 8 个字（必填） |
| naviBy | `'car' \| 'bus' \| 'walk'` | 出行方式：驾车 / 公交 / 步行 |

### Events 事件

| 事件名 | 参数 | 说明 |
|--------|------|------|
| select | `(result: PickerResult)` | 选址完成，回传位置信息 |
| error | `(message: string)` | 缺少 Key / 安全密钥时触发 |

### Exposed Methods 暴露方法

| 方法名 | 参数 | 返回值 | 说明 |
|--------|------|--------|------|
| openNavi | `(target?: string)` | - | 在新窗口打开路线规划，默认 `_blank` |
| getPickerUrl | - | `string` | 获取选址组件 URL |
| getNaviUrl | - | `string` | 获取路线规划 URL |

## 💡 使用示例

### 示例 1：选址

```vue
<template>
  <AmapLightMap
    mode="picker"
    height="420px"
    :picker-options="{ keywords: '写字楼,小区,学校', center: '116.470098,39.992838' }"
    @select="handleSelect"
  />
</template>

<script setup lang="ts">
import AmapLightMap from '@/components/amap/AmapLightMap.vue'
import type { PickerResult } from '@/components/amap/type'

const handleSelect = (result: PickerResult) => {
  // result: { location: '116.273938,39.998766', address: '...', name: '颐和园' }
  console.log(result)
}
</script>
```

### 示例 2：路线规划（新窗口打开）

```vue
<template>
  <AmapLightMap
    mode="navi"
    :navi-options="{
      start: '116.403124,39.940693',
      dest: '116.481488,39.990464',
      destName: '阜通西',
      naviBy: 'car'
    }"
  >
    <template #default="{ openNavi }">
      <el-button type="primary" @click="openNavi()">打开路线规划</el-button>
    </template>
  </AmapLightMap>
</template>
```

### 示例 3：路线规划（iframe 内嵌）

```vue
<AmapLightMap
  mode="navi"
  embed
  height="500px"
  :navi-options="{ start: '116.403124,39.940693', dest: '116.481488,39.990464', destName: '阜通西' }"
/>
```

### 示例 4：通过 ref 调用方法

```vue
<template>
  <AmapLightMap ref="amapRef" mode="navi" :navi-options="naviOptions" />
  <el-button @click="amapRef?.openNavi()">导航</el-button>
</template>

<script setup lang="ts">
import { ref } from 'vue'
import AmapLightMap from '@/components/amap/AmapLightMap.vue'

const amapRef = ref<InstanceType<typeof AmapLightMap>>()
const naviOptions = { dest: '116.481488,39.990464', destName: '阜通西' }
</script>
```

## 🔧 注意事项

1. **Key / 安全密钥**：必须先配置高德 Key 与安全密钥，否则组件触发 `error` 事件。
2. **使用场景**：LightMap 组件官方定位为「手机浏览器类应用」，选址依赖 iframe 的 postMessage 回传，路线规划建议在移动端使用。
3. **桌面端限制**：如需自定义地图、绘制、图层等完整能力，请改用高德 JS API 2.0，而非本 LightMap 组件。
4. **环境变量**：组件优先使用属性传入的 Key / 安全密钥，其次读取环境变量。
