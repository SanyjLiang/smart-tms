<template>
  <el-button :disabled="!canChange" @click="edit">编辑订单</el-button>
  <el-button :disabled="!canDispatch" @click="openDispatch">分配司机</el-button>
  <el-button type="danger" plain :disabled="!canChange || busy" @click="cancel">取消订单</el-button>
  <DispatchDialog
    v-model="dispatchVisible"
    :order-id="target?.orderId"
    @scheduled="onScheduled"
  />
</template>
<script setup lang="ts">
import { computed, ref, watch } from 'vue'
import { ElMessage, ElMessageBox } from 'element-plus'
import { useRoute, useRouter } from 'vue-router'
import { useUserStore } from '@/stores/user'
import { requestOrderCancellation } from '@/apis/order'
import type { OrderAddDTO } from '@/apis/order/type'
import DispatchDialog from './components/DispatchDialog.vue'
import { notifyWaybillRefresh } from '@/views/waybill/refresh'

/**
 * 订单操作所需的最小引用：列表页传分页行，详情页带 payload。
 * 分配司机的弹窗会自己按订单 ID 加载货物与司机/车辆数据。
 */
export interface OrderActionRef {
  orderId: number | string
  orderNo?: string
  status?: number
  payload?: Partial<OrderAddDTO>
  waybills?: unknown[]
}

const props = defineProps<{ order?: OrderActionRef }>()
const emit = defineEmits<{ changed: [] }>()
const route = useRoute(),
  router = useRouter(),
  user = useUserStore()
const busy = ref(false),
  dispatchVisible = ref(false),
  target = ref<OrderActionRef>()
const canChange = computed(() => props.order?.status === 50)
const canDispatch = computed(() => props.order?.status === 50)
function edit() {
  if (canChange.value && props.order)
    router.push({
      name: 'OrderEdit',
      params: { orderId: String(props.order.orderId) },
      query: route.query
    })
}
function openDispatch() {
  if (!canDispatch.value || !props.order) return
  target.value = props.order
  dispatchVisible.value = true
}
watch(
  [() => user.user?.id, () => user.user?.enterpriseId],
  () => {
    dispatchVisible.value = false
  }
)
function onScheduled() {
  notifyWaybillRefresh()
  emit('changed')
}
async function cancel() {
  const order = props.order
  if (!order || !canChange.value || busy.value) return
  busy.value = true
  try {
    await ElMessageBox.confirm('确定取消订单 ' + String(order.orderNo ?? order.orderId) + ' 吗？', '取消订单', {
      confirmButtonText: '确定取消',
      cancelButtonText: '返回',
      type: 'warning'
    })
    await requestOrderCancellation(user.user?.id ?? '', String(order.orderId))
    ElMessage.success('订单已取消')
    emit('changed')
  } catch (e) {
    if (e instanceof Error) {
      ElMessage.error(e.message)
      emit('changed')
    }
  } finally {
    busy.value = false
  }
}
defineExpose({ openDispatch })
</script>