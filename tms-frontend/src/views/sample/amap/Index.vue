<template>
  <section class="amap-demo">
    <!-- 选址组件演示 -->
    <el-card shadow="never">
      <template #header>
        <div class="card-header">
          <span>选址组件（picker）</span>
          <el-tag type="info" size="small">iframe 内嵌 + postMessage 回传</el-tag>
        </div>
      </template>

      <el-descriptions :column="1" border size="small" class="result-desc">
        <el-descriptions-item label="回传结果">
          <template v-if="pickerResult">
            {{ pickerResult.name }}｜{{ pickerResult.address }}｜{{ pickerResult.location }}
          </template>
          <el-text v-else type="info">在地图上选点后，此处会显示回传的位置信息</el-text>
        </el-descriptions-item>
      </el-descriptions>

      <AmapLightMap
        mode="picker"
        height="420px"
        :picker-options="pickerOptions"
        @select="handleSelect"
        @error="handleError"
      />
    </el-card>

    <!-- 路线规划演示 -->
    <el-card shadow="never">
      <template #header>
        <div class="card-header">
          <span>路线规划（navi）</span>
          <el-tag type="success" size="small">选址组件选点 + URL 调用</el-tag>
        </div>
      </template>

      <el-form :model="naviOptions" label-width="90px" class="navi-form">
        <el-form-item label="起点">
          <el-input :model-value="startDisplay" readonly placeholder="点击右侧按钮在地图上选点">
            <template #append>
              <el-button @click="openPicker('start')">地图选点</el-button>
            </template>
          </el-input>
        </el-form-item>
        <el-form-item label="终点">
          <el-input :model-value="destDisplay" readonly placeholder="点击右侧按钮在地图上选点">
            <template #append>
              <el-button @click="openPicker('dest')">地图选点</el-button>
            </template>
          </el-input>
        </el-form-item>
        <el-form-item label="出行方式">
          <el-select v-model="naviBy" placeholder="请选择出行方式">
            <el-option label="驾车" value="car" />
            <el-option label="公交" value="bus" />
            <el-option label="步行" value="walk" />
          </el-select>
        </el-form-item>
      </el-form>

      <AmapLightMap mode="navi" height="auto" :navi-options="naviOptions" @error="handleError">
        <template #default="{ openNavi }">
          <el-button type="primary" @click="handleOpenNavi(openNavi)"> 打开路线规划 </el-button>
        </template>
      </AmapLightMap>
    </el-card>

    <!-- 选点对话框 -->
    <el-dialog
      v-model="pickerVisible"
      :title="picking === 'start' ? '选择起点' : '选择终点'"
      width="90%"
      top="5vh"
      destroy-on-close
    >
      <AmapLightMap
        mode="picker"
        height="60vh"
        :picker-options="pickerOptions"
        @select="handlePick"
        @error="handleError"
      />
    </el-dialog>
  </section>
</template>

<script setup lang="ts">
import { computed, reactive, ref } from 'vue'
import { ElMessage } from 'element-plus'
import AmapLightMap from '@/components/amap/AmapLightMap.vue'
import type { NaviOptions, NaviType, PickerOptions, PickerResult } from '@/components/amap/type'

// 选址组件配置
const pickerOptions: PickerOptions = {
  keywords: '写字楼,小区,学校',
  center: '116.470098,39.992838',
  zoom: 15
}

// 选址卡片回传结果
const pickerResult = ref<PickerResult>()

/**
 * 选址完成回调
 */
function handleSelect(result: PickerResult) {
  pickerResult.value = result
  ElMessage.success(`已选择：${result.name || result.address || result.location}`)
}

/**
 * 错误回调
 */
function handleError(message: string) {
  ElMessage.error(message)
}

// 路线规划：起点 / 终点通过选址组件选点
const startPoint = ref<PickerResult>()
const destPoint = ref<PickerResult>()
const naviBy = ref<NaviType>('car')

const startDisplay = computed(() =>
  startPoint.value ? `${startPoint.value.name || ''}（${startPoint.value.location}）` : ''
)
const destDisplay = computed(() =>
  destPoint.value ? `${destPoint.value.name || ''}（${destPoint.value.location}）` : ''
)

// 路线规划参数（坐标），选点后填充
const naviOptions = reactive<NaviOptions>({
  dest: '',
  destName: ''
})

// 选点对话框
const pickerVisible = ref(false)
const picking = ref<'start' | 'dest'>('start')

/**
 * 打开选点对话框
 */
function openPicker(target: 'start' | 'dest') {
  picking.value = target
  pickerVisible.value = true
}

/**
 * 选点回调：将回传结果填入起点或终点
 */
function handlePick(result: PickerResult) {
  if (picking.value === 'start') {
    startPoint.value = result
  } else {
    destPoint.value = result
  }
  pickerVisible.value = false
  ElMessage.success('选点成功')
}

/**
 * 打开路线规划
 */
function handleOpenNavi(openNavi: (target?: string) => void) {
  if (!destPoint.value?.location) {
    ElMessage.warning('请先选择终点')
    return
  }
  naviOptions.start = startPoint.value?.location || ''
  naviOptions.dest = destPoint.value.location
  naviOptions.destName = (destPoint.value.name || '目的地').slice(0, 8)
  naviOptions.naviBy = naviBy.value
  openNavi()
}
</script>

<style scoped>
.amap-demo {
  display: flex;
  flex-direction: column;
  gap: 16px;
}

.card-header {
  display: flex;
  align-items: center;
  gap: 8px;
}

.result-desc {
  margin-bottom: 16px;
}

.navi-form {
  margin-bottom: 8px;
}
</style>
