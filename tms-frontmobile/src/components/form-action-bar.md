## FormActionBar

表单底部操作条。原型里三处底部按钮统一走此组件：费用上报/申请「提交」（`transit-*.html` 的 `.submit-btn`）、
装卸货「确定上传」（`waybill-loadunload-edit.html` 的 `.edit-btns`）、审批「审核 / 撤销」。

两种形态：

- `variant="bar"`（默认）：吸底操作条，`wd-button` 样式，适合详情/审批；
- `variant="solid"`：整宽实心按钮（原型费用表单的「提交」：高 50、圆角 8、`#1e7bff`），不吸底。

### 基础用法

```vue
<!-- 吸底条（审批） -->
<form-action-bar
  submit-text="审核"
  secondary-text="撤销"
  show-secondary
  :loading="submitting"
  tip="带 * 的为必填项"
  @submit="submit"
  @secondary="cancel"
/>

<!-- 整宽实心（费用表单 / 装卸货） -->
<form-action-bar
  variant="solid"
  submit-text="确定上传"
  show-cancel
  :loading="submitting"
  @submit="submit"
  @cancel="back"
/>
```

### Props

| 参数 | 类型 | 默认值 | 说明 |
| --- | --- | --- | --- |
| submitText | string | '提交' | 主按钮文案 |
| secondaryText | string | '' | 次要按钮文案 |
| cancelText | string | '取消' | 取消按钮文案 |
| loading | boolean | false | 提交中，禁用全部按钮并显示 loading |
| submitDisabled | boolean | false | 主按钮禁用 |
| secondaryDisabled | boolean | false | 次要按钮禁用 |
| showSecondary | boolean | false | 是否显示次要按钮 |
| showCancel | boolean | false | 是否显示取消按钮 |
| fixed | boolean | true | 是否固定底部（仅 bar 形态有效） |
| safeAreaInsetBottom | boolean | true | 是否补 `env(safe-area-inset-bottom)` |
| placeholder | boolean | true | fixed 时自动插入等高占位，避免遮挡内容 |
| tip | string | '' | 上方提示行（如「还有 2 项必填未完成」） |
| type | 'primary' \| 'success' \| 'info' \| 'warning' \| 'danger' | 'primary' | 主按钮主题（bar 形态） |
| variant | 'bar' \| 'solid' | 'bar' | 形态：吸底条 / 整宽实心 |
| customClass | string | '' | 根节点附加类名 |

### Events

| 名称 | 说明 |
| --- | --- |
| submit | 点击主按钮 |
| secondary | 点击次要按钮 |
| cancel | 点击取消按钮 |

### Slots

| 名称 | 说明 |
| --- | --- |
| left | 左侧信息区（如「合计 ¥1,200」） |
| default | 整体替换按钮区（solid 形态下渲染在按钮行下方） |
| tip | 自定义提示行（优先于 `tip` 属性） |

### 说明

- 组件只负责 UI 与防重复提交，**表单校验由页面完成**（`useExpenseForm().validate()` 等）。
- `fixed=true` 且 `placeholder=true` 时，组件会在自身位置渲染一个 68px 的占位，页面无需再写 `padding-bottom`。
- `<ApprovalActions>` 的底部条复用本组件的 bar 形态（主按钮=审核，次要按钮=撤销）。
- 费用表单与装卸货页统一用 solid 形态，避免每个页面各写一套 `.submit-btn` 样式。
