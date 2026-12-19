<!-- src/components/MobileSearchBar.vue -->
<script lang="ts">
export default {
  options: { addGlobalClass: true, virtualHost: true, styleIsolation: 'shared' },
}
</script>

<script lang="ts" setup>
const props = withDefaults(defineProps<{
  modelValue?: string
  placeholder?: string
  debounce?: number
  showFilter?: boolean
  filterText?: string
  /**
   * 展示形态：
   * - card：内容区灰底搜索框（默认，团队列表页通用）
   * - navbar：原型蓝色导航条（白底 32px 搜索框 + 28px 图标筛选按钮）
   */
  back?: boolean
  variant?: 'card' | 'navbar'
}>(), {
  modelValue: '',
  placeholder: '请输入关键词',
  debounce: 300,
  showFilter: false,
  filterText: '筛选',
  variant: 'card',
})

const emit = defineEmits<{
  (e: 'update:modelValue', value: string): void
  (e: 'search', value: string): void
  (e: 'filter'): void
}>()

const keyword = ref(props.modelValue)

// 批注：父组件重置条件（如「重置」按钮）时同步本地输入框。
watch(() => props.modelValue, (value) => {
  if (value !== keyword.value)
    keyword.value = value ?? ''
})

// 批注：输入即查需要防抖，否则每敲一个字都会打一次分页接口。
const emitDebounced = useDebounceFn((value: string) => {
  emit('search', value)
}, props.debounce)

function handleInput(value: string) {
  keyword.value = value
  emit('update:modelValue', value)
  emitDebounced(value)
}

// 批注：wd-search 的 search/change 事件载荷是对象 { value }，不是字符串（见组件 types）。
function handleConfirm(payload: { value: string }) {
  emit('search', payload?.value ?? keyword.value)
}

function handleClear() {
  keyword.value = ''
  emit('update:modelValue', '')
  emit('search', '')
}

/** 原生 input（navbar 形态）：uni-app 的 input 事件载荷是 { detail: { value } } */
function handleNativeInput(event: { detail: { value: string } }) {
  handleInput(event?.detail?.value ?? '')
}

function handleNativeConfirm(event: { detail: { value: string } }) {
  emit('search', event?.detail?.value ?? keyword.value)
}
function goBack() {
  if (getCurrentPages().length > 1)
    uni.navigateBack()
  else
    uni.switchTab({ url: '/pages/home/index' })
}
</script>

<template>
  <!-- 批注：原型运单/选择页顶部是蓝色导航条 + 白色搜索框，和内容区灰底搜索框是两种形态 -->
  <view v-if="variant === 'navbar'" class="m-search m-search--navbar">
    <view v-if="back" class="m-search__navbtn" @click="goBack">
      <view class="i-carbon:chevron-left m-search__navbtn-icon" />
    </view>
    <view class="m-search__box">
      <view class="i-carbon:search m-search__box-icon" />
      <input
        class="m-search__input"
        :value="keyword"
        :placeholder="placeholder"
        placeholder-style="color: #bbbbbb"
        confirm-type="search"
        @input="handleNativeInput"
        @confirm="handleNativeConfirm"
      >
    </view>
    <view
      v-if="showFilter"
      class="m-search__navbtn"
      @click="emit('filter')"
    >
      <view class="i-carbon:filter m-search__navbtn-icon" />
    </view>
  </view>

  <view v-else class="m-search">
    <view class="m-search__field">
      <wd-search
        :model-value="keyword"
        :placeholder="placeholder"
        :hide-cancel="true"
        variant="filled"
        @update:model-value="handleInput"
        @search="handleConfirm"
        @clear="handleClear"
      />
    </view>
    <view
      v-if="showFilter"
      class="m-search__filter"
      @click="emit('filter')"
    >
      <view class="i-carbon:filter m-search__filter-icon" />
      <text class="m-search__filter-text">
        {{ filterText }}
      </text>
    </view>
  </view>
</template>

<style scoped>
.m-search {
  display: flex;
  gap: 10px;
  align-items: center;
  padding: 4px 12px 8px;
}

.m-search__field { flex: 1; min-width: 0; }

.m-search__filter {
  display: flex;
  flex-shrink: 0;
  gap: 4px;
  align-items: center;
  height: 36px;
  padding: 0 12px;
  font-size: 13px;
  color: var(--wot-text-secondary);
  background: var(--wot-border-light);
  border-radius: 10px;
}

.dark .m-search__filter {
  color: rgba(255, 255, 255, 0.68);
  background: rgba(255, 255, 255, 0.08);
}

.m-search__filter-icon { font-size: 15px; }

/* ===== navbar 形态：原型 driver/waybill/waybill.html 顶部导航条 ===== */
.m-search--navbar {
  gap: 8px;
  height: 46px;
  padding: 0 10px;
  background: #2d7aff;
}

.m-search__box {
  display: flex;
  flex: 1;
  gap: 6px;
  align-items: center;
  min-width: 0;
  height: 32px;
  padding: 0 8px;
  background: #fff;
  border-radius: 4px;
}

.m-search__box-icon {
  flex-shrink: 0;
  font-size: 16px;
  color: #bbbbbb;
}

.m-search__input {
  flex: 1;
  min-width: 0;
  height: 32px;
  font-size: 13px;
  line-height: 32px;
  color: #1f2329;
  background: transparent;
}

.m-search__navbtn {
  display: flex;
  flex-shrink: 0;
  align-items: center;
  justify-content: center;
  width: 28px;
  height: 28px;
  color: #fff;
}

.m-search__navbtn-icon { font-size: 22px; }
</style>
