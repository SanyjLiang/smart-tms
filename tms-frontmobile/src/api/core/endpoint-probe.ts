import type { ApiResult } from '@/api/business/http'
import alovaInstance from './instance'
import { withSilentRequest } from './request-context'
import { withServicePrefix } from './service-prefix'

/**
 * 公用接口路径表 —— **以 C8 规范为准**。
 *
 * 依据：`documents/03、编码规范/公用接口统一规范（C组选型与落地）.md`。
 *
 * C8 的约定：前缀 `/app/common/{模块}/...`，动作词只有
 * `query-all | query-one | add-* | modify-*`，11 个下拉收口到
 * `data-selection/query-{对象}`，文件三件套 `file/{upload,download,query-by-key}`。
 *
 * 每条能力给一串候选：**C8 规范路径排第一**，后面是各历史路径。
 * 后端未切 C8 时 C8 路径 404 会自动回退，命中结果缓存到本地，切过去后自动生效。
 *
 * ⚠️ 以源码为准，不要以线上 OAS 文档为准。
 * C8 线上文档（47.114.75.153:8090/api-docs）把 6 个下拉接口的返回写成了单个对象，
 * 但 `tms-c8-common` 源码里明确是 `*ListVO`（`EmployeeNameVOListVO`、
 * `OilCardNameListVO`、`DriverBankNameVOListVO`、`CarCostCategoryListJsonVO`、
 * `DictNameListJsonVO`），data 是数组。已按源码接入。
 * 真正还没对齐的只剩下面两条（见各自注释）。
 */

/** 一个候选路径：可按需带参数改写与响应形状归一 */
interface Candidate {
  /** 接口路径 */
  path: string
  /** 入参改写：把调用方的前端口径（keyword 等）翻译成该后端认的参数名 */
  params?: (input: Record<string, any>) => Record<string, any>
  /** 响应 data 归一：把「单个对象」包成数组等 */
  normalize?: (data: any) => any
}

const p = (path: string, extra: Omit<Candidate, 'path'> = {}): Candidate => ({ path, ...extra })

/** `{a,b}` → 只保留有值的键 */
function compact<T extends Record<string, any>>(input: T): T {
  return Object.fromEntries(
    Object.entries(input).filter(([, v]) => v !== undefined && v !== null && v !== ''),
  ) as T
}

/** keyword 是前端统一口径，C8 各接口用不同的过滤字段名 */
function byKeyword(field: string) {
  return (input: Record<string, any>) => compact({
    pageIndex: input.pageIndex,
    pageSize: input.pageSize,
    [field]: input.keyword,
  })
}

export const COMMON_ENDPOINTS = {
  homeCarousel: [p('/app/common/home/query-all')],
  /* ---------------- 通知公告 ---------------- */
  noticeList: [
    // C8 必填 noticePushType（1=平台端/员工，2=司机端），服务端会校验它等于当前用户类型
    p('/app/common/notice/query-all', {
      params: input => compact({
        pageIndex: input.pageIndex,
        pageSize: input.pageSize,
        noticePushType: input.noticePushType,
        title: input.keyword,
      }),
    }),
    p('/notice/page'),
    p('/notice/employee/query'),
    p('/notice/query-all'),
    p('/notice/list'),
    p('/notice'),
  ],
  noticeDetail: [
    p('/app/common/notice/query-one'),
    p('/notice/detail'),
    p('/notice/query-one'),
  ],

  /* ---------------- 下拉数据选择（11 项） ---------------- */
  /** 地区：C8 不分页，parentCode 默认 0；返回列表 */
  areaChildren: [
    p('/app/common/data-selection/query-area', {
      params: input => compact({ parentCode: input.parentCode, areaName: input.keyword }),
    }),
    p('/data-selection/area/query-children'),
    p('/data-selection/area/children'),
    p('/area/values'),
    p('/area/query-children'),
    p('/region/query-child-names'),
  ],
  /** 数据字典：C8 必填 dictKeyCode；返回列表 */
  dictValues: [
    p('/app/common/data-selection/query-dict-name', {
      params: input => compact({ dictKeyCode: input.dictKeyCode, keyword: input.keyword }),
    }),
    p('/data-selection/dictionary/query-all'),
    p('/dict/values'),
    p('/dict/query-values'),
    p('/dict/query-options'),
    p('/data-selection/dict/options'),
    p('/dict/query-name-list'),
  ],
  /** 司机 */
  driverNames: [
    p('/app/common/data-selection/query-driver', { params: byKeyword('driverName') }),
    p('/data-selection/driver-name-list'),
    p('/data-selection/driver/query-all'),
    p('/driver/names'),
    p('/common/driver/names'),
    p('/driver/query-name-list'),
    p('/driver/query-name-page'),
  ],
  /** 车辆 */
  vehicleNames: [
    p('/app/common/data-selection/query-vehicle', { params: byKeyword('vehicleNumber') }),
    p('/data-selection/vehicle-name-list'),
    p('/data-selection/vehicle/query-all'),
    p('/common/vehicle/names'),
    p('/data-select/vehicle-names'),
    p('/selection/query-vehicles'),
    p('/vehicle/query-all'),
  ],
  /** 挂车 */
  trailerNames: [
    p('/app/common/data-selection/query-trailer', { params: byKeyword('bracketNo') }),
    p('/data-selection/bracket/query-all'),
    p('/data-selection/trailer-name-list'),
    p('/common/trailer/names'),
    p('/trailer/query-name-list'),
    p('/selection/query-brackets'),
    p('/bracket/query-all'),
  ],
  /** 车队 */
  fleetNames: [
    p('/app/common/data-selection/query-fleet', { params: byKeyword('fleetName') }),
    p('/data-selection/fleet/query-all'),
    p('/fleet/query-names'),
    p('/common/fleet/names'),
    p('/selection/query-fleets'),
    p('/fleet/query-all'),
  ],
  /** 货主 */
  shipperNames: [
    p('/app/common/data-selection/query-shipper', { params: byKeyword('consignor') }),
    p('/data-selection/shipper/query-all'),
    p('/common/shipper/names'),
    p('/shipper/names'),
    p('/data-select/shipper-names'),
    p('/shipper/query-name-list'),
    p('/owner/query-name-page'),
  ],
  /** 员工：C8 不分页；返回 EmployeeNameVOListVO（列表） */
  employeeNames: [
    p('/app/common/data-selection/query-employee', {
      params: input => compact({ actualName: input.keyword, departmentId: input.departmentId }),
    }),
    p('/enterprise-office/organization/employees/query'),
    p('/data-selection/employee/list'),
    p('/common/employee/query-all'),
    p('/data-selection/employee/options'),
    p('/employee/query-names'),
    p('/data-select/employee-names'),
    p('/employee/list'),
  ],
  /** 司机油卡：C8 必填 driverId；返回 OilCardNameListVO（列表） */
  oilCards: [
    p('/app/common/data-selection/query-oil-card', {
      params: input => compact({ driverId: input.driverId, enterpriseId: input.enterpriseId }),
    }),
    p('/oil/query-card-names'),
    p('/dataselect/oil-card/query'),
    p('/data-selection/oil-card/list'),
    p('/oil-card/query-names'),
    p('/data-selection/oil-card/query-all'),
    p('/api/driver/oil-card/list'),
    p('/driver-oil-card/list'),
  ],
  /** 司机银行卡：C8 必填 driverId；返回 DriverBankNameVOListVO（列表） */
  bankCards: [
    p('/app/common/data-selection/query-driver-bank', {
      params: input => compact({ driverId: input.driverId }),
    }),
    p('/data-selection/driver-bank/list'),
    p('/dataselect/driver-bank/query'),
    p('/driver-bank/query-names'),
    p('/driver/bank/list'),
    p('/api/driver/bank-card/list'),
    p('/driver-bank-card/list'),
  ],
  /** 费用科目：C8 返回 CarCostCategoryListJsonVO（列表） */
  costCategory: [
    p('/app/common/data-selection/query-car-cost-category', {
      params: input => compact({ costType: input.costType, payMode: input.payMode, keywords: input.keyword }),
    }),
    p('/cost/query-categories'),
    p('/dataselect/cost-category/query'),
    p('/data-selection/cost-category/list'),
    p('/selection/query-car-cost-categories'),
    p('/data-selection/cost-item/query-all'),
    p('/data-select/query-in-transit-cost-item-list'),
    p('/car-cost-category/list'),
  ],

  /* ---------------- 运单（公用部分，只读） ---------------- */
  /** 运单详情：C8 的 WaybillDetailDTO 字段比现有契约少（无货物/路径明细），待确认 */
  waybillDetail: [
    p('/app/common/waybill/query-one'),
    p('/waybill/query-detail'),
    p('/waybill/query-one'),
    p('/waybill/query-waybill-detail'),
  ],
  /** 装卸货记录列表 */
  loadUnloadList: [
    p('/app/common/waybill/query-load-unload-all', {
      params: input => compact({ waybillId: input.waybillId, type: input.type }),
    }),
    p('/waybill/voucher/list'),
    p('/waybill/goodsrecord/query-all'),
    p('/waybill/query-voucher-list'),
    p('/waybill/query-loading-unloading-list'),
    p('/waybill/query-load-unload-record-list'),
  ],
  /** 装卸货详情：C8 参数名是 voucherId（已映射），DTO 字段差异已在 adapters 里兼容 */
  loadUnloadDetail: [
    p('/app/common/waybill/query-load-unload-one', {
      params: input => compact({ voucherId: input.waybillVoucherId }),
    }),
    p('/waybill/voucher/detail'),
    p('/waybill/goodsrecord/query-one'),
    p('/waybill/query-voucher'),
    p('/waybill/query-load-unload'),
  ],
} satisfies Record<string, Candidate[]>

export type CommonCapability = keyof typeof COMMON_ENDPOINTS

/** 后端统一信封（复用 business/http 的 ApiResult；type-only 导入，不会产生运行时循环依赖） */
type CommonEnvelope<T> = ApiResult<T>

const SUCCESS_CODE = 10000

/** C8 规范前缀，出现即说明后端已按规范提供接口 */
const C8_PREFIX = '/app/common/'

/** 探测结果缓存（跨会话），键为能力名 */
const STORAGE_KEY = 'tms:common-endpoint:v1'

/**
 * 是否开启多路径探测。
 *
 * 默认开启：C8 排第一，后端未切换时自动回退到历史路径。
 * 8 组统一到 C8 之后，把 `VITE_API_PATH_PROBE` 设为 `false`，直接走第一条路径。
 */
const PROBE_ENABLED = import.meta.env.VITE_API_PATH_PROBE !== 'false'

/** 本进程已确认的路径 */
const resolvedPath = new Map<CommonCapability, string>()

/** 后端是否已经确认支持 C8 前缀（决定文件类静态地址用哪套） */
let c8Confirmed = false

function readCache(): Record<string, string> {
  try {
    const raw = uni.getStorageSync(STORAGE_KEY)
    const parsed = typeof raw === 'string' ? JSON.parse(raw) : raw
    return parsed && typeof parsed === 'object' ? parsed as Record<string, string> : {}
  }
  catch {
    return {}
  }
}

function writeCache(capability: CommonCapability, path: string): void {
  try {
    const cache = readCache()
    cache[capability] = path
    uni.setStorageSync(STORAGE_KEY, JSON.stringify(cache))
  }
  catch {
    // 小程序 / 隐私策略下可能不可用，忽略
  }
}

/** 某能力当前实际使用的路径（未探测出结果时返回首选路径） */
export function resolvedEndpoint(capability: CommonCapability): string {
  return resolvedPath.get(capability) ?? COMMON_ENDPOINTS[capability][0].path
}

/** 后端是否已确认支持 C8 前缀 */
export function isC8Active(): boolean {
  return c8Confirmed
}

/**
 * 文件类接口地址（上传 / 取 URL / 下载）。
 *
 * 这三个是拼给 `<image :src>`、`uni.uploadFile`、下载链接用的**静态地址**，
 * 不走 alova，所以前缀要在这里手动补（`withServicePrefix`），
 * 统一按 C8 的 `file/*` 三件套。
 */
export function fileApiPaths(): { upload: string, url: string, download: string } {
  return {
    upload: withServicePrefix(`${C8_PREFIX}file/upload`),
    url: withServicePrefix(`${C8_PREFIX}file/query-by-key`),
    download: withServicePrefix(`${C8_PREFIX}file/download`),
  }
}

/** 调试用：把当前命中的路径打到控制台，联调时一眼看出落到哪个组的接口 */
export function logResolvedEndpoints(): void {
  const table: Record<string, string> = {}
  for (const capability of Object.keys(COMMON_ENDPOINTS) as CommonCapability[])
    table[capability] = resolvedEndpoint(capability)
  table._c8 = c8Confirmed ? 'yes' : 'no'
  console.info('[tms-mobile] 公用接口命中路径', table)
}

function isAuthFailure(value: unknown): boolean {
  const code = (value as { code?: number } | null)?.code
  return code === 401 || code === 403
}

/** 记一次成功命中，C8 路径命中时把 c8Confirmed 打开 */
function remember(capability: CommonCapability, path: string): void {
  resolvedPath.set(capability, path)
  writeCache(capability, path)
  if (path.startsWith(C8_PREFIX))
    c8Confirmed = true
}

/**
 * 请求一个公用接口，必要时在等价路径之间自动切换。
 *
 * 顺序 = C8 规范路径 → 历史路径。命中后本进程与本地缓存都记住。
 * 鉴权失败（401/403）立即抛出，不再浪费请求试其他候选。
 */
export async function commonGet<T>(
  capability: CommonCapability,
  params: Record<string, any> = {},
  // 透传给 alova 的其余配置（如 exactIntegerResponse 的 dataType: 'text'）。
  // 用 any 而不是 unknown：unknown 展开后会把 dataType 变成 unknown，与 alova 的配置类型冲突。
  options: Record<string, any> = {},
): Promise<CommonEnvelope<T>> {
  const candidates = COMMON_ENDPOINTS[capability]
  if (!candidates?.length)
    throw new Error(`没有为 ${capability} 配置接口路径`)

  const runCandidate = (candidate: Candidate) => {
    const candidateParams = candidate.params ? candidate.params(params) : params
    return alovaInstance.Get<CommonEnvelope<T>>(candidate.path, { ...options, params: candidateParams })
  }
  const shape = (res: CommonEnvelope<T>, candidate: Candidate): CommonEnvelope<T> =>
    candidate.normalize && res ? { ...res, data: candidate.normalize(res.data) } : res

  if (!PROBE_ENABLED) {
    const first = candidates[0]
    return shape(await runCandidate(first), first)
  }

  const remembered = resolvedPath.get(capability) ?? readCache()[capability]
  const order = remembered
    ? [candidates.find(c => c.path === remembered), ...candidates.filter(c => c.path !== remembered)]
        .filter(Boolean) as Candidate[]
    : candidates
  const tried: string[] = []

  for (const [index, candidate] of order.entries()) {
    try {
      // 候选路径全部静默：C8 优先意味着后端尚未切换时首批请求必然 404，
      // 不能让它刷屏 toast。真正的失败由最后统一抛出的错误体现。
      const res = await (index === 0 && remembered ? runCandidate(candidate) : withSilentRequest(() => runCandidate(candidate)))

      if (isAuthFailure(res))
        throw new Error(res.message || res.msg || '登录已过期，请重新登录')

      if (res?.code !== SUCCESS_CODE) {
        tried.push(`${candidate.path} → code ${res?.code}`)
        continue
      }

      if (remembered !== candidate.path)
        remember(capability, candidate.path)
      return shape(res, candidate)
    }
    catch (error) {
      if (isAuthFailure(error))
        throw error
      const code = (error as { code?: number } | null)?.code
      tried.push(`${candidate.path} → ${code ?? (error as Error)?.message ?? '失败'}`)
      // 网络不通 / 超时：继续试别的路径没有意义
      const name = (error as Error)?.name
      if (name === 'NetworkError' || name === 'TimeoutError')
        break
    }
  }

  throw new Error(`${capability} 没有可用接口，已尝试：${tried.join('；')}`)
}
