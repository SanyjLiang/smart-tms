<script lang="ts" setup>
import type { WaybillGoods } from '@/api/business/types'
import { GOODS_UNIT_LABEL } from '@/api/business/dict'

/**
 * 运单详情 - 货物信息（严格对齐原型 waybill-detail.html）。
 *
 * 表头 13px #999；单元格 15px #333，flex 比例 1.3 / 1.3 / 0.8 / 0.8
 * （货物类型 / 名称 / 单位 / 货物量），列间 1×14px #e2e2e2 竖线，行 padding 12px 0。
 */
interface Props {
  items: WaybillGoods[]
  title?: string
}

withDefaults(defineProps<Props>(), {
  title: '货物信息',
})

const COLUMNS = [
  { label: '货物类型', flex: 1.3 },
  { label: '名称', flex: 1.3 },
  { label: '单位', flex: 0.8 },
  { label: '货物量', flex: 0.8 },
]

function unitName(item: WaybillGoods) {
  if (item.goodsUnitName)
    return item.goodsUnitName
  return item.goodsUnit != null ? GOODS_UNIT_LABEL[item.goodsUnit] : '--'
}
</script>

<template>
  <detail-section :title="title">
    <view class="cargo">
      <view class="cargo__row is-head">
        <text
          v-for="(column, index) in COLUMNS"
          :key="column.label"
          class="cargo__cell"
          :style="{ flex: column.flex }"
          :class="{ 'is-divider': index > 0 }"
        >
          {{ column.label }}
        </text>
      </view>

      <view v-for="item in items" :key="item.waybillGoodsId" class="cargo__row">
        <text class="cargo__cell" :style="{ flex: COLUMNS[0].flex }">
          {{ item.goodsTypeName || '--' }}
        </text>
        <text class="cargo__cell is-divider" :style="{ flex: COLUMNS[1].flex }">
          {{ item.goodsName || '--' }}
        </text>
        <text class="cargo__cell is-divider" :style="{ flex: COLUMNS[2].flex }">
          {{ unitName(item) }}
        </text>
        <text class="cargo__cell is-divider" :style="{ flex: COLUMNS[3].flex }">
          {{ item.goodsQuantity ?? '--' }}
        </text>
      </view>

      <view v-if="!items.length" class="cargo__empty">
        暂无货物信息
      </view>
    </view>
  </detail-section>
</template>

<style scoped>
.cargo__row {
  display: flex;
  align-items: center;
  padding: 12px 0;
  border-bottom: 1px solid #f0f0f0;
}

.cargo__row:last-child {
  border-bottom: none;
}

.cargo__row.is-head {
  padding: 4px 0 10px;
  border-bottom: none;
}

.cargo__cell {
  padding-left: 14px;
  font-size: 15px;
  line-height: 20px;
  color: #333;
  word-break: break-all;
}

.cargo__row.is-head .cargo__cell {
  font-size: 13px;
  color: #999;
}

.cargo__cell.is-divider {
  border-left: 1px solid #e2e2e2;
}

.cargo__row.is-head .cargo__cell.is-divider {
  border-left: none;
}

.cargo__empty {
  padding: 16px 0;
  font-size: 13px;
  color: #bbb;
  text-align: center;
}

.dark .cargo__cell {
  color: rgba(255, 255, 255, 0.85);
}

.dark .cargo__row {
  border-bottom-color: rgba(255, 255, 255, 0.08);
}

.dark .cargo__cell.is-divider {
  border-left-color: rgba(255, 255, 255, 0.12);
}
</style>
