<script lang="ts" setup>
import { computed, ref } from 'vue'

/**
 * 详情区块外壳（对齐原型 waybill-detail.html `.sec-title`）。
 *
 * 白卡：圆角 10px、`margin 10px 12px`、`padding 2px 16px 8px`；
 * 标题行高 52px、17px/600、左侧 4×16 蓝竖条、右距 10px。
 */
interface Props {
  title?: string
  collapsible?: boolean
  defaultExpanded?: boolean
  showMore?: boolean
  moreText?: string
  transparent?: boolean
  customClass?: string
}

const props = withDefaults(defineProps<Props>(), {
  title: '',
  collapsible: false,
  defaultExpanded: true,
  showMore: false,
  moreText: '查看更多',
  transparent: false,
  customClass: '',
})

const emit = defineEmits<{
  (e: 'toggle', expanded: boolean): void
  (e: 'more'): void
}>()

const expanded = ref(props.defaultExpanded)
const showBody = computed(() => !props.collapsible || expanded.value)

function onHeadClick() {
  if (!props.collapsible)
    return
  expanded.value = !expanded.value
  emit('toggle', expanded.value)
}
</script>

<template>
  <view class="detail-section" :class="[transparent ? 'is-transparent' : '', customClass]">
    <view class="detail-section__head" @click="onHeadClick">
      <view class="detail-section__title-wrap">
        <text class="detail-section__title">
          {{ title }}
        </text>
        <wd-icon
          v-if="collapsible"
          :name="expanded ? 'arrow-up' : 'arrow-down'"
          size="12px"
          custom-class="detail-section__arrow"
        />
      </view>
      <view class="detail-section__right">
        <slot name="right" />
        <text v-if="showMore" class="detail-section__more" @click.stop="emit('more')">
          {{ moreText }}
        </text>
      </view>
    </view>

    <view v-if="showBody" class="detail-section__body">
      <slot />
    </view>

    <view v-if="$slots.footer" class="detail-section__footer">
      <slot name="footer" />
    </view>
  </view>
</template>

<style scoped>
.detail-section {
  margin: 10px 12px;
  padding: 2px 16px 8px;
  background: #fff;
  border-radius: 10px;
}

.detail-section.is-transparent {
  margin: 0;
  padding: 0;
  background: transparent;
  border-radius: 0;
}

.detail-section__head {
  display: flex;
  align-items: center;
  justify-content: space-between;
  min-height: 52px;
}

.detail-section__title-wrap {
  display: flex;
  align-items: center;
  gap: 10px;
  min-width: 0;
}

/* 原型：4×16 蓝竖条、圆角 2、右距 10 */
.detail-section__title-wrap::before {
  content: '';
  flex-shrink: 0;
  width: 4px;
  height: 16px;
  background: #2d7aff;
  border-radius: 2px;
}

.detail-section.is-transparent .detail-section__title-wrap::before {
  display: none;
}

.detail-section__title {
  font-size: 17px;
  font-weight: 600;
  color: #222;
}

.detail-section__arrow {
  color: #bbb;
}

.detail-section__right {
  display: flex;
  align-items: center;
  gap: 8px;
}

.detail-section__more {
  font-size: 14px;
  color: #2d7aff;
}

.detail-section__body {
  padding-bottom: 4px;
}

.detail-section__footer {
  padding: 10px 0;
  border-top: 1px solid #f0f0f0;
}

.dark .detail-section {
  background: var(--wot-dark-background2, #1a1a1a);
}

.dark .detail-section__title {
  color: rgba(255, 255, 255, 0.9);
}

.dark .detail-section__more {
  color: #6ba4ff;
}

.dark .detail-section__footer {
  border-top-color: rgba(255, 255, 255, 0.08);
}
</style>
