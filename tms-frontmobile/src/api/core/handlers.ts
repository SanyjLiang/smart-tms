/*
 * @Author: weisheng
 * @Date: 2025-04-17 15:58:11
 * @LastEditTime: 2025-06-15 21:47:22
 * @LastEditors: weisheng
 * @Description: Alova response and error handlers
 * @FilePath: /wot-starter/src/api/core/handlers.ts
 */
import type { Method } from 'alova'
import router from '@/router'
import { parseExactJson } from './exact-json'
import { isSilentRequest } from './request-context'

/** 把请求还原成「GET /waybill/query」这种可直接搜代码的短串，便于联调定位 */
function describeRequest(method?: Method): string {
  if (!method)
    return ''
  const type = String(method.type ?? '').toUpperCase()
  // alova 3 把路径放在 method.url 上（MethodConfig 里没有 url）
  const url = String((method as unknown as { url?: string }).url ?? '')
  return `${type} ${url}`.trim()
}

/** 从错误响应体里抠出后端 message，附在提示后面，否则联调时只会看到「服务异常」四个字 */
function backendMessage(data: unknown): string {
  if (data == null)
    return ''
  let body: any = data
  if (typeof data === 'string') {
    const text = data.trim()
    if (!text)
      return ''
    try {
      body = JSON.parse(text)
    }
    catch {
      // 不是 JSON（比如网关的 HTML 错误页），截一小段原文
      return text.replace(/<[^>]+>/g, ' ').replace(/\s+/g, ' ').trim().slice(0, 80)
    }
  }
  const message = body?.message ?? body?.msg ?? body?.error
  if (typeof message === 'string' && message.trim())
    return message.trim().slice(0, 120)
  return ''
}

function errorText(statusCode: number, method?: Method, data?: unknown): string {
  const where = describeRequest(method)
  const hint = statusCode === 404
    ? '接口不存在（404）'
    : statusCode >= 500 ? '服务异常' : '请求被拒绝'
  const detail = backendMessage(data)
  const head = where ? `${hint}：${where}` : `${hint}（${statusCode}）`
  return detail ? `${head}｜${detail}` : head
}

// Custom error class for API errors
export class ApiError extends Error {
  code: number
  data?: any

  constructor(message: string, code: number, data?: any) {
    super(message)
    this.name = 'ApiError'
    this.code = code
    this.data = data
  }
}

// Define a type for the expected API response structure
interface ApiResponse {
  code: number
  msg?: string
  data?: any
  success?: boolean
  total?: number
  more?: boolean
}

// Handle successful responses
export async function handleAlovaResponse(
  response: UniApp.RequestSuccessCallbackResult | UniApp.UploadFileSuccessCallbackResult | UniApp.DownloadSuccessData,
  method?: Method,
) {
  const globalToast = useGlobalToast()
  // Extract status code and data from UniApp response
  const { statusCode, data } = response as UniNamespace.RequestSuccessCallbackResult

  // 处理401/403错误（如果不是在handleAlovaResponse中处理的）
  if ((statusCode === 401 || statusCode === 403)) {
    // 如果是未授权错误，清除用户信息并跳转到登录页
    if (!isSilentRequest())
      globalToast.error({ msg: '登录已过期，请重新登录！', duration: 500 })
    const timer = setTimeout(() => {
      clearTimeout(timer)
      router.replaceAll({ name: 'login' })
    }, 500)

    throw new ApiError('登录已过期，请重新登录！', statusCode, data)
  }

  // Handle HTTP error status codes
  if (statusCode >= 400) {
    // 探测备用接口路径时会连续产生 404，静默上下文里不弹 toast，避免刷屏
    if (!isSilentRequest())
      globalToast.error(errorText(statusCode, method, data))
    throw new ApiError(errorText(statusCode, method, data), statusCode, data)
  }

  // The data is already parsed by UniApp adapter
  const json = (method?.config.dataType === 'text' && typeof data === 'string' ? parseExactJson(data) : data) as ApiResponse

  // Return data for successful responses
  return json
}

// Handle request errors
export function handleAlovaError(error: any) {
  const globalToast = useGlobalToast()

  // 处理401/403错误（如果不是在handleAlovaResponse中处理的）
  if (error instanceof ApiError && (error.code === 401 || error.code === 403)) {
    // 如果是未授权错误，清除用户信息并跳转到登录页
    if (!isSilentRequest())
      globalToast.error({ msg: '登录已过期，请重新登录！', duration: 500 })
    const timer = setTimeout(() => {
      clearTimeout(timer)
      router.replaceAll({ name: 'login' })
    }, 500)
    throw new ApiError('登录已过期，请重新登录！', error.code, error.data)
  }

  const silent = isSilentRequest()

  // Handle different types of errors
  if (error.name === 'NetworkError') {
    if (!silent)
      globalToast.error('网络错误，请检查您的网络连接')
  }
  else if (error.name === 'TimeoutError') {
    if (!silent)
      globalToast.error('请求超时，请重试')
  }
  else if (error instanceof ApiError) {
    if (!silent)
      globalToast.error(error.message || '请求失败')
  }
  else {
    if (!silent)
      globalToast.error('发生意外错误')
  }

  throw error
}
