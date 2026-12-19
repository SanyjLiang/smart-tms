<script lang="ts" setup>
import type { OptionSheetItem } from './types'
import type { ExpenseScene } from '@/api/business/types'
import { computed, onMounted, ref, watch } from 'vue'
import { fetchVehicleNameList } from '@/api/business/expense'
import { useExpenseForm } from '@/composables/useExpenseForm'
import { useGlobalToast } from '@/composables/useGlobalToast'
import { formatDate } from '@/utils/format'
import FormRow from './form-row.vue'
import OptionSheet from './option-sheet.vue'

/**
 * 费用上报 / 申请页面外壳（内部组件，不是页面）。
 *
 * 严格对齐原型 driver/report/transit-*.html：
 * 单张白卡（圆角 10）+ 行高 56 的字段行（标签 86px）+ 底部整宽提交按钮（`FormActionBar` solid 形态）；
 * 提交后原地切到「上报成功」完成页（继续上报 / 返回费用上报）。
 * 各场景的差异字段（当前余额 / 支出油卡 / 油卡余额 / 加油类型 / 升数 / 充值油卡）
 * 通过 `after-vehicle`、`after-amount` 两个插槽塞进来，插槽参数暴露 form 与费用项操作。
 */
interface Props {
  scene: ExpenseScene
  waybillId?: string
  waybillNumber?: string
  vehicleId?: string
  vehicleNumber?: string
  /** 完成页文案里的费用名称：现金费用 / 加油费用 / ETC费用 / 尿素费用 / 出车款 / 油卡充值 */
  subject: string
  /** 金额行标题：费用金额 / 申请金额 */
  amountLabel?: string
  /** 上报场景显示「费用项」行（申请场景没有费用项） */
  showFeeItem?: boolean
  submitText?: string
  /** 进入来源：report=费用上报链路；waybill=运单在途费用（原型完成页按钮差异） */
  from?: 'report' | 'waybill'
}

const props = withDefaults(defineProps<Props>(), {
  waybillId: '',
  waybillNumber: '',
  vehicleId: '',
  vehicleNumber: '',
  amountLabel: '费用金额',
  showFeeItem: false,
  submitText: '提交',
  from: 'report',
})

const router = useRouter()
const toast = useGlobalToast()

const {
  form,
  categories,
  needOilCard,
  attachmentRequired,
  submitting,
  loadCategories,
  selectCategory,
  selectOilCard,
  validate,
  submit,
} = useExpenseForm(props.scene)

onMounted(() => {
  void loadCategories().catch(err => toast.error(err instanceof Error ? err.message : '费用项加载失败'))
})

watch(
  () => [props.waybillId, props.waybillNumber, props.vehicleId, props.vehicleNumber] as const,
  ([waybillId, waybillNumber, vehicleId, vehicleNumber]) => {
    if (form.vehicleId && vehicleId !== form.vehicleId)
      form.oilCardId = ''
    form.waybillId = waybillId
    form.waybillNumber = waybillNumber
    form.vehicleId = vehicleId
    form.vehicleNumber = vehicleNumber
  },
  { immediate: true },
)

/* ==================== 车辆（无运单时按原型可选车） ==================== */

const vehicleVisible = ref(false)
const vehicleOptions = ref<OptionSheetItem[]>([])

async function openVehicle() {
  // 批注：运单带出的车辆是只读的，只有「暂无运单直接上报」才允许选车（原型 picker-vehicle）
  if (form.vehicleId)
    return
  vehicleVisible.value = true
  if (vehicleOptions.value.length)
    return
  try {
    // 走数据选择接口 `GET /data-selection/vehicle-name-list`（后端只给 id + 车牌）
    const rows = await fetchVehicleNameList({ pageNum: 1, pageSize: 50 })
    vehicleOptions.value = rows.map(row => ({ label: row.name, value: row.id }))
  }
  catch (err) {
    toast.error({ msg: err instanceof Error ? err.message : '车辆加载失败', duration: 1800 })
  }
}

function pickVehicle(id: string) {
  const hit = vehicleOptions.value.find(item => item.value === id)
  if (!hit)
    return
  form.vehicleId = hit.value
  form.vehicleNumber = hit.label
}

/* ==================== 费用项 ==================== */

const feeItemVisible = ref(false)

const feeItemOptions = computed(() => categories.value.map(item => ({
  label: item.categoryName,
  value: item.categoryId,
})))

function onSelectFeeItem(categoryId: string) {
  const hit = categories.value.find(item => item.categoryId === categoryId)
  if (hit)
    selectCategory(hit)
}

/* ==================== 金额 ==================== */

const amountText = ref('')

function onAmountInput(event: { detail: { value: string } }) {
  const raw = event?.detail?.value ?? ''
  amountText.value = raw
  const num = Number(raw)
  form.amount = raw === '' || Number.isNaN(num) ? undefined : num
}

/* ==================== 费用时间 ==================== */

const timeVisible = ref(false)
const timeValue = ref(Date.now())

function openTime() {
  const parsed = Date.parse(form.createTime.replace(' ', 'T'))
  timeValue.value = Number.isNaN(parsed) ? Date.now() : parsed
  timeVisible.value = true
}

function onTimeConfirm(payload: { value: number | string }) {
  timeVisible.value = false
  const text = formatDate(payload?.value, true)
  if (text !== '--')
    form.createTime = `${text}:00`
}

/* ==================== 凭证 ==================== */

const attachmentFiles = computed({
  get: () => form.attachment,
  set: (files) => {
    form.attachment = files
  },
})

/* ==================== 提交 / 完成页 ==================== */

const done = ref(false)
const uploadState = ref({ uploading: 0, failed: 0 })

const showBack = computed(() => props.from !== 'waybill')
const showAgain = computed(() => props.from !== 'report')

async function onSubmit() {
  if (submitting.value)
    return
  if (uploadState.value.uploading || uploadState.value.failed) {
    toast.error(uploadState.value.uploading ? '请等待凭证上传完成' : '请重试或移除上传失败的凭证')
    return
  }
  const message = validate()
  if (message) {
    toast.error({ msg: message, duration: 1800 })
    return
  }
  try {
    await submit()
    done.value = true
  }
  catch (err) {
    toast.error({ msg: err instanceof Error ? err.message : '提交失败，请重试', duration: 1800 })
  }
}

/** 继续上报：清空本页所有填写内容，停留在表单状态 */
function resetForm() {
  form.categoryId = ''
  form.categoryName = ''
  form.payMode = undefined
  form.amount = undefined
  amountText.value = ''
  form.fuelType = undefined
  form.oilConsumption = undefined
  form.oilCardId = ''
  form.remark = ''
  form.attachment = []
  form.createTime = `${formatDate(Date.now(), true)}:00`
  done.value = false
}

/** 返回费用上报：上报链路是「费用上报 → 选择运单 → 表单」，回退两步即可 */
function goBackToHub() {
  if (getCurrentPages().length > 2) {
    uni.navigateBack({ delta: 2 })
    return
  }
  router.push({ name: 'expense-hub' })
}

onMounted(() => {
  form.createTime = `${formatDate(Date.now(), true)}:00`
})
</script>

<template>
  <view class="expense-page">
    <!-- 表单 -->
    <view v-if="!done" class="expense-page__body">
      <view class="form-card">
        <form-row v-if="form.waybillId" label="关联运单" :value="form.waybillNumber || form.waybillId" />
        <form-row
          v-if="showFeeItem"
          label="费用项"
          required
          arrow
          clickable
          :placeholder="!form.categoryName"
          :value="form.categoryName || '请选择费用项'"
          @click="feeItemVisible = true"
        />
        <form-row
          label="车辆"
          required
          :arrow="!form.vehicleId"
          :clickable="!form.vehicleId"
          :value="form.vehicleNumber || '--'"
          @click="openVehicle"
        />

        <slot
          name="after-vehicle"
          :form="form"
          :categories="categories"
          :need-oil-card="needOilCard"
          :select-category="selectCategory"
          :select-oil-card="selectOilCard"
        />

        <form-row :label="amountLabel" required>
          <input
            class="expense-input"
            type="number"
            :value="amountText"
            :placeholder="`请输入${amountLabel}`"
            placeholder-style="color: #bbbbbb"
            @input="onAmountInput"
          >
        </form-row>

        <slot name="after-amount" :form="form" />

        <form-row
          label="费用时间"
          arrow
          clickable
          :value="form.createTime"
          @click="openTime"
        />

        <form-row label="凭证" :required="attachmentRequired" top>
          <voucher-upload
            v-model="attachmentFiles"
            folder-type="expense"
            @state-change="uploadState = $event"
            hide-head
            :max="1"
            :required="attachmentRequired"
          />
        </form-row>

        <form-row label="备注" top>
          <view class="remark">
            <textarea
              v-model="form.remark"
              class="remark__area"
              :maxlength="140"
              placeholder="请输入备注"
              placeholder-style="color: #bbbbbb"
            />
            <text class="remark__count">
              {{ form.remark.length }}/140
            </text>
          </view>
        </form-row>
      </view>

      <form-action-bar
        variant="solid"
        :submit-text="submitText"
        :loading="submitting"
        @submit="onSubmit"
      />
    </view>

    <!-- 提交完成页 -->
    <view v-else class="done">
      <view class="done__icon">
        <text class="done__check">
          ✓
        </text>
      </view>
      <text class="done__title">
        上报成功
      </text>
      <text class="done__text">
        您的费用已上报成功,请等待审核{{ '\n' }}如需继续上报{{ subject }},请点击"继续上报"
      </text>
      <view class="done__btns">
        <view v-if="showBack" class="done__btn done__btn--back" @click="goBackToHub">
          返回费用上报
        </view>
        <view v-if="showAgain" class="done__btn done__btn--go" @click="resetForm">
          继续上报
        </view>
      </view>
    </view>

    <option-sheet
      v-model:visible="vehicleVisible"
      title="请选择车辆"
      :options="vehicleOptions"
      empty-text="暂无可选车辆"
      @select="pickVehicle"
    />

    <option-sheet
      v-model:visible="feeItemVisible"
      title="请选择费用项"
      :options="feeItemOptions"
      @select="onSelectFeeItem"
    />

    <wd-datetime-picker
      v-model="timeValue"
      v-model:visible="timeVisible"
      type="datetime"
      title="选择费用时间"
      @confirm="onTimeConfirm"
    />
  </view>
</template>

<style scoped>
.expense-page {
  min-height: 100vh;
  padding-bottom: 24px;
  background: #f5f6f8;
}

/* ===== 表单卡（原型 .form-card） ===== */
.form-card {
  margin: 12px 12px 0;
  padding: 0 16px;
  background: #fff;
  border-radius: 10px;
}

/* ===== 备注 ===== */
.remark {
  position: relative;
  flex: 1;
  min-width: 0;
}

.remark__area {
  width: 100%;
  height: 74px;
  font-size: 15px;
  line-height: 1.4;
  color: #333;
  background: transparent;
}

.remark__count {
  position: absolute;
  right: 0;
  bottom: 0;
  font-size: 12px;
  color: #bbb;
}

/* ===== 提交按钮：统一用 <FormActionBar variant="solid">（原型 .submit-btn 规格） ===== */

/* ===== 完成页（原型 .done-view） ===== */
.done {
  display: flex;
  flex-direction: column;
  min-height: calc(100vh - 82px);
  padding: 48px 24px 24px;
  margin: 12px 12px 0;
  background: #fff;
  border-radius: 10px;
}

.done__icon {
  display: flex;
  align-self: center;
  align-items: center;
  justify-content: center;
  width: 60px;
  height: 60px;
  background: #2d7aff;
  border-radius: 50%;
}

.done__check {
  font-size: 32px;
  line-height: 1;
  color: #fff;
}

.done__title {
  margin-top: 16px;
  font-size: 21px;
  font-weight: 700;
  color: #222;
  text-align: center;
}

.done__text {
  margin-top: 28px;
  font-size: 16px;
  line-height: 1.7;
  color: #999;
  text-align: center;
  white-space: pre-line;
}

.done__btns {
  display: flex;
  gap: 14px;
  padding-top: 24px;
  margin-top: auto;
}

.done__btn {
  height: 48px;
  font-size: 16px;
  line-height: 48px;
  color: #fff;
  text-align: center;
  background: #3d8bff;
  border-radius: 6px;
}

.done__btn:active { opacity: 0.9; }

.done__btn--back {
  flex-shrink: 0;
  width: 120px;
}

.done__btn--go { flex: 1; }
</style>
