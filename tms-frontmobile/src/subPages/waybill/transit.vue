<script lang="ts" setup>
import type { CarCostTabulation, ModuleType, WaybillStatus } from '@/api/business/types'
import { onLoad, onShow } from '@dcloudio/uni-app'
import { computed, nextTick, ref } from 'vue'
import { auditStatusMeta } from '@/api/business/dict'
import { fetchCarCostTabulations } from '@/api/business/expense'
import { fetchOilCardsByVehicle } from '@/api/business/oilcard'
import { FLOW_AUDIT_STATUS, MODULE_TYPE, WAYBILL_STATUS } from '@/api/business/types'
import { fileUrl } from '@/api/business/upload'
import { useGlobalToast } from '@/composables/useGlobalToast'
import { formatDateTime } from '@/utils/format'

/**
 * 在途费用（严格对齐原型 driver/waybill/waybill-transit.html）。
 *
 * 顶部费用类型页签（现金收入/现金支出/油卡收入/油卡加油/ETC/尿素）→ 6 个可折叠记录分区：
 * 分区头 52px（4×16 蓝条标题 + 「新增/申请」超链接 + 折叠箭头），收起时隐藏超链接；
 * 每条记录单独成卡（费用项 / 油卡 / 金额 + 审核状态角标 / 备注 / 凭证 / 时间 + 待审核「编辑」）。
 * 已作废运单整页只读：不显示新增超链接与编辑按钮。
 */
definePage({
  name: 'waybill-transit',
  type: 'page',
  style: {
    navigationBarTitleText: '在途费用',
  },
})

interface SectionDef {
  key: string
  tabLabel: string
  title: string
  addLabel: string
  emptyText: string
  moduleType: ModuleType
  /** 新增/申请跳转的表单页 */
  page: string
}

const SECTIONS: SectionDef[] = [
  { key: 'cashApply', tabLabel: '现金收入', title: '出车款申请记录', addLabel: '申请出车款', emptyText: '暂无出车款申请记录', moduleType: MODULE_TYPE.CASH_RECEIVE, page: 'expense-advance' },
  { key: 'cashPay', tabLabel: '现金支出', title: '现金支出记录', addLabel: '新增现金费用', emptyText: '暂无现金支出', moduleType: MODULE_TYPE.CASH_PAY, page: 'expense-cash' },
  { key: 'cardRecharge', tabLabel: '油卡收入', title: '油卡充值记录', addLabel: '申请充值', emptyText: '暂无油卡充值记录', moduleType: MODULE_TYPE.OIL_CARD_RECEIVE, page: 'expense-oil-recharge' },
  { key: 'cardFuel', tabLabel: '油卡加油', title: '油卡加油记录', addLabel: '申请加油', emptyText: '暂无油卡加油记录', moduleType: MODULE_TYPE.OIL_PAY, page: 'expense-oil' },
  { key: 'etc', tabLabel: 'ETC', title: 'ETC消费记录', addLabel: '新增ETC费用', emptyText: '暂无ETC消费记录', moduleType: MODULE_TYPE.ETC_PAY, page: 'expense-etc' },
  { key: 'urea', tabLabel: '尿素', title: '尿素消费记录', addLabel: '新增尿素费用', emptyText: '暂无尿素消费记录', moduleType: MODULE_TYPE.UREA_PAY, page: 'expense-urea' },
]

const router = useRouter()
const toast = useGlobalToast()

const waybillId = ref('')
const waybillNumber = ref('')
const vehicleId = ref('')
const vehicleNumber = ref('')
const waybillStatus = ref<WaybillStatus>()

const activeTab = ref(SECTIONS[0].key)
/** 原型默认只展开第一项 */
const opened = ref<Record<string, boolean>>({ [SECTIONS[0].key]: true })
const records = ref<CarCostTabulation[]>([])
const loading = ref(false)
const cardNoMap = ref<Record<string, string>>({})

const readOnly = computed(() => waybillStatus.value === WAYBILL_STATUS.CANCEL)

const sections = computed(() => SECTIONS.map(sec => ({
  ...sec,
  open: !!opened.value[sec.key],
  list: records.value.filter(item => item.moduleType === sec.moduleType),
})))

onLoad((options) => {
  waybillId.value = String(options?.waybillId ?? '')
  waybillNumber.value = String(options?.waybillNumber ?? '')
  vehicleId.value = String(options?.vehicleId ?? '')
  vehicleNumber.value = String(options?.vehicleNumber ?? '')
  const status = Number(options?.waybillStatus)
  waybillStatus.value = Number.isNaN(status) ? undefined : status as WaybillStatus
})

onShow(() => {
  void load()
})

async function load() {
  if (!waybillId.value)
    return
  loading.value = true
  try {
    const result = await fetchCarCostTabulations({
      waybillId: waybillId.value,
      waybillNumber: waybillNumber.value,
      pageNum: 1,
      pageSize: 100,
    })
    records.value = [...result.list].sort((a, b) =>
      String(b.createTime ?? '').localeCompare(String(a.createTime ?? '')))
  }
  catch (err) {
    toast.error({ msg: err instanceof Error ? err.message : '费用记录加载失败', duration: 1800 })
  }
  finally {
    loading.value = false
  }

  // 批注：记录里只有 oilCardId，卡号靠车辆绑定的油卡列表换算；失败不影响记录展示
  if (vehicleId.value && !Object.keys(cardNoMap.value).length) {
    try {
      const cards = await fetchOilCardsByVehicle(vehicleId.value)
      cardNoMap.value = Object.fromEntries(cards.map(card => [card.oilCardId, card.oilCardNo]))
    }
    catch {
      cardNoMap.value = {}
    }
  }
}

/* ==================== 页签 / 折叠 ==================== */

function selectTab(sec: SectionDef) {
  activeTab.value = sec.key
  opened.value = { ...opened.value, [sec.key]: true }
  // 批注：先展开再滚动，收起的区块高度为 0，直接滚动定位不到
  nextTick(() => {
    uni.pageScrollTo({
      selector: `#sec-${sec.key}`,
      duration: 200,
      fail: () => {},
    })
  })
}

function toggleSection(sec: SectionDef) {
  opened.value = { ...opened.value, [sec.key]: !opened.value[sec.key] }
}

/* ==================== 记录展示 ==================== */

/** 消费类分区（ETC/尿素）显示「消费金额」，其余显示「申请金额」 */
function amountLabel(sec: SectionDef) {
  return sec.title.includes('消费') ? '消费金额' : '申请金额'
}

/** 油卡充值分区是「充值油卡」，其余消费分区是「支出油卡」 */
function cardLabel(sec: SectionDef) {
  return sec.key === 'cardRecharge' ? '充值油卡' : '支出油卡'
}

function badgeTone(record: CarCostTabulation) {
  if (record.auditStatus === FLOW_AUDIT_STATUS.WAIT || record.auditStatus === FLOW_AUDIT_STATUS.PROCESSING)
    return 'pending'
  if (record.auditStatus === FLOW_AUDIT_STATUS.PASS)
    return 'ok'
  return 'muted'
}

function badgeText(record: CarCostTabulation) {
  return auditStatusMeta(record.auditStatus).label
}

/** 仅待审核的记录可编辑（原型 status === '待审核'） */
function editable(record: CarCostTabulation) {
  return record.auditStatus === FLOW_AUDIT_STATUS.WAIT
}

function preview(files: Array<{ fileKey: string, fileUrl?: string }>, index: number) {
  const urls = files.map(item => fileUrl(item)).filter(Boolean)
  if (!urls.length)
    return
  uni.previewImage({ urls, current: urls[index] })
}

/* ==================== 交互 ==================== */

function goForm(sec: SectionDef) {
  if (readOnly.value)
    return
  router.push({
    name: sec.page,
    // 批注：@wot-ui/router 按 name 跳转只认 params（会拼成 URL query），写 query 会被丢掉
    params: {
      waybillId: waybillId.value,
      waybillNumber: waybillNumber.value,
      vehicleId: vehicleId.value,
      vehicleNumber: vehicleNumber.value,
      from: 'waybill',
    },
  })
}

/**
 * 编辑待审核费用：原型是打开对应新增页预填原数据后原位更新。
 * 批注：后端还没有费用修改接口，先保留入口并提示，接口就绪后在这里带 tabulationId 进表单页。
 */
function editRecord(record: CarCostTabulation) {
  toast.info({ msg: `编辑费用接口待接入（${record.categoryName || record.tabulationId}）`, duration: 1800 })
}
</script>

<template>
  <view class="transit-page">
    <scroll-view class="type-tabs" scroll-x :show-scrollbar="false">
      <view class="type-tabs__inner">
        <view
          v-for="sec in SECTIONS"
          :key="sec.key"
          class="type-tab"
          :class="{ 'type-tab--active': activeTab === sec.key }"
          @click="selectTab(sec)"
        >
          {{ sec.tabLabel }}
        </view>
      </view>
    </scroll-view>

    <view class="content">
      <view
        v-for="sec in sections"
        :id="`sec-${sec.key}`"
        :key="sec.key"
        class="sec-card"
      >
        <view class="sec-head" @click="toggleSection(sec)">
          <text class="sec-title">
            {{ sec.title }}
          </text>
          <view class="sec-ops">
            <text
              v-if="sec.open && !readOnly"
              class="sec-add"
              @click.stop="goForm(sec)"
            >
              {{ sec.addLabel }}
            </text>
            <view class="sec-arrow" :class="{ 'sec-arrow--open': sec.open }" />
          </view>
        </view>

        <template v-if="sec.open">
          <view v-if="!sec.list.length" class="empty-state">
            <view class="i-carbon:cube empty-state__icon" />
            <text class="empty-state__text">
              {{ sec.emptyText }}
            </text>
          </view>

          <template v-else>
            <view
              v-for="record in sec.list"
              :key="record.tabulationId"
              class="rec"
            >
              <view v-if="record.categoryName" class="rec-row">
                <text class="rec-row__label">
                  费用项：{{ record.categoryName }}
                </text>
              </view>
              <view v-if="record.oilCardId" class="rec-row">
                <text class="rec-row__label">
                  {{ cardLabel(sec) }}：{{ cardNoMap[record.oilCardId] || '--' }}
                </text>
              </view>
              <view class="rec-row">
                <text class="rec-row__label">
                  {{ amountLabel(sec) }}：¥{{ record.amount }}元
                </text>
                <text class="rec-badge" :class="`rec-badge--${badgeTone(record)}`">
                  {{ badgeText(record) }}
                </text>
              </view>
              <view class="rec-row">
                <text class="rec-row__label">
                  备注：{{ record.remark || '--' }}
                </text>
              </view>
              <view class="rec-row">
                <text class="rec-row__label">
                  凭证：
                </text>
              </view>
              <view v-if="record.attachment?.length" class="rec-vouchers">
                <image
                  v-for="(file, index) in record.attachment"
                  :key="`${file.fileKey}-${index}`"
                  :src="fileUrl(file)"
                  mode="aspectFill"
                  class="rec-vouchers__img"
                  @click="preview(record.attachment, index)"
                />
              </view>
              <view class="rec-time">
                <text>{{ formatDateTime(record.createTime) }}</text>
                <text
                  v-if="editable(record) && !readOnly"
                  class="rec-edit"
                  @click="editRecord(record)"
                >
                  编辑
                </text>
              </view>
            </view>
          </template>
        </template>
      </view>

      <view v-if="!waybillId" class="hint">
        未指定运单，暂无在途费用
      </view>
      <view v-else-if="loading && !records.length" class="hint">
        加载中…
      </view>
    </view>
  </view>
</template>

<style scoped>
.transit-page {
  min-height: 100vh;
  background: #f5f6f8;
}

/* ===== 顶部费用类型页签（原型 .type-tabs） ===== */
.type-tabs {
  width: 100%;
  white-space: nowrap;
  background: #fff;
  border-bottom: 1px solid #f0f0f0;
}

.type-tabs__inner { display: inline-flex; }

.type-tab {
  position: relative;
  flex-shrink: 0;
  padding: 13px 16px;
  font-size: 15px;
  color: #666;
}

.type-tab--active {
  font-weight: 600;
  color: #2d7aff;
}

.type-tab--active::after {
  position: absolute;
  bottom: 4px;
  left: 50%;
  width: 24px;
  height: 3px;
  content: '';
  background: #2d7aff;
  border-radius: 2px;
  transform: translateX(-50%);
}

.content { padding-bottom: 20px; }

/* ===== 分区卡片（原型 .sec-card） ===== */
.sec-card {
  padding-bottom: 4px;
  margin-bottom: 8px;
  background: #fff;
  scroll-margin-top: 8px;
}

.sec-head {
  display: flex;
  align-items: center;
  justify-content: space-between;
  min-height: 52px;
  padding: 0 16px;
}

.sec-head:active { background: #f7f9fc; }

.sec-title {
  display: flex;
  align-items: center;
  font-size: 16px;
  font-weight: 600;
  color: #222;
}

.sec-title::before {
  width: 4px;
  height: 16px;
  margin-right: 10px;
  content: '';
  background: #2d7aff;
  border-radius: 2px;
}

.sec-ops {
  display: flex;
  gap: 12px;
  align-items: center;
}

.sec-add {
  font-size: 15px;
  color: #2d7aff;
}

.sec-add:active { opacity: 0.7; }

.sec-arrow {
  width: 8px;
  height: 8px;
  border-top: 1.6px solid #bbb;
  border-right: 1.6px solid #bbb;
  transform: rotate(45deg);
  transition: transform 0.2s;
}

.sec-arrow--open { transform: rotate(135deg); }

/* ===== 空状态 ===== */
.empty-state {
  display: flex;
  flex-direction: column;
  align-items: center;
  padding: 26px 0 34px;
}

.empty-state__icon {
  width: 88px;
  height: 88px;
  font-size: 88px;
  color: #e0e3e8;
}

.empty-state__text {
  margin-top: 6px;
  font-size: 14px;
  color: #999;
}

/* ===== 记录卡片（原型 .rec） ===== */
.rec {
  padding: 4px 16px 12px;
  margin-bottom: 8px;
  background: #fff;
}

.rec-row {
  display: flex;
  align-items: center;
  justify-content: space-between;
  min-height: 34px;
  font-size: 15px;
  color: #333;
}

.rec-row__label {
  flex: 1;
  min-width: 0;
  color: #333;
}

.rec-badge {
  display: inline-block;
  flex-shrink: 0;
  padding: 2px 8px;
  font-size: 12px;
  line-height: 1.4;
  border: 1px solid transparent;
  border-radius: 4px;
}

.rec-badge--ok {
  color: #67c23a;
  background: #f0f9eb;
  border-color: #95d475;
}

.rec-badge--pending {
  color: #e6a23c;
  background: #fdf6ec;
  border-color: #f5d9a8;
}

.rec-badge--muted {
  color: #909399;
  background: #f4f4f5;
  border-color: #d3d4d6;
}

.rec-vouchers {
  display: flex;
  flex-wrap: wrap;
  gap: 10px;
  padding: 4px 0 8px;
}

.rec-vouchers__img {
  width: 56px;
  height: 56px;
  background: #eef4ff;
  border-radius: 8px;
}

.rec-time {
  display: flex;
  align-items: center;
  justify-content: space-between;
  padding-top: 10px;
  margin-top: 8px;
  font-size: 14px;
  color: #999;
  border-top: 1px solid #f0f0f0;
}

.rec-edit {
  padding: 7px 18px;
  font-size: 14px;
  color: #fff;
  background: #2d7aff;
  border-radius: 6px;
}

.rec-edit:active { background: #1e6ef5; }

.hint {
  padding: 40px 0;
  font-size: 14px;
  color: #999;
  text-align: center;
}
</style>
