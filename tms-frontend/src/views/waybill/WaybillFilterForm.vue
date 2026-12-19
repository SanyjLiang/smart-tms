<template>
  <!--
    运单列表查询区（对齐参考原型）：
    四列网格，查询/重置与“隐藏作废单据”放在最后一行右侧。
    查询区整体显隐由 ListPage 工具栏的“显示查询/收起查询”控制，不再使用“展开更多”。
  -->
  <el-form
    class="waybill-filter"
    label-width="92px"
    label-suffix=":"
    @submit.prevent="emit('search')"
  >
    <el-row :gutter="12">
      <el-col :xs="24" :sm="12" :lg="6">
        <el-form-item label="运单号">
          <el-input
            v-model="form.waybillNumbers"
            placeholder="多个运单号用英文逗号分隔"
            clearable
          />
        </el-form-item>
      </el-col>

      <el-col :xs="24" :sm="12" :lg="6">
        <el-form-item label="销售">
          <EntitySelect
            v-model="form.managerIdList"
            :load-options="loadSales"
            multiple
            clearable
            placeholder="请选择销售员"
          />
        </el-form-item>
      </el-col>

      <el-col :xs="24" :sm="12" :lg="6">
        <el-form-item label="调度员">
          <EntitySelect
            v-model="form.scheduleIdList"
            :load-options="loadSchedule"
            multiple
            clearable
            placeholder="请选择调度员"
          />
        </el-form-item>
      </el-col>

      <el-col :xs="24" :sm="12" :lg="6">
        <el-form-item label="客服">
          <EntitySelect
            v-model="form.customerIdList"
            :load-options="loadCustomerService"
            multiple
            clearable
            placeholder="请选择客服"
          />
        </el-form-item>
      </el-col>

      <el-col :xs="24" :sm="12" :lg="6">
        <el-form-item label="货主">
          <ShipperSelect v-model="form.shipperId" width="100%" clearable placeholder="请选择货主" />
        </el-form-item>
      </el-col>

      <el-col :xs="24" :sm="12" :lg="6">
        <el-form-item label="车辆">
          <EntitySelect
            v-model="form.vehicleIdList"
            :load-options="listVehicleOptions"
            multiple
            clearable
            placeholder="请选择车辆"
          />
        </el-form-item>
      </el-col>

      <el-col :xs="24" :sm="12" :lg="6">
        <el-form-item label="司机">
          <EntitySelect
            v-model="form.driverIdList"
            :load-options="loadDrivers"
            multiple
            clearable
            placeholder="请选择司机"
          />
        </el-form-item>
      </el-col>

      <el-col :xs="24" :sm="12" :lg="6">
        <el-form-item label="关键字">
          <el-input
            v-model="form.keywords"
            placeholder="运单号/创建人/订单号/箱号/铅封号"
            clearable
          />
        </el-form-item>
      </el-col>

      <el-col :xs="24" :sm="12" :lg="6">
        <el-form-item label="车辆经营方式">
          <el-select
            v-model="form.vehicleBusinessMode"
            multiple
            clearable
            collapse-tags
            placeholder="请选择经营方式"
          >
            <el-option
              v-for="option in BUSINESS_MODE_OPTIONS"
              :key="option.value"
              :value="option.value"
              :label="option.label"
            />
          </el-select>
        </el-form-item>
      </el-col>

      <el-col :xs="24" :sm="12" :lg="6">
        <el-form-item label="运单异常类型">
          <el-select
            v-model="form.exceptionTypeList"
            multiple
            clearable
            collapse-tags
            placeholder="请选择异常类型"
          >
            <el-option
              v-for="option in EXCEPTION_TYPE_OPTIONS"
              :key="option.value"
              :value="option.value"
              :label="option.label"
            />
          </el-select>
        </el-form-item>
      </el-col>

      <el-col :xs="24" :sm="12" :lg="6">
        <el-form-item label="创建时间">
          <el-date-picker
            v-model="form.createDateRange"
            type="daterange"
            value-format="YYYY-MM-DD"
            start-placeholder="开始日期"
            end-placeholder="结束日期"
            range-separator="至"
            clearable
            style="width: 100%"
          />
        </el-form-item>
      </el-col>
    </el-row>

    <div class="waybill-filter__actions">
      <el-checkbox v-model="form.hideCancelFlag" @change="emit('search')">
        隐藏作废单据
      </el-checkbox>
      <el-button type="primary" native-type="submit" icon="icon-search">查询</el-button>
      <el-button icon="icon-reset" @click="emit('reset')">重置</el-button>
    </div>
  </el-form>
</template>

<script setup lang="ts">
import { toRef } from 'vue'
import EntitySelect from '@/components/entity-select/EntitySelect.vue'
import ShipperSelect from '@/components/shipper-select/ShipperSelect.vue'
import {
  listDriverOptions,
  listRoleEmployeeOptions,
  listVehicleOptions,
  WAYBILL_ROLE_CONFIG_KEYS
} from '@/apis/waybill/options'
import type { WaybillFilters } from './model'

const props = defineProps<{
  /** 列表草稿条件，直接修改对象字段，点击查询时才生效 */
  model: WaybillFilters
}>()

/**
 * 草稿模型别名
 * 用 toRef 跟随列表 draft 的替换（重置时会换成新对象），
 * 同时绕过 vue/no-mutating-props 对 props.model.x 的误报。
 */
const form = toRef(props, 'model')

const emit = defineEmits<{
  (event: 'search'): void
  (event: 'reset'): void
}>()

/** 车辆经营方式：1 内管车，2 挂靠车，3 外派车 */
const BUSINESS_MODE_OPTIONS = [
  { value: 1, label: '内管车' },
  { value: 2, label: '挂靠车' },
  { value: 3, label: '外派车' }
]

/** 运单异常类型：10 装货位置异常，20 卸货位置异常 */
const EXCEPTION_TYPE_OPTIONS = [
  { value: 10, label: '装货地点位置异常' },
  { value: 20, label: '卸货地点位置异常' }
]

const loadSales = () => listRoleEmployeeOptions(WAYBILL_ROLE_CONFIG_KEYS.sales)
const loadSchedule = () => listRoleEmployeeOptions(WAYBILL_ROLE_CONFIG_KEYS.schedule)
const loadCustomerService = () => listRoleEmployeeOptions(WAYBILL_ROLE_CONFIG_KEYS.customerService)
const loadDrivers = () => listDriverOptions()
</script>

<style scoped>
.waybill-filter {
  width: 100%;
  max-width: 1320px;
  margin: 0 auto;
  padding: 8px 12px 4px;
  background: var(--el-bg-color);
  border-radius: 6px;
  box-sizing: border-box;
}

.waybill-filter :deep(.el-form-item) {
  margin-bottom: 6px;
}

.waybill-filter__actions {
  display: flex;
  align-items: center;
  justify-content: flex-end;
  gap: 4px;
  padding-top: 0;
}

.waybill-filter__actions :deep(.el-checkbox) {
  margin-right: 6px;
}
</style>
