## VoucherUpload

凭证/图片上传（对齐原型 `waybill-loadunload-edit.html`，接口按 c5 契约）。

- **84×84 瓦块 + gap 12**：已传瓦块显示图片，右上删除角标 18×18（偏移 -7px）
- 未满上限时追加「添加块」：底 `#f4f5f7`、1px `#ededf0`、`+` 号 28px
- 每组最多 6 张（默认值），标题 16px/700，必填红星 `#f5222d`
- 上传走 `uni.uploadFile`（`UPLOAD_ACTION` = `POST /common/file/upload` + `buildUploadHeader()`），
  表单字段按 c5 只发 `folder`（目录编码 1~20）与 `fileName`，不再发 `folderType/fileType`
- 响应经 `resolveUploadFile()` 归一为 `FileVO`：只认 `fileKey`，`fileUrl` 仅用于预览；
  预览地址经 `previewUrl()` 换 `/common/file/url?fileKey=`，不把 fileKey 直接塞进 `<image>`
- 每张图片有独立状态（上传中/成功/失败），失败保留可重试，v-model 只暴露成功项

### 基础用法

```vue
<!-- 运单装卸货凭证：上传目录 waybill -->
<voucher-upload v-model="form.attachment" label="凭证" :required="true" :max="6" />

<!-- 费用凭证：换上传目录 -->
<voucher-upload
  v-model="files"
  label="费用附件"
  :required="true"
  :max="10"
  :folder-type="UPLOAD_FOLDER.EXPENSE"
/>
```

### Props

| 参数 | 类型 | 默认值 | 说明 |
| --- | --- | --- | --- |
| modelValue | FileVO[] | [] | `{ fileKey, fileName?, fileUrl? }`，只含上传成功项 |
| label | string | '' | 组标题（凭证 / 人车合影 / 磅单 / 附件） |
| required | boolean | false | 显示必填红星（校验由页面负责） |
| max | number | 6 | 最多张数 |
| readOnly | boolean | false | 只读：不显示添加块与删除角标 |
| disabled | boolean | false | 提交/截单期间整体禁用（视觉 + 禁止选图） |
| hideHead | boolean | false | 隐藏表头与外层卡片留白，用于嵌进表单行 |
| tip | string | '' | 标题下方提示文案 |
| folderType | string | `UPLOAD_FOLDER.WAYBILL` | 上传目录语义名，映射为 c5 的 folder 编码 |
| scene | string | '' | 兼容旧用法，等价于 `folderType` |
| customClass | string | '' | 根节点附加类名 |

### Events

| 名称 | 说明 |
| --- | --- |
| update:modelValue | 成功图片列表变化 |
| change | 同上，便于外部监听 |
| state-change | `{ uploading, failed, success, total }`，供页面做提交门禁 |

### Expose

| 方法/属性 | 说明 |
| --- | --- |
| retryAll() | 重试全部失败项 |
| counts | 当前 `{ uploading, failed, success }` |

### 说明

- 选择图片用 `uni.chooseImage`（相册 + 相机，压缩图）；上传并发 2，单文件自动重试 2 次（500/1500ms），仍失败则标红可手动重试。
- **回传的是完整 `FileVO[]`，页面不要在这里拆字符串**：c5 装卸货新增/修改接口要「英文逗号分隔的 fileKey 字符串」，
  转换统一放在 `api/business/adapters.joinFileKeys / toFileList`。
- 点击瓦块调用 `uni.previewImage` 预览整组图片；删除上传中的瓦片会 abort 请求。
- 校验（如「请上传凭证」）由页面在提交前统一处理，组件只负责选图、上传、预览与删除。
