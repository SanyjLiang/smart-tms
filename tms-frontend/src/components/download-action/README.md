# DownloadAction

## 组件说明
通用附件下载按钮，接收文件对象并触发浏览器下载。适用于证件、合同、订单附件等已有文件地址的下载入口。

## Props
| 参数 | 类型 | 默认值 | 说明 |
|---|---|---|---|
| file | `DownloadFile` | - | 文件对象 |
| type | Element Plus 按钮类型 | `primary` | 按钮类型 |
| link | `boolean` | `true` | 是否显示文字链接按钮 |

## 使用示例
```vue
<DownloadAction :file="contractFile">下载合同</DownloadAction>
```

文件对象至少包含 `name` 和 `url`，类型定义在本目录 `type.ts`。

## 事件
`success`：触发下载动作后返回文件对象。

## 注意事项
跨域文件下载行为受浏览器和服务器响应头影响。需要强制下载时，建议后端设置 `Content-Disposition: attachment`。
