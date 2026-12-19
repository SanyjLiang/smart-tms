# SidebarMenuItem 菜单条目渲染器

侧边菜单的**内部组件**，负责渲染单个菜单节点，由 `SidebarMenu` 内部使用，一般不需要直接引用。

## 渲染规则
- 节点存在 `children` 时渲染为 `el-sub-menu`（可展开的子菜单），并递归渲染子节点。
- 节点不存在 `children` 时渲染为 `el-menu-item`（叶子菜单项）。

## Props
| 参数 | 说明 | 类型 | 默认值 |
| --- | --- | --- | --- |
| menu | 当前菜单节点 | Menu | - |

## 图标处理
菜单图标统一经 `resolveMenuIcon` 解析，把后端返回的图标名翻译为 Element Plus 图标组件，
未收录的图标名回退到默认图标。

## 路由地址约定
叶子菜单的索引取 `menu.href`；未配置 `href` 时使用 `NO_ROUTE_PREFIX` 前缀占位，
表示该菜单不可跳转，选中时不会触发路由变化。
