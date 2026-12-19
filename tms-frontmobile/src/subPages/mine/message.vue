<script setup lang="ts">
import type { FlowTodo } from '@/api/business/types'
import { onShow } from '@dcloudio/uni-app'
import { fetchFlowTodos } from '@/api/business/approval'
import { auditStatusMeta } from '@/api/business/dict'

definePage({ name: 'message', style: { navigationBarTitleText: '消息通知', navigationBarBackgroundColor: '#2d7aff', navigationBarTextStyle: 'white' } })
const router = useRouter()
const { isStaff } = useRole()
const messages = ref<FlowTodo[]>([])
const loading = ref(false)
const error = ref('')
async function reload() {
  if (!isStaff.value || loading.value)
    return
  loading.value = true
  error.value = ''
  try {
    messages.value = await fetchFlowTodos({ scope: 'all' })
  }
  catch (e) {
    error.value = e instanceof Error ? e.message : '消息加载失败'
  }
  finally { loading.value = false }
}
onShow(reload)
</script>

<template>
  <view v-if="error" class="state" @click="reload">
    {{ error }} · 点击重试
  </view>
  <view v-else-if="loading || !messages.length" class="state">
    {{ loading ? '正在加载…' : '暂无消息' }}
  </view>
  <view v-for="item in messages" :key="item.rowKey" class="message" @click="router.push({ name: 'approval-list' })">
    <view class="meta">
      审批通知 <text>{{ item.createTime }}</text>
    </view>
    <view class="subject">
      {{ item.flowTypeName }} · {{ auditStatusMeta(item.auditStatus).label }}
    </view>
    <view>{{ item.applyUserName || '发起人' }} 发起了{{ item.flowTypeName }} {{ item.waybillNumber || item.businessCode }}</view>
  </view>
</template>

<style scoped>
.message{margin:12px;background:white;border-radius:10px;padding:16px;font-size:14px;line-height:1.7;color:#646a73}
.meta{display:flex;justify-content:space-between;color:#8a8f99;font-size:12px}
.subject{font-weight:600;font-size:16px;margin:10px 0 4px;color:#222}
.state{text-align:center;margin-top:30vh;color:#8a8f99}
</style>
