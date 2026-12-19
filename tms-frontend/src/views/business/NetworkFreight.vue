<template>
  <section class="network-freight" :aria-label="title">
    <header class="network-freight__toolbar">
      <h2>{{ title }}</h2>
      <template v-if="url">
        <el-button @click="frameKey++">刷新</el-button>
        <el-link :href="url" target="_blank" rel="noopener noreferrer" type="primary"
          >在新窗口打开</el-link
        >
      </template>
    </header>
    <iframe v-if="url" :key="frameKey" :src="url" :title="title" referrerpolicy="no-referrer" />
    <el-empty v-else description="网货平台地址未配置，请联系管理员。" />
  </section>
</template>

<script setup lang="ts">
import { computed, ref } from 'vue'
import { useRoute } from 'vue-router'
import { BUSINESS_PATHS } from '@/config/business'

const route = useRoute()
const frameKey = ref(0)
const isOrder = computed(() => route.path === BUSINESS_PATHS.networkFreightOrders)
const title = computed(() => (isOrder.value ? '网货订单管理' : '网货运单管理'))
const url = computed(() => {
  const configured = isOrder.value
    ? import.meta.env.VITE_NETWORK_FREIGHT_ORDER_URL
    : import.meta.env.VITE_NETWORK_FREIGHT_WAYBILL_URL
  try {
    const target = new URL(configured)
    if (!['https:', 'http:'].includes(target.protocol) || target.username || target.password)
      return ''
    const portalPaths: string[] = [
      BUSINESS_PATHS.networkFreightOrders,
      BUSINESS_PATHS.networkFreightWaybills
    ]
    if (
      target.origin === window.location.origin &&
      portalPaths.includes(target.pathname.replace(/\/$/, ''))
    )
      return ''
    return target.href
  } catch {
    return ''
  }
})
</script>

<style scoped>
.network-freight {
  min-height: 65vh;
  display: flex;
  flex-direction: column;
  gap: 12px;
}
.network-freight__toolbar {
  display: flex;
  align-items: center;
  gap: 12px;
}
.network-freight__toolbar h2 {
  margin: 0 auto 0 0;
  font-size: 18px;
}
iframe {
  width: 100%;
  min-height: 65vh;
  border: 1px solid var(--el-border-color-light);
}
</style>
