<script lang="ts" setup>
import type { MobileNotice } from '@/api/mobile/notices'
import { fetchNotice } from '@/api/mobile/notices'

definePage({ name: 'notice-detail', style: { navigationBarTitleText: '通知公告', navigationBarBackgroundColor: '#2d7aff', navigationBarTextStyle: 'white' } })

const id = ref('')
const detail = ref<MobileNotice>()
const loading = ref(false)
const error = ref('')

async function load() {
  loading.value = true
  error.value = ''
  try {
    if (!id.value)
      throw new Error('缺少公告编号')
    detail.value = await fetchNotice(id.value)
  }
  catch (err) {
    error.value = err instanceof Error ? err.message : '公告加载失败'
  }
  finally {
    loading.value = false
  }
}

onLoad((query) => {
  id.value = String(query?.id ?? '')
  void load()
})

function copyAttachment(url: string) {
  uni.setClipboardData({ data: url })
}
</script>

<template>
  <view class="notice">
    <wd-loading v-if="loading" />
    <wd-button v-else-if="error" plain @click="load">
      {{ error }}，重试
    </wd-button>
    <template v-else-if="detail">
      <view class="card">
        <view class="title">
          {{ detail.title }}
        </view>
        <view class="meta">
          发布时间：{{ detail.publishTime || '--' }}
        </view>
        <view class="meta">
          发布人：{{ detail.publisher || '--' }}
        </view>
      </view>
      <view class="card">
        <view class="label">
          内容：
        </view>
        <rich-text v-if="detail.contentHtml" :nodes="detail.contentHtml" />
        <view v-else class="whitespace-pre-wrap">
          {{ detail.contentText || detail.content?.join('\n') || '暂无正文' }}
        </view>
      </view>
      <detail-section v-if="detail.attachments?.length" title="附件">
        <wd-cell v-for="(url, index) in detail.attachments" :key="url" :title="`附件 ${index + 1}`" value="复制链接" clickable @click="copyAttachment(url)" />
      </detail-section>
    </template>
  </view>
</template>

<style scoped>
.notice {background:#f5f6f8;min-height:100vh;padding-top:1px;overflow-wrap:anywhere}
.card {background:#fff;border-radius:10px;margin:12px 12px 0;padding:18px 16px;font-size:15px;color:#333;line-height:1.8}
.title {font-size:17px;font-weight:700;color:#222;line-height:1.5}
.meta {margin-top:14px}
.label {font-size:16px;font-weight:700;color:#222;margin-bottom:10px}
</style>
