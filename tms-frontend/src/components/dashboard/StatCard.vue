<template>
  <el-card
    shadow="hover"
    class="stat-card animate-on-load"
    :class="[`stat-card--${variant}`, { 'stat-card--gradient': isGradient }]"
    :style="cardStyle"
    :body-style="bodyStyle"
  >
    <div class="stat-card-body">
      <div class="stat-icon-wrapper" :style="iconStyle">
        <el-icon :size="isGradient ? 46 : 24"><component :is="icon" /></el-icon>
      </div>
      <div class="stat-main">
        <div class="stat-label">{{ label }}</div>
        <div class="stat-count">{{ formattedValue }}{{ unit }}</div>
      </div>
    </div>
    <div class="stat-footer" v-if="!isGradient">
      <span :class="['trend-tag', trendType]">
        {{ trendValue }}
        <el-icon>
          <CaretTop v-if="trendType === 'up'" />
          <CaretBottom v-else />
        </el-icon>
      </span>
      <span class="footer-desc">较昨日同期</span>
    </div>
  </el-card>
</template>

<script setup lang="ts">
import { computed } from 'vue'
import { CaretTop, CaretBottom } from '@element-plus/icons-vue'
import type { StatCardVariant, TrendType } from '@/components/dashboard/type'

/**
 * 核心指标统计卡片组件
 */
interface Props {
  /** 指标名称 */
  label: string
  /** 目标值（保留用于上层数据语义/可能的后续计算） */
  value: number
  /** 动画展示值（从 0 增长到 value） */
  displayValue: number
  /** 单位（如 %） */
  unit?: string
  /** 趋势文案（如 12%） */
  trendValue: string
  /** 趋势类型 */
  trendType: TrendType
  /** Element Plus 图标组件 */
  icon: any
  /** 图标/主色 */
  color: string
  /** 图标背景色 */
  bgColor: string
  /** 入场动画延迟(ms) */
  delay?: number
  /** 卡片外观样式，默认 default 保持原有白底外观 */
  variant?: StatCardVariant
  /** 数值精度，不传时沿用历史规则（系统负载保留 1 位，其余取整） */
  precision?: number
}

const props = withDefaults(defineProps<Props>(), {
  unit: '',
  delay: 0,
  variant: 'default'
})

/** 是否为渐变样式 */
const isGradient = computed(() => props.variant === 'gradient')

/** 卡片外层样式 */
const cardStyle = computed(() => {
  if (!isGradient.value) return {}
  return {
    backgroundImage: `linear-gradient(135deg, ${props.color} 0%, ${darken(props.color, 18)} 100%)`
  }
})

/** 卡片内容区内边距 */
const bodyStyle = computed(() => ({
  padding: isGradient.value ? '18px 20px' : '20px'
}))

/** 图标容器样式 */
const iconStyle = computed(() => {
  if (isGradient.value) return { color: '#ffffff' }
  return { color: props.color, backgroundColor: props.bgColor }
})

/**
 * 计算数值的展示文本
 */
const formattedValue = computed(() => {
  // 未显式指定精度时沿用历史规则
  const precision = props.precision ?? (props.label === '系统负载' ? 1 : 0)
  if (precision > 0) return props.displayValue.toFixed(precision)
  return Math.floor(props.displayValue).toLocaleString()
})

/**
 * 把十六进制颜色按百分比调暗
 * @param hex 十六进制颜色，如 #409EFF
 * @param percent 调暗百分比（0-100）
 * @returns 调暗后的十六进制颜色
 */
function darken(hex: string, percent: number): string {
  const value = hex.replace('#', '')
  if (value.length !== 6) return hex
  const num = parseInt(value, 16)
  const factor = 1 - percent / 100
  const r = Math.round(((num >> 16) & 0xff) * factor)
  const g = Math.round(((num >> 8) & 0xff) * factor)
  const b = Math.round((num & 0xff) * factor)
  return `#${((r << 16) | (g << 8) | b).toString(16).padStart(6, '0')}`
}
</script>

<style scoped>
.stat-card {
  border: none;
  border-radius: 12px;
  transition: transform 0.3s ease;
}

.stat-card:hover {
  box-shadow: 0 8px 24px rgba(0, 0, 0, 0.1);
}

.animate-on-load {
  opacity: 0;
  animation: fadeIn 0.6s ease forwards;
}

@keyframes fadeIn {
  from {
    opacity: 0;
  }
  to {
    opacity: 1;
  }
}

.stat-card-body {
  display: flex;
  align-items: center;
  gap: 16px;
  margin-bottom: 12px;
}

.stat-icon-wrapper {
  width: 48px;
  height: 48px;
  border-radius: 10px;
  display: flex;
  justify-content: center;
  align-items: center;
  flex-shrink: 0;
}

.stat-label {
  font-size: 14px;
  color: var(--desc-color, #606266);
  margin-bottom: 4px;
}

.stat-count {
  font-size: 20px;
  font-weight: 800;
  color: var(--title-color, #2c3e50);
}

.stat-footer {
  display: flex;
  align-items: center;
  gap: 8px;
  font-size: 12px;
}

.trend-tag {
  display: flex;
  align-items: center;
  gap: 2px;
  font-weight: 600;
}

.trend-tag.up {
  color: #67c23a;
}
.trend-tag.down {
  color: #f56c6c;
}

.footer-desc {
  color: #909399;
}

/* 渐变样式（原型图 01 的数字概览） */
.stat-card--gradient {
  border-radius: 8px;
}

.stat-card--gradient .stat-card-body {
  margin-bottom: 0;
  justify-content: space-between;
}

.stat-card--gradient .stat-icon-wrapper {
  width: auto;
  height: auto;
  border-radius: 0;
  order: 2;
}

.stat-card--gradient .stat-main {
  order: 1;
}

.stat-card--gradient .stat-label {
  color: rgba(255, 255, 255, 0.88);
  font-size: 15px;
  margin-bottom: 6px;
}

.stat-card--gradient .stat-count {
  color: #ffffff;
  font-size: 32px;
  line-height: 1.1;
}
</style>
