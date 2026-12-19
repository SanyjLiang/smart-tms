<template>
  <el-config-provider :z-index="3100">
    <el-dialog
      v-model="visible"
      title="分配司机"
      width="min(920px, 94vw)"
      top="5vh"
      class="dispatch-dialog"
      append-to-body
      :close-on-click-modal="false"
      :close-on-press-escape="!submitting"
      :show-close="!submitting"
      @closed="emit('closed')"
    >
      <div v-if="loading" v-loading="true" class="dispatch-loading" aria-label="正在加载订单" />
      <el-result v-else-if="!snapshot && error" icon="error" :title="error">
        <template #extra>
          <el-button @click="load">重新查询</el-button>
        </template>
      </el-result>
      <template v-else-if="snapshot">
        <el-alert v-if="notice" :title="notice" type="success" show-icon :closable="false" />
        <el-descriptions :column="2" border class="dispatch-summary">
          <el-descriptions-item label="订单号">{{ snapshot.order.orderNo }}</el-descriptions-item>
          <el-descriptions-item label="货主">{{ snapshot.order.consignor }}</el-descriptions-item>
          <el-descriptions-item label="运输类型">{{
            snapshot.order.transportType
          }}</el-descriptions-item>
          <el-descriptions-item label="路线">{{ routeText }}</el-descriptions-item>
          <el-descriptions-item label="装货地点 / 时间">
            {{ snapshot.order.placingLocation || '—' }} / {{ snapshot.order.loadTime || '—' }}
          </el-descriptions-item>
          <el-descriptions-item label="卸货地点 / 时间">
            {{ snapshot.order.unloadingLocation || '—' }} / {{ snapshot.order.unloadTime || '—' }}
          </el-descriptions-item>
        </el-descriptions>

        <el-alert
          v-if="!hasRemaining"
          title="该订单已无剩余货物可分配"
          type="info"
          :closable="false"
        />
        <el-form
          ref="formRef"
          :model="form"
          :rules="rules"
          :disabled="submitting || !hasRemaining"
          label-position="top"
        >
          <h3>分配货物</h3>
          <el-table :data="goods" row-key="orderGoodsId" border size="small">
            <el-table-column prop="name" label="货物名称" min-width="125" />
            <el-table-column prop="unit" label="单位" width="70" />
            <el-table-column prop="total" label="总量" min-width="80" />
            <el-table-column prop="remaining" label="剩余量" min-width="80" />
            <el-table-column label="本单分配量" min-width="185">
              <template #default="{ row, $index }">
                <el-form-item :error="goodsErrors[row.orderGoodsId]" class="dispatch-quantity">
                  <el-input-number
                    :id="`dispatch-quantity-${$index}`"
                    v-model="row.quantity"
                    :aria-label="`${row.name}本单分配量`"
                    :step="1"
                    :controls="false"
                    :disabled="row.remaining <= 0"
                    @change="delete goodsErrors[row.orderGoodsId]"
                  />
                </el-form-item>
              </template>
            </el-table-column>
            <el-table-column prop="remark" label="货物备注" min-width="110" />
          </el-table>

          <h3>调度信息</h3>
          <div class="dispatch-fields">
            <el-form-item label="司机" prop="driverId">
              <el-select
                id="dispatch-driverId"
                v-model="form.driverId"
                filterable
                placeholder="请选择司机"
              >
                <el-option v-for="item in snapshot.drivers" :key="item.value" v-bind="item" />
              </el-select>
            </el-form-item>
            <el-form-item label="车辆" prop="vehicleId">
              <el-select
                id="dispatch-vehicleId"
                v-model="form.vehicleId"
                filterable
                placeholder="请选择车辆"
                no-data-text="当前企业暂无可用车辆"
              >
                <el-option v-for="item in snapshot.vehicles" :key="item.value" v-bind="item" />
              </el-select>
            </el-form-item>
            <el-form-item label="车队">
              <el-select v-model="form.fleetId" filterable clearable placeholder="请选择车队">
                <el-option v-for="item in snapshot.fleets" :key="item.value" v-bind="item" />
              </el-select>
            </el-form-item>
            <el-form-item label="业务日期" prop="businessDate">
              <el-date-picker
                id="dispatch-businessDate"
                v-model="form.businessDate"
                type="date"
                value-format="YYYY-MM-DD"
              />
            </el-form-item>
            <el-form-item label="结算方式" prop="settleMode">
              <el-select id="dispatch-settleMode" v-model="form.settleMode">
                <el-option v-for="item in SETTLEMENT_MODES" :key="item.value" v-bind="item" />
              </el-select>
            </el-form-item>
            <el-form-item label="运输方式" prop="transportMode">
              <el-select id="dispatch-transportMode" v-model="form.transportMode">
                <el-option v-for="item in TRANSPORT_MODES" :key="item.value" v-bind="item" />
              </el-select>
            </el-form-item>
            <el-form-item label="装货时间" prop="loadTime">
              <el-date-picker
                id="dispatch-loadTime"
                v-model="form.loadTime"
                type="datetime"
                value-format="YYYY-MM-DD HH:mm:ss"
              />
            </el-form-item>
            <el-form-item label="卸货时间" prop="unloadTime">
              <el-date-picker
                id="dispatch-unloadTime"
                v-model="form.unloadTime"
                type="datetime"
                value-format="YYYY-MM-DD HH:mm:ss"
              />
            </el-form-item>
            <el-form-item
              v-for="field in amountFields"
              :key="field.prop"
              :label="field.label"
              :prop="field.prop"
            >
              <el-input-number
                :id="`dispatch-${field.prop}`"
                v-model="form[field.prop]"
                :controls="false"
              />
            </el-form-item>
            <el-form-item label="费用项目" prop="costItemId">
              <CostItemSelect
                id="dispatch-costItemId"
                v-model="form.costItemId"
                placeholder="请选择费用项目"
              />
            </el-form-item>
            <el-form-item label="附加费用（元）" prop="costAmount">
              <el-input-number
                id="dispatch-costAmount"
                v-model="form.costAmount"
                :controls="false"
                :min="0"
                :precision="2"
              />
            </el-form-item>
            <el-form-item label="备注" class="dispatch-remark">
              <el-input v-model="form.remark" type="textarea" :rows="2" />
            </el-form-item>
          </div>
        </el-form>
        <el-alert v-if="error" :title="error" type="error" show-icon :closable="false" />
      </template>
      <template #footer>
        <el-button :disabled="submitting" @click="visible = false">关闭</el-button>
        <el-button v-if="hasRemaining" :disabled="submitting" @click="submit(true)"
          >分配并继续</el-button
        >
        <el-button
          type="primary"
          :disabled="!hasRemaining"
          :loading="submitting"
          @click="submit(false)"
        >
          确认分配
        </el-button>
      </template>
    </el-dialog>
  </el-config-provider>
</template>

<script setup lang="ts">
import { computed, nextTick, reactive, ref, watch } from 'vue'
import { ElMessage, type FormInstance, type FormRules } from 'element-plus'
import {
  isDispatchNumber,
  SETTLEMENT_MODES,
  TRANSPORT_MODES,
  type DispatchGoods,
  type DispatchRequest
} from '@/apis/order/dispatch'
import { useOrderDispatchStore } from '@/stores/order-dispatch'
import { nowText } from '@/utils/local-store'
import CostItemSelect from '@/components/cost-item-select/CostItemSelect.vue'

const props = defineProps<{ orderId?: DispatchRequest['orderId'] }>()
const visible = defineModel<boolean>({ required: true })
const store = useOrderDispatchStore()
const emit = defineEmits<{
  scheduled: [result: Awaited<ReturnType<typeof store.schedule>>]
  closed: []
}>()

type DispatchForm = Omit<
  DispatchRequest,
  'orderId' | 'goodsFormList' | 'driverId' | 'vehicleId'
> & {
  driverId?: DispatchRequest['driverId']
  vehicleId?: DispatchRequest['vehicleId']
}
type GoodsRow = DispatchGoods & { quantity?: number }

const formRef = ref<FormInstance>()
const snapshot = ref<Awaited<ReturnType<typeof store.load>>>()
const goods = ref<GoodsRow[]>([])
const goodsErrors = ref<Record<string, string>>({})
const form = reactive<DispatchForm>(initialForm())
const loading = ref(false)
const submitting = ref(false)
const error = ref('')
const notice = ref('')
const hasRemaining = computed(() => goods.value.some((item) => item.remaining > 0))
const routeText = computed(() => {
  const order = snapshot.value?.order
  if (!order) return '—'
  const stops = [...(order.sourceOrder?.pathList ?? [])]
    .sort((a, b) => a.type - b.type)
    .map(({ provinceName, cityName, districtName, address }) =>
      [provinceName, cityName, districtName, address].filter(Boolean).join('')
    )
    .filter(Boolean)
  return (
    (stops.length ? stops : [order.placingLocation, order.unloadingLocation].filter(Boolean)).join(
      ' → '
    ) || '—'
  )
})

const amountFields = [
  { prop: 'cashAmount', label: '现金运费（元）' },
  { prop: 'oilCardAmount', label: '油卡金额（元）' },
  { prop: 'receiveAmount', label: '收款金额（元）' }
] as const
const amountRule = {
  required: true,
  validator: (_: unknown, value: unknown, done: (error?: Error) => void) => {
    done(isDispatchNumber(value, 2) ? undefined : new Error('请输入非负金额，最多两位小数'))
  }
}
const rules: FormRules<DispatchForm> = {
  driverId: [{ required: true, message: '请选择司机' }],
  vehicleId: [{ required: true, message: '请选择车辆' }],
  businessDate: [{ required: true, message: '请选择业务日期' }],
  settleMode: [{ required: true, message: '请选择结算方式' }],
  transportMode: [{ required: true, message: '请选择运输方式' }],
  loadTime: [{ required: true, message: '请选择装货时间' }],
  unloadTime: [
    { required: true, message: '请选择卸货时间' },
    {
      validator: (_, value, done) =>
        done(
          form.loadTime && value < form.loadTime ? new Error('卸货时间不能早于装货时间') : undefined
        )
    }
  ],
  cashAmount: [amountRule],
  oilCardAmount: [amountRule],
  receiveAmount: [amountRule],
  costAmount: [amountRule],
  costItemId: [
    {
      validator: (_: unknown, value: unknown, done: (error?: Error) => void) => {
        if (Number(form.costAmount ?? 0) <= 0 || value) return done()
        done(new Error('填写附加费用时必须选择费用项目'))
      }
    }
  ]
}

function initialForm(): DispatchForm {
  const order = snapshot.value?.order
  return {
    driverId: undefined,
    vehicleId: undefined,
    fleetId: undefined,
    businessDate: nowText().slice(0, 10),
    settleMode: 10,
    transportMode: 10,
    loadTime: order?.loadTime ?? '',
    unloadTime: order?.unloadTime ?? '',
    cashAmount: order?.freightAmount ?? 0,
    oilCardAmount: 0,
    receiveAmount: order?.receiveAmount ?? 0,
    costItemId: undefined,
    costAmount: 0,
    remark: ''
  }
}

function resetForm(items: DispatchGoods[]) {
  goods.value = items.map((item) => ({ ...item, quantity: 0 }))
  goodsErrors.value = {}
  Object.assign(form, initialForm())
  void nextTick(() => formRef.value?.clearValidate())
}

let loadId = 0
async function load() {
  const id = ++loadId
  snapshot.value = undefined
  goods.value = []
  error.value = ''
  notice.value = ''
  loading.value = false
  if (!visible.value) return
  if (props.orderId == null) {
    error.value = '缺少订单 ID'
    return
  }
  loading.value = true
  try {
    const data = await store.load(props.orderId)
    if (id !== loadId) return
    snapshot.value = data
    resetForm(data.goods)
  } catch (cause) {
    if (id === loadId) error.value = (cause as Error).message || '订单加载失败'
  } finally {
    if (id === loadId) loading.value = false
  }
}

watch([visible, () => props.orderId], load, { immediate: true })

async function focusInput(id: string) {
  await nextTick()
  const input = document.getElementById(id)
  input?.scrollIntoView({ block: 'nearest' })
  input?.focus({ preventScroll: true })
}

function validateGoods() {
  const errors: Record<string, string> = {}
  for (const item of goods.value) {
    const quantity = item.quantity ?? 0
    const message = !isDispatchNumber(quantity, 3)
      ? '请输入非负数，最多三位小数'
      : quantity > item.remaining
        ? '分配量不能超过剩余量'
        : ''
    if (message) errors[item.orderGoodsId] = message
  }
  let firstInvalid = goods.value.findIndex((item) => errors[item.orderGoodsId])
  if (firstInvalid === -1 && !goods.value.some((item) => (item.quantity ?? 0) > 0)) {
    firstInvalid = goods.value.findIndex((item) => item.remaining > 0)
    const item = goods.value[firstInvalid]
    if (item) errors[item.orderGoodsId] = '请至少填写一项正数分配量'
  }
  goodsErrors.value = errors
  if (firstInvalid !== -1) void focusInput(`dispatch-quantity-${firstInvalid}`)
  return firstInvalid === -1
}

async function submit(continueDispatch: boolean) {
  const orderId = props.orderId
  if (submitting.value || orderId == null || !hasRemaining.value || !formRef.value) return
  error.value = ''
  notice.value = ''
  if (!validateGoods()) return
  submitting.value = true
  try {
    await formRef.value.validate()
  } catch (fields) {
    const first = Object.keys(fields as object)[0]
    submitting.value = false
    if (first) void focusInput(`dispatch-${first}`)
    return
  }
  try {
    const result = await store.schedule({
      ...form,
      orderId,
      driverId: form.driverId!,
      vehicleId: form.vehicleId!,
      fleetId: form.fleetId || undefined,
      goodsFormList: goods.value.flatMap(({ orderGoodsId, quantity, remark }) =>
        quantity ? [{ orderGoodsId, goodsQuantity: quantity, remark }] : []
      )
    })
    emit('scheduled', result)
    const success = result.waybillNumber ? `已生成运单 ${result.waybillNumber}` : '分配成功，已生成运单'
    if (continueDispatch && result.goods.some((item) => item.remaining > 0)) {
      resetForm(result.goods)
      notice.value = success
    } else {
      visible.value = false
      ElMessage.success(success)
    }
  } catch (cause) {
    error.value = (cause as Error).message || '分配失败，请稍后重试'
  } finally {
    submitting.value = false
  }
}
</script>

<style scoped>
:global(.el-dialog.dispatch-dialog) {
  max-height: 90vh;
  display: flex;
  flex-direction: column;
}
:global(.dispatch-dialog > .el-dialog__body) {
  overflow-y: auto;
  min-height: 0;
  padding: 2px;
}
.dispatch-loading {
  min-height: 120px;
}
.dispatch-summary {
  margin-bottom: 16px;
}
.dispatch-fields {
  display: grid;
  grid-template-columns: repeat(auto-fit, minmax(min(100%, 220px), 1fr));
  gap: 0 16px;
}
.dispatch-remark {
  grid-column: 1 / -1;
}
.dispatch-fields :deep(.el-date-editor),
.dispatch-fields :deep(.el-input-number),
.dispatch-quantity :deep(.el-input-number) {
  width: 100%;
}
.dispatch-quantity {
  margin: 0 0 16px;
}
</style>
