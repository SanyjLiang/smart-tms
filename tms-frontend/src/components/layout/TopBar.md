# TopBar 顶部栏

管理端顶部栏，左侧为折叠按钮、首页入口与页面标签，右侧为全局搜索、通知、设置与用户操作。

## 特性
- **折叠控制**：折叠按钮切换侧边菜单状态，通过 `v-model:collapsed` 双向绑定。
- **页面标签**：默认在标签区域渲染 `PageTabs`，也可通过 `tabs` 插槽替换。
- **全局搜索**：回车触发 `search` 事件。
- **通知角标**：内嵌 `HeaderNotice`，未读数量来自通知状态仓库。
- **登出清理**：退出登录时先清理本地的用户数据与标签页数据，再走认证中心登出，
  保证无论跳转是否成功都不会残留上一次的登录信息。

## Props
| 参数 | 说明 | 类型 | 默认值 |
| --- | --- | --- | --- |
| collapsed | 侧边菜单是否折叠（支持 v-model） | boolean | false |
| showLogout | 是否显示退出登录入口 | boolean | true |

## Events
| 事件 | 说明 | 参数 |
| --- | --- | --- |
| update:collapsed | 折叠状态变化 | boolean |
| search | 全局搜索 | string |
| logout | 退出登录 | - |
| user-info | 点击用户信息 | - |
| setting | 点击网站设置 | - |
| help | 点击帮助文档 | - |
| notice-more | 查看更多通知 | - |

## Slots
| 插槽 | 说明 |
| --- | --- |
| tabs | 替换默认的页面标签区域 |

## 使用示例
```vue
<template>
  <TopBar v-model:collapsed="collapsed" @search="handleSearch" @logout="handleLogout" />
</template>
```
