import type { OilCard, OilCardDTO } from './types'
import { commonGet } from '@/api/core/endpoint-probe'
import { mapOilCard } from './adapters'
import { callApi, clone, pendingApi, unwrap } from './http'
import { MOCK_OIL_CARDS } from './mock-dto'

/**
 * 油卡查询：`GET /oil/query-card-names`（query: oilCardNo / driverId / fuelType / type）。
 *
 * 注意两点后端现状（评审 4.2「油卡充值」）：
 * 1. 只有 `driverId`，**没有 `vehicleId`**，所以没法按「运单车牌」过滤油卡；
 * 2. 返回里带 `balance`，不用再单独查余额。
 *
 * `vehicleId` 参数保留：页面用它判断「有没有运单上下文」，
 * 有运单时卡片由运单带出（只读），没有运单时由用户自行选择。
 */
export function fetchOilCardsByVehicle(vehicleId?: string, options: { driverId?: string, fuelType?: number } = {}): Promise<OilCard[]> {
  const params = {
    ...(options.driverId ? { driverId: options.driverId } : {}),
    ...(options.fuelType != null ? { fuelType: options.fuelType } : {}),
  }
  return callApi(
    () => {
      // mock：不分车，全部返回（与真实接口「无 vehicleId 条件」保持一致）
      void vehicleId
      return clone(MOCK_OIL_CARDS.map(mapOilCard))
    },
    async () => {
      // 油卡：C1 `/oil/query-card-names`、C5 `/dataselect/oil-card/query` …
      // 路径差异见 core/endpoint-probe.ts
      const res = await commonGet<OilCardDTO[]>('oilCards', params)
      return (unwrap(res) ?? []).map(mapOilCard)
    },
  )
}

/** 油卡余额：后端无单独接口（列表里已带 balance），保留函数避免调用方改动 */
export function fetchOilCardBalance(oilCardId: string): Promise<number> {
  return pendingApi(
    () => MOCK_OIL_CARDS.find(item => item.oilCardId === oilCardId)?.balance ?? 0,
    '油卡余额接口待后端提供（评审：`/oil/query-card-names` 已带 balance，可不用单查）',
  )
}
