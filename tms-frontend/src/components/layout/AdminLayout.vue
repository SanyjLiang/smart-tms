<template>
  <div class="admin-layout" :style="layoutStyle">
    <!-- 左侧导航 -->
    <aside class="layout-sidebar" :class="{ 'is-collapsed': collapsed }">
      <!-- 品牌区 -->
      <div class="sidebar-brand">
        <img v-show="!collapsed" class="brand-logo" src="/logo.jpg" :title="appName" />
        <span v-show="!collapsed" class="brand-name">{{ appName }}</span>
        <span v-show="collapsed" class="brand-name">{{ appName.charAt(0) }}</span>
      </div>
      <!-- 菜单区 -->
      <div class="sidebar-body">
        <SidebarMenu
          :menus="menuData"
          :active-path="activePath"
          :collapsed="collapsed"
          @select="handleSelect"
        />
      </div>
    </aside>
    <!-- 右侧主体 -->
    <div class="layout-main">
      <!-- 顶部栏 -->
      <div class="layout-header">
        <TopBar
          v-model:collapsed="collapsed"
          :show-logout="showLogout"
          @search="(keyword) => emit('search', keyword)"
          @logout="emit('logout')"
          @user-info="emit('user-info')"
          @setting="emit('setting')"
          @help="emit('help')"
          @notice-more="emit('notice-more')"
        />
      </div>
      <!-- 内容区 -->
      <div class="layout-content">
        <Breadcrumb v-if="showBreadcrumb" class="layout-breadcrumb-wrap" :menus="menuData" />
        <el-scrollbar class="content-scroll">
          <div class="content-inner">
            <slot />
          </div>
        </el-scrollbar>
      </div>
      <!-- 底部版权 -->
      <footer v-if="showFooter" class="layout-footer">
        <slot name="footer">{{ appName }} @copyright {{ copyrightYears }}</slot>
      </footer>
    </div>
  </div>
</template>

<script setup lang="ts">
import { computed, ref, watch } from 'vue'
import { ElMessage } from 'element-plus'
import { useRoute, useRouter } from 'vue-router'
import { storeToRefs } from 'pinia'
import type { Menu } from '@/apis/login/type'
import { useUserStore } from '@/stores/user'
import { goBusinessTarget } from '@/utils/navigation'
import SidebarMenu from '@/components/layout/SidebarMenu.vue'
import TopBar from '@/components/layout/TopBar.vue'
import Breadcrumb from '@/components/layout/Breadcrumb.vue'

/**
 * 管理端布局容器
 * 由左侧导航、顶部栏、面包屑、内容区与底部版权组成
 */
interface Props {
  /** 菜单树数据，为空时取用户状态仓库中的菜单 */
  menus?: Menu[]
  /** 侧边菜单是否折叠 */
  collapsed?: boolean
  /** 是否显示面包屑 */
  showBreadcrumb?: boolean
  /** 是否显示底部版权 */
  showFooter?: boolean
  /** 是否显示退出登录入口 */
  showLogout?: boolean
  /** 侧边菜单展开时的宽度（像素） */
  menuWidth?: number
  /** 顶部栏高度（像素） */
  headerHeight?: number
}

const props = withDefaults(defineProps<Props>(), {
  menus: () => [],
  collapsed: false,
  showBreadcrumb: true,
  showFooter: true,
  showLogout: true,
  menuWidth: 220,
  headerHeight: 60
})

/**
 * 组件事件
 */
const emit = defineEmits<{
  /** 切换侧边菜单折叠状态 */
  (event: 'update:collapsed', value: boolean): void
  /** 全局搜索 */
  (event: 'search', keyword: string): void
  /** 退出登录 */
  (event: 'logout'): void
  /** 用户信息 */
  (event: 'user-info'): void
  /** 网站设置 */
  (event: 'setting'): void
  /** 帮助文档 */
  (event: 'help'): void
  /** 查看更多通知 */
  (event: 'notice-more'): void
}>()

const router = useRouter()
const route = useRoute()
const userStore = useUserStore()
// 必须使用 storeToRefs 取菜单，保持菜单数据替换后的响应性
const { menus: storeMenus } = storeToRefs(userStore)

/** 侧边菜单折叠状态 */
const collapsed = ref(props.collapsed)

watch(
  () => props.collapsed,
  (value) => {
    collapsed.value = value
  }
)

watch(collapsed, (value) => {
  emit('update:collapsed', value)
})

/** 应用名称 */
const appName = import.meta.env.VITE_APP_TITLE || '零壹TMS'

/** 菜单数据，优先使用传入的菜单 */
const menuData = computed<Menu[]>(() => (props.menus.length > 0 ? props.menus : storeMenus.value))

/** 当前激活的路由地址 */
const activePath = computed(() => route.path)

/** 版权年份区间 */
const copyrightYears = computed(() => `2015-${new Date().getFullYear()}`)

/** 布局尺寸变量 */
const layoutStyle = computed(() => ({
  '--layout-sidebar-width': `${props.menuWidth}px`,
  '--layout-sidebar-collapsed-width': '64px',
  '--layout-header-height': `${props.headerHeight}px`
}))

/**
 * 菜单选中后跳转路由
 * @param path 菜单对应的路由地址
 */
async function handleSelect(path: string) {
  if (!(await goBusinessTarget(router, path))) {
    ElMessage.warning('该菜单尚未配置可访问的页面')
  }
}
</script>

<style scoped>
.admin-layout {
  --layout-sidebar-bg: #2b3448;
  --layout-sidebar-text: rgba(255, 255, 255, 0.75);
  --layout-sidebar-active-bg: #409eff;
  --layout-header-bg: #ffffff;
  --layout-header-text: #606266;
  --layout-header-active: #409eff;
  --layout-content-bg: #f0f2f5;

  display: flex;
  width: 100%;
  height: 100vh;
  overflow: hidden;
  background-color: var(--layout-content-bg);
}

/* 左侧导航 */
.layout-sidebar {
  width: var(--layout-sidebar-width);
  flex-shrink: 0;
  display: flex;
  flex-direction: column;
  background-color: var(--layout-sidebar-bg);
  transition: width 0.25s ease;
  overflow: hidden;
}

.layout-sidebar.is-collapsed {
  width: var(--layout-sidebar-collapsed-width);
}

.sidebar-brand {
  height: var(--layout-header-height);
  flex-shrink: 0;
  display: flex;
  align-items: center;
  gap: 8px;
  padding: 0 16px;
  color: #ffffff;
  border-bottom: 1px solid rgba(255, 255, 255, 0.08);
}

.brand-logo {
  width: 26px;
  height: 26px;
  border-radius: 6px;
  flex-shrink: 0;
}

.brand-name {
  font-size: 16px;
  font-weight: 700;
  white-space: nowrap;
}

.sidebar-body {
  flex: 1;
  min-height: 0;
  padding: 6px 0;
}

/* 右侧主体 */
.layout-main {
  flex: 1;
  min-width: 0;
  display: flex;
  flex-direction: column;
}

.layout-header {
  height: var(--layout-header-height);
  flex-shrink: 0;
  background-color: var(--layout-header-bg);
}

.layout-content {
  flex: 1;
  min-width: 0;
  min-height: 0;
  display: flex;
  flex-direction: column;
  padding: 0 12px;
}

.layout-breadcrumb-wrap {
  flex-shrink: 0;
}

.content-scroll {
  flex: 1;
  min-width: 0;
  min-height: 0;
}

.content-inner {
  min-width: 0;
  padding: 0 0 12px;
}

/* 底部版权 */
.layout-footer {
  flex-shrink: 0;
  height: 40px;
  display: flex;
  align-items: center;
  justify-content: center;
  font-size: 13px;
  color: #909399;
  background-color: var(--layout-content-bg);
}

/* 侧边菜单样式 */
.sidebar-body :deep(.el-menu) {
  --el-menu-bg-color: transparent;
  --el-menu-text-color: var(--layout-sidebar-text);
  --el-menu-active-color: #ffffff;
  --el-menu-hover-bg-color: rgba(255, 255, 255, 0.08);
}

.sidebar-body :deep(.el-menu-item),
.sidebar-body :deep(.el-sub-menu__title) {
  height: 44px;
  line-height: 44px;
}

.sidebar-body :deep(.el-menu-item.is-active) {
  background-color: var(--layout-sidebar-active-bg);
  border-radius: 6px;
  margin: 0 8px;
  width: calc(100% - 16px);
}

.sidebar-body :deep(.el-menu-item.is-active .el-icon) {
  color: #ffffff;
}
</style>
