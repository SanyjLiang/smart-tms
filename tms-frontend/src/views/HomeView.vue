<template>
  <AdminLayout v-model:collapsed="collapsed" @search="handleSearch" @help="router.push(helpReaderPath)"
    @notice-more="router.push('/business/oa/message')">
    <!-- 二级路由出口，配合 KeepAlive 缓存已打开的页面 -->
    <router-view v-slot="{ Component, route }">
      <!-- 共用实体列表切换模块时重新初始化筛选条件并查询数据 -->
      <KeepAlive :include="keepAliveNames">
        <component :is="Component" :key="route.meta.entity ? route.path : undefined" />
      </KeepAlive>
    </router-view>
  </AdminLayout>
  <AiChatWidget
    v-model:current-agent="currentAgent"
    :agents="aiAgents"
    :agents-loading="aiAgentsLoading"
    :agents-error="aiAgentsError"
    :request="requestAi"
    :initial-messages="aiInitialMessages"
    @open="handleAiChatOpen"
    @retry-load-agents="handleRetryLoadAgents"
  />
</template>

<script setup lang="ts">
import { useRouter } from 'vue-router'
import { helpReaderPath } from './enterprise/routes'
import { onMounted, onUnmounted, ref } from 'vue'
import { storeToRefs } from 'pinia'
import { ElMessage } from 'element-plus'
import { useTabStore } from '@/stores/tab'
import { useNoticeStore } from '@/stores/notice'
import { useAiChatStore } from '@/stores/ai-chat'
import type { ChatImage, ChatMessage } from '@/components/ai-chat/type'
import AdminLayout from '@/components/layout/AdminLayout.vue'
import AiChatWidget from '@/components/ai-chat/AiChatWidget.vue'

/** 侧边菜单折叠状态 */
const collapsed = ref(false)
const router = useRouter()

// 标签页状态：需要缓存的路由组件名称
const tabStore = useTabStore()
const { keepAliveNames } = storeToRefs(tabStore)

// 通知数据：进入管理端时按需加载一次
const noticeStore = useNoticeStore()

// AI 对话：统一由 Pinia 管理智能体列表、当前选中智能体，以及请求实现
const aiChatStore = useAiChatStore()
const {
  currentAgent,
  agents: aiAgents,
  agentsLoading: aiAgentsLoading,
  agentsLoadError: aiAgentsError,
  initialMessages: aiInitialMessages
} = storeToRefs(aiChatStore)

onMounted(() => {
  // 加载通知与公告数据
  noticeStore.loadNotices()
})
onUnmounted(() => noticeStore.reset())

/**
 * 顶部栏全局搜索
 * @param keyword 搜索关键词
 */
function handleSearch(keyword: string) {
  if (!keyword) return
  ElMessage.info(`全局搜索「${keyword}」功能待接入`)
}

// AI 对话：按组件签名转发到 store
const handleAiChatOpen = () => aiChatStore.loadAgents()
const handleRetryLoadAgents = () => aiChatStore.loadAgents(true)
// 对话请求：按组件签名转发到 store
const requestAi = (text: string, history: ChatMessage[], images?: ChatImage[]) =>
  aiChatStore.requestAi(text, history, images)
</script>
