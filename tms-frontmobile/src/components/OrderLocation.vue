<script lang="ts" setup>
import type { OrderPath } from '@/api/business/orders'
import { fetchOrderAreas, ORDER_PATH_LABEL } from '@/api/business/orders'

const model = defineModel<OrderPath>({ required: true })
</script>

<template>
  <detail-section :title="`${ORDER_PATH_LABEL[model.type]}地点`">
    <business-choice label="省份" :selected="model.provinceName" :query="(keyword: string) => fetchOrderAreas('0', keyword)" @select="model = { ...model, province: $event.value, provinceName: $event.label, city: '', cityName: '', district: '', districtName: '' }" />
    <business-choice v-if="model.province" label="城市" :selected="model.cityName" :query="(keyword: string) => fetchOrderAreas(model.province, keyword)" @select="model = { ...model, city: $event.value, cityName: $event.label, district: '', districtName: '' }" />
    <business-choice v-if="model.city" label="区县" :selected="model.districtName" :query="(keyword: string) => fetchOrderAreas(model.city, keyword)" @select="model = { ...model, district: $event.value, districtName: $event.label }" />
    <order-field v-model="model.address" label="详细地址" placeholder="请输入详细地址" clearable />
    <order-field v-model="model.contactName" label="联系人" placeholder="请输入联系人" clearable />
    <order-field v-model="model.contactPhone" label="联系电话" placeholder="请输入联系电话" clearable />
  </detail-section>
</template>
