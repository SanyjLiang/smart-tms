<template>
  <section aria-labelledby="waybill-list-title">
    <h1 id="waybill-list-title">运单列表</h1>
    <el-table :data="waybillList" row-key="waybillId" empty-text="暂无运单">
      <el-table-column prop="waybillNumber" label="运单号" min-width="170" />
      <el-table-column prop="orderNo" label="订单号" min-width="170" />
      <el-table-column prop="shipperName" label="客户" min-width="120" />
      <el-table-column prop="vehicleNumber" label="车辆" min-width="120" />
      <el-table-column label="运单状态" min-width="120">
        <template #default="{ row }">
          <el-tag :type="row.status.type">
            {{ row.status.label }}
          </el-tag>
        </template>
      </el-table-column>
      <el-table-column label="操作" width="110">
        <template #default="{ row }">
          <router-link
            :to="{ name: 'WaybillDetail', params: { waybillId: row.waybillId } }"
            :aria-label="`查看详情 ${row.waybillNumber}`"
          >
            查看详情
          </router-link>
        </template>
      </el-table-column>
    </el-table>
  </section>
</template>

<script setup lang="ts">
import { waybillList } from './detail-data'
</script>

<style scoped>
h1 {
  margin: 0 0 16px;
  font-size: 22px;
}
</style>
