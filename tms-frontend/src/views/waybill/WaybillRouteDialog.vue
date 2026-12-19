<template>
  <el-dialog
    v-model="visible"
    title="修改路线"
    width="min(1100px, 96vw)"
    append-to-body
    destroy-on-close
    :close-on-click-modal="false"
    @open="initForm"
  >
    <el-form ref="formRef" :model="form" :rules="rules" label-width="120px" label-suffix=":">
      <el-form-item
        v-for="(row, index) in form.rows"
        :key="row.type"
        :label="row.label"
        :prop="`rows.${index}.region`"
        :rules="regionRules"
      >
        <div class="route-row">
          <el-cascader
            v-model="row.region"
            :props="cascaderProps"
            placeholder="请选择地区"
            clearable
            class="region-select"
            @change="(value: unknown) => onRegionChange(row, value)"
          />
          <el-input v-model="row.address" placeholder="请输入详细地址" class="address-input" />
          <el-input v-model="row.contactName" placeholder="请输入联系人" class="contact-input" />
          <el-input v-model="row.contactPhone" placeholder="请输入联系电话" class="contact-input" />
          <el-link type="primary" :underline="false" @click="openMap(index)">地图选点</el-link>
        </div>
      </el-form-item>
      <el-form-item label="运输距离(公里)" prop="distance">
        <el-input-number
          v-model="form.distance"
          :min="0"
          :precision="0"
          :step="10"
          controls-position="right"
        />
        <span class="distance-tip">按实际公里数填写</span>
      </el-form-item>
    </el-form>

    <template #footer>
      <el-button @click="visible = false">取消</el-button>
      <el-button type="primary" :loading="submitting" @click="submit">确认</el-button>
    </template>

    <el-dialog v-model="mapVisible" title="地图选点" width="min(760px, 94vw)" append-to-body>
      <AmapLightMap mode="picker" height="420px" @select="onMapSelect" @error="onMapError" />
    </el-dialog>
  </el-dialog>
</template>

<script setup lang="ts">
import { computed, reactive, ref } from 'vue'
import { ElMessage, type FormInstance, type FormRules } from 'element-plus'
import { MOCK_BUSINESS_ENABLED } from '@/mocks'
import { getWaybillPathInfo, modifyWaybillRoute } from '@/apis/waybill'
import { listAreaOptions } from '@/apis/waybill/options'
import type { WaybillPathDTO, WaybillPathVO } from '@/apis/waybill/type'
import AmapLightMap from '@/components/amap/AmapLightMap.vue'
import type { PickerResult } from '@/components/amap/type'

interface RouteRow {
  type: 1 | 2 | 3 | 4
  label: string
  region: string[]
  province?: string
  provinceName?: string
  city?: string
  cityName?: string
  district?: string
  districtName?: string
  address: string
  contactName: string
  contactPhone: string
  longitude?: number
  latitude?: number
}

const props = defineProps<{
  modelValue: boolean
  waybillId?: string | number
  routeName?: string
  distance?: number
  pathList?: WaybillPathVO[]
}>()

const emit = defineEmits<{
  'update:modelValue': [value: boolean]
  success: []
}>()

const visible = computed({
  get: () => props.modelValue,
  set: (value: boolean) => emit('update:modelValue', value)
})

const formRef = ref<FormInstance>()
const submitting = ref(false)
const mapVisible = ref(false)
const mapRowIndex = ref(-1)
const areaNames = new Map<string, string>()

const form = reactive({
  rows: [] as RouteRow[],
  distance: undefined as number | undefined
})

const regionRules = [{ required: true, message: '请选择地区', trigger: 'change' }]
const rules: FormRules = {
  distance: [{ required: true, message: '请输入运输距离', trigger: 'change' }]
}

const rowLabels: Record<number, string> = {
  1: '提箱地点',
  2: '装货地点',
  3: '卸货地点',
  4: '还箱地点'
}

const cascaderProps = {
  lazy: true,
  lazyLoad: async (node: any, resolve: (data: any[]) => void) => {
    try {
      const areas = await listAreaOptions(node.level === 0 ? '0' : node.value)
      areas.forEach((area) => areaNames.set(area.code, area.name))
      resolve(areas.map((area) => ({ value: area.code, label: area.name, leaf: area.leaf })))
    } catch {
      resolve([])
    }
  }
}

function createRow(type: 1 | 2 | 3 | 4): RouteRow {
  return {
    type,
    label: rowLabels[type]!,
    region: [],
    address: '',
    contactName: '',
    contactPhone: ''
  }
}

async function initForm() {
  let paths = props.pathList ?? []
  let distance = props.distance
  if (!paths.length && props.waybillId != null && !MOCK_BUSINESS_ENABLED) {
    try {
      const info = await getWaybillPathInfo(props.waybillId)
      paths = info.pathList ?? []
      distance = distance ?? info.distance
    } catch (error) {
      ElMessage.warning(error instanceof Error ? error.message : '运单路线加载失败')
    }
  }
  form.rows = ([1, 2, 3, 4] as const).map((type) => {
    const row = createRow(type)
    const path = paths.find((item) => Number(item.type) === type)
    if (path) {
      row.province = path.province
      row.provinceName = path.provinceName
      row.city = path.city
      row.cityName = path.cityName
      row.district = path.district
      row.districtName = path.districtName
      row.address = path.address ?? ''
      row.contactName = path.contactName ?? ''
      row.contactPhone = path.contactPhone ?? ''
      row.longitude = path.longitude
      row.latitude = path.latitude
      row.region = [path.province, path.city, path.district].filter((code): code is string =>
        Boolean(code)
      )
      row.region.forEach((code) => {
        if (code === path.province && path.provinceName) areaNames.set(code, path.provinceName)
        if (code === path.city && path.cityName) areaNames.set(code, path.cityName)
        if (code === path.district && path.districtName) areaNames.set(code, path.districtName)
      })
    }
    return row
  })
  form.distance = distance
  formRef.value?.clearValidate()
}

function onRegionChange(row: RouteRow, value: unknown) {
  const codes = Array.isArray(value) ? value.map((code) => String(code)) : []
  row.province = codes[0]
  row.city = codes[1]
  row.district = codes[2]
  row.provinceName = codes[0] ? areaNames.get(codes[0]) : undefined
  row.cityName = codes[1] ? areaNames.get(codes[1]) : undefined
  row.districtName = codes[2] ? areaNames.get(codes[2]) : undefined
}

function openMap(index: number) {
  mapRowIndex.value = index
  mapVisible.value = true
}

function onMapSelect(result: PickerResult) {
  const row = form.rows[mapRowIndex.value]
  if (!row) return
  if (result.address) row.address = result.address
  else if (result.name) row.address = result.name
  const [longitude, latitude] = String(result.location).split(',').map(Number)
  if (Number.isFinite(longitude)) row.longitude = longitude
  if (Number.isFinite(latitude)) row.latitude = latitude
  mapVisible.value = false
}

function onMapError(message: string) {
  ElMessage.warning(message)
  mapVisible.value = false
}

function buildPathList(): WaybillPathDTO[] {
  return form.rows.map((row) => ({
    type: row.type,
    province: row.province as string,
    provinceName: row.provinceName as string,
    city: row.city as string,
    cityName: row.cityName as string,
    district: row.district,
    districtName: row.districtName,
    address: row.address.trim() || undefined,
    contactName: row.contactName.trim() || undefined,
    contactPhone: row.contactPhone.trim() || undefined,
    longitude: row.longitude,
    latitude: row.latitude
  }))
}

async function submit() {
  if (props.waybillId == null || submitting.value) return
  const valid = await formRef.value?.validate().catch(() => false)
  if (!valid) return
  const loading = form.rows.find((row) => row.type === 2)
  const unloading = form.rows.find((row) => row.type === 3)
  const routeName =
    props.routeName ||
    `${loading?.cityName || loading?.provinceName || ''}-${unloading?.cityName || unloading?.provinceName || ''}`
  submitting.value = true
  try {
    await modifyWaybillRoute({
      waybillId: props.waybillId,
      routeName,
      distance: form.distance as number,
      pathList: buildPathList()
    })
    ElMessage.success('路线已修改')
    visible.value = false
    emit('success')
  } catch (error) {
    ElMessage.error(error instanceof Error ? error.message : '修改路线失败')
  } finally {
    submitting.value = false
  }
}
</script>

<style scoped>
.route-row {
  display: grid;
  grid-template-columns: 180px minmax(180px, 1.2fr) minmax(110px, 0.7fr) minmax(130px, 0.9fr) 70px;
  gap: 8px;
  width: 100%;
  align-items: center;
}
.region-select {
  width: 100%;
}
.address-input,
.contact-input {
  width: 100%;
}
.distance-tip {
  margin-left: 10px;
  color: var(--el-text-color-secondary);
  font-size: 12px;
}
</style>
