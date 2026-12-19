# DictSelect 字典选择

按字典编码生成下拉选项，封装了字典缓存与编码切换重查，业务只需给 `code`。

## 快速开始

```vue
<template>
  <dict-select v-model="form.vehicleType" :code="'vehicle-type'" placeholder="请选择车辆类型" />
</template>

<script setup lang="ts">
import DictSelect from '@/components/dict-select/DictSelect.vue'
</script>
```

离线调试或前端常量字典可以不传 `code`，直接传 `items`：

```vue
<dict-select
  v-model="form.vehicleType"
  :items="[{ id: '1', code: 'ST', label: '重型半挂牵引车' }]"
  item-value-key="code"
/>
```

## Props

| 属性 | 类型 | 默认 | 说明 |
| --- | --- | --- | --- |
| `modelValue` | `any` | - | 绑定值 |
| `code` | `string` | - | 字典编码，走 `useCommonStore` 缓存 |
| `items` | `DictItem[]` | - | 直接给字典项，传入后不再请求 |
| `itemValueKey` | `'id' \| 'code'` | `id` | 用字典项的哪个字段作为值 |
| `multiple` | `boolean` | `false` | 多选 |
| `clearable` | `boolean` | `true` | 可清空 |
| `disabled` | `boolean` | `false` | 禁用 |
| `filterable` | `boolean` | `true` | 本地筛选 |
| `placeholder` | `string` | - | 占位文本 |
| `width` | `string` | `100%` | 组件宽度 |

## 事件

`update:modelValue(value)`、`change(value, row)`。

## 注意事项

- **值字段必须和后端约定一致**：目前 `DictItem` 只有 `id` / `label` / `code`，默认用 `id` 作为值；如果后端用编码作为值，必须显式传 `item-value-key="code"`。这是接入前要跟后端确认的第一件事。
- 字典缓存由 `useCommonStore.loadDict` 承担，同一编码只请求一次；需要刷新时调用 `store.loadDict(code, true)`。
- 修改 `code` 会自动重新加载，不需要手动监听。

## 相关文件

- 组合式函数：`src/composables/useDictOptions.ts`
- 字典状态：`src/stores/common.ts`
