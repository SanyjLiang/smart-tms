<script lang="ts" setup>
import type { FormField } from './types'
import { computed, ref } from 'vue'
import { formatDate } from '@/utils/format'
import VehicleFormUpload from './upload.vue'

interface Props {
  field: FormField
  modelValue?: string
  model: Record<string, any>
}

const props = withDefaults(defineProps<Props>(), {
  modelValue: '',
})

const emit = defineEmits<{
  (e: 'update:modelValue', value: string): void
}>()

const selectRef = ref<{ open: () => void }>()
const dateRef = ref<{ open: () => void }>()

const value = computed(() => props.modelValue || '')

function update(next: string, extra?: any) {
  emit('update:modelValue', next)
  props.field.onChange?.(next, props.model)
  void extra
}

function onInput(event: any) {
  update(String(event?.detail?.value ?? ''))
}

function openSelect() {
  selectRef.value?.open()
}

function openDate() {
  dateRef.value?.open()
}

function onSelectConfirm(payload: { value?: string | number }) {
  update(String(payload?.value ?? ''))
}

function onDateConfirm(payload: { value?: number }) {
  if (!payload?.value)
    return
  update(formatDate(payload.value))
}

function clear() {
  update('')
}

const dateValue = computed(() => {
  const raw = value.value
  if (!raw)
    return Date.now()
  const time = new Date(raw.includes('T') ? raw : `${raw}T00:00:00`).getTime()
  return Number.isNaN(time) ? Date.now() : time
})

const displayValue = computed(() => {
  if (!value.value)
    return ''
  if (props.field.type === 'date')
    return formatDate(value.value)
  if (props.field.type === 'select')
    return props.field.options?.find(option => option.value === value.value)?.label || value.value
  return value.value
})
</script>

<template>
  <view class="vf-field" :class="[`is-${field.type}`, { 'is-block': field.type === 'textarea' || field.type === 'upload' }]">
    <view class="vf-field__label">
      <text class="vf-field__label-text">
        {{ field.label }}
      </text>
      <text v-if="field.required" class="vf-field__required">
        *
      </text>
    </view>

    <view class="vf-field__control">
      <template v-if="field.type === 'input'">
        <input
          class="vf-field__input"
          :value="value"
          :placeholder="field.placeholder || `请输入${field.label}`"
          placeholder-class="vf-field__placeholder"
          @input="onInput"
        >
      </template>

      <template v-else-if="field.type === 'textarea'">
        <textarea
          class="vf-field__textarea"
          :value="value"
          :placeholder="field.placeholder || `请输入${field.label}`"
          placeholder-class="vf-field__placeholder"
          :maxlength="field.maxlength || 140"
          :auto-height="false"
          @input="onInput"
        />
        <text class="vf-field__counter">
          {{ value.length }}/{{ field.maxlength || 140 }}
        </text>
      </template>

      <template v-else-if="field.type === 'select'">
        <view class="vf-field__picker" @click="openSelect">
          <text :class="value ? 'vf-field__value' : 'vf-field__placeholder-text'">
            {{ displayValue || field.placeholder || `请选择${field.label}` }}
          </text>
          <wd-icon name="arrow-right" size="15px" custom-class="vf-field__arrow" />
        </view>
        <wd-select-picker
          ref="selectRef"
          :z-index="110"
          :model-value="value"
          :columns="field.options || []"
          value-key="value"
          label-key="label"
          type="radio"
          :title="field.label"
          @confirm="onSelectConfirm"
        />
      </template>

      <template v-else-if="field.type === 'date'">
        <view class="vf-field__picker" @click="openDate">
          <text :class="value ? 'vf-field__value' : 'vf-field__placeholder-text'">
            {{ displayValue || field.placeholder || '请选择日期' }}
          </text>
          <view class="vf-field__picker-actions">
            <text v-if="value" class="vf-field__clear" @click.stop="clear">
              清除
            </text>
            <wd-icon name="arrow-right" size="15px" custom-class="vf-field__arrow" />
          </view>
        </view>
        <wd-datetime-picker
          ref="dateRef"
          :z-index="110"
          :model-value="dateValue"
          type="date"
          :title="field.label"
          @confirm="onDateConfirm"
        />
      </template>

      <template v-else-if="field.type === 'upload'">
        <vehicle-form-upload :model-value="value" :limit="field.limit || 1" @update:model-value="update" />
      </template>

      <text v-if="field.tip" class="vf-field__tip">
        {{ field.tip }}
      </text>
    </view>
  </view>
</template>

<style scoped>
.vf-field {
  display: flex;
  align-items: center;
  gap: 10px;
  min-height: 48px;
  padding: 7px 0;
  border-top: 1px solid #f1f5f9;
}

.vf-field:first-child {
  border-top: 0;
}

.vf-field.is-block {
  display: block;
}

.vf-field__label {
  display: flex;
  flex: none;
  align-items: center;
  width: 108px;
  font-size: 13px;
  line-height: 20px;
  color: var(--wot-text-secondary);
}

.vf-field.is-block .vf-field__label {
  width: 100%;
  margin-bottom: 6px;
}

.vf-field__required {
  margin-left: 2px;
  color: #ef4444;
}

.vf-field__control {
  flex: 1;
  min-width: 0;
}

.vf-field__input {
  width: 100%;
  height: 34px;
  font-size: 14px;
  color: var(--wot-text-main);
}

.vf-field__textarea {
  box-sizing: border-box;
  width: 100%;
  min-height: 72px;
  padding: 8px 10px;
  font-size: 13px;
  line-height: 1.5;
  color: var(--wot-text-main);
  background: #f8fafc;
  border-radius: 8px;
}

.vf-field__counter {
  display: block;
  margin-top: 4px;
  font-size: 11px;
  color: var(--wot-text-placeholder);
  text-align: right;
}

.vf-field__picker {
  display: flex;
  align-items: center;
  justify-content: space-between;
  min-height: 34px;
  gap: 8px;
}

.vf-field__picker-actions {
  display: flex;
  align-items: center;
  gap: 8px;
}

.vf-field__clear {
  font-size: 11px;
  color: #3b82f6;
}

.vf-field__value {
  font-size: 14px;
  color: var(--wot-text-main);
  word-break: break-all;
}

.vf-field__placeholder-text {
  font-size: 14px;
  color: var(--wot-text-placeholder);
}

.vf-field__arrow {
  flex: none;
  color: var(--wot-text-placeholder);
}

.vf-field__tip {
  display: block;
  margin-top: 2px;
  font-size: 11px;
  color: var(--wot-text-placeholder);
}

.dark .vf-field {
  border-top-color: rgba(255, 255, 255, 0.08);
}

.dark .vf-field__label,
.dark .vf-field__input,
.dark .vf-field__textarea,
.dark .vf-field__value {
  color: rgba(255, 255, 255, 0.88);
}

.dark .vf-field__textarea {
  background: rgba(255, 255, 255, 0.06);
}

.dark .vf-field__placeholder-text,
.dark .vf-field__tip,
.dark .vf-field__counter {
  color: rgba(255, 255, 255, 0.4);
}
</style>
