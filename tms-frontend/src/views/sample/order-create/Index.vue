<template>
  <section class="order-preview">
    <el-alert
      type="info"
      :closable="false"
      title="订单创建页预览"
      description="src/views/order/create/Index.vue。正式路由为 /order/create，保存/取消会跳 /order/list；本预览页只接事件、不跳转，方便单独调页面。"
    />

    <section v-if="lastPayload" class="order-preview__result">
      <el-collapse>
        <el-collapse-item :title="`最近一次提交数据（订单ID：${lastOrderId}）`">
          <pre class="order-preview__json">{{ lastPayload }}</pre>
        </el-collapse-item>
      </el-collapse>
    </section>

    <order-create
      @saved="handleSaved"
      @back-to-list="handleBackToList"
      @assign="handleAssign"
      @cancel="handleCancel"
    />
  </section>
</template>

<script setup lang="ts">
import { ref } from 'vue'
import { ElMessage } from 'element-plus'
import OrderCreate from '@/views/order/create/Index.vue'
import type { OrderCreateSavedPayload } from '@/views/order/create/type'

/** 最近一次提交的订单ID */
const lastOrderId = ref<number | string>()
/** 最近一次提交的请求体，格式化后用于自测核对 */
const lastPayload = ref('')

/** 保存成功：记录本次提交内容，方便核对字段 */
function handleSaved(payload: OrderCreateSavedPayload) {
  lastOrderId.value = payload.orderId
  lastPayload.value = JSON.stringify(payload.payload, null, 2)
}

/** 「保存」后的返回列表动作：预览页不跳转，只提示；正式路由会回 /order/list */
function handleBackToList(orderId: number | string) {
  ElMessage.success(`订单 ${orderId} 已保存（预览页不跳转，正式路由会返回订单列表）`)
}

/** 「保存并分配司机」：分配弹窗不在本次范围 */
function handleAssign(orderId: number | string) {
  ElMessage.info(`订单 ${orderId} 已保存，分配司机弹窗待接入`)
}

/** 取消创建 */
function handleCancel() {
  ElMessage.info('已取消创建（预览页不跳转，正式路由会返回订单列表）')
}
</script>

<style scoped>
.order-preview {
  display: flex;
  flex-direction: column;
  gap: 12px;
}

.order-preview__result {
  padding: 0 14px;
  background-color: #fff;
  border-radius: 5px;
}

.order-preview__json {
  margin: 0;
  max-height: 320px;
  overflow: auto;
  font-size: 12px;
  line-height: 1.6;
  color: var(--el-text-color-regular);
}
</style>
