import { callApi, unwrap } from '@/api/business/http'
import { commonGet } from '@/api/core/endpoint-probe'
import { exactIntegerResponse } from '@/api/core/exact-json'

export interface HomeBanner {
  picId: string
  title: string
  imageUrl: string
  sequence: number
}

export function fetchHomeBanners(type: 1 | 2) {
  return callApi<HomeBanner[]>(() => [], async () => {
    const data = unwrap(await commonGet<{ rows: HomeBanner[] }>(
      'homeCarousel', { type }, { ...exactIntegerResponse, cacheFor: 0 },
    ))
    return (data?.rows ?? [])
      .filter(item => item.imageUrl?.trim())
      .sort((a, b) => a.sequence - b.sequence)
  })
}
