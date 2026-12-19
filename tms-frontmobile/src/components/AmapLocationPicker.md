# AmapLocationPicker 高德地址选择器

`AmapLocationPicker` 是面向地理地址选择场景的高层组件，支持内嵌和弹窗两种模式。用户可以通过拖动地图、搜索地址或获取当前位置来选择地点，确认后返回结构化地址和 GCJ-02 经纬度。

该组件复用 Wot UI 的 `wd-popup`、`wd-search`、`wd-button` 和 `wd-loading`，并基于 uni-app 原生 `<map>` 渲染高德地图。

## 组件结构

| 组件 | 职责 |
| --- | --- |
| `AmapLocationPicker` | 对外 API，控制内嵌/弹窗模式、显隐和事件转发 |
| `AmapPickerPanel` | 地址搜索、当前位置、中心地址解析、确认与取消 |
| `AmapView` | 低层地图画布，负责地图移动、准心、定位和地图上下文 |
| `useAmapGeocoder` | 高德正向地理编码与反向地理编码 |

业务页面通常只需要使用 `AmapLocationPicker`；需要自有地图交互时再直接使用 `AmapView`。

## 功能

- 内嵌模式：直接插入页面或表单区域。
- 弹窗模式：通过 `wd-popup` 从底部弹出。
- 中心准心选点：拖动地图后，以固定的中心坐标作为选择结果。
- 地址搜索：输入省、市、区、地标或详细地址，地图自动跳转。
- 当前位置：调用浏览器或设备定位，将地图中心移动到当前位置。
- 中心地址解析：实时显示当前中心地址和经纬度。
- 确认/取消：确认后更新 `v-model` 并触发 `confirm`，取消不修改已确认地址。
- 响应式布局：宽屏双列工具区，窄屏自动切换为单列。
- 暗色模式：继承项目现有的 `.dark` 主题样式。

## 快速开始

### 弹窗模式

适合个人信息、收货地址、门店地址等表单场景。

```vue
<script setup lang="ts">
import type { AmapSelectedLocation } from '@/composables/types/amap'

const visible = ref(false)
const location = ref<AmapSelectedLocation | null>(null)

function handleConfirm(value: AmapSelectedLocation) {
  console.log('已选择地址：', value)
}
</script>

<template>
  <wd-cell title="家庭住址" is-link @click="visible = true">
    <view class="address-value">
      {{ location?.address || '请选择家庭住址' }}
    </view>
  </wd-cell>

  <amap-location-picker
    v-model="location"
    v-model:visible="visible"
    mode="popup"
    title="设置家庭住址"
    :height="360"
    confirm-text="使用该位置"
    @confirm="handleConfirm"
  />
</template>

<style scoped>
.address-value {
  max-width: 240px;
  text-align: right;
}
</style>
```

### 内嵌模式

适合独立地址选择页或较大的表单区域。

```vue
<script setup lang="ts">
import type { AmapSelectedLocation } from '@/composables/types/amap'

const location = ref<AmapSelectedLocation | null>(null)
</script>

<template>
  <amap-location-picker
    v-model="location"
    mode="embedded"
    title="选择门店位置"
    :height="420"
    confirm-text="确认门店位置"
  />
</template>
```

内嵌模式不需要控制 `visible`。

## 数据格式

确认后的地址结构：

```ts
interface AmapSelectedLocation {
  address: string
  latitude: number
  longitude: number
}
```

示例：

```ts
{
  address: '北京市东城区东华门街道天安门',
  latitude: 39.90923,
  longitude: 116.397428,
}
```

坐标使用 GCJ-02。传入 WGS84 坐标前应先转换，否则地图标记会出现偏移。

地址变化事件返回更完整的行政区信息：

```ts
interface AmapAddress {
  formattedAddress: string
  province?: string
  city?: string
  district?: string
  township?: string
  street?: string
  streetNumber?: string
}
```

## 选点流程

1. 打开弹窗或渲染内嵌组件。
2. 通过以下任一方式移动地图：
   - 拖动地图，把中心准心对准目标；
   - 输入地址并点击“搜索”；
   - 点击“使用当前位置”。
3. 组件读取地图中心，并调用反向地理编码解析地址。
4. 点击确认按钮后：
   - 再次读取当前中心；
   - 再次解析中心地址；
   - 触发 `update:modelValue`；
   - 触发 `confirm`；
   - 弹窗模式自动关闭。
5. 点击取消、关闭按钮只关闭弹窗或触发取消，不更新已确认的 `modelValue`。

点击地图本身不会选点，也不会生成标记。选择结果始终来自当前地图中心。

## 地址搜索

搜索使用高德 `AMap.Geocoder.getLocation()`。

- 支持城市、区县、地标和详细地址。
- 例如“上海市黄浦区外滩”“广州塔”“成都市武侯区天府大道”。
- 搜索成功后地图缩放到 `16` 级，并将中心准心放到匹配位置。
- 地址搜索使用高德返回的第一个匹配结果。
- 无法匹配或网络失败时，错误信息会显示在地址信息卡中。

## 当前位置

当前位置通过 `AmapView.locate()` 调用 `uni.getLocation()`。

- H5 需要浏览器定位权限。
- 正式环境需要 HTTPS；`localhost` 可直接用于本地开发。
- 定位成功后搜索词会自动清空，地图中心移动到当前位置。
- Android/iOS App 需要正确配置定位权限和高德 App Key。

## Props

| 参数 | 类型 | 默认值 | 说明 |
| --- | --- | --- | --- |
| mode | `'embedded' \| 'popup'` | `embedded` | 展示模式 |
| modelValue | `AmapSelectedLocation \| null` | `null` | 已确认的地址及经纬度 |
| visible | boolean | `false` | 弹窗是否可见，仅 `popup` 模式需要 |
| title | string | `选择位置` | 选择器标题 |
| height | `number \| string` | `360` | 地图高度；数字按 px 处理 |
| showActions | boolean | `true` | 是否显示底部取消和确认按钮 |
| cancelText | string | `取消` | 取消按钮文案 |
| confirmText | string | `确定` | 确认按钮文案 |

`modelValue` 只在用户点击确认后更新。搜索、拖动和当前位置会更新组件内部预选状态，但不会提前修改业务页面的已确认地址。

## Events

| 事件 | 参数 | 说明 |
| --- | --- | --- |
| `update:modelValue` | `AmapSelectedLocation` | 用户确认后更新地址 |
| `update:visible` | boolean | 弹窗显隐变化 |
| `confirm` | `AmapSelectedLocation` | 用户确认当前中心 |
| `cancel` | 无 | 点击取消或关闭按钮 |
| `addresschange` | `AmapAddress` | 拖动、搜索、当前位置或确认时中心地址更新 |

弹窗模式在 `confirm` 或 `cancel` 后会同步触发 `update:visible(false)`。

## 响应式行为

### 宽屏

- 搜索框和“使用当前位置”按钮位于同一行。
- 搜索框自适应剩余宽度。
- 搜索框高度和按钮高度均为 `36px`。
- 搜索框、地址卡和右侧按钮保持左右边缘对齐。

### 窄屏

- 小于等于 `640px` 时自动切换为单列。
- 搜索框独占一行，搜索操作位于输入框右侧。
- “使用当前位置”独占下一行，高度 `40px`。
- 弹窗地图高度自动调整为 `250px`。
- 底部取消/确认操作栏保持可见。
- 已处理 `wd-search` 和地图边框造成的横向溢出。

## 弹窗行为

- 使用 `wd-popup` 的底部弹出模式。
- 开启圆角、底部安全区和 `root-portal`。
- 点击遮罩不会直接关闭，避免误丢选择。
- 关闭按钮、取消按钮和确认完成都会更新 `visible`。
- 弹窗最大宽度为 `760px`，最大高度为 `88vh`。

## 高德配置

项目在 `.env` 中保存空变量模板，并从 `.env.local` 或 CI 环境变量读取真实高德配置：

```dotenv
VITE_AMAP_H5_KEY=
VITE_AMAP_H5_SECURITY_CODE=
VITE_AMAP_ANDROID_KEY=
VITE_AMAP_IOS_KEY=
VITE_AMAP_SERVICE_HOST=
```

`.env.local` 中的同名变量会覆盖 `.env` 中的空值。H5 地址搜索和地址解析需要有效的 Web 端 JS API Key、安全密钥及域名白名单。

详细 manifest 配置参见 [AmapView.md](./AmapView.md)。

## 平台支持

| 能力 | H5 | App | 小程序 |
| --- | --- | --- | --- |
| 地图展示与拖动 | 支持 | 支持 | 取决于平台原生 `<map>` |
| `AmapView` 中心准心坐标 | 支持 | 支持 | 支持 |
| `AmapLocationPicker` 完整确认流程 | 支持 | 当前不可用 | 当前不可用 |
| 浏览器/设备定位与地图移动 | 支持 | 需原生定位权限 | 需平台定位授权 |
| 高德地址搜索 | 支持 | 当前未接入 | 当前未接入 |
| 高德反向地址解析 | 支持 | 当前未接入 | 当前未接入 |

当前版本的地址搜索与地址解析基于 H5 环境中的 `window.AMap.Geocoder`。App 或小程序需要完整地址选择时，应扩展 `useAmapGeocoder`，接入对应端的原生地理编码服务。

## 使用注意事项

- 地址选择器不会自动重新适配所有标记；确认地址不会改变当前地图中心。
- 组件初始化时优先使用 `modelValue` 的坐标，没有值则使用北京天安门作为默认中心。
- 弹窗模式使用懒渲染，首次打开时地图才开始初始化。
- 搜索结果是高德返回的匹配地址，不一定等同于用户输入文本。
- 反向地址解析是异步操作；快速连续拖动时只采用最后一次请求结果。
- 当前只支持单一选择结果，不支持多地址管理。
- 业务数据持久化由父页面负责，本组件只返回选点结果。

## 项目内示例

个人信息页的家庭住址设置使用了弹窗模式：

`src/subPages/mine/profile.vue`

地址选择结果保存在 `userStore.userInfo.homeLocation`，点击页面“保存”后随用户信息一起持久化。
