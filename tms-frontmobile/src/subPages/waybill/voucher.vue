<script lang="ts" setup>
import type { FileVO, VoucherType, WaybillVoucher } from '@/api/business/types'
import { onLoad, onUnload } from '@dcloudio/uni-app'
import { computed, reactive, ref, watch } from 'vue'
import { VOUCHER_TYPE, WAYBILL_STATUS } from '@/api/business/types'
import { UPLOAD_FOLDER } from '@/api/business/upload'
import {
  fetchVoucherByType,
  fetchWaybillDetail,
  fetchWaybillVouchers,
  saveWaybillVoucher,
} from '@/api/business/waybill'
import { useGlobalDialog } from '@/composables/useGlobalDialog'
import { useGlobalToast } from '@/composables/useGlobalToast'
import { markWaybillChanged } from '@/composables/useWaybillChanges'

/**
 * 装卸货新增/编辑（严格对齐原型 waybill-loadunload-edit.html）。
 *
 * 页面结构（与原型一致）：
 * 自绘蓝色导航栏（新增装卸货 / 编辑装卸货）→ 大标题 → 装货/卸货切换
 * → 上传卡片「凭证（必填）/ 人车合影 / 磅单」→ 表单卡「位置（地图选点）/ 纬度 / 经度 / 磅重 / 上传时间」
 * → 取消 + 确定上传。
 *
 * 行为保留（原型同款）：
 * - 编辑已有记录时锁定类型，新增态才允许切换；
 * - 提交前校验「凭证 + 上传时间」，弹确认框后才写库；
 * - 运单已截单（非运输中）直接提示并返回；
 * - 表单按 `waybillId:type` 隔离草稿，切类型/返回再进都能恢复，提交成功或主动放弃才清掉。
 */
definePage({
  name: 'waybill-voucher',
  type: 'page',
  style: {
    // 原型 waybill-loadunload-edit.html 用自绘蓝色导航栏（46px、#2d7aff、返回箭头 + 居中标题）
    navigationStyle: 'custom',
    titleNView: false,
    navigationBarTitleText: '装卸货',
  },
})

const router = useRouter()
const toast = useGlobalToast()
const dialog = useGlobalDialog()

const waybillId = ref('')
const waybillNumber = ref('')
const voucherType = ref<VoucherType>(VOUCHER_TYPE.LOAD)
const submitting = ref(false)
const loading = ref(true)
const loadingRecord = ref(false)
const loadError = ref('')
/** 提交失败保留的提示（页面内可重试） */
const submitError = ref('')
/** 用户是否切过类型（新增态大标题：初始「新增装卸货」，切过之后「新增装货/新增卸货」） */
const switched = ref(false)

const vouchers = ref<WaybillVoucher[]>([])
const currentRecord = ref<WaybillVoucher>()
const originTime = ref('')
/** 表单有没有被用户改过（切换类型/离开时决定是否保存草稿） */
const touched = ref(false)
/** 提交成功 / 主动放弃时置位，避免 onUnload 或防抖定时器再把草稿写回去 */
let leaveWithoutDraft = false
/** 程序回填表单时不要当成用户编辑 */
let applying = false

const form = reactive<{
  attachment: FileVO[]
  sceneAttachment: FileVO[]
  poundListAttachment: FileVO[]
  poundListQuantity?: number
  location: string
  longitude?: number
  latitude?: number
  createTime: string
}>({
  attachment: [],
  sceneAttachment: [],
  poundListAttachment: [],
  poundListQuantity: undefined,
  location: '',
  longitude: undefined,
  latitude: undefined,
  createTime: nowText(),
})

/**
 * 草稿：模块级 Map，键 `waybillId:type`。
 *
 * 放模块级而不是组件内，是为了「切到卸货再切回装货」「返回详情再进来」都能恢复未提交内容；
 * 不同运单、不同类型天然不同键，不会串。提交成功 / 主动放弃时删除。
 */
interface DraftSnapshot {
  attachment: FileVO[]
  sceneAttachment: FileVO[]
  poundListAttachment: FileVO[]
  poundListQuantity?: number
  location: string
  longitude?: number
  latitude?: number
  createTime: string
  originTime: string
}
const DRAFT_STORE_KEY = 'tms:voucher-drafts'
const DRAFTS = loadDrafts()

function loadDrafts(): Map<string, DraftSnapshot> {
  try {
    const raw = uni.getStorageSync(DRAFT_STORE_KEY)
    if (!raw)
      return new Map()
    const data = typeof raw === 'string' ? JSON.parse(raw) : raw
    return new Map(Object.entries(data as Record<string, DraftSnapshot>))
  }
  catch {
    return new Map()
  }
}

function persistDrafts() {
  try {
    uni.setStorageSync(DRAFT_STORE_KEY, JSON.stringify(Object.fromEntries(DRAFTS)))
  }
  catch {
    // 存储失败不影响填写
  }
}

const draftKey = computed(() => `${waybillId.value}:${voucherType.value}`)

/** 统一输出 `YYYY-MM-DD HH:mm:ss`（原型上传时间同款格式） */
function formatTimeText(date: Date) {
  const pad = (n: number) => String(n).padStart(2, '0')
  return `${date.getFullYear()}-${pad(date.getMonth() + 1)}-${pad(date.getDate())} ${pad(date.getHours())}:${pad(date.getMinutes())}:${pad(date.getSeconds())}`
}

function nowText() {
  return formatTimeText(new Date())
}

/** 解析 `YYYY-MM-DD HH:mm:ss`（iOS Safari 不认 `-`，统一转 `/`） */
function parseTimeText(text: string) {
  const date = new Date(text.replace(/-/g, '/'))
  return Number.isNaN(date.getTime()) ? Date.now() : date.getTime()
}

const isLoad = computed(() => voucherType.value === VOUCHER_TYPE.LOAD)
const editing = computed(() => !!currentRecord.value)
const typeLabel = computed(() => (isLoad.value ? '装货' : '卸货'))

const pageTitle = computed(() => {
  if (editing.value)
    return `编辑${typeLabel.value}记录`
  return switched.value ? `新增${typeLabel.value}` : '新增装卸货'
})

const navTitle = computed(() => (editing.value ? '编辑装卸货' : '新增装卸货'))

const recordTip = computed(() => {
  if (!currentRecord.value)
    return ''
  if (currentRecord.value.waybillVoucherId || currentRecord.value.waybillPathId)
    return ''
  return '该类型已有记录，但后端未返回记录 ID，图片无法回显；本次保存将按新增覆盖该类型记录'
})

const typeOptions = [
  { value: VOUCHER_TYPE.LOAD, label: '装货' },
  { value: VOUCHER_TYPE.UNLOAD, label: '卸货' },
]

let draftTimer: ReturnType<typeof setTimeout> | null = null

function saveDraftSoon() {
  if (draftTimer)
    clearTimeout(draftTimer)
  draftTimer = setTimeout(() => {
    draftTimer = null
    saveDraft()
  }, 300)
}

watch(form, () => {
  if (!applying) {
    touched.value = true
    saveDraftSoon()
  }
}, { deep: true })

function cloneForm(): DraftSnapshot {
  return {
    attachment: [...form.attachment],
    sceneAttachment: [...form.sceneAttachment],
    poundListAttachment: [...form.poundListAttachment],
    poundListQuantity: form.poundListQuantity,
    location: form.location,
    longitude: form.longitude,
    latitude: form.latitude,
    createTime: form.createTime,
    originTime: originTime.value,
  }
}

function resetForm() {
  applying = true
  form.attachment = []
  form.sceneAttachment = []
  form.poundListAttachment = []
  form.poundListQuantity = undefined
  form.location = ''
  form.longitude = undefined
  form.latitude = undefined
  form.createTime = nowText()
  originTime.value = ''
  touched.value = false
  applying = false
}

function applyRecord(record?: WaybillVoucher) {
  currentRecord.value = record
  if (!record) {
    resetForm()
    uni.setNavigationBarTitle({ title: navTitle.value })
    return
  }
  applying = true
  form.attachment = [...(record.attachment ?? [])]
  form.sceneAttachment = [...(record.sceneAttachment ?? [])]
  form.poundListAttachment = [...(record.poundListAttachment ?? [])]
  form.poundListQuantity = record.poundListQuantity
  form.location = record.location ?? ''
  form.longitude = record.longitude
  form.latitude = record.latitude
  /**
   * 批注：**编辑也默认当前时间**，不再沿用记录里的旧时间。
   * 以前这里取 `record.handleTime`，导致第二次编辑保存后时间还是上一次的（用户报的 bug）；
   * 原时间另外用 originTime 展示，用户想改回去可以在时间选择器里选。
   */
  originTime.value = record.handleTime || record.createTime || ''
  form.createTime = nowText()
  touched.value = false
  applying = false
  uni.setNavigationBarTitle({ title: navTitle.value })
}

function restoreDraft() {
  const draft = DRAFTS.get(draftKey.value)
  if (!draft)
    return false
  applying = true
  form.attachment = [...draft.attachment]
  form.sceneAttachment = [...draft.sceneAttachment]
  form.poundListAttachment = [...draft.poundListAttachment]
  form.poundListQuantity = draft.poundListQuantity
  form.location = draft.location
  form.longitude = draft.longitude
  form.latitude = draft.latitude
  form.createTime = draft.createTime
  originTime.value = draft.originTime
  applying = false
  touched.value = true
  return true
}

function saveDraft() {
  if (!waybillId.value || !touched.value || leaveWithoutDraft)
    return
  DRAFTS.set(draftKey.value, cloneForm())
  persistDrafts()
}

/** 按「运单 + 类型」加载：服务端记录优先，本地草稿覆盖未提交修改 */
async function loadForType(type: VoucherType) {
  loadingRecord.value = true
  try {
    const record = await fetchVoucherByType(waybillId.value, type, vouchers.value)
    applyRecord(record ?? undefined)
  }
  catch {
    applyRecord(undefined)
  }
  finally {
    restoreDraft()
    loadingRecord.value = false
    uni.setNavigationBarTitle({ title: navTitle.value })
  }
}

const hasDraft = computed(() =>
  touched.value
  || form.attachment.length > 0
  || form.sceneAttachment.length > 0
  || form.poundListAttachment.length > 0
  || !!form.location
  || form.poundListQuantity != null)

async function performSwitch(type: VoucherType) {
  saveDraft()
  switched.value = true
  voucherType.value = type
  touched.value = false
  await loadForType(type)
}

/**
 * 切换装货 / 卸货。
 * 编辑已有记录时锁定（原型规则，也与数据库 `(waybill_id,type)` 唯一键一致）；
 * 有未保存内容时先确认，确认后当前内容进草稿，切回来还能恢复。
 */
function switchType(type: VoucherType) {
  if (type === voucherType.value || submitting.value || loadingRecord.value)
    return
  if (editing.value) {
    toast.info({ msg: '编辑已有记录时不可切换类型', duration: 1800 })
    return
  }
  if (!hasDraft.value) {
    void performSwitch(type)
    return
  }
  dialog.confirm({
    title: '切换类型',
    msg: '切换后会先保存当前填写内容；切回来时可以恢复。确定继续吗？',
    success: ({ action }) => {
      if (action === 'confirm')
        void performSwitch(type)
    },
  })
}

/** 导航栏返回：有历史就回退，直接打开时回运单列表（原型不拦截返回，也不回写未提交内容） */
function goBack() {
  if (getCurrentPages().length > 1)
    uni.navigateBack()
  else
    uni.switchTab({ url: '/pages/waybill/index' })
}

function chooseLocation() {
  uni.chooseLocation({
    success: (res) => {
      form.location = res.name || res.address || ''
      form.longitude = res.longitude
      form.latitude = res.latitude
    },
    fail: () => toast.error({ msg: '选择位置失败', duration: 1600 }),
  })
}

function onPoundInput(value: string | number) {
  const num = Number(String(value).replace(/[^\d.]/g, ''))
  form.poundListQuantity = Number.isNaN(num) ? undefined : num
}

/* ===== 上传时间（原型：整行点击 → 日期时间滚轮，确认后补 `:00`） ===== */
const timePickerVisible = ref(false)
const timePickerValue = ref<number>(Date.now())

function openTimePicker() {
  if (submitting.value)
    return
  timePickerValue.value = form.createTime ? parseTimeText(form.createTime) : Date.now()
  timePickerVisible.value = true
}

function onTimeConfirm(payload: { value: number | string }) {
  timePickerVisible.value = false
  const raw = payload?.value
  const date = typeof raw === 'number' ? new Date(raw) : new Date(String(raw ?? '').replace(/-/g, '/'))
  if (Number.isNaN(date.getTime()))
    return
  form.createTime = formatTimeText(date)
}

/* ===== 上传状态：页脚提交门禁用 ===== */
const uploadState = reactive({
  voucher: { uploading: 0, failed: 0, success: 0, total: 0 },
  scene: { uploading: 0, failed: 0, success: 0, total: 0 },
  weigh: { uploading: 0, failed: 0, success: 0, total: 0 },
})

function onUploadState(group: 'voucher' | 'scene' | 'weigh', state: { uploading: number, failed: number, success: number, total: number }) {
  uploadState[group] = state
}

const uploadingCount = computed(() => uploadState.voucher.uploading + uploadState.scene.uploading + uploadState.weigh.uploading)
const failedCount = computed(() => uploadState.voucher.failed + uploadState.scene.failed + uploadState.weigh.failed)

onLoad(async (options) => {
  waybillId.value = String(options?.waybillId ?? '')
  waybillNumber.value = String(options?.waybillNumber ?? '')
  const type = Number(options?.type ?? VOUCHER_TYPE.LOAD)
  voucherType.value = type === VOUCHER_TYPE.UNLOAD ? VOUCHER_TYPE.UNLOAD : VOUCHER_TYPE.LOAD
  const recordPathId = String(options?.waybillPathId ?? '')
  const recordVoucherId = String(options?.waybillVoucherId ?? '')

  if (!waybillId.value) {
    loading.value = false
    toast.error({ msg: '缺少运单参数，无法维护装卸货凭证', duration: 1800 })
    setTimeout(() => router.back(), 900)
    return
  }

  try {
    const [detail, records] = await Promise.all([
      fetchWaybillDetail(waybillId.value),
      fetchWaybillVouchers(waybillId.value),
    ])
    waybillNumber.value = waybillNumber.value || detail.waybillNumber
    if (detail.waybillStatus !== WAYBILL_STATUS.TRANSPORT) {
      toast.error({ msg: '该运单已截单，不可再装卸货', duration: 1800 })
      setTimeout(() => router.back(), 800)
      return
    }
    vouchers.value = records

    const target = records.find(item =>
      (recordVoucherId && item.waybillVoucherId === recordVoucherId)
      || (recordPathId && item.waybillPathId === recordPathId))
    if (target)
      voucherType.value = target.type

    await loadForType(voucherType.value)
  }
  catch (err) {
    loadError.value = err instanceof Error ? err.message : '加载失败'
  }
  finally {
    loading.value = false
  }
})

async function reloadPage() {
  loadError.value = ''
  loading.value = true
  try {
    await loadForType(voucherType.value)
  }
  finally {
    loading.value = false
  }
}

function validate() {
  if (!waybillNumber.value)
    return '缺少运单号，无法提交'
  if (uploadingCount.value > 0)
    return `还有 ${uploadingCount.value} 张图片上传中，请稍候`
  if (failedCount.value > 0)
    return `有 ${failedCount.value} 张图片上传失败，请重试或删除后再提交`
  if (!form.attachment.length)
    return '请上传凭证'
  if (!form.createTime)
    return '请选择上传时间'
  return ''
}

function submit() {
  if (submitting.value)
    return
  const message = validate()
  if (message) {
    toast.error({ msg: message, duration: 1800 })
    return
  }
  // 原型：确认框只展示一行提示「确认上传XX信息吗？」
  dialog.confirm({
    msg: `确认上传${typeLabel.value}信息吗？`,
    success: ({ action }) => {
      if (action === 'confirm')
        void doSubmit()
    },
  })
}

async function doSubmit() {
  if (submitting.value)
    return
  submitting.value = true
  submitError.value = ''
  try {
    await saveWaybillVoucher({
      waybillId: waybillId.value,
      waybillNumber: waybillNumber.value,
      waybillVoucherId: currentRecord.value?.waybillVoucherId || undefined,
      waybillPathId: currentRecord.value?.waybillPathId || undefined,
      type: voucherType.value,
      attachment: form.attachment,
      sceneAttachment: form.sceneAttachment,
      poundListAttachment: form.poundListAttachment,
      poundListQuantity: form.poundListQuantity,
      location: form.location,
      longitude: form.longitude,
      latitude: form.latitude,
      createTime: form.createTime,
    })
    DRAFTS.delete(draftKey.value)
    persistDrafts()
    leaveWithoutDraft = true
    touched.value = false
    markWaybillChanged(waybillId.value)
    toast.success({ msg: `${typeLabel.value}已上传`, duration: 1400 })
    setTimeout(() => router.back(), 600)
  }
  catch (err) {
    submitError.value = err instanceof Error ? err.message : '保存失败，请重试'
    toast.error({ msg: submitError.value, duration: 2000 })
  }
  finally {
    submitting.value = false
  }
}

function retrySubmit() {
  void doSubmit()
}

function cancel() {
  if (submitting.value)
    return
  if (!hasDraft.value) {
    router.back()
    return
  }
  dialog.confirm({
    title: '放弃修改',
    msg: '当前填写尚未保存，确定离开吗？',
    success: ({ action }) => {
      if (action === 'confirm') {
        DRAFTS.delete(draftKey.value)
        persistDrafts()
        leaveWithoutDraft = true
        router.back()
      }
    },
  })
}

onUnload(() => {
  // 页面返回不清草稿：下次进来还能恢复；提交成功或主动放弃时已显式删除
  if (!leaveWithoutDraft)
    saveDraft()
})
</script>

<template>
  <view class="voucher-edit">
    <!-- 自绘导航栏（原型 .nav-bar：46px #2d7aff、返回箭头 + 居中标题，右留 28 抵消返回键宽） -->
    <view class="page-nav">
      <view class="page-nav__btn" @click="goBack">
        <view class="page-nav__back" />
      </view>
      <text class="page-nav__title">
        {{ navTitle }}
      </text>
      <view class="page-nav__btn" />
    </view>

    <view class="voucher-edit__body">
      <view v-if="loading" class="voucher-edit__loading">
        <wd-loading />
      </view>

      <view v-else-if="loadError" class="voucher-edit__error">
        <text class="voucher-edit__error-text">
          {{ loadError }}
        </text>
        <view class="voucher-edit__error-actions">
          <view class="voucher-edit__retry-btn" @click="reloadPage">
            重新加载
          </view>
          <view class="voucher-edit__retry-btn" @click="goBack">
            返回
          </view>
        </view>
      </view>

      <template v-else>
        <view class="voucher-edit__head">
          {{ pageTitle }}
        </view>

        <view class="voucher-edit__type-bar">
          <view
            v-for="option in typeOptions"
            :key="option.value"
            class="voucher-edit__type-item"
            :class="{
              'is-active': voucherType === option.value,
              'is-loading': loadingRecord,
            }"
            @click="switchType(option.value)"
          >
            {{ option.label }}
          </view>
        </view>

        <view v-if="loadingRecord" class="voucher-edit__tip">
          <wd-loading size="14px" />
          <text class="voucher-edit__tip-text">
            正在加载该运单的{{ typeLabel }}记录…
          </text>
        </view>
        <view v-else-if="recordTip" class="voucher-edit__tip voucher-edit__tip--warn">
          <text class="voucher-edit__tip-text">
            {{ recordTip }}
          </text>
        </view>

        <voucher-upload
          v-model="form.attachment"
          label="凭证"
          :required="true"
          :max="6"
          :disabled="submitting"
          variant="card"
          :folder-type="UPLOAD_FOLDER.WAYBILL"
          @state-change="onUploadState('voucher', $event)"
        />
        <voucher-upload
          v-model="form.sceneAttachment"
          label="人车合影"
          :max="6"
          :disabled="submitting"
          variant="card"
          :folder-type="UPLOAD_FOLDER.WAYBILL"
          @state-change="onUploadState('scene', $event)"
        />
        <voucher-upload
          v-model="form.poundListAttachment"
          label="磅单"
          :max="6"
          :disabled="submitting"
          variant="card"
          :folder-type="UPLOAD_FOLDER.WAYBILL"
          @state-change="onUploadState('weigh', $event)"
        />

        <view class="voucher-edit__fields">
          <view class="voucher-edit__row">
            <text class="voucher-edit__label">
              位置
            </text>
            <view class="voucher-edit__field">
              <input v-model="form.location" class="voucher-edit__input" placeholder="请输入位置">
              <view class="voucher-edit__map-btn" @click="chooseLocation">
                地图选点
              </view>
            </view>
          </view>

          <view class="voucher-edit__row">
            <text class="voucher-edit__label">
              纬度
            </text>
            <view class="voucher-edit__field">
              <input
                :value="String(form.latitude ?? '')"
                class="voucher-edit__input"
                placeholder="请输入纬度"
                @input="(e: any) => { form.latitude = Number(e.detail.value) || undefined }"
              >
            </view>
          </view>

          <view class="voucher-edit__row">
            <text class="voucher-edit__label">
              经度
            </text>
            <view class="voucher-edit__field">
              <input
                :value="String(form.longitude ?? '')"
                class="voucher-edit__input"
                placeholder="请输入经度"
                @input="(e: any) => { form.longitude = Number(e.detail.value) || undefined }"
              >
            </view>
          </view>

          <view class="voucher-edit__row">
            <text class="voucher-edit__label">
              磅重
            </text>
            <view class="voucher-edit__field">
              <input
                :value="String(form.poundListQuantity ?? '')"
                class="voucher-edit__input"
                placeholder="请输入磅重"
                @input="(e: any) => { onPoundInput(e.detail.value) }"
              >
            </view>
          </view>

          <view class="voucher-edit__row" @click="openTimePicker">
            <text class="voucher-edit__label voucher-edit__label--req">
              上传时间
            </text>
            <view class="voucher-edit__field">
              <text class="voucher-edit__time-text" :class="{ 'is-placeholder': !form.createTime }">
                {{ form.createTime || '请选择上传时间' }}
              </text>
              <text class="voucher-edit__arrow">
                &gt;
              </text>
            </view>
          </view>
        </view>

        <view v-if="originTime" class="voucher-edit__hint">
          原上传时间：{{ originTime }}，保存后以当前填写时间为准
        </view>

        <view v-if="submitError" class="voucher-edit__submit-error">
          <text class="voucher-edit__submit-error-text">
            保存失败：{{ submitError }}，填写内容已保留
          </text>
          <text class="voucher-edit__submit-retry" @click="retrySubmit">
            重试
          </text>
        </view>

        <view class="voucher-edit__btns">
          <view class="voucher-edit__btn-cancel" :class="{ 'is-disabled': submitting }" @click="cancel">
            取消
          </view>
          <view class="voucher-edit__btn-submit" :class="{ 'is-disabled': submitting }" @click="submit">
            {{ submitting ? '上传中…' : '确定上传' }}
          </view>
        </view>
      </template>
    </view>

    <!-- 上传时间：日期时间滚轮（原型 TmsDatepicker） -->
    <wd-datetime-picker
      v-model="timePickerValue"
      v-model:visible="timePickerVisible"
      type="datetime"
      title="选择上传时间"
      @confirm="onTimeConfirm"
    />
  </view>
</template>

<style scoped>
.voucher-edit {
  min-height: 100vh;
  background: #f7f7f7;
}

/* 自绘导航栏（原型 .nav-bar：46px #2d7aff、返回箭头 + 居中标题，右留 28 抵消返回键宽） */
.page-nav {
  position: sticky;
  top: 0;
  z-index: 10;
  display: flex;
  align-items: center;
  box-sizing: content-box;
  height: 46px;
  padding: var(--status-bar-height, 0px) 10px 0;
  color: #fff;
  background: #2d7aff;
}

.page-nav__btn {
  display: flex;
  flex-shrink: 0;
  align-items: center;
  justify-content: center;
  width: 28px;
  height: 28px;
}

.page-nav__btn:active {
  opacity: 0.75;
}

.page-nav__back {
  width: 11px;
  height: 11px;
  border-left: 2px solid #fff;
  border-bottom: 2px solid #fff;
  border-radius: 1px;
  transform: rotate(45deg);
}

.page-nav__title {
  flex: 1;
  overflow: hidden;
  font-size: 17px;
  font-weight: 600;
  text-align: center;
  white-space: nowrap;
  text-overflow: ellipsis;
}

/* 原型 .content：padding 12px */
.voucher-edit__body {
  padding: 12px 12px calc(12px + env(safe-area-inset-bottom));
}

.voucher-edit__loading {
  padding-top: 120px;
  text-align: center;
}

.voucher-edit__error {
  display: flex;
  flex-direction: column;
  align-items: center;
  gap: 12px;
  padding-top: 110px;
}

.voucher-edit__error-text {
  font-size: 14px;
  color: #999;
}

.voucher-edit__error-actions {
  display: flex;
  gap: 12px;
}

.voucher-edit__retry-btn {
  padding: 7px 18px;
  font-size: 14px;
  color: #2d7aff;
  border: 1px solid #2d7aff;
  border-radius: 4px;
}

/* 原型 .edit-head */
.voucher-edit__head {
  padding: 4px 2px 10px;
  font-size: 16px;
  font-weight: 700;
  color: #222;
}

/* 原型 .type-bar / .type-item */
.voucher-edit__type-bar {
  display: flex;
  gap: 10px;
  margin-bottom: 12px;
}

.voucher-edit__type-item {
  flex: 1;
  height: 40px;
  font-size: 15px;
  line-height: 38px;
  color: #666;
  text-align: center;
  background: #fff;
  border: 1px solid #e5e5e5;
  border-radius: 20px;
}

.voucher-edit__type-item.is-active {
  font-weight: 600;
  color: #2d7aff;
  background: #eef4ff;
  border-color: #2d7aff;
}

.voucher-edit__type-item.is-loading {
  opacity: 0.6;
}

.voucher-edit__tip {
  display: flex;
  align-items: center;
  gap: 8px;
  padding: 8px 12px;
  margin-bottom: 12px;
  background: #f5f8ff;
  border-radius: 8px;
}

.voucher-edit__tip--warn {
  background: #fff8e8;
}

.voucher-edit__tip-text {
  flex: 1;
  font-size: 12px;
  line-height: 1.6;
  color: #7a8699;
}

.voucher-edit__tip--warn .voucher-edit__tip-text {
  color: #b7791f;
}

/* 原型 .form-card */
.voucher-edit__fields {
  margin-bottom: 12px;
  overflow: hidden;
  background: #fff;
  border-radius: 10px;
}

/* 原型 .form-row */
.voucher-edit__row {
  display: flex;
  align-items: center;
  min-height: 50px;
  padding: 12px 14px;
  border-bottom: 1px solid #f0f0f0;
}

.voucher-edit__row:last-child {
  border-bottom: none;
}

/* 原型 .form-label（宽 84，必填 `*` 绝对定位在左侧） */
.voucher-edit__label {
  position: relative;
  flex-shrink: 0;
  width: 84px;
  font-size: 15px;
  color: #222;
}

.voucher-edit__label--req::before {
  position: absolute;
  top: 0;
  left: -10px;
  color: #f5222d;
  content: '*';
}

/* 原型 .form-body */
.voucher-edit__field {
  display: flex;
  flex: 1;
  align-items: center;
  min-width: 0;
}

/* 原型 .form-input */
.voucher-edit__input {
  flex: 1;
  min-width: 0;
  font-size: 15px;
  color: #222;
  background: transparent;
  border: none;
  outline: none;
}

/* 原型 .form-value + .form-arrow */
.voucher-edit__time-text {
  flex: 1;
  overflow: hidden;
  font-size: 15px;
  color: #222;
  white-space: nowrap;
  text-overflow: ellipsis;
}

.voucher-edit__time-text.is-placeholder {
  color: #bbb;
}

.voucher-edit__arrow {
  flex-shrink: 0;
  margin-left: 4px;
  font-size: 18px;
  line-height: 1;
  color: #bbb;
}

/* 原型 .map-btn */
.voucher-edit__map-btn {
  flex-shrink: 0;
  height: 28px;
  padding: 0 12px;
  margin-left: 8px;
  font-size: 13px;
  line-height: 26px;
  color: #2d7aff;
  background: #fff;
  border: 1px solid #2d7aff;
  border-radius: 14px;
}

.voucher-edit__map-btn:active {
  background: #f0f6ff;
}

.voucher-edit__hint {
  margin: -4px 2px 12px;
  font-size: 12px;
  line-height: 1.4;
  color: #999;
}

.voucher-edit__submit-error {
  display: flex;
  align-items: center;
  justify-content: space-between;
  gap: 8px;
  padding: 10px 12px;
  margin-bottom: 12px;
  background: #fff1f0;
  border-radius: 8px;
}

.voucher-edit__submit-error-text {
  flex: 1;
  font-size: 12px;
  line-height: 1.5;
  color: #cf1322;
}

.voucher-edit__submit-retry {
  flex-shrink: 0;
  padding: 3px 12px;
  font-size: 13px;
  color: #fff;
  background: #2d7aff;
  border-radius: 12px;
}

/* 原型 .edit-btns：取消 flex 1 / 确定上传 flex 2，高 46、圆角 6 */
.voucher-edit__btns {
  display: flex;
  gap: 12px;
  padding-bottom: 8px;
}

.voucher-edit__btn-cancel,
.voucher-edit__btn-submit {
  font-size: 16px;
  line-height: 46px;
  text-align: center;
  border-radius: 6px;
}

.voucher-edit__btn-cancel {
  flex: 1;
  height: 46px;
  color: #666;
  background: #fff;
  border: 1px solid #ddd;
}

.voucher-edit__btn-submit {
  flex: 2;
  height: 46px;
  font-weight: 500;
  color: #fff;
  background: #2d7aff;
  box-shadow: 0 4px 12px rgba(45, 122, 255, 0.25);
}

.voucher-edit__btn-submit:active {
  background: #1e6ef5;
}

.voucher-edit__btn-cancel.is-disabled,
.voucher-edit__btn-submit.is-disabled {
  opacity: 0.6;
}

.dark .voucher-edit {
  background: var(--wot-dark-background, #121212);
}

.dark .voucher-edit__head,
.dark .voucher-edit__label,
.dark .voucher-edit__input,
.dark .voucher-edit__time-text {
  color: rgba(255, 255, 255, 0.9);
}

.dark .voucher-edit__fields {
  background: var(--wot-dark-background2, #1a1a1a);
}

.dark .voucher-edit__row {
  border-bottom-color: rgba(255, 255, 255, 0.08);
}

.dark .voucher-edit__type-item {
  background: transparent;
  border-color: rgba(255, 255, 255, 0.16);
}

.dark .voucher-edit__btn-cancel {
  background: transparent;
  border-color: rgba(255, 255, 255, 0.16);
}
</style>
