# EnumSelect 枚举选择

用于前端本地枚举（经营方式、车牌颜色、能源类型、审核状态等），不依赖后端字典。

## 快速开始

```vue
<template>
  <enum-select v-model="form.businessType" :options="businessOptions" placeholder="请选择经营方式" />
</template>

<script setup lang="ts">
import EnumSelect from '@/components/enum-select/EnumSelect.vue'

/** 对象形式：key 即值，value 即显示文本 */
const businessOptions = {
  internal: '内管',
  affiliate: '挂靠',
  outsource: '外派'
}
</script>
```

数组形式（需要禁用项时用）：

```vue
<enum-select
  v-model="form.status"
  :options="[
    { value: 1, label: '启用' },
    { value: 0, label: '停用', disabled: true }
  ]"
/>
```

## Props

| 属性 | 类型 | 默认 | 说明 |
| --- | --- | --- | --- |
| `modelValue` | `any` | - | 绑定值 |
| `options` | `Array<{value,label}> \| Record<string,string>` | - | 枚举选项 |
| `multiple` | `boolean` | `false` | 多选 |
| `clearable` | `boolean` | `true` | 可清空 |
| `disabled` | `boolean` | `false` | 禁用 |
| `filterable` | `boolean` | `true` | 本地筛选 |
| `placeholder` | `string` | - | 占位文本 |
| `width` | `string` | `100%` | 组件宽度 |

## 事件

`update:modelValue(value)`、`change(value, row)`。

## 注意事项

- 对象形式的枚举值一定是 **字符串**。如果后端用数字枚举，请用数组形式，否则会出现 `"1" !== 1` 导致选不中。
- 枚举是前端常量，值一旦被后端使用就不应随意改 key；新增项只追加，不重排。
- 需要颜色标签展示（状态圆点）时，不要塞进这个组件，应使用 `StatusTag`，本组件只负责"选"。
