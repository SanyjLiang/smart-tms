# FilePreview

## 组件说明
附件预览弹窗。图片使用 Element Plus 图片预览，PDF 使用 iframe；Office 等其他格式提供下载入口。

## Props
| 参数 | 类型 | 说明 |
|---|---|---|
| modelValue | `boolean` | 弹窗显示状态 |
| file | `PreviewFile \| null` | 当前文件 |

`PreviewFile` 结构见本目录 `type.ts`：`name`、`url` 必填，`id`、`type`、`size` 可选。

## 使用示例
```vue
<FilePreview v-model="previewVisible" :file="currentFile" />
```

```ts
const previewVisible = ref(false)
const currentFile = ref<PreviewFile | null>(null)
```

## 事件
- `update:modelValue`：弹窗显示状态变化。
- `download`：点击下载时触发，返回当前文件。

## 注意事项
PDF 地址需允许浏览器访问并支持 iframe。Office 在线预览需要后端转换或预览服务，本组件不伪造在线预览能力。
