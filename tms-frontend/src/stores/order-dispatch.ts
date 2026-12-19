import { defineStore } from 'pinia'
import { ref } from 'vue'
import { loadDispatch, scheduleWaybill, type DispatchRequest } from '@/apis/order/dispatch'

export const useOrderDispatchStore = defineStore('order-dispatch', () => {
  const revision = ref(0)

  async function schedule(request: DispatchRequest) {
    const result = await scheduleWaybill(request)
    revision.value++
    return result
  }

  return { load: loadDispatch, schedule, revision }
})
