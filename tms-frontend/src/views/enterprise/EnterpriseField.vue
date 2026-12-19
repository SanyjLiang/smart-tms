<template>
  <slot v-if="field.type === 'custom'" />
  <el-select v-else-if="field.type === 'select'" v-model="value" :clearable="!field.required"
    :aria-label="field.label" :placeholder="field.label">
    <el-option v-for="option in field.options" :key="String(option.value)" :label="option.label" :value="option.value" />
  </el-select>
  <el-switch v-else-if="field.type === 'switch'" v-model="value" :aria-label="field.label" />
  <el-input-number v-else-if="field.type === 'number'" v-model="value" :min="0" :precision="0" :aria-label="field.label" />
  <el-date-picker v-else-if="field.type === 'date' || field.type === 'datetime'" v-model="value"
    :type="field.type" :value-format="field.type === 'date' ? 'YYYY-MM-DD' : 'YYYY-MM-DD HH:mm:ss'" :aria-label="field.label"
    :placeholder="field.label" />
  <el-input v-else-if="field.type === 'lines'" :model-value="Array.isArray(value) ? value.join('\n') : value"
    :aria-label="field.label" type="textarea" :rows="2" placeholder="每行填写一个文件标识"
    @update:model-value="value = $event.split('\n')" />
  <el-input v-else v-model="value" :aria-label="field.label" :placeholder="field.label"
    :type="field.type === 'textarea' ? 'textarea' : field.key === 'accessKey' ? 'password' : 'text'" :rows="5" />
</template>

<script setup lang="ts">
import type { Field } from './definitions'

defineProps<{ field: Field }>()
const value = defineModel<any>()
</script>
