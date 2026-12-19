# FileUpload

## 组件说明
通用文件上传组件，基于 Element Plus `el-upload` 封装。支持自定义上传接口、文件大小校验、图片尺寸校验、上传进度、文件回显、移除和预览事件。

## Props

| 参数 | 类型 | 默认值 | 说明 |
|---|---|---|---|
| uploadFn | `(file: File, onProgress?: (percent: number) => void) => Promise<FileItem>` | 必填 | 业务上传方法，可调用 `onProgress` 上报进度 |
| accept | `string` | `image/*` | 文件类型限制 |
| limit | `number` | `5` | 最大文件数 |
| maxSize | `number` | `10` | 最大文件大小，单位 MB |
| multiple | `boolean` | `false` | 是否多选 |
| autoUpload | `boolean` | `true` | 是否自动上传 |
| listType | `'picture-card' \| 'text'` | `picture-card` | 列表类型 |
| tip | `string` | - | 提示文字 |
| modelValue | `FileItem[]` | `[]` | 已上传文件列表 |
| minImageWidth | `number` | `0` | 最小图片宽度 |
| minImageHeight | `number` | `0` | 最小图片高度 |

## 使用示例

```vue
<FileUpload
  v-model="form.files"
  :upload-fn="uploadFile"
  accept=".jpg,.jpeg,.png,.pdf"
  :limit="5"
  :max-size="10"
  list-type="text"
  tip="支持 JPG、PNG、PDF，单个文件不超过 10MB"
/>
```

```ts
import type { FileItem } from '@/components/file-upload/type'

async function uploadFile(file: File, onProgress?: (percent: number) => void): Promise<FileItem> {
  const data = new FormData()
  data.append('file', file)
  const response = await request.post('/file/upload', data, {
    onUploadProgress(event) {
      if (event.total) onProgress?.(event.loaded / event.total * 100)
    }
  })
  return response.data
}
```

不调用 `onProgress` 时进度条不显示，不影响上传本身。

## 事件
`update:modelValue`、`change`、`success`、`error`、`preview`、`remove`、`exceed`。

`v-model` 只同步已上传成功且有 `id` 和 `url` 的文件。`v-model`、`preview` 和 `remove` 使用上传接口返回或回显时传入的文件 `id`。

## 暴露方法
通过组件 ref 调用 `submit()` 手动上传，或 `clear()` 清空列表。

## 类型
本组件使用本目录 `type.ts` 中的 `FileItem`，不依赖工程级公共类型文件。
