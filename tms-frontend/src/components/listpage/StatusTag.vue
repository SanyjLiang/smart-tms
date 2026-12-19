<template>
  <el-tag effect="plain" :style="option?.color ? { color: option.color } : {}">{{
    option?.label ?? String(value ?? '—')
  }}</el-tag>
</template>
<script setup lang="ts">
import { computed } from 'vue'
import type { StatusValue, StatusOption } from './type'
const props = defineProps<{ value?: StatusValue; options: StatusOption[] }>()
const option = computed(() => props.options.find((item) => item.value === props.value))
</script>
