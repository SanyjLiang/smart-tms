# LoginHead 登录头部组件

## 概述

LoginHead 是登录/注册等认证相关页面的头部组件，提供：

- 渐变背景 + 轻量动效（入场、扫光、粒子）
- 品牌徽章（星球 + 卫星绕行 + 拖尾）
- 可选返回按钮
- 标题 + 可选副标题

## 基础用法

```vue
<template>
  <login-head title="欢迎登录" :show-back="false" />
</template>
```

## 带副标题

```vue
<template>
  <login-head
    title="欢迎登录-零壹xxx用户端"
    subtitle="手机号验证码登录 · 支持 OAuth2 授权"
    :show-back="false"
  />
</template>
```

## API

### Props

| 参数 | 类型 | 默认值 | 说明 |
| --- | --- | --- | --- |
| title | string | `请输入标题` | 主标题文本 |
| subtitle | string | `''` | 副标题文本，不传/为空则不渲染 |
| showBack | boolean | `true` | 是否显示返回按钮（点击执行 `uni.navigateBack()`） |

## 注意事项

- 组件使用了 `setTimeout` 触发入场动画（延迟 100ms）。
- 返回按钮仅在 `showBack` 为 `true` 时显示；在登录页一般设置为 `false`。
