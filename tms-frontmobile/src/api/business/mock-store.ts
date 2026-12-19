/**
 * mock 数据落盘（**只在 mock 模式生效**，真接口接入后整块删掉）。
 *
 * 问题：mock 的所有写入（装卸货凭证、铅封号、接单/完成后的状态）都在内存里，
 * 浏览器一刷新（F5）模块重新加载 → 刚提交的数据全没了，验收时很容易误判成「保存失败」。
 *
 * 做法：把「页面会改的那部分」序列化进本地缓存：
 * - `rows`：列表行的可变字段（状态 / 支付状态 / 铅封号 / 备注）；
 * - `records`：各运单的装卸货记录（列表口径：时间、磅重、张数、记录 ID）；
 * - `recordDetails`：记录详情（三组图片）。
 *
 * 图片之所以能活过刷新，是因为 mock 上传时已经把临时 blob 转成了 data URL（见
 * `components/voucher-upload.vue` 的 `toMockImageUrl`）。
 *
 * 兜底：本地缓存写满（H5 localStorage 约 5MB）或不可用时静默降级为内存态，
 * 优先保住记录本身 —— 太大就丢掉图片明细，至少时间/磅重/张数还在。
 */
const STORE_KEY = 'tms:mock-store:v1'
/** 超过这个字符数就先丢图片明细（localStorage 5MB 上限，留一半余量给其它缓存） */
const MAX_CHARS = 2_500_000

export interface MockRowPatch {
  waybillStatus?: number
  payStatus?: number
  leadSealNumber?: string
  remark?: string
}

export interface MockSnapshot {
  rows: Record<string, MockRowPatch>
  records: Record<string, unknown[]>
  recordDetails: Record<string, unknown>
  savedAt?: number
}

export function saveMockSnapshot(snapshot: Omit<MockSnapshot, 'savedAt'>): void {
  const payload: MockSnapshot = { ...snapshot, savedAt: Date.now() }
  try {
    let text = JSON.stringify(payload)
    if (text.length > MAX_CHARS)
      text = JSON.stringify({ ...payload, recordDetails: {} })
    uni.setStorageSync(STORE_KEY, text)
  }
  catch (err) {
    // 隐私模式 / 超限 / 非浏览器端：静默降级为内存态，不影响页面
    console.warn('[mock-store] 本地缓存写入失败，本次改动只在内存生效：', err)
  }
}

export function readMockSnapshot(): MockSnapshot | undefined {
  try {
    const raw = uni.getStorageSync(STORE_KEY)
    if (!raw)
      return undefined
    const text = typeof raw === 'string' ? raw : JSON.stringify(raw)
    const parsed = JSON.parse(text) as MockSnapshot
    return parsed && typeof parsed === 'object' ? parsed : undefined
  }
  catch {
    return undefined
  }
}

/** 调试 / 验收用：清掉落盘数据，回到代码里的种子数据 */
export function clearMockSnapshot(): void {
  try {
    uni.removeStorageSync(STORE_KEY)
  }
  catch {
    // 忽略
  }
}
