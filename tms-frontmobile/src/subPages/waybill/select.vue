<script lang="ts" setup>
import type { ExpenseScene, Waybill } from '@/api/business/types'
import { onLoad } from '@dcloudio/uni-app'
import { computed, ref } from 'vue'
import { EXPENSE_SCENES } from '@/api/business/dict'
import { WAYBILL_STATUS } from '@/api/business/types'
import { fetchWaybillList } from '@/api/business/waybill'
import { useGlobalToast } from '@/composables/useGlobalToast'

/**
 * 选择运单（严格对齐原型 driver/report/report-select.html）。
 *
 * 结构：可上报运单卡片（运单号 16px #888 → 装/卸路线行 → 右对齐「费用上报」）
 *      → 「--我是有底线的--」→ 底部「暂无运单,直接上报」。
 * 交互：点「费用上报」带运单上下文进对应表单；点底部按钮清空运单上下文直接进表单。
 *
 * 接口口径（评审 P1/P2）：
 * - 列表走 `GET /waybill/query-all`，**分页参数是 pageIndex / pageSize**（不是 pageNum），
 *   返回体是 `{ pageIndex, pageSize, total, pages, rows }`，换算在 `api/business/http`；
 * - 后端只支持单个 `waybillStatus`，没有 `waybillStatusList`，所以先取「运输中 + 运输完成」
 *   两页合并去重；同理列表 DTO 没有装卸地点，缺失时卡片退化为「货主简称 / 车牌」两行，
 *   等后端补 `placingLocation` / `unloadingLocation` 后自动恢复原型样式。
 */
definePage({
  name: 'waybill-select',
  type: 'page',
  style: {
    navigationBarTitleText: '选择运单',
  },
})

const router = useRouter()
const toast = useGlobalToast()

const PAGE_SIZE = 20

const scene = ref<ExpenseScene>('cash')
const waybillId = ref('')
const waybillNumber = ref('')
const rows = ref<Waybill[]>([])
const loading = ref(false)
const finished = ref(false)
const pageNum = ref(1)

const sceneMeta = computed(() => EXPENSE_SCENES[scene.value])
/** 每个功能点一张独立页面：现金/油费/ETC/尿素/出车款/油卡充值 */
const targetName = computed(() => sceneMeta.value.page)
const rowActionText = computed(() => (sceneMeta.value.kind === 'report' ? '费用上报' : '去申请'))
/** 批注：原型文案是半角逗号「暂无运单,直接上报」 */
const skipText = computed(() => (sceneMeta.value.kind === 'report' ? '暂无运单,直接上报' : '暂无运单,直接申请'))

/** 是否展示装/卸地点行：后端列表 DTO 有地址才展示，否则退化为货主/车牌 */
function hasAddress(row: Waybill) {
  return !!(row.placingLocation || row.unloadingLocation)
}

async function loadMore() {
  if (loading.value || finished.value)
    return
  loading.value = true
  try {
    // 只有运输中 / 运输完成的运单才能补录费用（待接单与作废不出现）
    const statusList = [WAYBILL_STATUS.TRANSPORT, WAYBILL_STATUS.COMPLETE]
    const results = await Promise.all(statusList.map(waybillStatus => fetchWaybillList({
      waybillStatus,
      pageNum: pageNum.value,
      pageSize: PAGE_SIZE,
    })))
    const merged = results.flatMap(result => result.list)
    // 两页合并后按运单号去重（同一运单不会跨状态重复，这里只防接口抖动）
    const existing = new Set(rows.value.map(item => item.waybillId))
    const next = merged.filter(item => !existing.has(item.waybillId))
    rows.value = [...rows.value, ...next]
    const total = results.reduce((sum, result) => sum + result.total, 0)
    finished.value = next.length === 0 || rows.value.length >= total || results.every(result => result.list.length < PAGE_SIZE)
    if (next.length)
      pageNum.value += 1
  }
  catch (err) {
    toast.error({ msg: err instanceof Error ? err.message : '运单加载失败', duration: 1800 })
  }
  finally {
    loading.value = false
  }
}

onLoad((options) => {
  const value = String(options?.scene ?? 'cash') as ExpenseScene
  scene.value = EXPENSE_SCENES[value] ? value : 'cash'
  waybillId.value = String(options?.waybillId ?? '')
  waybillNumber.value = String(options?.waybillNumber ?? '')
  void loadMore()
})

function goForm(waybill?: Waybill) {
  router.push({
    name: targetName.value,
    params: {
      scene: scene.value,
      waybillId: waybill?.waybillId ?? waybillId.value,
      waybillNumber: waybill?.waybillNumber ?? waybillNumber.value,
      vehicleId: waybill?.vehicleId ?? '',
      vehicleNumber: waybill?.vehicleNumber ?? '',
    },
  })
}
</script>

<template>
  <view class="waybill-select">
    <scroll-view class="waybill-select__content" scroll-y @scrolltolower="loadMore">
      <view v-for="item in rows" :key="item.waybillId" class="wb-card">
        <view class="wb-card__no">
          {{ item.waybillNumber }}
        </view>

        <!-- 有装卸地点：原型样式（装 / 卸 两行） -->
        <template v-if="hasAddress(item)">
          <view class="wb-card__row">
            <text class="wb-card__tag wb-card__tag--load">
              装
            </text>
            <text class="wb-card__address">
              {{ item.placingLocation || '--' }}
            </text>
          </view>
          <view class="wb-card__row">
            <text class="wb-card__tag wb-card__tag--unload">
              卸
            </text>
            <text class="wb-card__address">
              {{ item.unloadingLocation || '--' }}
            </text>
          </view>
        </template>

        <!-- 后端列表 DTO 暂未下发装卸地点（评审 P2）：退化为货主 / 车牌，不留空白卡 -->
        <template v-else>
          <view class="wb-card__row">
            <text class="wb-card__tag wb-card__tag--load">
              货
            </text>
            <text class="wb-card__address">
              {{ item.shortName || '--' }}
            </text>
          </view>
          <view class="wb-card__row">
            <text class="wb-card__tag wb-card__tag--unload">
              车
            </text>
            <text class="wb-card__address">
              {{ item.vehicleNumber || '--' }}
            </text>
          </view>
        </template>

        <view class="wb-card__op">
          <text class="wb-card__btn" @click="goForm(item)">
            {{ rowActionText }}
          </text>
        </view>
      </view>

      <view v-if="loading" class="wb-list-tip">
        加载中…
      </view>
      <view v-else-if="finished" class="wb-list-end">
        --我是有底线的--
      </view>
      <view v-else class="wb-list-tip" @click="loadMore">
        上拉加载更多
      </view>
    </scroll-view>

    <view v-if="scene !== 'oilRecharge'" class="waybill-select__foot">
      <view class="waybill-select__foot-btn" @click="goForm()">
        {{ skipText }}
      </view>
    </view>
  </view>
</template>

<style scoped>
.waybill-select {
  display: flex;
  flex-direction: column;
  min-height: 100vh;
  background: #f5f6f8;
}

.waybill-select__content {
  flex: 1;
  height: 0;
  padding-bottom: 92px;
}

/* ===== 运单卡片（原型 .wb-card） ===== */
.wb-card {
  padding: 0 16px 14px;
  margin: 12px 12px 0;
  background: #fff;
  border-radius: 10px;
}

.wb-card__no {
  padding: 14px 0 12px;
  font-size: 16px;
  color: #888;
  border-bottom: 1px solid #f0f0f0;
}

.wb-card__row {
  display: flex;
  gap: 10px;
  align-items: center;
  margin-top: 13px;
  font-size: 15px;
  color: #333;
}

.wb-card__tag {
  flex-shrink: 0;
  width: 21px;
  height: 21px;
  font-size: 12px;
  line-height: 21px;
  color: #fff;
  text-align: center;
  border-radius: 5px;
}

.wb-card__tag--load { background: #2d7aff; }

.wb-card__tag--unload { background: #ff8a2d; }

.wb-card__address {
  flex: 1;
  min-width: 0;
  word-break: break-all;
}

.wb-card__op {
  display: flex;
  justify-content: flex-end;
  margin-top: 14px;
}

.wb-card__btn {
  display: inline-flex;
  align-items: center;
  justify-content: center;
  min-width: 68px;
  height: 34px;
  padding: 0 16px;
  font-size: 14px;
  font-weight: 600;
  letter-spacing: 1px;
  color: #fff;
  background: linear-gradient(135deg, #4facfe 0%, #2d7aff 100%);
  border-radius: 8px;
  box-shadow: 0 3px 8px rgba(45, 122, 255, 0.35);
}

.wb-card__btn:active { filter: brightness(0.94); }

.wb-list-end,
.wb-list-tip {
  padding: 20px 0 8px;
  font-size: 14px;
  color: #bbb;
  text-align: center;
}

.wb-list-tip { color: #2d7aff; }

/* ===== 底部固定按钮（原型 .foot） ===== */
.waybill-select__foot {
  position: fixed;
  right: 0;
  bottom: 0;
  left: 0;
  padding: 12px 12px calc(12px + env(safe-area-inset-bottom));
  background: #f5f6f8;
}

.waybill-select__foot-btn {
  height: 50px;
  font-size: 17px;
  font-weight: 600;
  line-height: 50px;
  color: #fff;
  text-align: center;
  background: #1e7bff;
  border-radius: 8px;
}

.waybill-select__foot-btn:active { opacity: 0.9; }
</style>
