<template>
  <el-drawer
    v-model="visible"
    title="货主详情"
    size="680px"
    destroy-on-close
    :close-on-click-modal="false"
  >
    <div v-loading="loading" class="shipper-detail">
      <el-alert
        v-if="display?.disableFlag === 1"
        class="shipper-detail__alert"
        type="warning"
        :closable="false"
        show-icon
        title="该货主已停用"
        description="停用货主不会出现在订单货主下拉中；已有订单仍可查看，但重新选择时需改用其他货主。"
      />

      <el-tabs v-model="activeTab" class="shipper-detail__tabs">
        <!-- 基础信息 -->
        <el-tab-pane label="基本信息" name="basic">
          <el-descriptions v-if="display" :column="2" border>
            <el-descriptions-item label="货主名称" :span="2">
              {{ display.shipperName || '-' }}
            </el-descriptions-item>
            <el-descriptions-item label="货主简称">
              {{ display.shortName || '-' }}
            </el-descriptions-item>
            <el-descriptions-item label="所在地区">
              {{ display.area || '-' }}
            </el-descriptions-item>
            <el-descriptions-item label="货主类型">
              {{ getShipperNatureText(display.shipperNature) }}
            </el-descriptions-item>
            <el-descriptions-item label="业务关系">
              {{ shipperTypeText }}
            </el-descriptions-item>
            <el-descriptions-item label="业务负责人">
              {{ display.managerName || '-' }}
            </el-descriptions-item>
            <el-descriptions-item label="客服负责人">
              {{ display.customerServiceName || '-' }}
            </el-descriptions-item>
            <el-descriptions-item label="审核状态">
              <el-tag
                v-if="display.auditStatus !== null && display.auditStatus !== undefined"
                :type="getAuditStatusTagType(display.auditStatus)"
              >
                {{ getAuditStatusText(display.auditStatus) }}
              </el-tag>
              <span v-else>-</span>
            </el-descriptions-item>
            <el-descriptions-item label="税点(%)">
              {{ formatValue(display.taxPoint) }}
            </el-descriptions-item>
            <el-descriptions-item label="账期(天)">
              {{ formatValue(display.accountPeriod) }}
            </el-descriptions-item>
            <el-descriptions-item label="是否需要开票">
              {{ display.makeInvoiceFlag === 1 ? '需要' : '不需要' }}
            </el-descriptions-item>
            <el-descriptions-item label="创建人">
              {{ display.createUserName || '-' }}
            </el-descriptions-item>
            <el-descriptions-item label="创建时间" :span="2">
              {{ display.createTime || '-' }}
            </el-descriptions-item>
            <el-descriptions-item label="备注" :span="2">
              {{ display.remark || '-' }}
            </el-descriptions-item>
          </el-descriptions>
          <el-empty v-else description="暂无货主信息" />
        </el-tab-pane>

        <!-- 联系人 -->
        <el-tab-pane name="contact">
          <template #label>
            联系人
            <el-badge
              v-if="contactList.length"
              :value="contactList.length"
              type="primary"
              class="shipper-detail__badge"
            />
          </template>
          <el-table
            v-if="contactList.length"
            :data="contactList"
            border
            size="small"
            row-key="contactId"
          >
            <el-table-column prop="contactName" label="联系人姓名" min-width="120" />
            <el-table-column prop="contactPhone" label="联系电话" min-width="140" />
            <el-table-column prop="position" label="岗位" min-width="110">
              <template #default="{ row }">{{ row.position || '-' }}</template>
            </el-table-column>
            <el-table-column label="默认" width="70" align="center">
              <template #default="{ row }">
                <el-tag v-if="row.defaultFlag === 1" type="success" size="small">默认</el-tag>
                <span v-else>-</span>
              </template>
            </el-table-column>
            <el-table-column prop="remark" label="备注" min-width="140">
              <template #default="{ row }">{{ row.remark || '-' }}</template>
            </el-table-column>
          </el-table>
          <el-empty v-else description="该货主暂无联系人" />
        </el-tab-pane>

        <!-- 可用地址 -->
        <el-tab-pane name="address">
          <template #label>
            可用地址
            <el-badge
              v-if="addressList.length"
              :value="addressList.length"
              type="primary"
              class="shipper-detail__badge"
            />
          </template>
          <el-table
            v-if="addressList.length"
            :data="addressList"
            border
            size="small"
            row-key="mailAddressId"
          >
            <el-table-column prop="receivePerson" label="收件人" min-width="100" />
            <el-table-column prop="receivePersonPhone" label="联系电话" min-width="130" />
            <el-table-column label="所在地区" min-width="160">
              <template #default="{ row }">
                {{ formatAddressRegion(row as ShipperAddressVO) }}
              </template>
            </el-table-column>
            <el-table-column prop="receiveAddress" label="详细地址" min-width="200">
              <template #default="{ row }">{{ row.receiveAddress || '-' }}</template>
            </el-table-column>
            <el-table-column label="默认" width="70" align="center">
              <template #default="{ row }">
                <el-tag v-if="row.defaultFlag === 1" type="success" size="small">默认</el-tag>
                <span v-else>-</span>
              </template>
            </el-table-column>
          </el-table>
          <el-empty v-else description="该货主暂无可用地址" />
        </el-tab-pane>
      </el-tabs>
    </div>
  </el-drawer>
</template>

<script setup lang="ts">
import { computed, ref, watch } from 'vue'
import { ElMessage } from 'element-plus'
import { getShipperDetail } from '@/apis/shipper'
import type {
  ShipperAddressVO,
  ShipperDetailVO,
  ShipperListVO
} from '@/apis/shipper/type'
import {
  getAuditStatusTagType,
  getAuditStatusText,
  getShipperNatureText,
  getShipperTypeText
} from '@/constants/shipper'

const props = defineProps<{
  /** 是否显示抽屉 */
  modelValue: boolean
  /** 货主 ID */
  shipperId?: number | null
  /** 详情加载失败时用于兜底展示的列表行数据 */
  fallback?: ShipperListVO | null
}>()

const emit = defineEmits<{
  (event: 'update:modelValue', value: boolean): void
}>()

const visible = computed({
  get: () => props.modelValue,
  set: (value: boolean) => emit('update:modelValue', value)
})

const loading = ref(false)
const detail = ref<ShipperDetailVO | null>(null)
const activeTab = ref<'basic' | 'contact' | 'address'>('basic')

/** 详情接口失败时用列表行兜底 */
const display = computed<Partial<ShipperDetailVO> | null>(
  () => detail.value ?? props.fallback ?? null
)

/** 联系人列表 */
const contactList = computed(() => detail.value?.contactList ?? [])

/** 可用地址列表 */
const addressList = computed(() => detail.value?.mailAddressList ?? [])

/** 业务关系文本：优先详情返回的 shipperTypeList，兼容单值 shipperType */
const shipperTypeText = computed(() => {
  const list = detail.value?.shipperTypeList ?? []
  if (list.length) return list.map((item) => getShipperTypeText(item)).join('、')
  return getShipperTypeText(display.value?.shipperType)
})

/**
 * 加载货主详情
 */
async function loadDetail() {
  if (!props.shipperId) {
    detail.value = null
    return
  }
  loading.value = true
  detail.value = null
  try {
    detail.value = await getShipperDetail(props.shipperId)
  } catch (error) {
    detail.value = null
    const message = error instanceof Error ? error.message : '获取货主详情失败'
    ElMessage.error(message)
  } finally {
    loading.value = false
  }
}

/**
 * 格式化空值
 */
function formatValue(value?: number | string | null): string {
  if (value === undefined || value === null || value === '') return '-'
  return String(value)
}

/**
 * 拼接地址的省市区文本
 */
function formatAddressRegion(row: ShipperAddressVO): string {
  const region = [row.receiveProvinceName, row.receiveCityName, row.receiveDistrictName]
    .filter((item): item is string => Boolean(item))
    .join('')
  return region || '-'
}

watch(
  () => props.modelValue,
  (open) => {
    if (open) {
      activeTab.value = 'basic'
      loadDetail()
    }
  }
)

watch(
  () => props.shipperId,
  () => {
    if (props.modelValue) {
      loadDetail()
    }
  }
)
</script>

<style scoped>
.shipper-detail {
  min-height: 160px;
}

.shipper-detail__alert {
  margin-bottom: 12px;
}

.shipper-detail__tabs :deep(.el-tabs__header) {
  margin-bottom: 12px;
}

.shipper-detail__badge {
  margin-left: 4px;
  vertical-align: middle;
}

.shipper-detail__badge :deep(.el-badge__content) {
  transform: translateY(-2px);
}
</style>
