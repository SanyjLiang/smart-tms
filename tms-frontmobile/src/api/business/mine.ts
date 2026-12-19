import type { ApiResult } from './http'
import api from '@/api/core/instance'
import { callApi, unwrap } from './http'

export async function loadPolicy(key: 'privacy' | 'agreement') {
  const name = key === 'privacy' ? 'query-privacy-policy' : 'query-user-agreement'
  const result = await api.Get<ApiResult<{ content?: string }>>(`/app/common/mine/${name}`)
  const content = unwrap(result)?.content?.trim()
  if (!content)
    throw new Error('暂无协议正文')
  return content
}

export function sendFeedback(content: string, imageUrlList: string[]) {
  return callApi(() => undefined, async () => {
    if (!content.trim() || content.length > 140)
      throw new Error('请填写 1 至 140 个字符')
    const result = await api.Post<ApiResult<string>>('/app/common/mine/add-feedback', {
      content: content.trim(),
      imageUrlList,
    })
    unwrap(result)
  })
}
