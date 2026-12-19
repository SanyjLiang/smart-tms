<script lang="ts" setup>
import type { Choice } from '@/api/business/orders'

const props = defineProps<{
  label: string
  selected?: string
  query: (keyword: string) => Promise<Choice[]>
}>()
const emit = defineEmits<{ select: [option: Choice] }>()

const visible = ref(false)
const keyword = ref('')
const options = ref<Choice[]>([])
const loading = ref(false)
const error = ref('')
let version = 0

async function search() {
  const request = ++version
  loading.value = true
  error.value = ''
  try {
    const result = await props.query(keyword.value.trim())
    if (request === version)
      options.value = result
  }
  catch (err) {
    if (request === version) {
      options.value = []
      error.value = err instanceof Error ? err.message : '查询失败'
    }
  }
  finally {
    if (request === version)
      loading.value = false
  }
}

function open() {
  keyword.value = ''
  visible.value = true
  void search()
}

function select(option: Choice) {
  emit('select', option)
  visible.value = false
}
</script>

<template>
  <wd-cell :title="label" :value="selected || '请选择'" is-link @click="open" />
  <wd-popup v-model="visible" position="bottom" :z-index="110" safe-area-inset-bottom>
    <view class="m-3">
      <view class="mb-3 text-base font-bold">
        {{ label }}
      </view>
      <mobile-search-bar v-model="keyword" :placeholder="`搜索${label}`" @search="search" />
      <scroll-view scroll-y style="height: 45vh">
        <view v-if="loading" class="p-4">
          <wd-loading />
        </view>
        <view v-else-if="error" class="p-4" @click="search">
          {{ error }}，点击重试
        </view>
        <view v-else-if="!options.length" class="p-4">
          暂无匹配结果
        </view>
        <wd-cell v-for="item in options" v-else :key="item.value" :title="item.label" clickable @click="select(item)" />
      </scroll-view>
    </view>
  </wd-popup>
</template>
