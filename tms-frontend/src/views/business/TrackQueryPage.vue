<template>
  <div class="track-query">
    <section class="query-grid">
      <el-card shadow="never" class="query-card">
        <el-form :model="form" label-width="88px">
          <el-form-item label="车牌号">
            <el-input v-model="form.vehicleNumber" placeholder="请输入车牌号" clearable />
          </el-form-item>
          <el-form-item label="车牌颜色">
            <el-select v-model="form.plateColor" clearable placeholder="全部">
              <el-option label="蓝色" value="蓝色" />
              <el-option label="黄色" value="黄色" />
              <el-option label="绿色" value="绿色" />
            </el-select>
          </el-form-item>
          <el-form-item label="运输时间">
            <el-date-picker
              v-model="form.range"
              type="datetimerange"
              range-separator="至"
              start-placeholder="开始时间"
              end-placeholder="结束时间"
              value-format="YYYY-MM-DD HH:mm:ss"
            />
          </el-form-item>
          <el-form-item>
            <el-button type="primary" :icon="Search" :loading="loading" @click="onQuery">
              查询
            </el-button>
            <el-button @click="onReset">重置</el-button>
          </el-form-item>
        </el-form>
      </el-card>

      <el-card shadow="never" class="map-card">
        <iframe
          :src="mapSrc"
          class="track-map"
          title="车辆轨迹地图"
          loading="lazy"
          referrerpolicy="no-referrer"
        />
        <div class="map-caption">
          <span>{{ result ? `${form.vehicleNumber} · 轨迹概览` : '车辆位置概览' }}</span>
          <el-tag v-if="result" type="success" effect="plain">已查询</el-tag>
        </div>
      </el-card>
    </section>

    <template v-if="result">
      <el-row :gutter="16" class="metrics">
        <el-col :span="6">
          <el-card shadow="never"
            ><span class="metric-label">总里程</span><b>{{ result.mileage }} km</b></el-card
          >
        </el-col>
        <el-col :span="6">
          <el-card shadow="never"
            ><span class="metric-label">行驶时长</span><b>{{ result.duration }}</b></el-card
          >
        </el-col>
        <el-col :span="6">
          <el-card shadow="never"
            ><span class="metric-label">轨迹点数</span><b>{{ result.points.length }} 个</b></el-card
          >
        </el-col>
        <el-col :span="6">
          <el-card shadow="never"
            ><span class="metric-label">平均速度</span><b>{{ result.avgSpeed }} km/h</b></el-card
          >
        </el-col>
      </el-row>

      <el-card shadow="never" header="轨迹明细">
        <el-timeline>
          <el-timeline-item
            v-for="point in result.points"
            :key="point.time + point.address"
            :timestamp="point.time"
            placement="top"
            :type="point.type"
          >
            <div class="point">
              <b>{{ point.address }}</b>
              <span class="point-meta">速度 {{ point.speed }} km/h · {{ point.status }}</span>
            </div>
          </el-timeline-item>
        </el-timeline>
        <el-empty v-if="!result.points.length" description="该时间段没有定位数据" />
      </el-card>
    </template>

    <el-empty v-else description="输入车牌号与时间范围后查询车辆轨迹" />
  </div>
</template>

<script setup lang="ts">
import { computed, reactive, ref } from 'vue'
import { ElMessage } from 'element-plus'
import { Search } from '@element-plus/icons-vue'

/**
 * 轨迹查询
 *
 * 联调环境暂无轨迹接口，这里先给交互壳 + 演示数据：
 * 查询条件（车牌 + 时间范围）→ 汇总指标 + 轨迹时间轴。
 * TODO 接入 GPS 平台/高德轨迹服务后替换 `mockTrack()`；
 *      若要地图展示，可在此页嵌 `@amap/amap-jsapi-loader` 并画 polyline。
 */

interface TrackPoint {
  time: string
  address: string
  speed: number
  status: string
  type: 'primary' | 'success' | 'warning' | 'info'
}
interface TrackResult {
  mileage: number
  duration: string
  avgSpeed: number
  points: TrackPoint[]
}

const form = reactive({
  vehicleNumber: '',
  plateColor: '',
  range: [] as string[]
})

const loading = ref(false)
const result = ref<TrackResult>()
const mapSrc = computed(() => {
  const bbox =
    form.vehicleNumber.includes('豫') || form.vehicleNumber.includes('郑')
      ? '112.8,34.3,114.4,35.2'
      : '119.7,29.0,122.2,30.6'
  return `https://www.openstreetmap.org/export/embed.html?bbox=${encodeURIComponent(
    bbox
  )}&layer=mapnik&marker=30.2741,120.1551`
})

/** 演示轨迹（按车牌后四位做轻微偏移，保证不同车看起来不一样） */
function mockTrack(vehicleNumber: string): TrackResult {
  const seed = Number(vehicleNumber.replace(/\D/g, '').slice(-2) || 22)
  const points: TrackPoint[] = [
    {
      time: '2026-12-06 08:12:00',
      address: '杭州市余杭区良渚街道 起点',
      speed: 0,
      status: '点火',
      type: 'success'
    },
    {
      time: '2026-12-06 08:40:00',
      address: '杭州绕城高速 良渚入口',
      speed: 62 + (seed % 10),
      status: '行驶中',
      type: 'primary'
    },
    {
      time: '2026-12-06 10:05:00',
      address: '嘉兴服务区',
      speed: 0,
      status: '停车休息 18 分钟',
      type: 'warning'
    },
    {
      time: '2026-12-06 11:38:00',
      address: 'G60 沪昆高速 嘉兴段',
      speed: 78 + (seed % 8),
      status: '行驶中',
      type: 'primary'
    },
    {
      time: '2026-12-06 13:20:00',
      address: '宁波北仑港区 3 号闸口',
      speed: 0,
      status: '到达卸货地',
      type: 'success'
    }
  ]
  return {
    mileage: 186 + (seed % 20),
    duration: '5 小时 08 分',
    avgSpeed: 58 + (seed % 6),
    points
  }
}

function onQuery() {
  if (!form.vehicleNumber.trim()) {
    ElMessage.warning('请输入车牌号')
    return
  }
  loading.value = true
  // 模拟请求耗时，真实实现改成 await api.queryTrack(...)
  setTimeout(() => {
    result.value = mockTrack(form.vehicleNumber.trim())
    loading.value = false
  }, 300)
}

function onReset() {
  form.vehicleNumber = ''
  form.plateColor = ''
  form.range = []
  result.value = undefined
}
</script>

<style scoped>
.track-query {
  display: flex;
  flex-direction: column;
  gap: 16px;
}
.query-grid {
  display: grid;
  grid-template-columns: minmax(320px, 0.9fr) minmax(420px, 1.4fr);
  gap: 16px;
}
.query-card :deep(.el-card__body) {
  padding-bottom: 4px;
}
.query-card :deep(.el-select),
.query-card :deep(.el-date-editor) {
  width: 100%;
}
.map-card {
  position: relative;
  min-height: 280px;
}
.map-card :deep(.el-card__body) {
  height: 280px;
  padding: 0;
}
.track-map {
  display: block;
  width: 100%;
  height: 100%;
  border: 0;
}
.map-caption {
  position: absolute;
  right: 28px;
  bottom: 24px;
  left: 28px;
  display: flex;
  align-items: center;
  justify-content: space-between;
  padding: 10px 12px;
  color: var(--el-text-color-primary);
  background: rgb(255 255 255 / 92%);
  border: 1px solid var(--el-border-color-lighter);
  border-radius: 4px;
  box-shadow: var(--el-box-shadow-light);
}
.metrics :deep(.el-card__body) {
  display: flex;
  flex-direction: column;
  gap: 6px;
}
.metric-label {
  color: var(--el-text-color-secondary);
  font-size: 13px;
}
.metrics b {
  font-size: 20px;
}
.point {
  display: flex;
  flex-direction: column;
  gap: 4px;
}
.point-meta {
  color: var(--el-text-color-secondary);
  font-size: 13px;
}
@media (width <= 900px) {
  .query-grid {
    grid-template-columns: 1fr;
  }
}
</style>
