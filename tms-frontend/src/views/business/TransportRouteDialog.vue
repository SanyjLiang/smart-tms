<template>
  <el-dialog
    :model-value="true"
    :title="title"
    width="min(900px, 95vw)"
    :close-on-click-modal="false"
    :before-close="() => !busy && emit('close')"
  >
    <el-form label-width="104px" :disabled="Boolean(busy) || readOnly" @submit.prevent>
      <el-form-item label="路线名称" :required="!readOnly">
        <el-input v-model="form.transportRouteName" maxlength="200" />
      </el-form-item>
      <el-form-item label="运输类型" :required="!readOnly">
        <el-select :model-value="form.transportRouteType" @update:model-value="changeType">
          <el-option v-for="option in TRANSPORT_TYPE_OPTIONS" :key="option.value" v-bind="option" />
        </el-select>
      </el-form-item>
      <el-form-item label="里程（km）" :required="!readOnly">
        <el-input-number v-model="form.mileage" :min="0" :precision="2" />
        <el-button
          v-if="!readOnly"
          class="distance-button"
          :loading="busy === 'distance'"
          @click="calculate"
        >
          计算里程
        </el-button>
      </el-form-item>
      <el-form-item label="路线状态">
        <el-switch
          v-model="form.disabledFlag"
          :active-value="false"
          :inactive-value="true"
          active-text="启用"
          inactive-text="禁用"
        />
      </el-form-item>
      <el-card
        v-for="(location, index) in locations"
        :key="location.key"
        class="location"
        shadow="never"
      >
        <div class="location-fields">
          <el-select v-model="location.point.type" :aria-label="'地点 ' + (index + 1) + ' 类型'">
            <el-option
              v-for="type in types"
              :key="type"
              :label="PATH_TYPE_LABEL[type]"
              :value="type"
            />
          </el-select>
          <span v-if="readOnly">{{ regionNames(location.point) || '—' }}</span>
          <AreaCascader
            v-else
            :model-value="location.point.district || location.point.city"
            :path="[
              location.point.province ?? '',
              location.point.city ?? '',
              location.point.district ?? ''
            ]"
            @select="setArea(location.point, $event)"
          />
          <el-input
            v-model="location.point.address"
            placeholder="详细地址"
            aria-label="详细地址"
            maxlength="255"
          />
          <el-input
            v-model="location.point.contactName"
            placeholder="联系人"
            aria-label="联系人"
            maxlength="100"
          />
          <el-input
            v-model="location.point.contactPhone"
            placeholder="联系电话"
            aria-label="联系电话"
            maxlength="100"
          />
          <el-button v-if="!readOnly" link type="danger" @click="locations.splice(index, 1)"
            >移除</el-button
          >
        </div>
      </el-card>
      <el-button v-if="!readOnly" :disabled="locations.length >= 20" @click="addPoint"
        >添加地点</el-button
      >
    </el-form>
    <template #footer>
      <el-button :disabled="Boolean(busy)" @click="emit('close')">{{
        readOnly ? '关闭' : '取消'
      }}</el-button>
      <el-button
        v-if="!readOnly"
        type="primary"
        :disabled="Boolean(busy)"
        :loading="busy === 'save'"
        @click="save"
        >保存</el-button
      >
    </template>
  </el-dialog>
</template>

<script setup lang="ts">
import { computed, reactive, ref } from 'vue'
import { ElMessage, ElMessageBox } from 'element-plus'
import {
  PATH_TYPE,
  PATH_TYPE_LABEL,
  TRANSPORT_TYPE,
  TRANSPORT_TYPE_OPTIONS
} from '@/apis/order/constants'
import type { OrderPathDTO } from '@/apis/order/type'
import {
  countRouteDistance,
  saveRoute,
  type RouteDetail,
  type RouteForm,
  type RoutePlan
} from '@/apis/transport-management'
import AreaCascader from '@/views/order/create/components/AreaCascader.vue'
import type { AreaSelectPayload } from '@/views/order/create/type'

const props = defineProps<{
  initial: RouteForm & { transportRouteId?: RouteDetail['transportRouteId'] }
  readOnly: boolean
}>()
const emit = defineEmits<{ close: []; saved: [] }>()
const id = props.initial.transportRouteId
const form = reactive({
  transportRouteName: props.initial.transportRouteName,
  transportRouteType: Number(props.initial.transportRouteType),
  mileage: props.initial.mileage == null ? undefined : Number(props.initial.mileage),
  disabledFlag: props.initial.disabledFlag
})
let nextKey = 0
const locations = ref(
  (props.initial.pathList ?? []).map((point) => ({ point: { ...point }, key: nextKey++ }))
)
const busy = ref<'distance' | 'save'>()
const title = computed(() =>
  props.readOnly ? '路线详情' : id === undefined ? '新增运输路线' : '编辑运输路线'
)
const types = computed(() =>
  form.transportRouteType === TRANSPORT_TYPE.GENERAL
    ? [PATH_TYPE.LOAD, PATH_TYPE.UNLOAD]
    : [PATH_TYPE.PICKUP, PATH_TYPE.LOAD, PATH_TYPE.UNLOAD, PATH_TYPE.RETURN]
)

function regionNames(point: OrderPathDTO) {
  return [point.provinceName, point.cityName, point.districtName].filter(Boolean).join(' / ')
}

function setArea(point: OrderPathDTO, area: AreaSelectPayload | null) {
  const [province, city, district] = area?.codes ?? []
  const [provinceName, cityName, districtName] = area?.names ?? []
  Object.assign(point, { province, city, district, provinceName, cityName, districtName })
}

function addPoint() {
  locations.value.push({ key: nextKey++, point: { type: PATH_TYPE.LOAD } })
}

async function changeType(type: number) {
  if (type === form.transportRouteType) return
  if (
    type === TRANSPORT_TYPE.GENERAL &&
    locations.value.some(({ point }) => point.type === 1 || point.type === 4)
  ) {
    try {
      await ElMessageBox.confirm('切换到普货运输将移除提箱和还箱地点，继续吗？', '切换运输类型')
    } catch {
      return
    }
    locations.value = locations.value.filter(({ point }) => point.type !== 1 && point.type !== 4)
  }
  form.transportRouteType = type
}

function plan(): RoutePlan {
  const transportRouteName = form.transportRouteName.trim()
  if (!transportRouteName) throw new Error('请输入路线名称')
  const pathList = locations.value.map(({ point }) => point)
  const required =
    form.transportRouteType === TRANSPORT_TYPE.GENERAL
      ? [PATH_TYPE.LOAD, PATH_TYPE.UNLOAD]
      : [PATH_TYPE.PICKUP, PATH_TYPE.RETURN]
  if (!required.every((type) => pathList.some((point) => point.type === type))) {
    throw new Error(`请添加${required.map((type) => PATH_TYPE_LABEL[type]).join('和')}`)
  }
  if (
    pathList.some(
      (point) => !point.province || !point.city || !point.provinceName || !point.cityName
    )
  ) {
    throw new Error('请选择每个地点的所属地区')
  }
  return { transportRouteName, transportRouteType: form.transportRouteType, pathList }
}

async function calculate() {
  if (busy.value) return
  busy.value = 'distance'
  try {
    const result = await countRouteDistance(plan())
    const mileage = Number(result)
    if (result == null || !Number.isFinite(mileage) || mileage < 0)
      throw new Error('服务未返回有效里程')
    form.mileage = mileage
  } catch (error) {
    ElMessage.error((error as Error).message)
  } finally {
    busy.value = undefined
  }
}

async function save() {
  if (busy.value) return
  busy.value = 'save'
  try {
    const data = plan()
    if (form.mileage == null || !Number.isFinite(form.mileage) || form.mileage < 0)
      throw new Error('请输入有效里程')
    await saveRoute({ ...data, disabledFlag: form.disabledFlag, mileage: form.mileage }, id)
    ElMessage.success('路线已保存')
    emit('saved')
  } catch (error) {
    ElMessage.error((error as Error).message)
  } finally {
    busy.value = undefined
  }
}
</script>

<style scoped>
.location {
  margin-bottom: 12px;
}
.location-fields {
  display: grid;
  grid-template-columns: repeat(auto-fit, minmax(180px, 1fr));
  gap: 12px;
  align-items: center;
}
.distance-button {
  margin-left: 12px;
}
</style>
