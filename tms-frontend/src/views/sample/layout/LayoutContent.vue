<template>
  <div v-if="route.path === '/overview'" class="layout-content-sample">
    <FeatureGrid
      title="示例快捷入口"
      :items="features"
      :columns="2"
      shape="circle"
      :show-title-action="false"
      @select="(item) => router.push(item.path)"
    />
    <div class="layout-content-sample__stats">
      <StatCard v-bind="stat" />
      <StatCard v-bind="stat" label="本周完成" :display-value="28" variant="gradient" />
    </div>
    <QrCodeCard title="二维码占位示例" :items="[{ label: '移动端' }, { label: '公众号' }]" />
  </div>
  <NoticeList
    v-else
    :title="String(route.meta.label || '')"
    :items="visibleNotices"
    :action-text="showEmpty ? '恢复数据' : '查看空态'"
    @more="showEmpty = !showEmpty"
    @item-click="(item) => (item.read = true)"
  />
</template>

<script setup lang="ts">
import { computed, ref, watch } from 'vue'
import { useRoute, useRouter } from 'vue-router'
import { Bell, Document, Tickets } from '@element-plus/icons-vue'
import FeatureGrid from '@/components/dashboard/FeatureGrid.vue'
import StatCard from '@/components/dashboard/StatCard.vue'
import NoticeList from '@/components/dashboard/NoticeList.vue'
import QrCodeCard from '@/components/dashboard/QrCodeCard.vue'
import type { FeatureItem, StatCardItem } from '@/components/dashboard/type'
import type { NoticeItem } from '@/types/Notice'

const route = useRoute()
const router = useRouter()
const showEmpty = ref(false)
const examples: Record<string, NoticeItem[]> = {
  '/todos': [{ id: 'todo', title: '检查附件归档', time: '今天', read: false }],
  '/announcements': [{ id: 'notice', title: '公共组件演示更新', time: '今天', read: false }]
}
const lists = ref(examples)
const visibleNotices = computed(() => (showEmpty.value ? [] : (lists.value[route.path] ?? [])))
watch(
  () => route.path,
  () => {
    showEmpty.value = false
  }
)

const features: FeatureItem[] = [
  { name: '待办示例', desc: '查看列表状态', icon: Document, bgColor: '#409eff', path: '/todos' },
  { name: '公告示例', desc: '查看未读标记', icon: Bell, bgColor: '#16a085', path: '/announcements' }
]
const stat: StatCardItem = {
  label: '示例任务',
  value: 36,
  displayValue: 36,
  unit: '项',
  trendValue: '12%',
  trendType: 'up',
  icon: Tickets,
  color: '#2979d4',
  bgColor: '#edf5ff'
}
</script>

<style scoped>
.layout-content-sample__stats {
  display: grid;
  grid-template-columns: repeat(2, minmax(0, 1fr));
  gap: 12px;
  margin-bottom: 12px;
}
</style>
