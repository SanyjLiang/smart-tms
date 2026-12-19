<script lang="ts" setup>
import type { ExpenseScene } from '@/api/business/types'
import { onLoad } from '@dcloudio/uni-app'
import { ref } from 'vue'

/**
 * 费用上报入口（严格对齐原型 driver/report/expense-report.html）。
 *
 * 两张白卡：费用上报 2×2 宫格（现金 / 加油 / ETC / 尿素）、费用申请 1×2 宫格（出车款 / 油卡充值）。
 * 点任意入口先进「选择运单」，再由选择页按类型进入对应表单页。
 */
definePage({
  name: 'expense-hub',
  type: 'page',
  style: {
    navigationBarTitleText: '费用上报',
  },
})

const router = useRouter()

const waybillId = ref('')
const waybillNumber = ref('')

onLoad((options) => {
  waybillId.value = String(options?.waybillId ?? '')
  waybillNumber.value = String(options?.waybillNumber ?? '')
})

interface EntryItem {
  key: ExpenseScene
  label: string
}

const REPORT_ENTRIES: EntryItem[] = [
  { key: 'cash', label: '现金' },
  { key: 'oil', label: '加油' },
  { key: 'etc', label: 'ETC' },
  { key: 'urea', label: '尿素' },
]

const APPLY_ENTRIES: EntryItem[] = [
  { key: 'advance', label: '出车款' },
  { key: 'oilRecharge', label: '油卡充值' },
]

function go(scene: ExpenseScene) {
  router.push({
    name: 'waybill-select',
    params: {
      scene,
      waybillId: waybillId.value,
      waybillNumber: waybillNumber.value,
    },
  })
}
</script>

<template>
  <view class="expense-hub">
    <view class="section-card">
      <view class="section-card__title">
        费用上报
      </view>
      <view class="grid--four grid">
        <view
          v-for="item in REPORT_ENTRIES"
          :key="item.key"
          class="grid__item"
          @click="go(item.key)"
        >
          <image class="grid__icon" :src="`/static/tms/${item.key}.svg`" />
          <text class="grid__label">
            {{ item.label }}
          </text>
        </view>
      </view>
    </view>

    <view class="section-card">
      <view class="section-card__title">
        费用申请
      </view>
      <view class="grid">
        <view
          v-for="item in APPLY_ENTRIES"
          :key="item.key"
          class="grid__item"
          @click="go(item.key)"
        >
          <image class="grid__icon" :src="`/static/tms/${item.key}.svg`" />
          <text class="grid__label">
            {{ item.label }}
          </text>
        </view>
      </view>
    </view>
  </view>
</template>

<style scoped>
.expense-hub {
  min-height: 100vh;
  padding-bottom: 24px;
  background: #f5f6f8;
}

/* ===== 区块卡片（原型 .section-card） ===== */
.section-card {
  margin: 12px 12px 0;
  overflow: hidden;
  background: #fff;
  border-radius: 10px;
}

.section-card__title {
  padding: 16px;
  font-size: 17px;
  font-weight: 700;
  color: #222;
  border-bottom: 1px solid #f0f0f0;
}

/* ===== 图标宫格（原型 .grid） ===== */
.grid {
  display: grid;
  grid-template-columns: 1fr 1fr;
}

.grid__item {
  display: flex;
  flex-direction: column;
  gap: 12px;
  align-items: center;
  padding: 30px 0 26px;
  font-size: 16px;
  color: #333;
}

.grid__item:active { background: #f7f9fc; }

.grid__item:nth-child(odd) { border-right: 1px solid #f0f0f0; }

/* 批注：四宫格第一行要补一条横向分隔线（原型 .grid.four .grid-item:nth-child(-n+2)） */
.grid--four .grid__item:nth-child(-n + 2) { border-bottom: 1px solid #f0f0f0; }

.grid__icon {
  width: 44px;
  height: 44px;
  font-size: 44px;
}

.grid__label {
  font-size: 16px;
  color: #333;
}
</style>
