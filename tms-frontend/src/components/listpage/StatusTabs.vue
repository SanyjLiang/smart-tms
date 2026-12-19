<template>
  <el-tabs :model-value="modelValue" @tab-change="$emit('change', $event)">
    <el-tab-pane
      v-for="item in options"
      :key="item.value"
      :name="item.value"
      :label="item.count == null ? item.label : item.label + ' (' + item.count + ')'"
    />
  </el-tabs>
</template>
<script setup lang="ts">
import type { StatusValue, StatusOption } from './type'
defineProps<{ modelValue?: StatusValue; options: StatusOption[] }>()
defineEmits<{ change: [value: StatusValue] }>()
</script>
