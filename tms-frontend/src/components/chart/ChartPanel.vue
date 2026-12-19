<template>
  <div v-if="option" ref="chartElement" class="chart-panel" role="img" :aria-label="label" />
  <el-empty v-else :description="emptyText" />
</template>

<script setup lang="ts">
import { ref, watch } from 'vue'
import { init, use, type ECharts, type EChartsCoreOption } from 'echarts/core'
import { CanvasRenderer } from 'echarts/renderers'

const props = withDefaults(
  defineProps<{ option: EChartsCoreOption | null; label: string; emptyText?: string }>(),
  { emptyText: '暂无图表数据' }
)

use([CanvasRenderer])

const chartElement = ref<HTMLElement | null>(null)
let chart: ECharts | null = null

watch(
  chartElement,
  (element, _, onCleanup) => {
    if (!element) return

    const resizeChart = () => {
      // 隐藏的容器没有可用尺寸，等它显示后再初始化。
      if (!element.clientWidth || !element.clientHeight || !props.option) return
      if (chart) {
        chart.resize()
      } else {
        chart = init(element)
        chart.setOption(props.option)
      }
    }

    const observer = new ResizeObserver(resizeChart)
    observer.observe(element)
    resizeChart()

    onCleanup(() => {
      observer.disconnect()
      chart?.dispose()
      chart = null
    })
  },
  { flush: 'post' }
)

watch(
  () => props.option,
  (option) => {
    if (option) chart?.setOption(option, { notMerge: true })
  }
)
</script>

<style scoped>
.chart-panel {
  width: 100%;
  min-width: 0;
  height: 280px;
}
</style>
