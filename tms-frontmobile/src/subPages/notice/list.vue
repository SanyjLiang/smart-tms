<script lang="ts" setup>
import type { MobileNotice } from '@/api/mobile/notices'
import { fetchNotices } from '@/api/mobile/notices'

definePage({ name: 'notice-list', style: { navigationStyle: 'custom', navigationBarTitleText: '通知公告', enablePullDownRefresh: true } })

const router = useRouter()
const keyword = ref('')
const { rows, count, loading, state, error, search, retry } = useMobileListPage<MobileNotice>({
  fetcher: query => fetchNotices(query, keyword.value.trim()),
  keyOf: row => row.noticeId,
  pullDownRefresh: true,
})
</script>

<template>
  <mobile-list-page :count="count" :loading="loading" :state="state" :error="error" empty-tip="暂无通知公告" @retry="retry">
    <template #header>
      <mobile-search-bar v-model="keyword" variant="navbar" back placeholder="搜索标题" @search="search" />
    </template>
    <record-card
      v-for="item in rows"
      :key="item.noticeId"
      :title="item.title"
      :fields="[{ label: '发布时间', value: item.publishTime }]"
      :status="item.noticeTypeName ? { label: item.noticeTypeName, color: 'primary' } : undefined"
      clickable
      @click="router.push({ name: 'notice-detail', params: { id: item.noticeId } })"
    />
  </mobile-list-page>
</template>
