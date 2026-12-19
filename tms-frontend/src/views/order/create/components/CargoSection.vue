<template>
  <section-card title="货物信息">
    <section class="cargo__toolbar">
      <el-link type="primary" underline="never" @click="addGoods">添加货物</el-link>
    </section>

    <el-table
      class="cargo__table"
      :data="form.goodsList"
      border
      empty-text="暂无数据"
      :row-class-name="rowClassName"
    >
      <el-table-column label="货物类型" width="180">
        <template #default="{ row }">
          <dict-select
            v-model="row.goodsType"
            :items="GOODS_TYPE_ITEMS"
            item-value-key="code"
            placeholder="请选择"
          />
        </template>
      </el-table-column>
      <el-table-column label="货物名称" min-width="200">
        <template #default="{ row }">
          <el-input v-model="row.goodsName" placeholder="请输入货物名称" clearable />
        </template>
      </el-table-column>
      <el-table-column label="货物单位" width="140">
        <template #default="{ row }">
          <enum-select v-model="row.goodsUnit" :options="GOODS_UNIT_OPTIONS" placeholder="请选择" />
        </template>
      </el-table-column>
      <el-table-column label="货物量" width="150">
        <template #default="{ row }">
          <el-input-number
            v-model="row.goodsQuantity"
            :controls="false"
            :min="0"
            :precision="3"
            placeholder="请输入货物量"
            style="width: 100%"
          />
        </template>
      </el-table-column>
      <el-table-column label="备注" min-width="180">
        <template #default="{ row }">
          <el-input v-model="row.remark" placeholder="请输入备注" clearable maxlength="1000" />
        </template>
      </el-table-column>
      <el-table-column label="操作" width="80" align="center">
        <template #default="{ $index }">
          <el-link type="danger" underline="never" @click="removeGoods($index)">删除</el-link>
        </template>
      </el-table-column>
    </el-table>

    <section v-if="errorMessage" class="cargo__error">{{ errorMessage }}</section>
  </section-card>
</template>

<script setup lang="ts">
import { ref } from 'vue'
import DictSelect from '@/components/dict-select/DictSelect.vue'
import EnumSelect from '@/components/enum-select/EnumSelect.vue'
import {
  GOODS_TYPE_ITEMS,
  GOODS_UNIT,
  GOODS_UNIT_OPTIONS
} from '@/apis/order/constants'
import SectionCard from './SectionCard.vue'
import type { OrderFormModel, OrderGoodsForm } from '../type'

/** 组件属性 */
const props = defineProps<{
  model: OrderFormModel
}>()

/** 共享模型别名，四个区块改的是页面上的同一份对象 */
const form = props.model

/** 校验错误提示 */
const errorMessage = ref('')
/** 校验失败的行下标 */
const errorRows = ref<Record<string, boolean>>({})

/**
 * 添加一行空白货物
 * 默认单位给「车」，减少一次选择；类型和名称仍由用户填写
 */
function addGoods() {
  const row: OrderGoodsForm = {
    goodsType: undefined,
    goodsName: undefined,
    goodsQuantity: undefined,
    goodsUnit: GOODS_UNIT.TRUCK,
    remark: undefined
  }
  form.goodsList.push(row)
  errorMessage.value = ''
}

/**
 * 删除一行货物
 * @param index 行下标
 */
function removeGoods(index: number) {
  form.goodsList.splice(index, 1)
  errorRows.value = {}
  errorMessage.value = ''
}

/**
 * 行样式：校验失败的行标红
 * @param param 行数据与下标
 */
function rowClassName({ rowIndex }: { row: OrderGoodsForm; rowIndex: number }) {
  return errorRows.value[String(rowIndex)] ? 'is-error' : ''
}

/**
 * 货物区校验
 * 接口要求 goodsList 必填，因此至少要一行，且每行四个关键字段要完整
 * @returns 错误提示列表，空数组代表通过
 */
function validate(): string[] {
  const messages: string[] = []
  errorRows.value = {}

  if (form.goodsList.length === 0) {
    messages.push('请至少添加一条货物信息')
    errorMessage.value = messages.join('；')
    return messages
  }

  form.goodsList.forEach((row, index) => {
    const missing: string[] = []
    if (!row.goodsType) missing.push('货物类型')
    if (!row.goodsName || !row.goodsName.trim()) missing.push('货物名称')
    if (row.goodsUnit === undefined || row.goodsUnit === null) missing.push('货物单位')
    if (row.goodsQuantity === undefined || row.goodsQuantity === null || row.goodsQuantity <= 0) {
      missing.push('货物量')
    }
    if (missing.length) {
      errorRows.value[String(index)] = true
      messages.push(`第 ${index + 1} 行货物缺少或无效：${missing.join('、')}`)
    }
  })

  errorMessage.value = messages.join('；')
  return messages
}

/** 清除校验状态 */
function clearValidate() {
  errorRows.value = {}
  errorMessage.value = ''
}

defineExpose({ validate, clearValidate, addGoods })
</script>

<style scoped>
.cargo__toolbar {
  margin-bottom: 8px;
}

.cargo__toolbar :deep(.el-link) {
  font-size: 13px;
}

.cargo__table :deep(.is-error) td {
  background-color: var(--el-color-danger-light-9);
}

.cargo__error {
  margin-top: 8px;
  font-size: 12px;
  color: var(--el-color-danger);
}
</style>
