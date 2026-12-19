<!-- src/components/MobileListPage.vue -->
<script lang="ts" setup>
import type { LoadMoreState } from '@/composables/useMobileListPage'

const props = withDefaults(defineProps<{
  count: number
  loading?: boolean
  state?: LoadMoreState
  error?: string
  emptyTip?: string
  emptyDesc?: string
  emptyIcon?: string
  emptyImage?: string
  emptyActionText?: string
  fab?: boolean
  fabBottom?: string
  skeletonCount?: number
  /** 触底加载文案：加载中 / 没有更多 / 失败重试（透传给 wd-loadmore） */
  loadingText?: string
  finishedText?: string
  errorText?: string
}>(), {
  loading: false,
  state: undefined,
  error: '',
  emptyTip: '暂无数据',
  emptyDesc: '',
  emptyIcon: 'empty',
  emptyImage: '',
  emptyActionText: '',
  fab: false,
  fabBottom: 'calc(env(safe-area-inset-bottom) + 24px)',
  skeletonCount: 3,
  loadingText: '加载中...',
  finishedText: '没有更多了',
  errorText: '加载失败，点击重试',
})

const emit = defineEmits<{
  (e: 'retry'): void
  (e: 'empty-action'): void
  (e: 'fab'): void
}>()

/**
 * 批注：三个分支互斥且以「没有数据」为前提。
 * 已有数据时即使刷新失败也保留列表（错误只体现在 loadmore 上），
 * 否则用户滑到第 3 页失败一次，整屏数据会消失。
 */
const showSkeleton = computed(() => props.loading && props.count === 0)
const showError = computed(() => !props.loading && props.count === 0 && !!props.error)
const showEmpty = computed(() => !props.loading && props.count === 0 && !props.error)
</script>

<script lang="ts">
export default {
  options: { addGlobalClass: true, virtualHost: true, styleIsolation: 'shared' },
}
</script>

<template>
  <view class="mobile-list" :class="{ 'mobile-list--fab': fab }">
    <!-- 批注：header 放在状态判断之外，搜索/筛选项在加载中也要可见可操作 -->
    <slot name="header" />

    <view v-if="showSkeleton" class="mobile-list__skeleton">
      <view v-for="n in skeletonCount" :key="n" class="skeleton-card">
        <view class="skeleton-card__bar skeleton-card__bar--title" />
        <view class="skeleton-card__bar" />
        <view class="skeleton-card__bar skeleton-card__bar--short" />
      </view>
    </view>

    <!-- 批注：错误态单独用 error 插槽。以前复用 empty 插槽，页面一旦自定义空态，
         首屏失败就没有「重新加载」按钮了（列表页踩过）。 -->
    <template v-else-if="showError">
      <slot name="error">
        <mobile-empty
          icon="info-circle"
          tip="加载失败"
          :description="error"
          action-text="重新加载"
          @action="emit('retry')"
        />
      </slot>
    </template>

    <template v-else-if="showEmpty">
      <slot name="empty">
        <mobile-empty
          :icon="emptyIcon"
          :image="emptyImage"
          :tip="emptyTip"
          :description="emptyDesc"
          :action-text="emptyActionText"
          @action="emit('empty-action')"
        />
      </slot>
    </template>

    <template v-else>
      <slot />

      <!-- 批注：wd-loadmore 的 state 只接受 loading/error/finished；
           为空时组件不渲染任何内容，正好对应「还有下一页但没在加载」 -->
      <wd-loadmore
        :state="state"
        :loading-text="loadingText"
        :finished-text="finishedText"
        :error-text="errorText"
        @reload="emit('retry')"
      />
    </template>

    <slot name="footer" />

    <!-- 批注：FAB 用 fixed 定位，页签页必须传 fabBottom=66px 避开 50px 的底部导航 -->
    <view
      v-if="fab"
      class="mobile-list__fab"
      :style="{ bottom: fabBottom }"
      @click="emit('fab')"
    >
      新建
    </view>
  </view>
</template>

<style scoped>
.mobile-list { padding-top: var(--status-bar-height, 0px); }

/* 批注：给 FAB 预留 76px，避免遮住最后一张卡片的操作区 */
.mobile-list--fab { padding-bottom: 76px; }

.mobile-list__skeleton { padding: 6px 12px; }

.skeleton-card {
  padding: 16px 14px;
  margin-bottom: 10px;
  background: rgba(255, 255, 255, 0.9);
  border-radius: 14px;
}

.dark .skeleton-card { background: rgba(255, 255, 255, 0.06); }

.skeleton-card__bar {
  height: 12px;
  margin-bottom: 10px;
  background: var(--wot-border-light);
  border-radius: 6px;
  animation: skeleton-breath 1.4s ease-in-out infinite;
}

.dark .skeleton-card__bar { background: rgba(255, 255, 255, 0.12); }

.skeleton-card__bar--title {
  width: 46%;
  height: 16px;
}

.skeleton-card__bar--short { width: 62%; margin-bottom: 0; }

@keyframes skeleton-breath {
  0%, 100% { opacity: 1; }
  50% { opacity: 0.45; }
}

.mobile-list__fab {
  position: fixed;
  right: 18px;
  z-index: 9;
  display: flex;
  align-items: center;
  justify-content: center;
  width: 52px;
  height: 52px;
  color: #fff;
  background: #2d7aff;
  font-size: 14px;
  border-radius: 50%;
  box-shadow: 0 12px 24px rgba(37, 99, 235, 0.34);
}

.mobile-list__fab:active { transform: scale(0.94); }
</style>
