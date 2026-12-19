# ImportDialog

## 组件说明
Excel 导入弹窗，负责模板下载、文件选择和类型校验、上传进度、导入结果及逐行错误明细。具体业务接口通过 `importFn` 传入。

## Props
| 参数 | 类型 | 默认值 | 说明 |
|---|---|---|---|
| modelValue | `boolean` | 必填 | 弹窗显示状态 |
| importFn | `(file, onProgress) => Promise<ImportResult>` | 必填 | 导入接口 |
| title | `string` | `Excel 导入` | 弹窗标题 |
| accept | `string` | `.xlsx,.xls` | 文件类型 |
| templateUrl | `string` | - | 模板地址 |
| templateName | `string` | `导入模板.xlsx` | 模板名称 |

## 使用示例
```vue
<ImportDialog
  v-model="importVisible"
  :template-url="templateUrl"
  :import-fn="importOrders"
  @success="refreshList"
/>
```

```ts
async function importOrders(file: File, onProgress?: (percent: number) => void) {
  const formData = new FormData()
  formData.append('file', file)
  const response = await request.post('/order/import', formData, {
    onUploadProgress(event) {
      if (event.total) onProgress?.(event.loaded / event.total * 100)
    }
  })
  return response.data
}
```

## 类型
本目录 `type.ts` 定义 `ImportResult` 和 `ImportError`。结果字段：`success`、`message`、可选 `errors`；错误包含 Excel 行号 `row`、原因 `reason` 和可选原始数据 `raw`。

## 事件
`update:modelValue`、`success`、`error`。

## 业务说明
如果接口支持部分成功，请由后端明确 `success` 字段语义，前端 API 层适配成上述结构。
