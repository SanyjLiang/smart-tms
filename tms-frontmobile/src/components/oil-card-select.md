## OilCardSelect

油卡选择器。对齐参考项目 `VehicleOilCardSelect`：油卡按**车辆**绑定
（`GET /oil/card/vehicle/query/list/{vehicleId}`），所以必须先选运单才能选卡。

### 基础用法

```vue
<oil-card-select
  v-model="form.oilCardId"
  :vehicle-id="form.vehicleId"
  :required="needOilCard"
/>
```

### Props

| 参数 | 类型 | 默认值 | 说明 |
| --- | --- | --- | --- |
| modelValue | string | '' | 选中的 `oilCardId` |
| vehicleId | string | '' | 运单带出的车辆 id；为空时提示「请先选择运单」 |
| label | string | '使用油卡' | 字段名 |
| placeholder | string | '请选择油卡' | 未选中时的占位文案 |
| required | boolean | false | 是否显示必填星号（校验在表单层） |
| disabled | boolean | false | 禁用 |
| customClass | string | '' | 根节点附加类名 |

### Events

| 名称 | 说明 |
| --- | --- |
| update:modelValue | 选中油卡 id |
| change | 选中油卡对象 `(card?: OilCard)` |

### 说明

- 列表项展示：卡号、品牌、燃料类型（柴油/汽油）、余额。
- 弹窗为底部 `wd-popup`，打开时重新拉取列表，空态提示「该车辆暂无绑定油卡」。
- 切换运单（车辆变化）时，调用方应把 `oilCardId` 清空（`expense-form` 已做）。
- 联调时只需确认 `/oil/card/vehicle/query/list/{vehicleId}` 的返回结构
  （`oilCardId / oilCardNo / brand / balance / fuelType`）。
