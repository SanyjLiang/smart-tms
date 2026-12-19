<script lang="ts" setup>
/**
 * 地址选择器对外包装组件。
 *
 * 内嵌模式直接渲染 AmapPickerPanel；弹窗模式由 Wot UI `wd-popup` 承载同一个面板，
 * 确保两种模式共用地图、搜索、定位、地址解析和确认逻辑。
 */
import type {
  AmapAddress,
  AmapLocationPickerProps,
  AmapSelectedLocation,
} from '@/composables/types/amap'

/** 公开属性及默认值；具体说明见同目录 AmapLocationPicker.md。 */
const props = withDefaults(defineProps<AmapLocationPickerProps>(), {
  cancelText: '取消',
  confirmText: '确定',
  height: 360,
  mode: 'embedded',
  modelValue: null,
  showActions: true,
  title: '选择位置',
  visible: false,
})

/** 向业务页面转发选择结果、弹窗显隐和取消事件。 */
const emit = defineEmits<{
  'addresschange': [address: AmapAddress]
  'cancel': []
  'confirm': [location: AmapSelectedLocation]
  'update:modelValue': [location: AmapSelectedLocation]
  'update:visible': [visible: boolean]
}>()

/** 只有 popup 模式才需要创建 wd-popup，其余场景保持内联。 */
const isPopup = computed(() => props.mode === 'popup')

/** `v-model:visible` 的受控代理。 */
const popupVisible = computed({
  get: () => props.visible,
  set: (value: boolean) => emit('update:visible', value),
})

/** 转发中心地址变化，业务可用于联动地址详情或行政区表单。 */
function handleAddressChange(address: AmapAddress) {
  emit('addresschange', address)
}

/** 转发确认后的结构化地址，不在此处直接写业务状态。 */
function handleModelUpdate(location: AmapSelectedLocation) {
  emit('update:modelValue', location)
}

/** 确认成功后先抛事件，再关闭弹窗。 */
function handleConfirm(location: AmapSelectedLocation) {
  emit('confirm', location)
  popupVisible.value = false
}

/** 取消时保留父页面已确认的 modelValue，只关闭弹窗。 */
function handleCancel() {
  emit('cancel')
  popupVisible.value = false
}
</script>

<script lang="ts">
/**
 * uni-app 组件配置：允许外部 class 并共享 Wot UI 弹窗内部样式。
 */
export default {
  inheritAttrs: false,
  options: {
    addGlobalClass: true,
    styleIsolation: 'shared',
    virtualHost: true,
  },
}
</script>

<template>
  <!-- 弹窗模式 -->
  <wd-popup
    v-if="isPopup"
    v-model="popupVisible"
    position="bottom"
    round
    root-portal
    :close-on-click-modal="false"
    safe-area-inset-bottom
    custom-class="amap-location-picker__popup"
  >
    <amap-picker-panel
      v-bind="$attrs"
      :model-value="modelValue"
      :title="title"
      :height="height"
      :mode="mode"
      :show-actions="showActions"
      :cancel-text="cancelText"
      :confirm-text="confirmText"
      @update:model-value="handleModelUpdate"
      @addresschange="handleAddressChange"
      @confirm="handleConfirm"
      @cancel="handleCancel"
    />
  </wd-popup>

  <!-- 内嵌模式 -->
  <amap-picker-panel
    v-else
    v-bind="$attrs"
    :model-value="modelValue"
    :title="title"
    :height="height"
    :mode="mode"
    :show-actions="showActions"
    :cancel-text="cancelText"
    :confirm-text="confirmText"
    @update:model-value="handleModelUpdate"
    @addresschange="handleAddressChange"
    @confirm="handleConfirm"
    @cancel="handleCancel"
  />
</template>

<style lang="scss" scoped>
:deep(.amap-location-picker__popup) {
  width: 100%;
  max-width: 760px;
  margin: 0 auto;
  overflow: hidden;
}
</style>
