# AdminLayout 管理端布局容器

管理端的整体布局骨架，由左侧导航、顶部栏、面包屑、内容区与底部版权五个部分组成。

## 特性
- **五区骨架**：侧栏、顶栏、面包屑、内容区、页脚。
- **菜单数据内置**：默认取用户状态仓库中按当前用户授权返回的菜单树。
- **路由高亮同步**：当前激活的菜单跟随路由变化。
- **页面缓存**：内容区支持配合标签页状态仓库缓存已打开的页面。
- **配色可调**：通过 CSS 变量统一控制侧栏、顶栏与内容区的配色。

## Props
| 参数 | 说明 | 类型 | 默认值 |
| --- | --- | --- | --- |
| menus | 菜单树数据，为空时取用户状态仓库中的菜单 | Menu[] | [] |
| collapsed | 侧边菜单是否折叠（支持 v-model） | boolean | false |
| showBreadcrumb | 是否显示面包屑 | boolean | true |
| showFooter | 是否显示底部版权 | boolean | true |
| showLogout | 是否显示退出登录入口 | boolean | true |
| menuWidth | 侧边菜单展开时的宽度（像素） | number | 220 |
| headerHeight | 顶部栏高度（像素） | number | 60 |

## Events
| 事件 | 说明 | 参数 |
| --- | --- | --- |
| update:collapsed | 侧边菜单折叠状态变化 | boolean |
| search | 顶部栏全局搜索 | string |
| logout | 退出登录 | - |
| user-info | 点击用户信息 | - |
| setting | 点击网站设置 | - |
| help | 点击帮助文档 | - |
| notice-more | 查看更多通知 | - |

## Slots
| 插槽 | 说明 |
| --- | --- |
| default | 主内容区 |
| footer | 底部版权内容 |

## 使用示例
```vue
<template>
  <AdminLayout v-model:collapsed="collapsed" @search="handleSearch">
    <router-view v-slot="{ Component }">
      <KeepAlive :include="keepAliveNames">
        <component :is="Component" />
      </KeepAlive>
    </router-view>
  </AdminLayout>
</template>

<script setup lang="ts">
import { ref } from 'vue'
import { storeToRefs } from 'pinia'
import AdminLayout from '@/components/layout/AdminLayout.vue'
import { useTabStore } from '@/stores/tab'

const collapsed = ref(false)
const tabStore = useTabStore()
const { keepAliveNames } = storeToRefs(tabStore)
</script>
```

## 样式变量
| 变量 | 说明 | 默认值 |
| --- | --- | --- |
| --layout-sidebar-bg | 侧栏背景色 | #2b3448 |
| --layout-sidebar-text | 侧栏文字颜色 | rgba(255,255,255,.75) |
| --layout-sidebar-active-bg | 侧栏选中项背景色 | #409eff |
| --layout-header-bg | 顶栏背景色 | #ffffff |
| --layout-header-text | 顶栏图标文字颜色 | #606266 |
| --layout-content-bg | 内容区背景色 | #f0f2f5 |
