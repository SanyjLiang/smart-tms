import { defineStore } from 'pinia'
import { reactive } from 'vue'
import { getWaybillDetail, listLoadUnloadRecords } from '@/apis/waybill'
import type { WaybillDetailVO, WaybillVoucherVO } from '@/apis/waybill/type'

interface DetailState {
  detail: WaybillDetailVO | null
  records: WaybillVoucherVO[]
  loading: boolean
  vouchersLoading: boolean
  error: string
  voucherError: string
}

function message(error: unknown, fallback: string) {
  return error instanceof Error ? error.message : fallback
}

export const useWaybillDetailStore = defineStore('waybill-detail', () => {
  const entries = reactive<Record<string, DetailState>>({})

  async function load(id: string) {
    const state = reactive<DetailState>({
      detail: null,
      records: [],
      loading: true,
      vouchersLoading: true,
      error: '',
      voucherError: ''
    })
    // 使用新的状态对象，旧请求完成时只会写入旧对象。
    entries[id] = state
    await Promise.all([
      getWaybillDetail(id)
        .then((detail) => {
          state.detail = detail
        })
        .catch((error: unknown) => {
          state.error = message(error, '运单详情加载失败')
        })
        .finally(() => {
          state.loading = false
        }),
      listLoadUnloadRecords(id)
        .then((records) => {
          state.records = records
        })
        .catch((error: unknown) => {
          state.voucherError = message(error, '凭证加载失败')
        })
        .finally(() => {
          state.vouchersLoading = false
        })
    ])
  }

  return { entries, load }
})
