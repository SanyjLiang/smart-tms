## PrivacyPopup

微信小程序隐私授权弹窗组件。

用于响应 `wx.onNeedPrivacyAuthorization` 事件，弹出隐私协议提示，并通过 `open-type="agreePrivacyAuthorization"` 触发微信侧授权流程。

### 基础用法

建议全局挂载一次（例如放在布局/根组件里），无需手动控制显示，组件会自行监听并弹出。

```vue
<privacy-popup />
```

### 自定义文案

```vue
<privacy-popup
  title="用户隐私保护提示"
  desc="感谢您使用本应用，您使用本应用的服务之前请仔细阅读并同意"
  protocol="《用户隐私保护指引》"
  sub-desc="当您点击同意并开始使用产品服务时，即表示你已理解并同意该条款内容。"
/>
```

### Props

| 参数 | 类型 | 默认值 | 说明 |
| --- | --- | --- | --- |
| title | string | '用户隐私保护提示' | 弹窗标题 |
| desc | string | '感谢您使用本应用，您使用本应用的服务之前请仔细阅读并同意' | 协议前置描述 |
| subDesc | string | '。当您点击同意并开始时用产品服务时，即表示你已理解并同意该条款内容，该条款将对您产生法律约束力。如您拒绝，将无法使用相应服务。' | 协议后置补充描述 |
| protocol | string | '《用户隐私保护指引》' | 协议名称文本（可点击打开） |

### Events

| 事件名 | 说明 |
| --- | --- |
| agree | 用户同意隐私协议并完成授权 |
| disagree | 用户拒绝隐私协议 |

### 行为说明

- 组件会在 `onBeforeMount` 注册 `wx.onNeedPrivacyAuthorization` 监听，并收集回调 `resolve`。
- 点击“同意”会对所有收集到的 `resolve` 逐个回传 `{ event: 'agree', buttonId: 'agree-btn' }`，并触发 `agree` 事件。
- 点击“拒绝”会对所有收集到的 `resolve` 回传 `{ event: 'disagree' }`，并触发 `disagree` 事件。
- 点击协议名称会调用 `wx.openPrivacyContract({})` 打开微信隐私协议页面。

### 注意事项

- 该组件仅适用于微信小程序环境；如果运行环境不存在 `wx`，需要在业务侧自行控制是否渲染本组件。

