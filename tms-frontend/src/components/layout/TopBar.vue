<template>
  <header class="top-bar">
    <!-- 左侧：折叠按钮、首页、页面标签 -->
    <div class="top-left">
      <el-button class="top-bar-btn" link @click="emit('update:collapsed', !collapsed)">
        <el-icon :size="18"><Fold v-if="!collapsed" /><Expand v-else /></el-icon>
      </el-button>
      <el-button class="top-bar-btn" link @click="handleHome">
        <el-icon :size="18"><HomeFilled /></el-icon>
      </el-button>
      <div class="top-tabs">
        <slot name="tabs">
          <PageTabs />
        </slot>
      </div>
    </div>
    <!-- 右侧：搜索、通知、设置、用户 -->
    <div class="top-right">
      <el-input
        v-model="keyword"
        class="top-search"
        placeholder="请输入"
        clearable
        :prefix-icon="Search"
        @keyup.enter="handleSearch"
      />
      <HeaderNotice
        :notices="notices"
        :unread="unreadCount"
        :loading="noticeLoading"
        @read="handleNoticeRead"
        @read-all="handleNoticeReadAll"
        @more="handleNoticeMore"
      />
      <el-dropdown trigger="click" @command="handleCommand">
        <el-button class="top-bar-btn" link>
          <el-icon :size="18"><Setting /></el-icon>
        </el-button>
        <template #dropdown>
          <el-dropdown-menu>
            <el-dropdown-item command="setting">
              <el-icon :size="15"><Setting /></el-icon>网站设置
            </el-dropdown-item>
            <el-dropdown-item v-if="showLogout" command="logout">
              <el-icon :size="15"><SwitchButton /></el-icon>退出登录
            </el-dropdown-item>
          </el-dropdown-menu>
        </template>
      </el-dropdown>
      <el-dropdown trigger="click" @command="handleCommand">
        <span class="user-area">
          <el-avatar :size="26" :src="user?.avatar" />
          <span class="user-name">{{ userName }}</span>
          <el-icon :size="12"><CaretBottom /></el-icon>
        </span>
        <template #dropdown>
          <el-dropdown-menu>
            <el-dropdown-item command="user-info">
              <el-icon :size="15"><User /></el-icon>用户信息
            </el-dropdown-item>
            <el-dropdown-item v-if="showLogout" command="logout">
              <el-icon :size="15"><SwitchButton /></el-icon>退出登录
            </el-dropdown-item>
          </el-dropdown-menu>
        </template>
      </el-dropdown>
      <el-button class="help-btn" link @click="emit('help')">
        <el-icon :size="16"><QuestionFilled /></el-icon>
        <span class="help-text">帮助文档</span>
      </el-button>
    </div>
  </header>
</template>

<script setup lang="ts">
import { ElMessage } from 'element-plus'
import { computed, ref } from 'vue'
import { useRouter } from 'vue-router'
import { storeToRefs } from 'pinia'
import {
  CaretBottom,
  Expand,
  Fold,
  HomeFilled,
  QuestionFilled,
  Search,
  Setting,
  SwitchButton,
  User
} from '@element-plus/icons-vue'
import { useUserStore } from '@/stores/user'
import { useNoticeStore } from '@/stores/notice'
import { useTabStore } from '@/stores/tab'
import { useAuthManager } from '@/plugins/auth-manager'
import HeaderNotice from '@/components/layout/HeaderNotice.vue'
import PageTabs from '@/components/layout/PageTabs.vue'

/**
 * 管理端顶部栏
 * 左侧为折叠按钮、首页入口与页面标签，右侧为全局搜索、通知、设置与用户操作
 */
interface Props {
  /** 侧边菜单是否折叠 */
  collapsed?: boolean
  showLogout?: boolean
}

withDefaults(defineProps<Props>(), {
  collapsed: false,
  showLogout: true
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
const userStore = useUserStore()
const noticeStore = useNoticeStore()
const tabStore = useTabStore()
const { user } = storeToRefs(userStore)
const { notices, unreadCount, loading: noticeLoading } = storeToRefs(noticeStore)

/** 全局搜索关键词 */
const keyword = ref('')

/** 顶栏展示的用户名（优先取用户姓名 actualName） */
const userName = computed(() => user.value?.actualName || user.value?.username || '游客')

/**
 * 跳转首页
 */
function handleHome() {
  router.push({ path: tabStore.indexPath })
}

/**
 * 执行全局搜索
 */
function handleSearch() {
  emit('search', keyword.value.trim())
}

/**
 * 标记单条通知为已读
 * @param id 通知唯一标识
 */
function handleNoticeRead(id: string) {
  void noticeStore.markRead(id).catch(() => ElMessage.error('标记已读失败'))
}

/**
 * 标记全部通知为已读
 */
function handleNoticeReadAll() {
  void noticeStore.markAllRead().catch(() => ElMessage.error('标记全部已读失败'))
}

/**
 * 查看更多通知
 */
function handleNoticeMore() {
  emit('notice-more')
}

/**
 * 下拉菜单命令处理
 * @param command 命令标识
 */
function handleCommand(command: string | number | object) {
  if (command === 'logout') {
    handleLogout()
  } else if (command === 'user-info') {
    emit('user-info')
  } else if (command === 'setting') {
    emit('setting')
  }
}

/**
 * 退出登录
 * 先通知后端登出并清理本地的用户数据与标签页数据，再走认证中心登出，
 * 保证无论跳转是否成功都不会残留上一次的登录信息与标签页
 */
function handleLogout() {
  // 账号登录（j1 /login/logout）：后端失效令牌 + 本地清理，失败不影响后续跳转
  userStore.logout()
  tabStore.reset()
  useAuthManager()
    .logout()
    .catch((err) => {
      // 跳转失败时兜底跳转到登录页
      if (err.message.includes('Failed to fetch')) {
        router.push({ name: 'Login' })
      }
    })
  emit('logout')
}
</script>

<style scoped>
.top-bar {
  display: flex;
  align-items: center;
  justify-content: space-between;
  height: 100%;
  padding: 0 12px 0 4px;
  background-color: var(--layout-header-bg, #ffffff);
  border-bottom: 1px solid var(--el-border-color-lighter, #ebeef5);
}

.top-left {
  display: flex;
  align-items: center;
  gap: 4px;
  flex: 1;
  min-width: 0;
  height: 100%;
}

.top-tabs {
  flex: 1;
  min-width: 0;
  height: 100%;
  margin-left: 4px;
}

.top-right {
  display: flex;
  align-items: center;
  gap: 12px;
  flex-shrink: 0;
}

.top-bar-btn {
  padding: 6px;
  color: var(--layout-header-text, #606266);
}

.top-bar-btn:hover {
  color: var(--layout-header-active, #409eff);
}

.top-search {
  width: 220px;
}

.user-area {
  display: flex;
  align-items: center;
  gap: 6px;
  cursor: pointer;
  outline: none;
  color: var(--layout-header-text, #606266);
}

.user-name {
  font-size: 14px;
}

.help-btn {
  display: flex;
  align-items: center;
  gap: 4px;
  color: var(--layout-header-text, #606266);
}

.help-text {
  font-size: 14px;
}
</style>
