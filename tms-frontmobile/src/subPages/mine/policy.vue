<script setup lang="ts">
import { onLoad } from '@dcloudio/uni-app'
import PolicyReader from '@/components/PolicyReader.vue'

definePage({ name: 'policy', style: { navigationBarTitleText: '用户协议', navigationBarBackgroundColor: '#2d7aff', navigationBarTextStyle: 'white' } })
const reader = ref<InstanceType<typeof PolicyReader>>()
const kind = ref<'privacy' | 'agreement'>('agreement')
onLoad((params) => {
  kind.value = params?.kind === 'privacy' ? 'privacy' : 'agreement'
  uni.setNavigationBarTitle({ title: kind.value === 'privacy' ? '隐私条款' : '用户协议' })
})
onMounted(() => reader.value?.open(kind.value))
</script>

<template>
  <PolicyReader ref="reader" menu page />
</template>
