# RichTextEditor

## 组件说明
基于 WangEditor 5 封装的 Vue 3 富文本编辑器，支持双向绑定、内容回显、基础/简洁工具栏和只读状态。

## 安装依赖
```bash
npm install @wangeditor/editor @wangeditor/editor-for-vue
```

## Props
| 参数 | 类型 | 默认值 | 说明 |
|---|---|---|---|
| modelValue | `string` | `''` | HTML 内容 |
| height | `string` | `300px` | 编辑区高度 |
| placeholder | `string` | `请输入内容...` | 占位文字 |
| disabled | `boolean` | `false` | 只读状态 |
| mode | `'default' \| 'simple'` | `default` | 工具栏模式 |

## 使用示例
```vue
<RichTextEditor v-model="noticeContent" height="360px" placeholder="请输入公告内容" />
```

## 事件
`update:modelValue`、`change`，均返回 HTML 字符串。

## 安全说明
富文本 HTML 提交和展示前应由服务端或可信的 HTML 清洗库执行白名单过滤。不要直接信任用户输入的 HTML。
