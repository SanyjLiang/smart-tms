# QrCodeCard 二维码卡片

以卡片形式展示一组二维码，图片地址由页面层传入。

## 特性
- **只做容器**：只负责排版与占位，图片地址由页面层通过 props 传入。
- **占位兜底**：图片地址为空时渲染虚线占位框，不会出现破图。
- **水平居中**：多个二维码水平均匀排列，每张下方展示说明文字。

## 类型
- `items` 使用的模型为 [QrCodeItem](./type.ts)

## Props
| 参数 | 说明 | 类型 | 默认值 |
| --- | --- | --- | --- |
| items | 二维码条目列表 | QrCodeItem[] | [] |
| title | 卡片标题 | string | '扫码下载' |
| titleIcon | 标题前的方形图标 | any | - |

## 使用示例
```vue
<template>
  <QrCodeCard :items="qrCodes" :title-icon="Cellphone" />
</template>

<script setup lang="ts">
import { Cellphone } from '@element-plus/icons-vue'
import QrCodeCard from '@/components/dashboard/QrCodeCard.vue'
import type { QrCodeItem } from '@/components/dashboard/type'

const qrCodes: QrCodeItem[] = [
  { label: '移动端', src: '' },
  { label: '微信号', src: '' }
]
</script>
```

## 说明
图片地址当前留空，展示的是占位框；等后端或运营提供真实的二维码图片后，
把 `src` 填上即可，组件无需改动。
