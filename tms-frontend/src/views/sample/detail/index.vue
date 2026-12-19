<template>
  <div class="sample-controls">
    <label for="waybill-demo-scenario">演示场景</label>
    <el-select id="waybill-demo-scenario" v-model="scenario" :disabled="loading">
      <el-option label="正常加载" value="normal" />
      <el-option label="装卸地址不完整" value="incomplete-addresses" />
      <el-option label="装卸凭证均已提交" value="both-vouchers" />
      <el-option label="仅费用明细为空" value="no-costs" />
      <el-option label="仅操作记录为空" value="no-logs" />
      <el-option label="查不到运单" value="empty" />
      <el-option label="首次加载失败" value="error" />
    </el-select>
  </div>

  <DetailPanel
    :loading="loading"
    :error="error"
    :empty="!waybill"
    empty-text="暂无运单信息"
    @retry="loadWaybill(true)"
  >
    <template v-if="waybill">
      <DetailSection title="运单基本信息">
        <el-descriptions :column="2" border>
          <el-descriptions-item label="运单编号">
            <div class="detail-field-with-action">
              <span>{{ waybill.waybillNo }}</span>
              <el-button
                link
                type="primary"
                aria-label="复制运单编号"
                @click="copyWaybillNo(waybill.waybillNo)"
              >
                复制
              </el-button>
            </div>
          </el-descriptions-item>
          <el-descriptions-item label="运输状态">
            <el-tag type="primary">{{ waybill.statusText }}</el-tag>
          </el-descriptions-item>
          <el-descriptions-item label="司机">{{ waybill.driverName }}</el-descriptions-item>
          <el-descriptions-item label="车牌号">{{ waybill.vehiclePlate }}</el-descriptions-item>
          <el-descriptions-item label="运单备注" :span="2">
            <div class="detail-field-with-action">
              <span id="waybill-remark">{{ displayedRemark }}</span>
              <el-button
                v-if="hasLongRemark"
                link
                type="primary"
                :aria-expanded="remarkExpanded"
                aria-controls="waybill-remark"
                @click="remarkExpanded = !remarkExpanded"
              >
                {{ remarkExpanded ? '收起' : '展开' }}
              </el-button>
            </div>
          </el-descriptions-item>
        </el-descriptions>
      </DetailSection>
      <DetailSection title="装卸地址">
        <el-descriptions :column="1" border>
          <el-descriptions-item
            v-for="stop in transportStops"
            :key="stop.label"
            :label="stop.label"
          >
            <div class="detail-field-with-action">
              <span>{{ stop.addressText }}</span>
              <el-link
                v-if="stop.mapUrl"
                :href="stop.mapUrl"
                :aria-label="`在高德地图查看${stop.label}（新标签页）`"
                target="_blank"
                rel="noopener noreferrer"
                type="primary"
              >
                查看地图
              </el-link>
            </div>
          </el-descriptions-item>
        </el-descriptions>
      </DetailSection>
      <DetailSection title="装卸凭证">
        <WaybillVouchers
          :loading-voucher="waybill.loadingVoucher"
          :unloading-voucher="waybill.unloadingVoucher"
        />
      </DetailSection>
      <DetailSection title="费用明细">
        <MyTable
          v-if="waybill.costs.length"
          :tabdatacolumns="costColumns"
          :tabdata="costData"
          :istabpage="false"
          :istabseq="true"
          :tabattr="costTableAttributes"
        />
        <el-empty v-else description="暂无费用明细" />
      </DetailSection>
      <DetailSection title="费用分布">
        <ChartPanel
          :option="costChartOption"
          label="各类运单费用柱状图"
          empty-text="暂无费用数据"
        />
      </DetailSection>
      <DetailSection title="操作记录">
        <OperationLog :records="waybill.logs" />
      </DetailSection>
    </template>
  </DetailPanel>
</template>

<script setup lang="ts">
import { BarChart, type BarSeriesOption } from 'echarts/charts'
import {
  GridComponent,
  TooltipComponent,
  type GridComponentOption,
  type TooltipComponentOption
} from 'echarts/components'
import { use, type ComposeOption } from 'echarts/core'
import { ElMessage } from 'element-plus'
import { computed, ref, watch } from 'vue'
import ChartPanel from '@/components/chart/ChartPanel.vue'
import DetailPanel from '@/components/detail/DetailPanel.vue'
import DetailSection from '@/components/detail/DetailSection.vue'
import OperationLog from '@/components/detail/OperationLog.vue'
import WaybillVouchers from '@/components/detail/WaybillVouchers.vue'
import type { OperationLogRecord, WaybillAddress, WaybillVoucher } from '@/components/detail/type'
import MyTable from '@/components/mytable/MyTable.vue'
import { createPageDTO, type MyTableAttr, type MyTableColumn } from '@/components/mytable/type'
import loadingVoucherImage from '@/assets/waybill/loading-voucher.png'
import unloadingVoucherImage from '@/assets/waybill/unloading-voucher.png'

use([BarChart, GridComponent, TooltipComponent])

// 每条费用记录的类型
interface CostItem {
  name: string
  amountInCents: number
  remark: string
}
// 页面只提供演示数据，由 OperationLog 负责排序和展示。
const logs: OperationLogRecord[] = [
  {
    operationtime: '2026-11-20 10:30:00',
    operationperson: '张师傅',
    operation: '上报运输进度',
    remark: '已驶离装货点，正在前往卸货地点，预计今日下午到达。'
  },
  {
    operationtime: '2026-11-20 10:00:00',
    operationperson: '张师傅',
    operation: '确认发车',
    remark: '—'
  },
  {
    operationtime: '2026-11-20 09:30:00',
    operationperson: '调度员小李',
    operation: '分配司机',
    remark: '张师傅，苏A12345'
  },
  {
    operationtime: '2026-11-20 09:00:00',
    operationperson: '调度员小李',
    operation: '创建运单',
    remark: '—'
  }
]
// 决定表格有哪些列
const costColumns: MyTableColumn[] = [
  { label: '费用名称', prop: 'name' },
  { label: '金额（元）', prop: 'amount', align: 'right' },
  { label: '备注', prop: 'remark' }
]

// 费用用整数分存储，汇总后再换算成元显示。
const sampleCosts: CostItem[] = [
  { name: '运费', amountInCents: 350000, remark: '—' },
  { name: '装卸费', amountInCents: 20000, remark: '人工装卸' },
  { name: '停车费', amountInCents: 0, remark: '免费停车' }
]
const sampleWaybill = {
  waybillNo: 'YD202611180001',
  statusText: '运输中',
  driverName: '张师傅',
  vehiclePlate: '苏A12345',
  remark:
    '车辆到达装货园区后，请先在南门登记运单编号与车牌号，等候仓库人员通知后再驶入装货区。装车后请核对件数和封签号码，并拍照上传。到达卸货点前请提前联系收货人，共同确认卸货月台及交接时间。'
}

type WaybillDetail = typeof sampleWaybill & {
  loadingAddress: WaybillAddress | null
  unloadingAddress: WaybillAddress | null
  loadingVoucher: WaybillVoucher | null
  unloadingVoucher: WaybillVoucher | null
  costs: CostItem[]
  logs: OperationLogRecord[]
}

const sampleAddresses = {
  loadingAddress: {
    formattedAddress:
      '江苏省南京市江宁区某物流园南门进入后沿园区主路直行至二期物流中心，1号仓东侧收货月台（到场后请先到门卫处登记）',
    longitude: 118.85,
    latitude: 31.95
  },
  unloadingAddress: {
    formattedAddress: '江苏省苏州市吴中区某配送中心2号仓',
    longitude: 120.635,
    latitude: 31.269
  }
}

const sampleLoadingVoucher: WaybillVoucher = {
  submitter: sampleWaybill.driverName,
  submittedAt: '2026-11-20 09:55:00',
  images: [{ name: '装货确认单', url: loadingVoucherImage }]
}

const sampleUnloadingVoucher: WaybillVoucher = {
  submitter: sampleWaybill.driverName,
  submittedAt: '2026-11-20 14:20:00',
  images: [{ name: '签收回单', url: unloadingVoucherImage }]
}

type DemoScenario =
  | 'normal'
  | 'incomplete-addresses'
  | 'both-vouchers'
  | 'no-costs'
  | 'no-logs'
  | 'empty'
  | 'error'

const scenario = ref<DemoScenario>('normal')
const loading = ref(false)
const error = ref('')
const waybill = ref<WaybillDetail | null>(null)
const remarkExpanded = ref(false)
const remarkPreviewLength = 64
const remark = computed(() => waybill.value?.remark.trim() || '—')
const hasLongRemark = computed(() => remark.value.length > remarkPreviewLength)
const displayedRemark = computed(() =>
  hasLongRemark.value && !remarkExpanded.value
    ? `${remark.value.slice(0, remarkPreviewLength)}…`
    : remark.value
)

async function copyWaybillNo(waybillNo: string) {
  try {
    await navigator.clipboard.writeText(waybillNo)
    ElMessage.success('已复制运单编号')
  } catch {
    ElMessage.error('无法复制运单编号，请手动选中复制')
  }
}

const costs = computed(() => waybill.value?.costs ?? [])
const costData = computed(() => {
  const rows = costs.value.map(({ name, amountInCents, remark }) => ({
    name,
    amount: (amountInCents / 100).toFixed(2),
    remark
  }))
  return createPageDTO({ total: rows.length, rows })
})

const currencyFormatter = new Intl.NumberFormat('zh-CN', {
  style: 'currency',
  currency: 'CNY'
})

type CostChartOption = ComposeOption<BarSeriesOption | GridComponentOption | TooltipComponentOption>

const costChartOption = computed<CostChartOption | null>(() => {
  if (!costs.value.length) return null

  const amountsByCategory = new Map<string, number>()
  for (const { name, amountInCents } of costs.value) {
    amountsByCategory.set(name, (amountsByCategory.get(name) ?? 0) + amountInCents)
  }

  return {
    grid: {
      top: 36,
      right: 16,
      bottom: 8,
      left: 12,
      outerBoundsMode: 'same',
      outerBoundsContain: 'axisLabel'
    },
    tooltip: {
      trigger: 'axis',
      axisPointer: { type: 'shadow' },
      renderMode: 'richText',
      valueFormatter: (value) => (typeof value === 'number' ? currencyFormatter.format(value) : '—')
    },
    xAxis: { type: 'category', data: [...amountsByCategory.keys()] },
    yAxis: { type: 'value', name: '金额（元）' },
    series: [
      {
        name: '费用',
        type: 'bar',
        barMaxWidth: 56,
        data: [...amountsByCategory.values()].map((cents) => cents / 100)
      }
    ]
  }
})

const costTotalInCents = computed(() =>
  costs.value.reduce((total, cost) => total + cost.amountInCents, 0)
)

const costTableAttributes: MyTableAttr = {
  border: true,
  'show-summary': true,
  'summary-method': ({ columns }) =>
    columns.map(({ property }) => {
      if (property === 'name') return '费用合计'
      if (property === 'amount') return currencyFormatter.format(costTotalInCents.value / 100)
      return ''
    })
}

const transportStops = computed(() =>
  [
    { label: '装货地址', address: waybill.value?.loadingAddress },
    { label: '卸货地址', address: waybill.value?.unloadingAddress }
  ].map(({ label, address }) => ({
    label,
    addressText: address?.formattedAddress?.trim() || '—',
    mapUrl: address ? createMapUrl(label, address) : undefined
  }))
)

function createMapUrl(label: string, { longitude, latitude }: WaybillAddress) {
  if (
    longitude === null ||
    latitude === null ||
    !Number.isFinite(longitude) ||
    !Number.isFinite(latitude) ||
    Math.abs(longitude) > 180 ||
    Math.abs(latitude) > 90
  ) {
    return undefined
  }

  const url = new URL('https://uri.amap.com/marker')
  url.searchParams.set('position', `${longitude},${latitude}`)
  url.searchParams.set('name', label)
  url.searchParams.set('coordinate', 'gaode')
  url.searchParams.set('src', 'zero-one-tms')
  return url.href
}

async function loadWaybill(isRetry = false) {
  if (loading.value) return

  loading.value = true
  error.value = ''
  waybill.value = null
  remarkExpanded.value = false
  const selectedScenario = scenario.value

  // 模拟接口延迟，便于在演示页观察加载和重试过程。
  await new Promise<void>((resolve) => setTimeout(resolve, 500))

  if (selectedScenario === 'error' && !isRetry) {
    error.value = '暂时无法获取运单信息，请重试。'
  } else if (selectedScenario !== 'empty') {
    const addresses =
      selectedScenario === 'incomplete-addresses'
        ? {
            loadingAddress: { ...sampleAddresses.loadingAddress, longitude: null, latitude: null },
            unloadingAddress: null
          }
        : sampleAddresses

    const hasUnloadingVoucher = selectedScenario === 'both-vouchers'
    waybill.value = {
      ...sampleWaybill,
      statusText: hasUnloadingVoucher ? '已签收' : sampleWaybill.statusText,
      ...addresses,
      loadingVoucher: sampleLoadingVoucher,
      unloadingVoucher: hasUnloadingVoucher ? sampleUnloadingVoucher : null,
      costs: selectedScenario === 'no-costs' ? [] : sampleCosts,
      logs: selectedScenario === 'no-logs' ? [] : logs
    }
  }

  loading.value = false
}

watch(scenario, () => void loadWaybill(), { immediate: true })
</script>

<style scoped>
.sample-controls {
  display: grid;
  gap: 6px;
  max-width: 220px;
  margin-bottom: 16px;
}

.detail-field-with-action {
  display: flex;
  flex-wrap: wrap;
  min-width: 0;
  align-items: center;
  gap: 6px 12px;
}

.detail-field-with-action > span {
  min-width: 0;
  max-width: 100%;
  overflow-wrap: anywhere;
  white-space: pre-wrap;
}

.detail-field-with-action > :is(.el-button, .el-link) {
  flex-shrink: 0;
}
</style>
