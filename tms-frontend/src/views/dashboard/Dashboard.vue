<template>
  <div class="dashboard">
    <el-row :gutter="12">
      <!-- 左侧主列 -->
      <el-col :md="16" class="main-col">
        <!-- 我的应用 -->
        <FeatureGrid
          class="block"
          :items="quickLinks"
          :columns="8"
          shape="circle"
          :show-desc="false"
          title="我的应用"
          :title-icon="Grid"
          :show-title-action="false"
          @select="handleQuickAction"
        />
        <!-- 数字概览 -->
        <el-card shadow="never" class="block section-card">
          <template #header>
            <div class="card-header">
              <div class="header-left">
                <span class="title-icon">
                  <el-icon :size="14"><TrendCharts /></el-icon>
                </span>
                <span class="header-title">数字概览</span>
              </div>
            </div>
          </template>
          <el-row :gutter="12">
            <el-col :span="6" v-for="item in statCards" :key="item.label">
              <StatCard v-bind="item" variant="gradient" />
            </el-col>
          </el-row>
        </el-card>
        <!-- 待办事项 与 证件过期分析 -->
        <el-row :gutter="12" class="bottom-row">
          <el-col :md="12" class="equal-col">
            <NoticeList
              class="block"
              title="待办事项"
              :items="todos"
              action-text="换一批"
              :title-icon="Checked"
              @more="handleRefreshTodos"
            />
          </el-col>
          <el-col :md="12" class="equal-col">
            <el-card shadow="never" class="block section-card">
              <template #header>
                <div class="card-header">
                  <div class="header-left">
                    <span class="title-icon">
                      <el-icon :size="14"><PieChart /></el-icon>
                    </span>
                    <span class="header-title">证件过期分析</span>
                  </div>
                </div>
              </template>
              <div ref="chartRef" class="chart-container"></div>
            </el-card>
          </el-col>
        </el-row>
      </el-col>
      <!-- 右侧栏 -->
      <el-col :md="8" class="side-col">
        <!-- 用户问候卡 -->
        <div class="greeting-card block">
          <div class="greeting-row">
            <el-avatar :size="52" :src="user?.avatar" class="greeting-avatar" />
            <div class="greeting-info">
              <div class="greeting-text">{{ greetingText }}，{{ userName }}</div>
              <div class="greeting-date">{{ dateText }} {{ weekText }} 农历{{ lunarText }}</div>
            </div>
            <div class="greeting-ip">IP：{{ hostText }}</div>
          </div>
        </div>
        <NoticeList
          class="block"
          title="公告"
          :items="announcements"
          :title-icon="Bell"
          @more="handleMoreAnnouncement"
        />
        <NoticeList
          class="block"
          title="通知"
          :items="notices"
          :title-icon="ChatDotRound"
          @more="handleMoreNotice"
        />
        <!-- 移动端与微信二维码 -->
        <QrCodeCard class="block qr-push" :items="qrCodes" :title-icon="Cellphone" />
      </el-col>
    </el-row>
  </div>
</template>

<script setup lang="ts">
import { computed, markRaw, nextTick, onMounted, onUnmounted, ref } from 'vue'
import { useRouter } from 'vue-router'
import { storeToRefs } from 'pinia'
import { ElMessage } from 'element-plus'
import {
  Bell,
  Cellphone,
  ChatDotRound,
  Checked,
  Document,
  Grid,
  PieChart,
  Tickets,
  TrendCharts,
  User,
  Van
} from '@element-plus/icons-vue'
// 引入 echarts 核心模块
import * as echarts from 'echarts/core'
// 引入饼图图表
import { PieChart as EChartsPieChart } from 'echarts/charts'
// 引入提示框与图例组件
import { TooltipComponent, LegendComponent } from 'echarts/components'
// 引入标签自动布局等特性
import { LabelLayout } from 'echarts/features'
// 引入 Canvas 渲染器
import { CanvasRenderer } from 'echarts/renderers'
import FeatureGrid from '@/components/dashboard/FeatureGrid.vue'
import StatCard from '@/components/dashboard/StatCard.vue'
import NoticeList from '@/components/dashboard/NoticeList.vue'
import QrCodeCard from '@/components/dashboard/QrCodeCard.vue'
import type { FeatureItem, QrCodeItem, StatCardItem } from '@/components/dashboard/type'
import { BUSINESS_ENTRIES } from '@/config/business'
import type { NoticeItem } from '@/types/Notice'
import { useUserStore } from '@/stores/user'
import { goBusinessTarget } from '@/utils/navigation'
import { useNoticeStore } from '@/stores/notice'

// 注册 echarts 组件
echarts.use([EChartsPieChart, TooltipComponent, LegendComponent, LabelLayout, CanvasRenderer])

const router = useRouter()
const userStore = useUserStore()
const noticeStore = useNoticeStore()
const { user } = storeToRefs(userStore)
const { notices, announcements } = storeToRefs(noticeStore)

/** 顶部展示的用户名（优先取用户姓名 actualName） */
const userName = computed(() => user.value?.actualName || user.value?.username || '游客')

/** 根据当前时间生成的问候语 */
const greetingText = computed(() => {
  const hour = new Date().getHours()
  if (hour < 5) return '凌晨好'
  if (hour < 11) return '早上好'
  if (hour < 13) return '中午好'
  if (hour < 18) return '下午好'
  return '晚上好'
})

/** 公历日期 */
const dateText = computed(() => {
  const now = new Date()
  const pad = (value: number) => String(value).padStart(2, '0')
  return `${now.getFullYear()}-${pad(now.getMonth() + 1)}-${pad(now.getDate())}`
})

/** 星期 */
const weekText = computed(
  () => new Intl.DateTimeFormat('zh-CN', { weekday: 'long' }).format(new Date())
)

/** 农历（浏览器原生支持中国农历，无需额外依赖） */
const lunarText = computed(() => {
  try {
    const text = new Intl.DateTimeFormat('zh-CN-u-ca-chinese', { dateStyle: 'full' }).format(
      new Date()
    )
    // 完整格式形如「2026丙午年十月初十星期三」，截取其中的农历部分
    const matched = text.match(/^\d{4}.*?年(.*?)星期/)
    return matched ? matched[1] : ''
  } catch {
    return ''
  }
})

/** 当前访问的主机名 */
const hostText = computed(() => window.location.hostname || '-')

/** 我的应用：常用业务入口（统一来自 src/config/business.ts，与侧栏菜单、路由保持同一套路径） */
const quickLinks: FeatureItem[] = BUSINESS_ENTRIES

/** 数字概览：核心业务指标 */
const statCards = ref<StatCardItem[]>([
  {
    label: '司机',
    value: 128,
    displayValue: 0,
    unit: '',
    trendValue: '0%',
    trendType: 'up',
    icon: markRaw(User),
    color: '#409eff',
    bgColor: '#ecf5ff'
  },
  {
    label: '车辆',
    value: 96,
    displayValue: 0,
    unit: '',
    trendValue: '0%',
    trendType: 'up',
    icon: markRaw(Van),
    color: '#52c41a',
    bgColor: '#f0f9eb'
  },
  {
    label: '订单',
    value: 42,
    displayValue: 0,
    unit: '',
    trendValue: '0%',
    trendType: 'up',
    icon: markRaw(Tickets),
    color: '#fa8c16',
    bgColor: '#fdf6ec'
  },
  {
    label: '运单',
    value: 37,
    displayValue: 0,
    unit: '',
    trendValue: '0%',
    trendType: 'up',
    icon: markRaw(Document),
    color: '#f5222d',
    bgColor: '#fef0f0'
  }
])

/** 待办事项 */
const todos = ref<NoticeItem[]>([])

/**
 * 移动端与微信二维码
 * 图片地址由后端或运营配置提供，当前留空展示占位框
 */
const qrCodes: QrCodeItem[] = [
  { label: '移动端', src: '' },
  { label: '微信号', src: '' }
]

/** 证件过期分析图表数据 */
const expiryData = [
  { name: '已到期', value: 0, itemStyle: { color: '#2f54eb' } },
  { name: '3天内到期', value: 0, itemStyle: { color: '#a0d911' } },
  { name: '7天内到期', value: 0, itemStyle: { color: '#faad14' } },
  { name: '15天内到期', value: 0, itemStyle: { color: '#f5222d' } },
  { name: '30天内到期', value: 0, itemStyle: { color: '#13c2c2' } },
  { name: '未到期', value: 128, itemStyle: { color: '#52c41a' } }
]

/** 图表容器 */
const chartRef = ref<HTMLElement | null>(null)
/** 图表实例 */
let chart: echarts.ECharts | null = null

/**
 * 以requestAnimationFrame驱动的数字增长动画
 * @param target 目标值
 * @param currentRef 需要被更新的引用对象（形如 { value: number }）
 * @param duration 动画时长(ms)
 */
function animateNumber(target: number, currentRef: { value: number }, duration: number = 1000) {
  const start = 0
  const startTime = performance.now()

  const update = (now: number) => {
    const elapsed = now - startTime
    const progress = Math.min(elapsed / duration, 1)
    const easeProgress = progress === 1 ? 1 : 1 - Math.pow(2, -10 * progress)
    currentRef.value = start + (target - start) * easeProgress
    if (progress < 1) {
      requestAnimationFrame(update)
    } else {
      currentRef.value = target
    }
  }

  requestAnimationFrame(update)
}

/**
 * 初始化证件过期分析环形图
 */
async function initChart() {
  await nextTick()
  if (!chartRef.value) return
  chart = echarts.init(chartRef.value)
  chart.setOption({
    tooltip: { trigger: 'item' },
    legend: {
      bottom: 0,
      itemWidth: 14,
      itemHeight: 10,
      icon: 'roundRect',
      textStyle: { color: '#606266', fontSize: 12 }
    },
    series: [
      {
        type: 'pie',
        radius: ['52%', '74%'],
        center: ['50%', '42%'],
        avoidLabelOverlap: true,
        label: { show: false },
        labelLine: { show: false },
        data: expiryData
      }
    ]
  })
}

/**
 * 处理窗口尺寸变化
 */
function handleResize() {
  chart?.resize()
}

onMounted(async () => {
  // 加载通知与公告数据
  noticeStore.loadNotices()
  // 核心指标逐项错开增长动画
  statCards.value.forEach((card, index) => {
    const wrapper = {
      get value() {
        return card.displayValue
      },
      set value(v) {
        card.displayValue = v
      }
    }
    setTimeout(() => {
      animateNumber(card.value, wrapper, 1500)
    }, index * 100)
  })
  // 初始化图表
  await initChart()
  window.addEventListener('resize', handleResize)
})

onUnmounted(() => {
  chart?.dispose()
  chart = null
  window.removeEventListener('resize', handleResize)
})

/**
 * 点击快捷入口
 * 统一走 goBusinessTarget：目标路由已注册则跳转，未注册则提示「建设中」，不会 404
 * @param item 快捷入口数据
 */
async function handleQuickAction(item: FeatureItem) {
  if (!item.path) return
  const navigated = await goBusinessTarget(router, item.path)
  if (!navigated) ElMessage.info(`「${item.name}」模块正在建设中`)
}

/**
 * 换一批待办事项
 */
function handleRefreshTodos() {
  ElMessage.info('暂无可处理的待办事项')
}

/**
 * 查看更多公告
 */
function handleMoreAnnouncement() {
  void router.push('/notice/notice-employee-list')
}

/**
 * 查看更多通知
 */
function handleMoreNotice() {
  void router.push('/business/oa/message')
}
</script>

<style scoped>
.dashboard {
  padding-bottom: 12px;
}

.block {
  margin-bottom: 12px;
}

/*
 * 同行等高布局
 * el-row 是 flex 布局，会把子级 el-col 拉伸到等高，但列内卡片的高度仍由内容决定、
 * 顶部对齐，导致同行卡片的底边错位。这里把列本身改成纵向 flex，卡片撑满列高，
 * 使同一行的卡片底边落在同一水平线上。
 */
.equal-col {
  display: flex;
  flex-direction: column;
}

.equal-col :deep(.el-card) {
  flex: 1;
}

/*
 * 底部对齐
 * 外层 el-row 把左右两列拉伸到等高，但列内内容顶部对齐，列底不等于内容底。
 * 两列都改成纵向 flex：主列的底行用 flex:1 撑满剩余高度（紧贴上方模块，不留空），
 * 右列最后一个区块用 margin-top:auto 推到列底，
 * 三张卡片的底边就落在同一水平线上。
 */
.main-col,
.side-col {
  display: flex;
  flex-direction: column;
}

/* 主列最后一个区块：待办事项 / 证件过期分析，紧贴上方并向下撑满 */
.bottom-row {
  flex: 1 0 auto;
}

/* 右列最后一个区块：扫码下载贴到列底 */
.qr-push {
  margin-top: auto;
}

.section-card {
  border: none;
  border-radius: 8px;
}

.section-card :deep(.el-card__header) {
  padding: 12px 16px;
}

.card-header {
  display: flex;
  align-items: center;
  justify-content: space-between;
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

/* 证件过期分析图表 */
.chart-container {
  width: 100%;
  height: 320px;
}

/* 用户问候卡 */
.greeting-card {
  border-radius: 8px;
  padding: 18px 20px;
  color: #ffffff;
  background-image: linear-gradient(135deg, #409eff 0%, #2f6fd0 100%);
  box-shadow: 0 4px 16px rgba(64, 158, 255, 0.25);
}

.greeting-row {
  display: flex;
  align-items: center;
  gap: 14px;
}

.greeting-avatar {
  background-color: rgba(255, 255, 255, 0.28);
  flex-shrink: 0;
}

.greeting-info {
  flex: 1;
  min-width: 0;
}

.greeting-text {
  font-size: 20px;
  font-weight: 700;
  margin-bottom: 6px;
}

.greeting-date {
  font-size: 13px;
  color: rgba(255, 255, 255, 0.88);
}

.greeting-ip {
  font-size: 12px;
  color: rgba(255, 255, 255, 0.75);
  flex-shrink: 0;
  align-self: flex-start;
}
</style>
