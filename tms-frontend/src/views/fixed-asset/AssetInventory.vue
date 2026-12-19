<template>
  <section v-loading="locked" class="inventory">
    <div class="inventory__summary">
      <span v-if="detail.employeeList"
        >盘点人 {{ assetText('employeeList', detail.employeeList) }}</span
      >
      <span>未盘点 {{ totals.unchecked }} 项</span>
      <span>盘盈 {{ totals.gain }} 项</span>
      <span>盘亏 {{ totals.loss }} 项</span>
    </div>
    <el-table :data="items" row-key="itemId" border max-height="470" empty-text="暂无盘点明细">
      <el-table-column prop="assetNo" label="资产编号" min-width="125" />
      <el-table-column prop="assetName" label="资产名称" min-width="135" />
      <el-table-column label="盘点结果" min-width="132">
        <template #default="{ row }">
          <el-select
            v-if="!complete"
            v-model="row.status"
            :disabled="locked"
            :aria-label="`盘点结果 ${row.assetName || row.assetNo}`"
            @change="mark(row)"
          >
            <el-option v-for="option in inventoryStates" :key="option.value" v-bind="option" />
          </el-select>
          <template v-else>{{ assetText('status', row.status, inventoryStates) }}</template>
        </template>
      </el-table-column>
      <el-table-column label="盘点备注" min-width="180">
        <template #default="{ row }">
          <el-input
            v-if="!complete"
            v-model="row.remark"
            maxlength="255"
            :disabled="locked"
            :aria-label="`盘点备注 ${row.assetName || row.assetNo}`"
            @input="mark(row)"
          />
          <template v-else>{{ assetText('remark', row.remark) }}</template>
        </template>
      </el-table-column>
      <el-table-column prop="employeeName" label="记录人" min-width="105" />
      <el-table-column prop="checkTime" label="盘点时间" min-width="165" />
    </el-table>
    <div v-if="!complete" class="inventory__actions">
      <el-button :disabled="!changes.size || locked" type="primary" @click="saveResults"
        >保存盘点结果</el-button
      >
      <el-date-picker
        v-model="completeTime"
        type="datetime"
        value-format="YYYY-MM-DD HH:mm:ss"
        placeholder="选择完成时间"
        aria-label="盘点完成时间"
        :disabled="locked"
      />
      <el-button :disabled="Boolean(changes.size) || locked" @click="finish">完成盘点</el-button>
    </div>
  </section>
</template>

<script setup lang="ts">
import { computed, ref, watch } from 'vue'
import { ElMessage, ElMessageBox } from 'element-plus'
import { requestAsset, rowId, type AssetRecord } from '@/apis/fixed-asset'
import { nowText } from '@/utils/local-store'
import { assetText } from './asset-format'
import { inventoryStates } from './modules'

const props = defineProps<{ detail: AssetRecord; reloading?: boolean }>()
const emit = defineEmits<{ updated: []; finished: [] }>()
const items = ref<AssetRecord[]>([])
const changes = ref(new Set<string>())
const busy = ref(false)
const locked = computed(() => busy.value || props.reloading === true)
const completeTime = ref(nowText())
const complete = computed(
  () =>
    assetText('completeFlag', props.detail.completeFlag) === '已完成' ||
    Boolean(props.detail.completeTime)
)
const totals = computed(() => ({
  unchecked: items.value.filter(({ status }) => Number(status) === 5).length,
  gain: items.value.filter(({ status }) => Number(status) === 15).length,
  loss: items.value.filter(({ status }) => Number(status) === 20).length
}))

watch(
  () => props.detail,
  (detail) => {
    const rows = Array.isArray(detail.assetList) ? (detail.assetList as AssetRecord[]) : []
    items.value = rows.map((row) => ({ ...row, status: Number(row.status ?? 5) }))
    changes.value.clear()
  },
  { immediate: true }
)

function mark(row: AssetRecord) {
  changes.value.add(String(rowId(row, 'itemId')))
}

async function saveResults() {
  if (!changes.value.size || complete.value || locked.value) return
  busy.value = true
  try {
    const assetList = items.value.flatMap((row) => {
      const itemId = rowId(row, 'itemId')
      return changes.value.has(String(itemId))
        ? [{ itemId, status: row.status, remark: row.remark ?? '' }]
        : []
    })
    await requestAsset('/asset/check/update', {
      checkId: rowId(props.detail, 'checkId'),
      assetList
    })
    changes.value.clear()
    emit('updated')
    ElMessage.success('盘点结果已保存')
  } catch (error) {
    ElMessage.error((error as Error).message)
  } finally {
    busy.value = false
  }
}

async function finish() {
  if (locked.value || complete.value || changes.value.size) return
  if (!completeTime.value) {
    ElMessage.warning('请选择完成时间')
    return
  }
  busy.value = true
  try {
    const unchecked = totals.value.unchecked
    const message = unchecked ? `仍有 ${unchecked} 项未盘点，确定完成盘点？` : '确定完成盘点？'
    await ElMessageBox.confirm(message, '完成盘点', { type: 'warning' })
    await requestAsset('/asset/check/complete', {
      checkId: rowId(props.detail, 'checkId'),
      completeTime: completeTime.value
    })
    emit('finished')
    ElMessage.success('盘点已完成')
  } catch (error) {
    if (error !== 'cancel' && error !== 'close') ElMessage.error((error as Error).message)
  } finally {
    busy.value = false
  }
}
</script>

<style scoped>
.inventory {
  display: grid;
  gap: 12px;
  margin-top: 18px;
}
.inventory__summary,
.inventory__actions {
  display: flex;
  align-items: center;
  flex-wrap: wrap;
  gap: 12px;
}
</style>
