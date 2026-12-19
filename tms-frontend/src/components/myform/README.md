# MyForm 系列表单组件

零壹 TMS 管理端的统一表单方案，包含三个组件和一个渲染器：

| 组件 | 作用 |
| --- | --- |
| `MyForm` | 页面级表单：分组、表格式布局、校验、重置、提交、返回 |
| `MyFormRender` | 唯一渲染入口：把一条 `item` 配置渲染成具体控件 |
| `MyFormDialog` | 弹窗级表单：打开/回填/校验/提交中状态/关闭前提醒 |
| `type.ts` | 表单属性模型与各控件属性模型 |

设计原则：**渲染只有一个入口**。`MyForm` 与 `MyFormDialog` 都不自己写控件分支，统一交给 `MyFormRender`，新增控件只改一处。

## 一、快速开始

```vue
<template>
  <my-form
    formtitle="新建车辆"
    :model="formData"
    :items="formItems"
    :rules="rules"
    submittext="提交审核"
    @do-submit="handleSubmit"
  />
</template>

<script setup lang="ts">
import { reactive } from 'vue'
import MyForm from '@/components/myform/MyForm.vue'
import type { MyFormItemAttr } from '@/components/myform/type'

const formData = reactive<Record<string, any>>({ plateNo: '' })

const formItems = reactive<MyFormItemAttr[]>([
  {
    type: 'input',
    prop: 'plateNo',
    label: '车牌号',
    group: '基础信息',
    rules: [{ required: true, message: '请输入车牌号', trigger: 'blur' }],
    fprops: { placeholder: '请输入车牌号', clearable: true }
  },
  {
    type: 'dict',
    prop: 'vehicleType',
    label: '车辆类型',
    group: '基础信息',
    fprops: { code: 'vehicle-type', placeholder: '请选择' }
  }
])
</script>
```

## 二、表格式分组布局

与原型一致：每个 `group` 渲染成一张卡片，卡片内是「灰底标签单元格 + 白色控件单元格」的表格，默认一行 3 组（`columns=3`）。

- `item.group`：分组名，不填归入默认分组
- `item.span`：占几组，`2` 表示占两列（控件单元格自动 colspan）
- `props.columns`：一行显示几组，默认 3
- `props.bordered`：是否带边框，默认 `true`；设为 `false` 为无边框布局
- `formattr['label-width']`：标签列宽度，默认 `120px`

最后一行不足时会自动补空单元格，保证表格右边框完整。

## 三、MyFormItemAttr 字段

| 字段 | 类型 | 说明 |
| --- | --- | --- |
| `type` | `MyFormItemType` | 控件类型，见下表 |
| `prop` | `string` | 对应 `model` 的字段名 |
| `label` | `string` | 标签文本 |
| `fprops` | `object` | 控件属性（透传给 Element Plus 或选择器组件） |
| `rules` | `FormItemRule[]` | 单字段校验规则 |
| `required` | `boolean` | 必填标记（也会触发必填校验） |
| `group` | `string` | 所属分组 |
| `span` | `number` | 占用列数，默认 1 |
| `tip` | `string` | 标签旁的提示文案 |
| `hidden` | `boolean \| (model) => boolean` | 是否隐藏该字段 |

## 四、支持的控件类型

| type | 渲染控件 | 关键 fprops |
| --- | --- | --- |
| `input` | `el-input` | `placeholder`、`clearable`、`maxlength` |
| `textarea` | `el-input type=textarea` | `rows`、`autosize`、`maxlength` |
| `number` | `el-input-number` | `min`、`max`、`step` |
| `select` | `el-select` | `options`、`multiple`、`filterable` |
| `cascader` | `el-cascader` | `options`、`props` |
| `cascader-panel` | `el-cascader-panel` | `options`、`props` |
| `date` | `el-date-picker` | `type`（date/daterange/datetime）、`value-format` |
| `switch` | `el-switch` | `active-text`、`active-value`、`inactive-value` |
| `checkbox` / `checkbox-group` | `el-checkbox(-group)` | `checkboxes` |
| `radio` / `radio-group` | `el-radio(-group)` | `radioboxes` |
| `entity` | `EntitySelect` | `loadOptions`/`options`、`params`、`remote`、`valueKey`、`labelKey` |
| `dict` | `DictSelect` | `code` 或 `items`、`itemValueKey` |
| `enum` | `EnumSelect` | `options`（数组或 `{值:文本}`） |
| `tree` | `TreeSelect` | `data`/`load`、`nodeKey`、`labelKey` |
| `file` | 占位 | 默认只占位，由 `itemdefault` 插槽接管上传控件 |

`fprops` 中的 `width`、`options`、`checkboxes`、`radioboxes`、`code`、`items`、`loadOptions`、`params`、`valueKey`、`labelKey` 等属于组件自定义键，渲染器会剔除后再透传给 Element Plus，避免出现脏 DOM 属性。

## 五、MyForm 属性

| 属性 | 类型 | 默认 | 说明 |
| --- | --- | --- | --- |
| `model` | `object` | 必填 | 表单数据（与 `modelValue` 等价） |
| `modelValue` | `object` | - | v-model 形式，优先于 `model` |
| `items` | `MyFormItemAttr[]` | 必填 | 表单域配置 |
| `formtitle` | `string` | - | 卡片标题 |
| `formattr` | `MyFormAttr` | - | `disabled`、`label-width`、`size` 等 |
| `rules` | `FormRules` | - | 表单级校验规则 |
| `columns` | `number` | 3 | 每行组数 |
| `bordered` | `boolean` | `true` | 是否带边框 |
| `showheader` | `boolean` | `true` | 是否显示头部 |
| `showfooter` | `boolean` | `true` | 是否显示底部按钮 |
| `showback` / `showreset` | `boolean` | `true` | 返回 / 重置按钮 |
| `submittext` | `string` | `提交` | 提交按钮文字 |

事件：`do-submit(data)`、`model-change(prop, val)`、`item-change(prop, val, row)`、`update:modelValue(model)`、`reset()`。

插槽：

| 插槽 | 参数 | 用途 |
| --- | --- | --- |
| `header` | `form`、`model` | 卡片头部右侧操作区 |
| `itemahead` | `item`、`model` | 控件前置内容 |
| `itemdefault` | `item`、`model` | 覆盖默认渲染（上传、复合控件） |
| `itemtail` | `item`、`model` | 控件后置内容 |
| `footer` | `form`、`model` | 底部左侧操作区 |

暴露方法：`validate()`（Promise\<boolean\>）、`resetFields()`、`clearValidate()`、`getFormRef()`、`getModel()`。

## 六、关键实现说明

1. **表单数据不拷贝**：`MyForm` 直接操作传入的 `model` 对象，外部改了对象（编辑另一种记录）页面立即回填，不会出现“绑定了新数据但输入框还是旧值”。
2. **统一渲染**：所有控件分支集中在 `MyFormRender`，`MyFormDialog` 内嵌 `MyForm`（关闭头部与底部），因此弹窗和页面永远长得一样。
3. **必填星号**：由 `required` 或规则中的 `required` 计算，显示在标签单元格内；错误提示仍由 `el-form-item` 输出在控件下方。
4. **`file` 类型**只占位，不要直接绑 `v-model`，请在 `itemdefault` 插槽里放上传组件，并把返回的文件信息写回 `model[item.prop]`。

## 七、常见坑

- 不要给 `fprops` 传 Element Plus 不认识的键（如 `dictCode`），需要新增自定义键时在 `MyFormRender` 的 `CUSTOM_KEYS` 里登记。
- `select` 的 `options` 必须是 `{ label, value }` 结构；后端字段映射请用 `EntitySelect`。
- 表单校验规则写在 `item.rules` 或 `props.rules[prop]`，二者会合并生效，不要重复写两份不同的规则。
- `MyFormDialog` 每次 `open(data)` 都会重建表单数据，不需要手动清空对象。
