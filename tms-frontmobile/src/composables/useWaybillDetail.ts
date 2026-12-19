import type { MaybeRef } from 'vue'
import type { WaybillDetail } from '@/api/business/types'
import { computed, ref, unref } from 'vue'
import { fetchWaybillDetail } from '@/api/business/waybill'

/**
 * 运单详情加载。
 *
 * 详情页与凭证页共用：详情页整页取一次数，凭证页提交后回详情页刷新。
 *
 * @param waybillId 运单 id（支持 ref，页面从路由 query 取值）
 */
export function useWaybillDetail(waybillId: MaybeRef<string>) {
  const detail = ref<WaybillDetail>()
  const loading = ref(false)
  const error = ref('')

  const id = computed(() => unref(waybillId))

  async function load() {
    if (!id.value) {
      error.value = '缺少运单参数'
      return
    }
    loading.value = true
    error.value = ''
    try {
      detail.value = await fetchWaybillDetail(id.value)
    }
    catch (err) {
      error.value = err instanceof Error ? err.message : '运单加载失败'
    }
    finally {
      loading.value = false
    }
  }

  return {
    detail,
    loading,
    error,
    load,
    refresh: load,
  }
}
