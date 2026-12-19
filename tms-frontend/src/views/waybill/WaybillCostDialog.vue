<template>
  <el-dialog
    v-model="visible"
    title="费用"
    width="min(880px, 94vw)"
    append-to-body
    destroy-on-close
    :close-on-click-modal="false"
    @open="initForm"
  >
    <div v-loading="loading" class="cost-dialog">
      <el-descriptions v-if="detail || waybill" :column="3" border size="small">
        <el-descriptions-item label="运单号">{{
          detail?.waybillNumber || waybill?.waybillNumber || '--'
        }}</el-descriptions-item>
        <el-descriptions-item label="订单号">{{
          detail?.orderNo || waybill?.orderNo || '--'
        }}</el-descriptions-item>
        <el-descriptions-item label="货主">{{
          detail?.shipperName || waybill?.shipperName || '--'
        }}</el-descriptions-item>
        <el-descriptions-item label="司机">{{
          detail?.driverName || waybill?.driverName || '--'
        }}</el-descriptions-item>
        <el-descriptions-item label="车辆">{{
          detail?.vehicleNumber || waybill?.vehicleNumber || '--'
        }}</el-descriptions-item>
        <el-descriptions-item label="创建时间">{{
          detail?.createTime || waybill?.createTime || '--'
        }}</el-descriptions-item>
      </el-descriptions>

      <el-tabs v-model="activeTab">
        <el-tab-pane label="运单-应付明细" name="payable">
          <el-table :data="payableRows" empty-text="暂无应付费用明细">
            <el-table-column prop="costItemName" label="费用名称" min-width="140" />
            <el-table-column label="应付金额" min-width="150">
              <template #default="{ row }">
                <el-input-number
                  v-model="row.costAmount"
                  :min="0"
                  :precision="2"
                  :step="100"
                  controls-position="right"
                  class="amount-input"
                />
              </template>
            </el-table-column>
            <el-table-column label="备注" min-width="200">
              <template #default="{ row }">
                <el-input v-model="row.remark" placeholder="请输入备注" maxlength="1000" />
              </template>
            </el-table-column>
          </el-table>
        </el-tab-pane>
        <el-tab-pane label="运单-应收明细" name="receivable">
          <el-table :data="receivableRows" empty-text="暂无应收费用明细">
            <el-table-column prop="costItemName" label="费用名称" min-width="140" />
            <el-table-column label="金额" min-width="150">
              <template #default="{ row }">
                <el-input-number
                  v-model="row.costAmount"
                  :min="0"
                  :precision="2"
                  :step="100"
                  controls-position="right"
                  class="amount-input"
                />
              </template>
            </el-table-column>
            <el-table-column label="备注" min-width="200">
              <template #default="{ row }">
                <el-input v-model="row.remark" placeholder="请输入备注" maxlength="1000" />
              </template>
            </el-table-column>
          </el-table>
        </el-tab-pane>
      </el-tabs>
    </div>

    <template #footer>
      <el-button @click="visible = false">取消</el-button>
      <el-button type="primary" :loading="submitting" @click="submit">提交</el-button>
    </template>
  </el-dialog>
</template>

<script setup lang="ts">
import { computed, ref } from 'vue'
import { ElMessage } from 'element-plus'
import { MOCK_BUSINESS_ENABLED } from '@/mocks'
import { getWaybillCostDetail, modifyWaybillCost } from '@/apis/waybill'
import type {
  WaybillFeeDetailVO,
  WaybillPayableCostVO,
  WaybillReceiveCostVO,
  WaybillVO
} from '@/apis/waybill/type'

const props = defineProps<{
  modelValue: boolean
  waybillId?: string | number
  waybill?: WaybillVO | null
}>()

const emit = defineEmits<{
  'update:modelValue': [value: boolean]
  success: []
}>()

const visible = computed({
  get: () => props.modelValue,
  set: (value: boolean) => emit('update:modelValue', value)
})

interface EditablePayable extends WaybillPayableCostVO {
  costAmount?: number
  remark?: string
}

interface EditableReceive extends WaybillReceiveCostVO {
  costAmount?: number
  remark?: string
}

const loading = ref(false)
const submitting = ref(false)
const activeTab = ref('payable')
const detail = ref<WaybillFeeDetailVO>()
const payableRows = ref<EditablePayable[]>([])
const receivableRows = ref<EditableReceive[]>([])

async function initForm() {
  detail.value = undefined
  payableRows.value = []
  receivableRows.value = []
  activeTab.value = 'payable'
  if (props.waybillId == null) return
  if (MOCK_BUSINESS_ENABLED) return
  loading.value = true
  try {
    const data = await getWaybillCostDetail(props.waybillId)
    detail.value = data
    payableRows.value = (data.costList ?? []).map((row) => ({ ...row }))
    receivableRows.value = (data.receiveCostList ?? []).map((row) => ({ ...row }))
  } catch (error) {
    ElMessage.error(error instanceof Error ? error.message : '运单费用加载失败')
  } finally {
    loading.value = false
  }
}

function validAmount(value: unknown) {
  return typeof value === 'number' && Number.isFinite(value) && value >= 0
}

async function submit() {
  if (props.waybillId == null || submitting.value) return
  const payable = payableRows.value.filter((row) => row.waybillCostId != null)
  const receivable = receivableRows.value.filter((row) => row.waybillReceiveCostId != null)
  if (![...payable, ...receivable].every((row) => validAmount(row.costAmount))) {
    ElMessage.warning('费用金额必须为非负数')
    return
  }
  submitting.value = true
  try {
    await modifyWaybillCost({
      waybillId: props.waybillId,
      costItemList: payable.map((row) => ({
        waybillCostId: row.waybillCostId as string | number,
        costAmount: row.costAmount as number,
        remark: row.remark?.trim() || undefined
      })),
      receiveCostItemList: receivable.map((row) => ({
        waybillReceiveCostId: row.waybillReceiveCostId as string | number,
        costAmount: row.costAmount as number,
        remark: row.remark?.trim() || undefined
      }))
    })
    ElMessage.success('费用已保存')
    visible.value = false
    emit('success')
  } catch (error) {
    ElMessage.error(error instanceof Error ? error.message : '保存费用失败')
  } finally {
    submitting.value = false
  }
}
</script>

<style scoped>
.cost-dialog {
  display: grid;
  gap: 14px;
}
.amount-input {
  width: 100%;
}
</style>
