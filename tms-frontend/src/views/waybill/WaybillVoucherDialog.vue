<template>
  <el-dialog
    v-model="visible"
    :title="title"
    width="min(560px, 94vw)"
    append-to-body
    destroy-on-close
    :close-on-click-modal="false"
    @open="initForm"
    @close="closeForm"
  >
    <el-form
      ref="formRef"
      v-loading="recordLoading"
      :model="form"
      :rules="rules"
      label-width="92px"
      label-suffix=":"
    >
      <el-form-item label="凭证类型">
        <el-tag effect="plain" :type="isLoadingType ? 'primary' : 'warning'">
          {{ typeLabel }}
        </el-tag>
        <el-tag class="mode-tag" :type="recordId == null ? 'success' : 'info'" effect="plain">
          {{ recordId == null ? '新增' : '修改' }}
        </el-tag>
      </el-form-item>
      <el-form-item label="操作时间" prop="operateTime">
        <el-date-picker
          v-model="form.operateTime"
          type="datetime"
          value-format="YYYY-MM-DD HH:mm:ss"
          placeholder="请选择操作时间"
          style="width: 100%"
        />
      </el-form-item>
      <el-form-item label="操作地点" prop="location">
        <el-input v-model="form.location" placeholder="请输入装/卸货地点" clearable />
      </el-form-item>
      <el-form-item label="经纬度">
        <div class="coord-row">
          <el-input v-model="form.longitude" placeholder="经度" clearable />
          <el-input v-model="form.latitude" placeholder="纬度" clearable />
          <el-button :loading="locating" @click="locate">定位</el-button>
        </div>
      </el-form-item>
      <el-form-item label="磅单重量" prop="poundListQuantity">
        <el-input
          v-model="form.poundListQuantity"
          placeholder="请输入磅单重量，如 18.250"
          clearable
        >
          <template #append>吨</template>
        </el-input>
      </el-form-item>
      <el-alert v-if="recordError" type="error" :title="recordError" :closable="false" show-icon />
      <el-form-item v-for="field in voucherAttachmentFields" :key="field.key" :label="field.label">
        <el-input v-model="form[field.key]" placeholder="请输入文件 Key 或访问地址" clearable />
      </el-form-item>
    </el-form>

    <template #footer>
      <el-button @click="visible = false">取消</el-button>
      <el-button type="primary" :loading="submitting" :disabled="recordLoading || !!recordError" @click="submit">保存</el-button>
    </template>
  </el-dialog>
</template>

<script setup lang="ts">
import { computed, reactive, ref } from 'vue'
import { ElMessage, type FormInstance, type FormRules } from 'element-plus'
import {
  addLoadingVoucher,
  getLoadUnloadRecord,
  listLoadUnloadRecords,
  modifyLoadingVoucher
} from '@/apis/waybill'
import { normalizeAttachments, voucherAttachmentFields } from '@/apis/waybill/attachments'
import { LOAD_UNLOAD_TYPE, type LoadUnloadType, type WaybillVoucherDTO, type WaybillVoucherVO } from '@/apis/waybill/type'

const props = defineProps<{
  /** 是否显示弹窗 */
  modelValue: boolean
  /** 运单主键 */
  waybillId?: string | number
  /** 凭证类型，1 装货，2 卸货 */
  type: LoadUnloadType
  /** 已加载的凭证，传入后不再重复查询 */
  record?: WaybillVoucherVO | null
}>()

const emit = defineEmits<{
  /** 更新显示状态 */
  'update:modelValue': [value: boolean]
  /** 保存成功 */
  success: []
}>()

const visible = computed({
  get: () => props.modelValue,
  set: (value: boolean) => emit('update:modelValue', value)
})

const labels: Record<LoadUnloadType, string> = {
  [LOAD_UNLOAD_TYPE.LOADING]: '装货',
  [LOAD_UNLOAD_TYPE.UNLOADING]: '卸货',
  [LOAD_UNLOAD_TYPE.PACKING]: '装箱',
  [LOAD_UNLOAD_TYPE.UNPACKING]: '卸箱'
}
const typeLabel = computed(() => labels[props.type])
const isLoadingType = computed(() => props.type === LOAD_UNLOAD_TYPE.LOADING || props.type === LOAD_UNLOAD_TYPE.PACKING)
const title = computed(
  () => `${recordId.value == null ? '新增' : '修改'}${typeLabel.value}`
)

const formRef = ref<FormInstance>()
const recordLoading = ref(false)
const recordError = ref('')
const submitting = ref(false)
const locating = ref(false)
const recordId = ref<string | number | null>(null)
let originalAttachments = { attachment: '', sceneAttachment: '', poundListAttachment: '' }
const form = reactive({
  operateTime: '',
  location: '',
  longitude: '',
  latitude: '',
  attachment: '',
  sceneAttachment: '',
  poundListAttachment: '',
  poundListQuantity: ''
})
let loadRequest = 0

const rules: FormRules = {
  operateTime: [{ required: true, message: '请选择操作时间', trigger: 'change' }],
  poundListQuantity: [
    {
      validator: (_rule, value: string, callback) => {
        if (value == null || value === '') return callback()
        if (!/^\d+(\.\d{1,3})?$/.test(value)) {
          return callback(new Error('磅单重量最多保留 3 位小数'))
        }
        callback()
      },
      trigger: 'blur'
    }
  ]
}

/** 弹窗打开时初始化表单：已有记录走修改，否则新增 */
async function initForm() {
  const request = ++loadRequest
  formRef.value?.resetFields()
  fillForm(undefined)
  recordId.value = null
  recordError.value = ''
  const id = props.waybillId
  const type = props.type
  if (id == null) return
  recordLoading.value = true
  try {
    const record = await resolveRecord()
    if (request === loadRequest && visible.value && props.waybillId === id && props.type === type && record) {
      fillForm(record)
    }
  } catch (error) {
    if (request === loadRequest && visible.value && props.waybillId === id && props.type === type) {
      recordError.value = error instanceof Error ? error.message : '装卸货记录加载失败'
    }
  } finally {
    if (request === loadRequest) recordLoading.value = false
  }
}

function closeForm() {
  loadRequest++
  recordLoading.value = false
}

/** 查找当前运单、当前类型下已有的装卸货记录 */
async function resolveRecord(): Promise<WaybillVoucherVO | undefined> {
  if (props.record) return fetchRecord(props.record)
  const records = await listLoadUnloadRecords(props.waybillId!, props.type)
  return records[0] ? fetchRecord(records[0]) : undefined
}

/** 列表数据可能不含完整字段，尽量按 voucherId 再查一次详情 */
async function fetchRecord(record: WaybillVoucherVO): Promise<WaybillVoucherVO> {
  const voucherId = voucherIdOf(record)
  if (voucherId == null) return record
  try {
    return (await getLoadUnloadRecord(voucherId)) ?? record
  } catch {
    return record
  }
}

function fillForm(record?: WaybillVoucherVO) {
  form.operateTime = record?.createTime || record?.operateTime || defaultOperateTime()
  form.location = record?.location || ''
  form.longitude = stringOf(record?.longitude)
  form.latitude = stringOf(record?.latitude)
  for (const field of voucherAttachmentFields) {
    form[field.key] = normalizeAttachments(record?.[field.key])
      .map((file) => file.fileKey ?? file.fileId ?? file.fileUrl ?? '')
      .filter(Boolean)
      .join(', ')
  }
  originalAttachments = {
    attachment: form.attachment,
    sceneAttachment: form.sceneAttachment,
    poundListAttachment: form.poundListAttachment
  }
  form.poundListQuantity = stringOf(record?.poundListQuantity)
  recordId.value = voucherIdOf(record) ?? null
}

function voucherIdOf(record?: WaybillVoucherVO) {
  return record?.voucherId ?? record?.waybillVoucherId ?? null
}

function stringOf(value?: string | number) {
  return value == null ? '' : String(value)
}

function defaultOperateTime() {
  const date = new Date()
  const pad = (value: number) => String(value).padStart(2, '0')
  return `${date.getFullYear()}-${pad(date.getMonth() + 1)}-${pad(date.getDate())} ${pad(
    date.getHours()
  )}:${pad(date.getMinutes())}:${pad(date.getSeconds())}`
}

/** 读取浏览器定位，填充经纬度 */
function locate() {
  if (!navigator.geolocation) {
    ElMessage.warning('当前浏览器不支持定位')
    return
  }
  locating.value = true
  navigator.geolocation.getCurrentPosition(
    (position) => {
      form.longitude = position.coords.longitude.toFixed(6)
      form.latitude = position.coords.latitude.toFixed(6)
      locating.value = false
    },
    () => {
      locating.value = false
      ElMessage.warning('定位失败，请手动填写经纬度')
    },
    { timeout: 8000 }
  )
}

async function submit() {
  if (submitting.value || recordLoading.value || recordError.value) return
  if (props.waybillId == null) {
    ElMessage.warning('缺少运单信息')
    return
  }
  const valid = await formRef.value?.validate().catch(() => false)
  if (!valid) return
  const longitudeText = form.longitude.trim()
  const latitudeText = form.latitude.trim()
  const longitude = longitudeText ? Number(longitudeText) : undefined
  const latitude = latitudeText ? Number(latitudeText) : undefined
  if ((longitude != null && (!Number.isFinite(longitude) || Math.abs(longitude) > 180)) ||
      (latitude != null && (!Number.isFinite(latitude) || Math.abs(latitude) > 90))) {
    ElMessage.warning('请输入有效的经纬度')
    return
  }
  // j9 运单凭证：新增带 waybillId/type，修改只带 waybillVoucherId；
  // 附件字段为字符串，经纬度与磅单重量为数字。
  const payload = {
    poundListQuantity: form.poundListQuantity.trim() ? Number(form.poundListQuantity) : undefined,
    createTime: form.operateTime,
    location: form.location.trim(),
    longitude,
    latitude
  }
  const attachments: Record<string, string> = {}
  for (const field of voucherAttachmentFields) {
    const input = form[field.key].trim()
    // 修改时只提交改动过的附件，避免把旧记录里无法还原的附件清空
    if (recordId.value == null || input !== originalAttachments[field.key]) {
      attachments[field.key] = input
    }
  }
  submitting.value = true
  try {
    if (recordId.value == null) {
      await addLoadingVoucher({
        waybillId: props.waybillId,
        type: props.type,
        ...attachments,
        ...payload
      } satisfies WaybillVoucherDTO)
    } else {
      await modifyLoadingVoucher({
        waybillVoucherId: recordId.value,
        // 仅本地 Mock 使用，真实接口会在 API 层剔除
        waybillId: props.waybillId,
        ...attachments,
        ...payload
      })
    }
    ElMessage.success(`${typeLabel.value}凭证已保存`)
    visible.value = false
    emit('success')
  } catch (error) {
    ElMessage.error(error instanceof Error ? error.message : '保存失败')
  } finally {
    submitting.value = false
  }
}
</script>

<style scoped>
.coord-row {
  display: grid;
  grid-template-columns: 1fr 1fr auto;
  gap: 8px;
  width: 100%;
}

.mode-tag {
  margin-left: 8px;
}
</style>
