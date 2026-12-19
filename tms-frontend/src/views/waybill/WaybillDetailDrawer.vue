<template>
  <el-drawer v-model="visible" title="运单详情" size="min(840px, 94vw)" destroy-on-close>
    <WaybillDetailContent
      v-if="visible"
      :waybill-id="waybill?.waybillId"
      @updated="emit('updated')"
    />
  </el-drawer>
</template>

<script setup lang="ts">
import { computed } from 'vue'
import type { WaybillVO } from '@/apis/waybill/type'
import WaybillDetailContent from './WaybillDetailContent.vue'

const props = defineProps<{ modelValue: boolean; waybill: WaybillVO | null }>()
const emit = defineEmits<{ 'update:modelValue': [value: boolean]; updated: [] }>()
const visible = computed({
  get: () => props.modelValue,
  set: (open: boolean) => emit('update:modelValue', open)
})
</script>
