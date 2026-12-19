## TitleBlock

通用标题区块组件，用于页面内分组展示（标题 + 内容插槽）。

### 基础用法

```vue
<title-block title="基础设置" transparent>
  <wd-cell-group border custom-class="rounded-2! overflow-hidden">
    <wd-cell title="设置主题" is-link />
  </wd-cell-group>
</title-block>
```

### Props

| 参数 | 类型 | 默认值 | 说明 |
| --- | --- | --- | --- |
| title | string | '' | 标题文本 |
| customClass | string | '' | 额外自定义类名（追加到根容器上） |
| ver | number \| string | 10 | 内容区上下内边距（px），仅在 `transparent=false` 时生效 |
| hor | number \| string | 15 | 内容区左右外边距（px），仅在 `transparent=false` 时生效 |
| transparent | boolean | false | 是否透明背景；为 `false` 时根容器自动使用浅色/暗色背景 |

### Slot

| 名称 | 说明 |
| --- | --- |
| default | 内容区域插槽 |

### 说明

- 当 `transparent=false` 时，组件会为根容器添加 `bg-white dark:bg-[var(--wot-dark-background2)]` 背景，并给内容区添加 `margin/padding`（由 `hor/ver` 控制）。
- 当 `transparent=true` 时，不额外设置背景与内容区 margin/padding，外观由页面自行控制。

