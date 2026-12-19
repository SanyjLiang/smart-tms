# EntitySelect 实体选择器

按实体数据源选择"货主 / 司机 / 车辆 / 负责人"等业务对象，负责加载、搜索、回显和联动重查；业务只提供数据源和字段映射。

## 何时使用

- 下拉里选一个业务实体（单选/多选）
- 实体列表需要远程搜索（货主简称、司机姓名、车牌号）
- 选择结果依赖上游字段（选了车队才能查司机）

数据量大、需要多条件筛选和跨页勾选时，用 `EntityPickerModal`。

## 快速开始

```vue
<template>
  <entity-select
    v-model="form.shipperId"
    :load-options="loadShippers"
    remote
    placeholder="输入货主简称或全称"
    @change="handleShipperChange"
  />
</template>

<script setup lang="ts">
import EntitySelect from '@/components/entity-select/EntitySelect.vue'

/** 数据源：入参带 keyword，返回后端原始记录 */
const loadShippers = (params: Record<string, any> = {}) =>
  listShippers({ keyword: params.keyword, pageIndex: 1, pageSize: 50 }).then((res) => res.rows)

function handleShipperChange(value: any, row: any) {
  console.log('id =', value, '完整对象 =', row)
}
</script>
```

## Props

| 属性 | 类型 | 默认 | 说明 |
| --- | --- | --- | --- |
| `modelValue` | `any` | - | 绑定值，多选为数组 |
| `valueKey` | `string` | `id` | 值字段名 |
| `labelKey` | `string` | `name` | 显示字段名 |
| `options` | `Record<string, any>[]` | - | 静态选项，与 `loadOptions` 二选一 |
| `loadOptions` | `(params) => Promise<Record[]>` | - | 异步数据源，返回原始记录数组 |
| `params` | `Record<string, any>` | - | 联动参数，变化自动重查 |
| `remote` | `boolean` | `false` | 远程搜索（输入关键字触发 `loadOptions`） |
| `searchKey` | `string` | `keyword` | 远程搜索参数名 |
| `multiple` | `boolean` | `false` | 多选 |
| `clearable` | `boolean` | `true` | 可清空 |
| `disabled` | `boolean` | `false` | 禁用 |
| `filterable` | `boolean` | `false` | 静态选项本地筛选 |
| `defaultFirst` | `boolean` | `false` | 无值时自动选第一项 |
| `debounce` | `number` | `300` | 远程搜索防抖时间（ms） |
| `placeholder` | `string` | - | 占位文本 |
| `width` | `string` | `100%` | 组件宽度 |

## 事件

| 事件 | 参数 | 说明 |
| --- | --- | --- |
| `update:modelValue` | `value` | 值变化 |
| `change` | `value, row` | 值 + 选中对象，多选时 `row` 为数组 |
| `loaded` | `options` | 首次加载完成 |

## 暴露方法

`refresh()`：清缓存后重新加载。

## 实现要点（也是使用注意事项）

1. **已选项回显**：组件内部维护 `selectedCache`，即使已选对象不在当前搜索结果里，也会合并进选项列表。编辑页只有 ID 时不会显示成裸数字（拿不到名称时先显示 ID，加载后自动修正）。
2. **联动重查**：`params` 是响应式对象时，内部 `watch` 到变化会重新请求，并把过期响应丢弃。上游变化后**是否清空已选值由业务决定**，建议在页面里监听上游变化手动清空。
3. **请求竞态**：内部用自增 `requestId` 丢弃旧响应，快速输入不会出现"后发先至"的结果错乱。
4. **`loadOptions` 返回值**：直接返回后端记录数组，字段映射由 `valueKey` / `labelKey` 完成，不要在组件外再转成 `{label, value}`。

## 已知限制

- 远程分页（滚动加载更多）暂未实现，`loadOptions` 一次最多返回约定条数（建议 50 条），大数据量请用表格弹窗。
- 懒加载 + 回显依赖后端能按 ID 返回对象；只有 ID 时先显示 ID。
