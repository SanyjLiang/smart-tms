<template>
  <div class="page-tabs">
    <!-- 标签列表 -->
    <div class="tabs-scroll">
      <div class="tabs-list">
        <!-- 首页标签 -->
        <div
          class="tab-item"
          :class="{ 'is-active': activeIndex === indexPath }"
          @click="handleActivate(indexPath)"
        >
          <el-icon class="tab-icon"><HomeFilled /></el-icon>
          <span class="tab-title">首页</span>
        </div>
        <!-- 已打开的业务页面标签 -->
        <div
          v-for="tab in tabs"
          :key="tab.path"
          class="tab-item"
          :class="{ 'is-active': activeIndex === tab.path }"
          @click="handleActivate(tab.path)"
        >
          <span class="tab-title">{{ tab.label }}</span>
          <el-icon class="tab-close" @click.stop="handleClose(tab.path)"><Close /></el-icon>
        </div>
      </div>
    </div>
    <!-- 标签操作菜单 -->
    <el-dropdown trigger="click" @command="handleCommand">
      <el-button class="tabs-more" link>
        <el-icon :size="16"><MoreFilled /></el-icon>
      </el-button>
      <template #dropdown>
        <el-dropdown-menu>
          <el-dropdown-item command="all" :disabled="tabs.length === 0">关闭所有标签页</el-dropdown-item>
          <el-dropdown-item command="left" :disabled="!canCloseLeft">关闭当前标签页左边</el-dropdown-item>
          <el-dropdown-item command="right" :disabled="!canCloseRight">关闭当前标签页右边</el-dropdown-item>
        </el-dropdown-menu>
      </template>
    </el-dropdown>
  </div>
</template>

<script setup lang="ts">
import { computed } from 'vue'
import { useRouter } from 'vue-router'
import { storeToRefs } from 'pinia'
import { Close, HomeFilled, MoreFilled } from '@element-plus/icons-vue'
import { useTabStore } from '@/stores/tab'

/**
 * 页面标签栏
 * 负责已打开页面的切换与关闭，标签数据统一由标签页状态仓库维护
 */
const router = useRouter()
const tabStore = useTabStore()
const { tabs, activeIndex, indexPath } = storeToRefs(tabStore)

/** 当前激活标签在标签数组中的下标，未打开时为 -1 */
const currentIndex = computed(() => tabs.value.findIndex((item) => item.path === activeIndex.value))

/** 是否可以关闭当前标签左边的标签 */
const canCloseLeft = computed(() => currentIndex.value > 0)

/** 是否可以关闭当前标签右边的标签 */
const canCloseRight = computed(() => {
  if (currentIndex.value === -1) return tabs.value.length > 0
  return currentIndex.value < tabs.value.length - 1
})

/**
 * 激活指定标签并跳转路由
 * @param path 标签对应的路由地址
 */
function handleActivate(path: string) {
  if (path === activeIndex.value) return
  tabStore.setActiveIndex(path)
  router.push({ path })
}

/**
 * 关闭指定标签
 * @param path 标签对应的路由地址
 */
function handleClose(path: string) {
  const index = tabs.value.findIndex((item) => item.path === path)
  if (index === -1) return
  // 关闭的是当前激活标签，需要把激活态落到左邻标签
  const wasActive = path === activeIndex.value
  tabStore.remTab(path)
  if (!wasActive) return
  const next = tabs.value[index - 1]
  const nextPath = next ? next.path : indexPath.value
  tabStore.setActiveIndex(nextPath)
  router.push({ path: nextPath })
}

/**
 * 标签页批量操作
 * @param command 操作标识：all 关闭全部 / left 关闭左边 / right 关闭右边
 */
function handleCommand(command: string | number | object) {
  if (command === 'all') {
    tabStore.reset()
    router.push({ path: indexPath.value })
  } else if (command === 'left') {
    tabStore.remBeforeTab(activeIndex.value)
  } else if (command === 'right') {
    tabStore.remAfterTab(activeIndex.value)
  }
}
</script>

<style scoped>
.page-tabs {
  display: flex;
  align-items: center;
  gap: 4px;
  height: 100%;
  min-width: 0;
}

.tabs-scroll {
  flex: 1;
  min-width: 0;
  overflow-x: auto;
  overflow-y: hidden;
  scrollbar-width: none;
}

.tabs-scroll::-webkit-scrollbar {
  display: none;
}

.tabs-list {
  display: flex;
  align-items: center;
  gap: 2px;
  height: 100%;
  padding: 0 4px;
}

.tab-item {
  display: flex;
  align-items: center;
  gap: 4px;
  height: 34px;
  padding: 0 10px;
  border-radius: 6px 6px 0 0;
  font-size: 13px;
  color: var(--layout-tab-text, #606266);
  white-space: nowrap;
  cursor: pointer;
  transition:
    background-color 0.2s,
    color 0.2s;
}

.tab-item:hover {
  background-color: var(--layout-tab-hover, #f5f7fa);
}

.tab-item.is-active {
  background-color: var(--layout-tab-active-bg, #ecf5ff);
  color: var(--layout-tab-active-text, #409eff);
  font-weight: 600;
}

.tab-icon {
  font-size: 14px;
}

.tab-close {
  font-size: 12px;
  border-radius: 50%;
  padding: 2px;
  opacity: 0.55;
}

.tab-close:hover {
  background-color: rgba(0, 0, 0, 0.12);
  opacity: 1;
}

.tabs-more {
  padding: 0 6px;
  color: var(--layout-tab-text, #606266);
}
</style>
