import type { ApiResult, BackendPage, PageResult } from './http'
import type {
  DriverBankDTO,
  FileVO,
  OilCardRechargeDTO,
  OrderPath,
  PayableSettleDTO,
  VoucherType,
  Waybill,
  WaybillCostItem,
  WaybillCostUpdateDTO,
  WaybillDetail,
  WaybillDTO,
  WaybillFee,
  WaybillFeeDTO,
  WaybillListDTO,
  WaybillQueryForm,
  WaybillVoucher,
  WaybillVoucherAddBody,
  WaybillVoucherModifyBody,
} from './types'
import { commonGet } from '@/api/core/endpoint-probe'
import { exactIntegerResponse, int64Body, int64Json } from '@/api/core/exact-json'
import alovaInstance from '@/api/core/instance'
import { withSilentRequest } from '@/api/core/request-context'
import {
  asText,
  joinFileKeys,
  mapHandleRecord,
  mapHandleRecordDetail,
  mapVoucherListRow,
  mapWaybillDetail,
  mapWaybillFee,
  mapWaybillList,
  toHandleType,
} from './adapters'
import { ApiPendingError, callApi, clone, paginate, toPageQuery, toPageResult, unwrap } from './http'
import { MOCK_HANDLE_RECORD_DETAILS, MOCK_WAYBILL_DETAILS, MOCK_WAYBILL_LIST, patchMockWaybillDetail, upsertMockVoucher } from './mock-dto'
import { PATH_TYPE, PAY_STATUS, WAYBILL_STATUS } from './types'

// C8 平台负责运单列表与结算，C8 公用负责详情、装卸和铅封，C5 司机负责接单。
/** c5 的 data 结构没有全部展开：数组 / rows / list / records 都兼容 */
function asRows<T>(data: unknown): T[] {
  if (Array.isArray(data))
    return data as T[]
  const obj = data as { rows?: T[], list?: T[], records?: T[] } | undefined
  if (Array.isArray(obj?.rows))
    return obj.rows
  if (Array.isArray(obj?.list))
    return obj.list
  if (Array.isArray(obj?.records))
    return obj.records
  return []
}

/* ==========================================================================
 * 列表
 * ========================================================================== */

/**
 * 客户端过滤：c5 的 `GET /waybill/query` 支持 keyword + 单个 waybillStatus，
 * 但没有多状态（选择运单页）与 payStatus（费用页签），这两项继续在前端兜底。
 */
function filterWaybills(rows: Waybill[], query: WaybillQueryForm): Waybill[] {
  const keyword = query.keywords?.trim()
  const hasPayStatus = rows.some(row => row.payStatus != null)
  return rows.filter((row) => {
    if (query.waybillStatus != null && row.waybillStatus !== query.waybillStatus)
      return false
    if (query.waybillStatusList?.length && !query.waybillStatusList.includes(row.waybillStatus))
      return false
    // 批注：未申请 / 已支付是「运输完成」的应付结算子状态，不是独立运输状态（原型 matchesStatus）
    if (query.payStatus != null && hasPayStatus) {
      if (row.payStatus !== query.payStatus || row.waybillStatus !== WAYBILL_STATUS.COMPLETE)
        return false
    }
    if (keyword) {
      const text = `${row.waybillNumber}${row.orderNo ?? ''}${row.vehicleNumber ?? ''}${row.containerNumber ?? ''}${row.leadSealNumber ?? ''}${row.driverName ?? ''}${row.driverTelephone ?? ''}`
      if (!text.includes(keyword))
        return false
    }
    return true
  })
}

/** 运单列表（分页 + 条件） */
export function fetchWaybillList(query: WaybillQueryForm): Promise<PageResult<Waybill>> {
  return callApi(
    () => {
      const filtered = filterWaybills(MOCK_WAYBILL_LIST.map(mapWaybillList), query)
      return paginate(clone(filtered), query.pageNum, query.pageSize)
    },
    async () => {
      // C8 平台：`GET /app/platform/waybill/query-all`（过滤字段是 keywords）
      // 关键词同时匹配运单号/订单号/箱号/铅封号；司机身份由后端登录态过滤
      const singleStatus = query.waybillStatus ?? (query.waybillStatusList?.length === 1 ? query.waybillStatusList[0] : undefined)
      const params = {
        ...toPageQuery(query),
        ...(singleStatus != null ? { waybillStatus: singleStatus } : {}),
        ...(query.waybillNumber ?? query.keywords ? { keywords: query.waybillNumber ?? query.keywords } : {}),
        ...(query.shipperId ? { shipperId: query.shipperId } : {}),
      }
      const res = await alovaInstance.Get<ApiResult<BackendPage<WaybillListDTO>>>('/app/platform/waybill/query-all', { ...exactIntegerResponse, params })
      const data = unwrap(res)
      const page = Array.isArray(data)
        ? paginate((data as WaybillListDTO[]).map(mapWaybillList), query.pageNum, query.pageSize)
        : toPageResult(data, mapWaybillList)
      return { ...page, list: filterWaybills(page.list, query) }
    },
  )
}

/* ==========================================================================
 * 详情
 * ========================================================================== */

/** 列表行拼一个空明细的详情（后端详情缺数据时的兜底，避免点卡片直接报错） */
function detailFromRow(row: Waybill): WaybillDetail {
  const pathList: OrderPath[] = []
  if (row.placingLocation)
    pathList.push({ type: PATH_TYPE.PLACING, address: row.placingLocation })
  if (row.unloadingLocation)
    pathList.push({ type: PATH_TYPE.UNLOADING, address: row.unloadingLocation })
  return { ...row, goodsList: [], pathList, voucherVOList: [] }
}

/** 运单详情：C8 公用 `GET /app/common/waybill/query-one?waybillId=` */
export function fetchWaybillDetail(waybillId: string): Promise<WaybillDetail> {
  return callApi(
    () => {
      const hit = MOCK_WAYBILL_DETAILS[String(waybillId)]
      if (hit)
        return clone(mapWaybillDetail(hit))
      const row = MOCK_WAYBILL_LIST.find(item => String(item.waybillId) === String(waybillId))
      if (!row)
        throw new Error('运单不存在或已作废')
      return clone(detailFromRow(mapWaybillList(row)))
    },
    async () => {
      const res = await commonGet<WaybillDTO>('waybillDetail', { waybillId }, exactIntegerResponse)
      const dto = unwrap(res)
      if (!dto)
        throw new Error('运单不存在或已作废')
      return mapWaybillDetail(dto)
    },
  )
}

/* ==========================================================================
 * 装卸货记录 / 凭证
 * ========================================================================== */

/**
 * 装卸货记录列表（C8：`/app/common/waybill/query-load-unload-all`）。
 *
 * list 通常只给数量与记录 ID，图片仍按条走 detail。
 */
export function fetchWaybillVouchers(waybillId: string, type?: VoucherType): Promise<WaybillVoucher[]> {
  return callApi(
    () => {
      const hit = MOCK_WAYBILL_DETAILS[String(waybillId)]
      const records = (hit?.goodsHandleRecordList ?? []).map(mapHandleRecord)
      return clone(type ? records.filter(item => item.type === type) : records)
    },
    async () => {
      const res = await commonGet<BackendPage<Record<string, any>>>('loadUnloadList', {
        waybillId,
        ...(type != null ? { type } : {}),
        pageIndex: 1,
        pageSize: 50,
      }, exactIntegerResponse)
      return asRows<Record<string, any>>(unwrap(res)).map(mapVoucherListRow)
    },
  )
}

/** 装卸货记录详情（含三组图片；C8：`/app/common/waybill/query-load-unload-one`） */
export function fetchLoadUnloadRecord(params: {
  waybillId: string
  waybillVoucherId?: string
  waybillPathId?: string
}): Promise<WaybillVoucher> {
  return callApi(
    () => {
      if (params.waybillPathId) {
        const hit = MOCK_HANDLE_RECORD_DETAILS[`${params.waybillId}:${params.waybillPathId}`]
        if (hit)
          return clone(mapHandleRecordDetail(hit))
      }
      const list = MOCK_WAYBILL_DETAILS[String(params.waybillId)]?.goodsHandleRecordList ?? []
      const record = params.waybillVoucherId
        ? list.find(item => String(item.waybillVoucherId ?? '') === String(params.waybillVoucherId))
        : list.find(item => String(item.waybillPathId ?? '') === String(params.waybillPathId ?? ''))
      if (!record)
        throw new Error('装卸货记录不存在')
      return clone(mapHandleRecord(record))
    },
    async () => {
      if (!params.waybillVoucherId)
        throw new Error('缺少装卸货记录 ID，无法回显图片')
      const res = await commonGet<Record<string, any>>('loadUnloadDetail', {
        waybillVoucherId: params.waybillVoucherId,
      }, exactIntegerResponse)
      const dto = unwrap(res)
      if (!dto)
        throw new Error('装卸货记录不存在')
      return mapVoucherListRow(dto)
    },
  )
}

/**
 * 按「运单 + 凭证类型」取一条装卸货记录（含三组图片）。
 *
 * c5 列表给了 `waybillVoucherId` 后就能精确回显；
 * 缺失时退回数量口径，由页面提示「图片无法回显」。
 */
export async function fetchVoucherByType(
  waybillId: string,
  type: VoucherType,
  records?: WaybillVoucher[],
): Promise<WaybillVoucher | undefined> {
  const list = records ?? await fetchWaybillVouchers(waybillId, type)
  const hit = list.find(item => item.type === type)
  if (!hit)
    return undefined
  if (!hit.waybillVoucherId && !hit.waybillPathId)
    return hit
  try {
    return await fetchLoadUnloadRecord({
      waybillId,
      waybillVoucherId: hit.waybillVoucherId,
      waybillPathId: hit.waybillPathId,
    })
  }
  catch {
    return hit
  }
}

/** 装卸货凭证提交参数 */
export interface WaybillVoucherPayload {
  /** 关联运单 ID（c5 新增用它定位） */
  waybillId?: string
  /** 运单号（页面兜底校验 / 旧接口兼容） */
  waybillNumber?: string
  type: VoucherType
  attachment: FileVO[]
  sceneAttachment?: FileVO[]
  poundListAttachment?: FileVO[]
  /** 磅重（运单表口径，仅页面透传） */
  poundListQuantity?: number
  location?: string
  longitude?: number
  latitude?: number
  /** 上传时间（后端要求 `YYYY-MM-DD HH:mm:ss`） */
  createTime?: string
  /** 记录 ID：有则走 modify，没有则走新增 */
  waybillVoucherId?: string
  /** 记录查询 ID（兼容旧 mock / 旧接口） */
  waybillPathId?: string
}

/** 保存结果：调用方据此提示「新增」还是「修改」 */
export interface SaveVoucherResult {
  mode: 'add' | 'modify'
  waybillVoucherId?: string
}

/** C8 新增、修改凭证共用相同的基础字段。 */
export function saveWaybillVoucher(payload: WaybillVoucherPayload): Promise<SaveVoucherResult> {
  const real = async (): Promise<SaveVoucherResult> => {
    if (!payload.waybillId || !payload.attachment.length)
      throw new Error('请选择运单并上传凭证')
    const fields: WaybillVoucherAddBody = {
      waybillId: payload.waybillId,
      type: toHandleType(payload.type),
      attachment: joinFileKeys(payload.attachment),
      sceneAttachment: joinFileKeys(payload.sceneAttachment),
      poundListAttachment: joinFileKeys(payload.poundListAttachment),
      poundWeight: payload.poundListQuantity,
      location: payload.location,
      longitude: payload.longitude?.toString(),
      latitude: payload.latitude?.toString(),
      operateTime: payload.createTime || nowText(),
    }
    if (payload.waybillVoucherId) {
      const body: WaybillVoucherModifyBody = { ...fields, voucherId: payload.waybillVoucherId }
      unwrap(await alovaInstance.Post<ApiResult<unknown>>('/app/common/waybill/modify-load-unload', int64Body({ ...body }, ['waybillId', 'voucherId'])))
      return { mode: 'modify', waybillVoucherId: payload.waybillVoucherId }
    }
    unwrap(await alovaInstance.Post<ApiResult<unknown>>('/app/common/waybill/add-load-unload', int64Body({ ...fields }, ['waybillId'])))
    return { mode: 'add' }
  }

  return callApi(
    // mock：同一运单同类型覆盖、不同类型各自保留（逻辑在 mock-dto.upsertMockVoucher，便于单测）
    () => {
      // 本地验收用：localStorage 置 1 可让下一次保存失败一次（只影响 mock）
      if ((globalThis as any).localStorage?.getItem('tms:mock-save-fail') === '1') {
        (globalThis as any).localStorage?.removeItem('tms:mock-save-fail')
        throw new Error('网络异常，凭证保存失败')
      }
      upsertMockVoucher({
        waybillId: String(payload.waybillId ?? ''),
        handleType: toHandleType(payload.type),
        waybillVoucherId: payload.waybillVoucherId,
        waybillPathId: payload.waybillPathId,
        attachmentUrls: payload.attachment.map(item => item.fileUrl || item.fileKey),
        sceneUrls: (payload.sceneAttachment ?? []).map(item => item.fileUrl || item.fileKey),
        poundUrls: (payload.poundListAttachment ?? []).map(item => item.fileUrl || item.fileKey),
        poundListQuantity: payload.poundListQuantity,
        createTime: payload.createTime,
      })
      return {
        mode: payload.waybillVoucherId ? 'modify' as const : 'add' as const,
        waybillVoucherId: payload.waybillVoucherId ?? `v${toHandleType(payload.type)}`,
      }
    },
    real,
  )
}

/* ==========================================================================
 * 运单动作
 * ========================================================================== */

/**
 * 修改铅封号时提交原值，供服务端核对并发变更。
 */
export function updateLeadSeal(waybillNumber: string, leadSealNumber: string, waybillId?: string, previousLeadSealNumber?: string): Promise<void> {
  return callApi(
    () => {
      const row = MOCK_WAYBILL_LIST.find(item => String(item.waybillNumber) === String(waybillNumber))
      if (row) {
        row.leadSealNumber = leadSealNumber
        patchMockWaybillDetail(String(row.waybillId), { leadSealNumber })
      }
      return undefined
    },
    async () => {
      if (!waybillId)
        throw new Error('缺少运单编号')
      unwrap(await alovaInstance.Post<ApiResult<unknown>>('/app/common/waybill/modify-lead-seal', int64Body({
        waybillId,
        leadSealNumber,
        previousLeadSealNumber,
      }, ['waybillId'])))
    },
  )
}

/**
 * 完成运单：按 C8 DTO 原样传递运单编号。
 */
export function finishWaybill(waybillId: string, finishTime: string): Promise<void> {
  return callApi(
    () => {
      const row = MOCK_WAYBILL_LIST.find(item => String(item.waybillId) === String(waybillId))
      if (row) {
        row.waybillStatus = WAYBILL_STATUS.COMPLETE
        row.completeTime = finishTime
        row.payStatus = PAY_STATUS.NO_APPLY
        row.unloadTime = finishTime
        patchMockWaybillDetail(String(row.waybillId), {
          waybillStatus: WAYBILL_STATUS.COMPLETE,
          completeTime: finishTime,
          unloadTime: finishTime,
        })
      }
      return undefined
    },
    async () => {
      // C8 平台：完成运单是 POST `/app/platform/waybill/complete`（老契约是 PUT /waybill/finish）
      unwrap(await alovaInstance.Post<ApiResult<unknown>>('/app/platform/waybill/complete', int64Body({ waybillId, completeTime: finishTime }, ['waybillId'])))
    },
  )
}

/** 当前时间，格式与后端一致：YYYY-MM-DD HH:mm:ss */
function nowText(): string {
  const d = new Date()
  const pad = (n: number) => String(n).padStart(2, '0')
  return `${d.getFullYear()}-${pad(d.getMonth() + 1)}-${pad(d.getDate())} ${pad(d.getHours())}:${pad(d.getMinutes())}:${pad(d.getSeconds())}`
}

/** C5 司机接单，编号按 DTO 使用十进制字符串。 */
export function receiveWaybill(waybillId: string): Promise<void> {
  return callApi(
    () => {
      const row = MOCK_WAYBILL_LIST.find(item => String(item.waybillId) === String(waybillId))
      if (row) {
        const acceptTime = nowText()
        row.waybillStatus = WAYBILL_STATUS.TRANSPORT
        row.payStatus = PAY_STATUS.NO_APPLY
        row.acceptTime = acceptTime
        row.departTime = undefined
        patchMockWaybillDetail(String(row.waybillId), {
          waybillStatus: WAYBILL_STATUS.TRANSPORT,
          payStatus: PAY_STATUS.NO_APPLY,
          acceptTime,
          departTime: undefined,
        })
      }
      return undefined
    },
    async () => {
      const prefix = import.meta.env.VITE_C5_DRIVER_PREFIX ?? '/tms-c5-driver'
      const data = unwrap(await alovaInstance.Post<ApiResult<{ waybillId: string, waybillStatus: number }>>(
        `${prefix}/waybill/accept`,
        { waybillId },
        exactIntegerResponse,
      ))
      if (String(data?.waybillId) !== waybillId || Number(data?.waybillStatus) !== WAYBILL_STATUS.TRANSPORT)
        throw new Error('未确认接单结果，请刷新运单后核对')
    },
  )
}

/**
 * 司机发车。
 *
 * 接口契约待后端确认（建议 `PUT /waybill/depart`），真实模式下抛 `ApiPendingError`。
 * 方案 B：只写 departTime，不改变 waybillStatus；列表无法单独筛「待发车」，
 * 详情/卡片通过 `departTime` 是否为空展示发车状态。
 *
 * @param waybillId 运单 ID
 * @param departTime 发车时间，默认当前时间
 */
export function departWaybill(waybillId: string, departTime?: string): Promise<void> {
  return callApi(
    () => {
      const row = MOCK_WAYBILL_LIST.find(item => String(item.waybillId) === String(waybillId))
      if (row) {
        const time = departTime || nowText()
        row.departTime = time
        // 方案 A（后端若新增 15）：这里可改为 WAYBILL_STATUS.WAIT_DEPART；当前方案 B 不动状态
        if (row.waybillStatus === WAYBILL_STATUS.WAIT_RECEIVE)
          row.waybillStatus = WAYBILL_STATUS.TRANSPORT
        patchMockWaybillDetail(String(row.waybillId), {
          departTime: time,
          waybillStatus: row.waybillStatus,
        })
      }
      return undefined
    },
    async () => {
      throw new ApiPendingError('发车接口待后端提供（建议 PUT /waybill/depart）', 'ch5')
    },
  )
}

/** 作废运单：`PUT /waybill/void`（body: waybillNumber + voidReason） */
export function voidWaybill(waybillNumber: string, voidReason: string): Promise<void> {
  return callApi(
    () => {
      const row = MOCK_WAYBILL_LIST.find(item => String(item.waybillNumber) === String(waybillNumber))
      if (row) {
        row.waybillStatus = WAYBILL_STATUS.CANCEL
        row.payStatus = PAY_STATUS.CANCEL
        row.remark = voidReason || row.remark
        patchMockWaybillDetail(String(row.waybillId), {
          waybillStatus: WAYBILL_STATUS.CANCEL,
          payStatus: PAY_STATUS.CANCEL,
          remark: row.remark,
        })
      }
      return undefined
    },
    async () => {
      // C8 平台：作废/取消是 POST `/app/platform/waybill/cancel`
      unwrap(await alovaInstance.Post<ApiResult<unknown>>('/app/platform/waybill/cancel', { waybillNumber, voidReason }))
    },
  )
}

/**
 * 提交应付结算（C8 `POST /app/platform/waybill/payable-settlement`）。
 *
 * 写入收款银行 / 开户名 / 银行账号并把运单置为已支付；
 * 油卡费用不在本接口结算（走「油卡充值」独立流程），已支付的运单后端会返回失败。
 */
export function settlePayable(payload: PayableSettleDTO): Promise<void> {
  return callApi(
    () => {
      const row = MOCK_WAYBILL_LIST.find(item => String(item.waybillId) === String(payload.waybillId))
      if (row) {
        row.payStatus = PAY_STATUS.PAID
        patchMockWaybillDetail(String(row.waybillId), { payStatus: PAY_STATUS.PAID })
      }
      return undefined
    },
    async () => {
      unwrap(await alovaInstance.Post<ApiResult<unknown>>(
        '/app/platform/waybill/payable-settlement',
        int64Body({ ...payload }, ['waybillId']),
      ))
    },
  )
}

/** 油卡充值（C8 `POST /app/platform/waybill/oil-card-recharge`，字段：waybillId / oilCardId / remark） */
export function rechargeOilCard(payload: OilCardRechargeDTO): Promise<void> {
  return callApi(
    () => undefined,
    async () => {
      unwrap(await alovaInstance.Post<ApiResult<unknown>>(
        '/app/platform/waybill/oil-card-recharge',
        int64Body({ ...payload }, ['waybillId', 'oilCardId']),
      ))
    },
  )
}

/** 司机银行卡（C8 公用 `GET /app/common/data-selection/query-driver-bank?driverId=`） */
export function fetchDriverBanks(driverId?: string): Promise<DriverBankDTO[]> {
  return callApi(
    () => [
      { bankId: 'b1', bankName: '中国光大银行' },
      { bankId: 'b2', bankName: '中国工商银行' },
      { bankId: 'b3', bankName: '中国建设银行' },
    ],
    async () => {
      // C8 该接口 driverId 必填：拿不到司机 ID 时直接返回空，避免发一个必然失败的请求
      if (!driverId)
        return []
      const res = await commonGet<DriverBankDTO[]>('bankCards', { driverId }, exactIntegerResponse)
      return (unwrap(res) ?? []).map(item => ({
        bankId: asText(item?.bankId),
        bankName: asText(item?.bankName),
      }))
    },
  )
}

/* ==========================================================================
 * 运单费用（C8 平台 `query-cost` / `modify-cost`）
 * ========================================================================== */

/** mock：运单费用快照（每张运单一份，保存修改后就地更新） */
const MOCK_FEE_MAP = new Map<string, WaybillFee>()

function mockWaybillFee(waybillId: string): WaybillFee {
  const key = String(waybillId)
  const cached = MOCK_FEE_MAP.get(key)
  if (cached)
    return clone(cached)
  const detail = MOCK_WAYBILL_DETAILS[key]
  const payable = Number(detail?.payableAmount ?? 0)
  // mock：应付金额 >= 500 时拆成「现金 + 油卡(300)」，方便本地验证应付结算 / 油卡充值两个入口
  const payableList: WaybillCostItem[] = !payable
    ? []
    : payable >= 500
      ? [
          { costItemId: '1', waybillCostId: '1', costItemName: '现金', costAmount: payable - 300, costItemType: 1 },
          { costItemId: '2', waybillCostId: '2', costItemName: '油卡', costAmount: 300, costItemType: 1 },
        ]
      : [{ costItemId: '1', waybillCostId: '1', costItemName: '现金', costAmount: payable, costItemType: 1 }]
  const fee: WaybillFee = {
    waybillId: key,
    waybillNumber: asText(detail?.waybillNumber),
    shipperId: asText(detail?.shipperId),
    shortName: asText(detail?.shortName) ?? asText(detail?.shipperName),
    vehicleId: asText(detail?.vehicleId),
    vehicleNumber: asText(detail?.vehicleNumber),
    waybillStatus: (detail?.waybillStatus ?? undefined) as WaybillFee['waybillStatus'],
    receiveCostList: [],
    payableCostList: payableList,
    receiveAmount: Number((detail as { receiveAmount?: number | string } | undefined)?.receiveAmount ?? 0) || 0,
    payableAmount: payable,
  }
  MOCK_FEE_MAP.set(key, fee)
  return clone(fee)
}

/** 运单费用（C8 `GET /app/platform/waybill/query-cost?waybillId=`） */
export function fetchWaybillFee(waybillId: string): Promise<WaybillFee> {
  return callApi(
    () => mockWaybillFee(waybillId),
    async () => {
      // C8 平台：`GET /app/platform/waybill/query-cost`
      const res = await alovaInstance.Get<ApiResult<WaybillFeeDTO>>(
        '/app/platform/waybill/query-cost',
        { params: { waybillId }, ...exactIntegerResponse },
      )
      return mapWaybillFee(unwrap(res))
    },
  )
}

/** 结算 / 充值页需要的司机信息 */
export interface WaybillDriverInfo {
  driverId?: string
  driverName?: string
  driverTelephone?: string
}

/**
 * 取运单的司机信息（布局：先详情，缺字段再回退列表）。
 *
 * 批注：C8 公用 `query-one` 的详情 DTO 字段很少（文档里没有 driverId / driverTelephone），
 * 而 C8 平台 `query-all` 的列表 DTO 明确带 `driverId / driverName / driverTelephone`，
 * 所以详情拿不到司机时按运单号回查一次列表兜底，保证结算页能选到司机绑定的银行卡、充值页能选到司机油卡。
 */
export async function fetchWaybillDriverInfo(waybillId: string, waybillNumber?: string): Promise<WaybillDriverInfo> {
  let info: WaybillDriverInfo = {}
  try {
    const detail = await withSilentRequest(() => fetchWaybillDetail(waybillId))
    info = {
      driverId: detail.driverId,
      driverName: detail.driverName,
      driverTelephone: detail.driverTelephone,
    }
  }
  catch {
    // 详情失败时继续用列表兜底
  }
  if (info.driverId || info.driverName || info.driverTelephone)
    return info
  try {
    const page = await withSilentRequest(() => fetchWaybillList({
      keywords: waybillNumber?.trim() || undefined,
      pageNum: 1,
      pageSize: 10,
    }))
    const row = page.list.find(item => item.waybillId === waybillId)
      ?? page.list.find(item => !!waybillNumber && item.waybillNumber === waybillNumber)
    if (row) {
      return {
        driverId: row.driverId,
        driverName: row.driverName,
        driverTelephone: row.driverTelephone,
      }
    }
  }
  catch {
    // 兜底失败就返回详情里已有的（可能为空）
  }
  return info
}

/**
 * 修改运单费用（C8 `POST /app/platform/waybill/modify-cost`）。
 *
 * body 是 `WaybillCostUpdateDTO`：应付项按 `waybillCostId`、应收项按 `waybillReceiveCostId` 定位，
 * 只传要改的那一段列表即可（见 `POST /app/platform/waybill/modify-cost`）。
 */
export function saveWaybillFee(payload: WaybillCostUpdateDTO): Promise<void> {
  return callApi(
    () => {
      const key = String(payload.waybillId)
      const fee = MOCK_FEE_MAP.get(key)
      if (fee) {
        for (const item of payload.costItemList ?? []) {
          const target = fee.payableCostList.find(row => row.waybillCostId === item.waybillCostId || row.costItemId === item.waybillCostId)
          if (target)
            target.costAmount = Number(item.costAmount) || 0
        }
        for (const item of payload.receiveCostItemList ?? []) {
          const target = fee.receiveCostList.find(row => row.waybillReceiveCostId === item.waybillReceiveCostId || row.costItemId === item.waybillReceiveCostId)
          if (target)
            target.costAmount = Number(item.costAmount) || 0
        }
        fee.payableAmount = fee.payableCostList.reduce((total, item) => total + (Number(item.costAmount) || 0), 0)
        fee.receiveAmount = fee.receiveCostList.reduce((total, item) => total + (Number(item.costAmount) || 0), 0)
        MOCK_FEE_MAP.set(key, fee)
        patchMockWaybillDetail(key, { payableAmount: fee.payableAmount.toFixed(2) })
      }
      return undefined
    },
    async () => {
      // C8 平台：修改费用是 POST `/app/platform/waybill/modify-cost`
      // 嵌套的 waybillCostId / waybillReceiveCostId 必须按 JSON 数字下发（Oat++ Int64）
      unwrap(await alovaInstance.Post<ApiResult<unknown>>(
        '/app/platform/waybill/modify-cost',
        int64Json(payload, ['waybillId', 'waybillCostId', 'waybillReceiveCostId']),
      ))
    },
  )
}
