<template>
  <el-card shadow="never" class="feature-card">
    <template #header>
      <div class="card-header">
        <div class="header-left">
          <span v-if="titleIcon" class="title-icon">
            <el-icon :size="14"><component :is="titleIcon" /></el-icon>
          </span>
          <span class="header-title">{{ title }}</span>
        </div>
        <el-button v-if="showTitleAction" type="primary" link :icon="Setting" @click="emit('manage')">
          管理快捷入口
        </el-button>
      </div>
    </template>
    <div class="feature-grid" :style="{ gridTemplateColumns: `repeat(${columns}, 1fr)` }">
      <div
        class="feature-item animate-on-load"
        :class="{ 'feature-item--circle': shape === 'circle' }"
        v-for="(link, index) in items"
        :key="link.name"
        :style="{ animationDelay: `${delayOffset + index * delayStep}ms` }"
        @click="emit('select', link)"
      >
        <div class="feature-icon" :style="{ backgroundColor: link.bgColor }">
          <el-icon :size="shape === 'circle' ? 24 : 22" color="#fff">
            <component :is="link.icon" />
          </el-icon>
        </div>
        <span class="feature-name">{{ link.name }}</span>
        <span v-if="showDesc" class="feature-desc">{{ link.desc }}</span>
      </div>
    </div>
  </el-card>
</template>

<script setup lang="ts">
import { Setting } from '@element-plus/icons-vue'
import type { FeatureItem, FeatureShape } from '@/components/dashboard/type'

/**
 * 常用功能入口网格组件
 */
interface Props {
  /** 功能项列表 */
  items: FeatureItem[]
  /** 初始动画延迟(ms) */
  delayOffset?: number
  /** 每一项的延迟步长(ms) */
  delayStep?: number
  /** 网格列数，默认 4 保持历史布局 */
  columns?: number
  /** 图标形状，默认 square 保持历史样式 */
  shape?: FeatureShape
  /** 是否显示功能描述，默认显示 */
  showDesc?: boolean
  /** 卡片标题，默认「常用功能」 */
  title?: string
  /** 标题前的方形图标，不传则不显示 */
  titleIcon?: any
  /** 是否显示标题右侧的「管理快捷入口」按钮，默认显示 */
  showTitleAction?: boolean
}

withDefaults(defineProps<Props>(), {
  delayOffset: 100,
  delayStep: 30,
  columns: 4,
  shape: 'square',
  showDesc: true,
  title: '常用功能',
  showTitleAction: true
})

/**
 * 组件事件
 */
const emit = defineEmits<{
  /** 点击某个快捷入口 */
  (event: 'select', item: FeatureItem): void
  /** 点击「管理快捷入口」 */
  (event: 'manage'): void
}>()
</script>

<style scoped>
.feature-card {
  border: none;
  border-radius: 12px;
  margin-bottom: 12px;
}

.card-header {
  display: flex;
  justify-content: space-between;
  align-items: center;
}

.header-left {
  display: flex;
  align-items: center;
  gap: 8px;
}

.title-icon {
  width: 22px;
  height: 22px;
  border-radius: 6px;
  background-color: #409eff;
  color: #ffffff;
  display: flex;
  align-items: center;
  justify-content: center;
  flex-shrink: 0;
}

.header-title {
  font-size: 16px;
  font-weight: 700;
  color: var(--title-color, #2c3e50);
}

.feature-grid {
  display: grid;
  grid-template-columns: repeat(4, 1fr);
  gap: 16px;
}

.feature-item {
  display: flex;
  flex-direction: column;
  align-items: center;
  text-align: center;
  padding: 16px;
  border-radius: 10px;
  transition: all 0.3s;
  border: 1px solid transparent;
  cursor: pointer;
}

.feature-item:hover {
  background-color: #fff;
  box-shadow: 0 8px 20px rgba(0, 0, 0, 0.08);
  border-color: #e4e7ed;
  transform: translateY(-5px);
}

.animate-on-load {
  opacity: 0;
  animation: fadeInUp 0.4s ease-out forwards;
}

@keyframes fadeInUp {
  from {
    opacity: 0;
    transform: translateY(10px);
  }
  to {
    opacity: 1;
    transform: translateY(0);
  }
}

.feature-icon {
  width: 44px;
  height: 44px;
  border-radius: 10px;
  display: flex;
  align-items: center;
  justify-content: center;
  margin-bottom: 12px;
}

.feature-item--circle .feature-icon {
  width: 48px;
  height: 48px;
  border-radius: 50%;
}

.feature-name {
  font-size: 14px;
  font-weight: 600;
  color: var(--title-color, #2c3e50);
  margin-bottom: 4px;
}

.feature-desc {
  font-size: 12px;
  color: #909399;
}
</style>
