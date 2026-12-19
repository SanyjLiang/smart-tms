<template>
  <div class="print-view">
    <div class="print-actions no-print">
      <el-button type="primary" :disabled="disabled" @click="print"
        ><slot name="action">打印</slot></el-button
      >
    </div>
    <section class="print-content"><slot /></section>
  </div>
</template>

<script setup lang="ts">
import { ElMessage } from 'element-plus'

withDefaults(defineProps<{ disabled?: boolean }>(), { disabled: false })

function cleanup() {
  document.body.classList.remove('tms-printing')
}
function print() {
  document.body.classList.add('tms-printing')
  // 只依赖 afterprint 清理：Chrome 的打印是异步的，
  // 用定时器会在用户还在选择打印机时提前移除打印样式
  window.addEventListener('afterprint', cleanup, { once: true })
  try {
    window.print()
  } catch {
    cleanup()
    ElMessage.error('当前环境无法调用打印功能')
  }
}
</script>

<style>
@media print {
  body.tms-printing * {
    visibility: hidden !important;
  }
  body.tms-printing .print-view,
  body.tms-printing .print-view * {
    visibility: visible !important;
  }
  body.tms-printing .print-view {
    position: absolute !important;
    left: 0 !important;
    top: 0 !important;
    width: 100% !important;
    margin: 0 !important;
    padding: 0 !important;
  }
  body.tms-printing .no-print {
    display: none !important;
  }
  @page {
    margin: 12mm;
  }
}
</style>
