<script lang="ts" setup>
import type { FormSection } from './types'
import VehicleFormField from './field.vue'
import VehicleFormSection from './section.vue'

interface Props {
  title: string
  sections: FormSection[]
  model: Record<string, any>
  submitting?: boolean
  submitText?: string
}

withDefaults(defineProps<Props>(), {
  submitting: false,
  submitText: '提交审核',
})

const emit = defineEmits<{
  (e: 'submit'): void
  (e: 'cancel'): void
  (e: 'field-change', payload: { prop: string, value: string }): void
}>()
</script>

<template>
  <view class="vf-page">
    <view class="vf-page__nav">
      <view class="vf-page__back" @click="emit('cancel')">
        <wd-icon name="arrow-left" size="20px" />
      </view>
      <text class="vf-page__title">
        {{ title }}
      </text>
      <view class="vf-page__nav-right" />
    </view>

    <view class="vf-page__body">
      <vehicle-form-section
        v-for="section in sections"
        :key="section.title"
        :title="section.title"
      >
        <vehicle-form-field
          v-for="field in section.fields"
          :key="field.prop"
          :field="field"
          :model-value="String(model[field.prop] ?? '')"
          :model="model"
          @update:model-value="emit('field-change', { prop: field.prop, value: $event })"
        />
      </vehicle-form-section>

      <view class="vf-page__tip">
        请核对信息后提交，提交后进入审核流程
      </view>
    </view>

    <form-action-bar
      :submit-text="submitText"
      :loading="submitting"
      :show-cancel="true"
      cancel-text="取消"
      @submit="emit('submit')"
      @cancel="emit('cancel')"
    />
  </view>
</template>

<style scoped>
.vf-page {
  min-height: 100vh;
  background: #f5f6f8;
}

.vf-page__nav {
  position: sticky;
  top: 0;
  z-index: 20;
  display: flex;
  align-items: center;
  height: 46px;
  padding: var(--status-bar-height, 0px) 12px 0;
  background: #2d7aff;
  color: #fff;
}

.vf-page__back {
  display: flex;
  align-items: center;
  justify-content: flex-start;
  width: 44px;
  height: 44px;
}

.vf-page__title {
  flex: 1;
  font-size: 16px;
  font-weight: 600;
  color: #fff;
  text-align: center;
}

.vf-page__nav-right {
  width: 44px;
}

.vf-page__body {
  padding: 2px 0 12px;
}

.vf-page__tip {
  padding: 4px 24px 0;
  font-size: 11px;
  line-height: 1.6;
  color: var(--wot-text-auxiliary);
  text-align: center;
}

.dark .vf-page {
  background: var(--wot-dark-background, #111827);
}

.dark .vf-page__nav {
  background: var(--wot-dark-background2, #1f2937);
}

.dark .vf-page__title {
  color: rgba(255, 255, 255, 0.92);
}

.dark .vf-page__tip {
  color: rgba(255, 255, 255, 0.4);
}
</style>
