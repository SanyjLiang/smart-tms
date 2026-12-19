/**
 * 后端 DTO → 视图模型（**唯一的字段映射层**）。
 *
 * 评审结论（`api-review/移动端44接口评审意见.md` 第七章第 3 条）：
 * 「审批列表返回的是 snake_case，不要再在组件里改名后直接回传；要改名就做一层显式
 * DTO 映射，并且只读。」——本文件就是那一层，组件里不允许再出现 `order_No`、
 * `current_task_name`、`voucherAttachment` 这类后端字段名。
 *
 * 同时集中处理评审点名的几处类型坑：
 * - `WaybillDTO.waybillNumber` 文档写成 integer（P1），这里统一 `String()`；
 * - id 有 int64 / string 两种口径（P1），统一转 string 防精度丢失；
 * - 附件「上传是数组、下发是单个 string」（P1），这里统一解析成 `FileVO[]`。
 */
import type {
  CarCostCategory,
  CostCategoryDTO,
  FileInfoDTO,
  FileVO,
  FlowTodo,
  FlowType,
  GoodsHandleRecordDetailDTO,
  GoodsHandleRecordDTO,
  GoodsInfoDTO,
  OilCard,
  OilCardDTO,
  OrderPath,
  PathInfoDTO,
  VoucherType,
  WaitFlowDTO,
  Waybill,
  WaybillCostDTO,
  WaybillCostItem,
  WaybillCostItemDTO,
  WaybillDetail,
  WaybillDTO,
  WaybillFee,
  WaybillFeeDTO,
  WaybillGoods,
  WaybillListDTO,
  WaybillReceiveCostDTO,
  WaybillStatus,
  WaybillVoucher,
} from './types'
import {
  COST_TYPE,
  FLOW_AUDIT_STATUS,
  FLOW_TYPE,
  GOODS_UNIT,
  PATH_TYPE,
  PAY_MODE,
  VOUCHER_TYPE,
  WAYBILL_STATUS,
} from './types'

/* ==========================================================================
 * 基础工具
 * ========================================================================== */

/** int64 / string / null → string（空值给空串，调用方自行判空） */
export function asId(value?: number | string | null): string {
  if (value === undefined || value === null)
    return ''
  return String(value)
}

/** 文本归一：null / undefined → undefined，其余 String */
export function asText(value?: number | string | null): string | undefined {
  if (value === undefined || value === null)
    return undefined
  const text = String(value)
  return text === '' ? undefined : text
}

/** 金额/数量文本 → number（后端大量用 string 传数字） */
export function asNumber(value?: number | string | null): number | undefined {
  if (value === undefined || value === null || value === '')
    return undefined
  const num = Number(value)
  return Number.isFinite(num) ? num : undefined
}

function isAbsoluteUrl(value: string): boolean {
  return /^https?:\/\//i.test(value) || value.startsWith('//') || value.startsWith('data:')
}

/**
 * 单条附件字符串 → FileVO。
 *
 * 后端 `GoodsHandleRecordDetailDTO.voucherAttachment` 是**一个 string**（评审 P1），
 * 里面可能是 fileKey，也可能已经是访问地址；是地址就直接当 `fileUrl` 用。
 */
export function fileFromKey(key: string): FileVO {
  const text = key.trim()
  const absolute = isAbsoluteUrl(text)
  return {
    fileKey: text,
    fileName: absolute ? text.split('/').pop() : text,
    fileUrl: absolute ? text : undefined,
  }
}

/**
 * 附件归一：后端三种口径 → `FileVO[]`
 *
 * 1. 上传返回的 `FileInfoDTO[]`（`{fileKey,url}`）
 * 2. 装卸货新增/修改用的 `string[]`（fileKey 数组）
 * 3. 装卸货详情下发的单个 string（可能是 JSON 数组、逗号分隔、或单个 key）
 */
export function toFileList(value?: unknown): FileVO[] {
  if (value === undefined || value === null || value === '')
    return []

  if (Array.isArray(value)) {
    const files: FileVO[] = []
    for (const item of value) {
      if (item === undefined || item === null)
        continue
      if (typeof item === 'string') {
        files.push(fileFromKey(item))
        continue
      }
      if (typeof item === 'object') {
        const obj = item as FileInfoDTO & FileVO
        if (obj.fileKey || obj.url || obj.fileUrl) {
          files.push({
            fileId: obj.fileId,
            fileName: obj.fileName,
            fileSize: obj.fileSize,
            fileKey: obj.fileKey || obj.fileUrl || obj.url || '',
            fileType: obj.fileType,
            fileUrl: obj.fileUrl || obj.url,
          })
        }
      }
    }
    return files.filter(item => !!item.fileKey)
  }

  if (typeof value !== 'string')
    return []

  const text = value.trim()
  if (!text)
    return []

  // 可能是 JSON 数组字符串
  if (text.startsWith('[')) {
    try {
      const parsed = JSON.parse(text) as unknown
      if (Array.isArray(parsed))
        return toFileList(parsed)
    }
    catch {
      // 落到下面按分隔符切
    }
  }

  // 后端分隔符没有约定（评审 P1），这里把逗号/分号/顿号都当分隔符
  return splitAttachmentText(text).map(fileFromKey)
}

/** data URL：`data:<mime>[;param],<base64>`，base64 里不会出现 `,` `;` `:` */
const DATA_URL_TOKEN = /data:[^,]*,[A-Za-z0-9+/=]*/g

/**
 * 附件串切分（`,` `;` `、` 都算分隔符）。
 *
 * 批注：data URL 自带 `;`（`;base64`）和 `,`（头部与数据的分别符），直接按分隔符切会把
 * **一张图切成三张且都打不开**（验收时踩过：上传 1 张，刷新后变 3 张无法查看）。
 * 这里先把 data URL 整体当成一个 token 抠出来，剩下的片段再按分隔符切。
 */
function splitAttachmentText(text: string): string[] {
  if (!text.includes('data:'))
    return splitPlain(text)

  const parts: string[] = []
  let cursor = 0
  DATA_URL_TOKEN.lastIndex = 0
  let match = DATA_URL_TOKEN.exec(text)
  while (match) {
    if (match.index > cursor)
      parts.push(...splitPlain(text.slice(cursor, match.index)))
    parts.push(match[0])
    cursor = match.index + match[0].length
    match = DATA_URL_TOKEN.exec(text)
  }
  if (cursor < text.length)
    parts.push(...splitPlain(text.slice(cursor)))
  return parts
}

function splitPlain(text: string): string[] {
  return text.split(/[,;、]/).map(item => item.trim()).filter(Boolean)
}

/** 附件上传回传：`FileVO[]` → `string[]`（后端 add/modify 的附件字段是 array<string>） */
export function toAttachmentKeys(files?: FileVO[]): string[] {
  return (files ?? []).map(item => item.fileKey).filter(Boolean)
}

/**
 * 附件 → c5 的「英文逗号分隔 fileKey 字符串」。
 *
 * c5 的 `attachment / scene_attachment / pound_list_attachment` 都是 string，
 * 不是数组、不是 JSON、也不是 URL；空数组返回空串（modify 时表示清空该组）。
 */
export function joinFileKeys(files?: FileVO[]): string {
  return toAttachmentKeys(files).join(',')
}

/**
 * c5 凭证列表 / 详情行 → 视图模型。
 *
 * c5 对 `GET /waybill/voucher/list` 与 `/waybill/voucher/detail` 的 data 字段没有展开，
 * 这里同时兼容 camelCase 与 snake_case，并复用详情接口的三组图片字符串。
 */
export function mapVoucherListRow(raw: Record<string, any>): WaybillVoucher {
  const type = toVoucherType(Number(raw.type ?? raw.handleType ?? raw.handle_type))
  const voucherAttachment = raw.voucherAttachment ?? raw.attachment
  return {
    // C8 的 LoadUnloadDetailDTO 用 voucherId
    waybillVoucherId: asText(raw.waybillVoucherId ?? raw.waybill_voucher_id ?? raw.voucherId ?? raw.id),
    waybillPathId: asText(raw.waybillPathId ?? raw.waybill_path_id),
    type,
    handleType: Number(raw.handleType ?? raw.handle_type ?? type),
    handleTime: asText(raw.handleTime ?? raw.handle_time ?? raw.createTime ?? raw.create_time ?? raw.operateTime),
    createTime: asText(raw.createTime ?? raw.create_time ?? raw.handleTime ?? raw.handle_time ?? raw.operateTime),
    // C8 用 poundWeight
    poundListQuantity: asNumber(raw.poundListQuantity ?? raw.pound_list_quantity ?? raw.weight ?? raw.poundWeight),
    voucherNumber: Number(raw.voucherNumber ?? raw.voucher_number ?? 0) || 0,
    sceneNumber: Number(raw.sceneNumber ?? raw.scene_number ?? 0) || 0,
    poundListNumber: Number(raw.poundListNumber ?? raw.pound_list_number ?? 0) || 0,
    attachment: toFileList(voucherAttachment),
    sceneAttachment: toFileList(raw.sceneAttachment ?? raw.scene_attachment),
    poundListAttachment: toFileList(raw.poundListAttachment ?? raw.pound_list_attachment),
    location: asText(raw.location),
    longitude: asNumber(raw.longitude),
    latitude: asNumber(raw.latitude),
  }
}

/* ==========================================================================
 * 运单
 * ========================================================================== */

function toWaybillStatus(value?: number): WaybillStatus {
  return (value ?? WAYBILL_STATUS.WAIT_RECEIVE) as WaybillStatus
}

function toGoodsUnit(value?: number): WaybillGoods['goodsUnit'] {
  return (value ?? GOODS_UNIT.ITEM) as WaybillGoods['goodsUnit']
}

/** `GoodsInfoDTO` → `WaybillGoods` */
export function mapGoodsInfo(dto: GoodsInfoDTO): WaybillGoods {
  const goodsType = asText(dto.goodsType)
  return {
    goodsType,
    // 后端 GoodsInfoDTO 只给一个 goodsType（已经是名称），原型要「货物类型」文本，这里同名兜底
    goodsTypeName: goodsType,
    goodsName: asText(dto.goodsName),
    goodsUnit: toGoodsUnit(dto.goodsUnit),
    goodsQuantity: asText(dto.goodsQuantity),
  }
}

/**
 * `PathInfoDTO` → 线路列表。
 *
 * 后端把装卸地点塞进同一条记录（loadAddress / unloadAddress），
 * 原型线路区是「装」「卸」两条，这里按有值就产出一条，保持一致。
 */
export function mapPathInfos(list?: PathInfoDTO[]): OrderPath[] {
  const paths: OrderPath[] = []
  for (const item of list ?? []) {
    if (item.loadAddress) {
      paths.push({
        type: PATH_TYPE.PLACING,
        address: item.loadAddress,
        contactName: asText(item.contactName),
        // c5 契约补了联系人电话；数据库 t_waybill_path 也有 contact_phone，后端补齐后自动生效
        contactPhone: asText(item.contactPhone),
      })
    }
    if (item.unloadAddress) {
      paths.push({
        type: PATH_TYPE.UNLOADING,
        address: item.unloadAddress,
        contactName: asText(item.contactName),
        contactPhone: asText(item.contactPhone),
      })
    }
  }
  return paths
}

/**
 * 运单列表行 → 视图模型。
 *
 * 入参容忍 `extra`：用于承接后端**尚未下发**但原型要用的字段（司机、装卸地、费用状态…，评审 P2）。
 * mock 里会带上这些字段以便验收原型；真实接口补齐后这段自然生效，页面无需改动。
 * 键名与视图模型冲突的（id / 运单号 / 状态）由本函数统一转换，其余原样透传。
 */
export function mapWaybillList(
  dto: WaybillListDTO & Partial<Omit<Waybill, 'waybillId' | 'waybillNumber' | 'waybillStatus'>>,
): Waybill {
  return {
    waybillId: asId(dto.waybillId),
    waybillNumber: asId(dto.waybillNumber),
    waybillStatus: toWaybillStatus(dto.waybillStatus),
    shortName: asText(dto.shortName),
    vehicleNumber: asText(dto.vehicleNumber),
    remark: asText(dto.remark),
    completeTime: asText(dto.completeTime),
    // ---- 以下为后端列表 DTO 暂缺、原型需要展示的字段 ----
    driverId: asText(dto.driverId),
    driverName: asText(dto.driverName),
    driverTelephone: asText(dto.driverTelephone),
    vehicleId: asText(dto.vehicleId),
    orderNo: asText(dto.orderNo),
    leadSealNumber: asText(dto.leadSealNumber),
    containerNumber: asText(dto.containerNumber),
    fleetName: asText(dto.fleetName),
    placingLocation: asText(dto.placingLocation),
    unloadingLocation: asText(dto.unloadingLocation),
    payStatus: dto.payStatus,
    acceptTime: asText(dto.acceptTime),
    departTime: asText(dto.departTime),
    allowedActions: dto.allowedActions ? [...dto.allowedActions] : undefined,
    auditStatus: dto.auditStatus,
    loadTime: asText(dto.loadTime),
    unloadTime: asText(dto.unloadTime),
    createTime: asText(dto.createTime),
  }
}

/** 运单详情 → 视图模型 */
export function mapWaybillDetail(
  dto: WaybillDTO & Partial<Omit<WaybillDetail, 'waybillId' | 'waybillNumber' | 'waybillStatus'>>,
): WaybillDetail {
  return {
    waybillId: asId(dto.waybillId),
    waybillNumber: asId(dto.waybillNumber),
    waybillStatus: toWaybillStatus(dto.waybillStatus),
    leadSealNumber: asText(dto.leadSealNumber),
    // 后端字段名 order_No（评审 P1 建议改 orderNo，改名前这里兼容两套）
    orderNo: asText(dto.order_No) ?? asText(dto.orderNo),
    fleetName: asText(dto.fleetName),
    driverName: asText(dto.driverName),
    vehicleNumber: asText(dto.vehicleNumber),
    payableAmount: asNumber(dto.payableAmount),
    remark: asText(dto.remark),
    goodsList: (dto.goodsInfoList ?? dto.goodsList ?? []).map(item => mapGoodsInfo(item as GoodsInfoDTO)),
    pathList: dto.pathInfoList
      ? mapPathInfos(dto.pathInfoList)
      : (dto.pathList ?? []),
    // 详情里的装卸货记录只有数量口径，图片要按记录单独拉（fetchLoadUnloadRecord）
    voucherVOList: (dto.goodsHandleRecordList ?? dto.voucherVOList ?? [])
      .map(item => mapHandleRecord(item as GoodsHandleRecordDTO)),
    // ---- 后端详情 DTO 暂缺、组件可选的字段 ----
    driverId: asText(dto.driverId),
    vehicleId: asText(dto.vehicleId),
    fleetId: asText(dto.fleetId),
    shipperId: asText(dto.shipperId),
    shipperName: asText(dto.shipperName),
    shortName: asText(dto.shortName),
    driverTelephone: asText(dto.driverTelephone),
    containerNumber: asText(dto.containerNumber),
    orderId: asText(dto.orderId),
    businessTypeCode: dto.businessTypeCode,
    loadTime: asText(dto.loadTime),
    unloadTime: asText(dto.unloadTime),
    createTime: asText(dto.createTime),
    completeTime: asText(dto.completeTime),
    acceptTime: asText(dto.acceptTime),
    departTime: asText(dto.departTime),
    payStatus: dto.payStatus,
    allowedActions: dto.allowedActions ? [...dto.allowedActions] : undefined,
    auditStatus: dto.auditStatus,
  }
}

/* ==========================================================================
 * 装卸货记录 / 凭证
 * ========================================================================== */

/** 后端 handleType → 前端凭证类型（1装 2卸 101装箱 102卸箱） */
export function toVoucherType(handleType?: number): VoucherType {
  switch (handleType) {
    case VOUCHER_TYPE.UNLOAD:
      return VOUCHER_TYPE.UNLOAD
    case VOUCHER_TYPE.LOAD_CONTAINER:
      return VOUCHER_TYPE.LOAD_CONTAINER
    case VOUCHER_TYPE.UNLOAD_CONTAINER:
      return VOUCHER_TYPE.UNLOAD_CONTAINER
    default:
      return VOUCHER_TYPE.LOAD
  }
}

/** 凭证类型 → 后端 handleType（新增/修改接口只接受 1 / 2） */
export function toHandleType(type: VoucherType): number {
  return type === VOUCHER_TYPE.UNLOAD || type === VOUCHER_TYPE.UNLOAD_CONTAINER
    ? VOUCHER_TYPE.UNLOAD
    : VOUCHER_TYPE.LOAD
}

/** 装卸货记录（列表口径：只有数量，没有图片）→ 视图模型 */
export function mapHandleRecord(dto: GoodsHandleRecordDTO): WaybillVoucher {
  return {
    // 评审 P0-3：列表 DTO 目前没有主键，两个 ID 都可能为空 → 该记录只读
    waybillVoucherId: asText(dto.waybillVoucherId),
    waybillPathId: asText(dto.waybillPathId),
    type: toVoucherType(dto.handleType),
    handleType: dto.handleType,
    handleTime: asText(dto.handleTime),
    createTime: asText(dto.handleTime),
    poundListQuantity: asNumber(dto.poundListQuantity),
    voucherNumber: dto.voucherNumber ?? 0,
    sceneNumber: dto.sceneNumber ?? 0,
    poundListNumber: dto.poundListNumber ?? 0,
    attachment: [],
    sceneAttachment: [],
    poundListAttachment: [],
  }
}

/** 装卸货记录详情（带图片字符串）→ 视图模型 */
export function mapHandleRecordDetail(dto: GoodsHandleRecordDetailDTO): WaybillVoucher {
  const base = mapHandleRecord(dto)
  return {
    ...base,
    attachment: toFileList(dto.voucherAttachment),
    sceneAttachment: toFileList(dto.sceneAttachment),
    poundListAttachment: toFileList(dto.poundListAttachment),
    voucherNumber: dto.voucherNumber ?? toFileList(dto.voucherAttachment).length,
    sceneNumber: dto.sceneNumber ?? toFileList(dto.sceneAttachment).length,
    poundListNumber: dto.poundListNumber ?? toFileList(dto.poundListAttachment).length,
  }
}

/* ==========================================================================
 * 运单费用
 * ========================================================================== */

/** 旧文档字段（`costItemId`）→ 视图模型 */
function mapLegacyCostItem(dto: WaybillCostItemDTO): WaybillCostItem {
  return {
    costItemId: asId(dto.costItemId),
    costItemName: asText(dto.costItemName),
    costAmount: asNumber(dto.costAmount) ?? 0,
    costItemType: dto.costItemType,
  }
}

/** C8 应付费用 `WaybillCostDTO` → 视图模型 */
function mapPayableCostItem(dto: WaybillCostDTO): WaybillCostItem {
  return {
    costItemId: asId(dto.waybillCostId ?? dto.costItemId),
    waybillCostId: asText(dto.waybillCostId),
    costItemName: asText(dto.costItemName),
    costAmount: asNumber(dto.costAmount) ?? 0,
    costItemType: dto.costItemType,
    paidCostAmount: asNumber(dto.paidCostAmount),
    remark: asText(dto.remark),
  }
}

/** C8 应收费用 `WaybillReceiveCostDTO` → 视图模型 */
function mapReceiveCostItem(dto: WaybillReceiveCostDTO): WaybillCostItem {
  return {
    costItemId: asId(dto.waybillReceiveCostId ?? dto.costItemId),
    waybillReceiveCostId: asText(dto.waybillReceiveCostId),
    costItemName: asText(dto.costItemName),
    costAmount: asNumber(dto.costAmount) ?? 0,
    costItemType: dto.costItemType,
    remark: asText(dto.remark),
  }
}

/**
 * 运单费用 → 视图模型。
 *
 * 批注：C8 `query-cost` 下发的是 `WaybillCostSummaryDTO`（`costList` 应付 + `receiveCostList` 应收），
 * 每个费用项的定位键是 `waybillCostId` / `waybillReceiveCostId`；历史文档里的
 * `payableCostList` + `costItemId` 仍然兼容，方便 mock 与旧接口过渡。
 */
export function mapWaybillFee(dto: WaybillFeeDTO): WaybillFee {
  const receiveList = (dto.receiveCostList ?? []).map(mapReceiveCostItem)
  const payableList = dto.costList?.length
    ? dto.costList.map(mapPayableCostItem)
    : (dto.payableCostList ?? []).map(mapLegacyCostItem)
  const sum = (list: WaybillCostItem[]) => list.reduce((total, item) => total + (item.costAmount || 0), 0)
  return {
    waybillId: asId(dto.waybillId),
    waybillNumber: asText(dto.waybillNumber),
    shipperId: asText(dto.shipperId),
    shortName: asText(dto.shortName),
    vehicleId: asText(dto.vehicleId),
    vehicleNumber: asText(dto.vehicleNumber),
    waybillStatus: dto.waybillStatus != null ? toWaybillStatus(dto.waybillStatus) : undefined,
    receiveCostList: receiveList,
    payableCostList: payableList,
    receiveAmount: asNumber(dto.receiveAmount) ?? sum(receiveList),
    payableAmount: asNumber(dto.payableAmount) ?? sum(payableList),
    paidAmount: asNumber(dto.paidAmount),
    profitAmount: asNumber(dto.profitAmount),
  }
}

/* ==========================================================================
 * 审批
 * ========================================================================== */

/**
 * 审批类型文案 → 流程类型。
 *
 * 后端 `flow_name` 是文案（运单调度审核 / 油卡充值审核 / 付款审核 / 收款审核），
 * 没有枚举（评审 P0-1），只能按关键字归类。
 */
export function flowTypeOfName(flowName?: string): FlowType {
  const name = flowName ?? ''
  if (name.includes('油卡'))
    return FLOW_TYPE.OIL_CARD
  if (name.includes('付款') || name.includes('应付'))
    return FLOW_TYPE.PAY
  if (name.includes('收款') || name.includes('应收'))
    return FLOW_TYPE.RECEIVE
  return FLOW_TYPE.WAYBILL
}

/**
 * 待办审批行 → 视图模型。
 *
 * @param dto 后端 `WaitFlowDTO`（snake_case）
 * @param options 列表口径
 * @param options.scope `todo` 为「待我审批」（`/flow/list`，列表即待审核）；
 *   `all` 为「全部」（`/flow/all`，状态未知）
 */
export function mapWaitFlow(dto: WaitFlowDTO, options: { scope?: 'todo' | 'all' } = {}): FlowTodo {
  const flowName = asText(dto.flow_name) ?? '审批'
  const waybillNumber = asText(dto.waybill_number)
  const createTime = asText(dto.create_time)
  const initiatorId = asId(dto.initiator_id)
  const rowKey = [initiatorId, waybillNumber ?? '', createTime ?? '', flowName].join('|')

  return {
    rowKey,
    // 后端没有审批实例 ID：详情、审核提交都还调不了（评审 P0-1）
    instanceId: undefined,
    flowType: flowTypeOfName(flowName),
    flowTypeName: flowName,
    applyUserName: asText(dto.actual_name),
    businessCode: waybillNumber,
    waybillNumber,
    shortName: asText(dto.short_name),
    driverName: asText(dto.driver_name),
    vehicleNumber: asText(dto.vehicle_number),
    currentTaskName: asText(dto.current_task_name),
    createTime,
    // 后端没有状态字段（评审 P0-1）：待办列表按「审核中」展示，全部列表不给状态
    auditStatus: options.scope === 'all' ? undefined : FLOW_AUDIT_STATUS.WAIT,
    canAudit: options.scope !== 'all',
  }
}

/* ==========================================================================
 * 数据选择 / 费用项 / 油卡 / 文件
 * ========================================================================== */

/** `CostCategoryDTO` → 费用项视图模型 */
export function mapCostCategory(dto: CostCategoryDTO): CarCostCategory {
  return {
    categoryId: asId(dto.categoryId),
    categoryName: asText(dto.categoryName) ?? '未命名费用项',
    costType: (dto.costType ?? COST_TYPE.CASH) as CarCostCategory['costType'],
    payMode: (dto.payMode ?? PAY_MODE.CASH) as CarCostCategory['payMode'],
    sort: dto.sort,
  }
}

/** `OilCardDTO` → 油卡视图模型 */
export function mapOilCard(dto: OilCardDTO): OilCard {
  return {
    oilCardId: asId(dto.oilCardId),
    oilCardNo: asText(dto.oilCardNo) ?? '',
    brand: dto.brand,
    displayName: asText(dto.displayName),
    type: dto.type,
    balance: asNumber(dto.balance),
    fuelType: dto.fuelType as OilCard['fuelType'],
    driverId: asText(dto.driverId),
  }
}

/** `FileInfoDTO` → `FileVO`（后端 `url` → 前端 `fileUrl`） */
export function mapFileInfo(dto: FileInfoDTO): FileVO {
  return {
    fileId: dto.fileId,
    fileName: asText(dto.fileName),
    fileSize: dto.fileSize,
    fileKey: asText(dto.fileKey) ?? asText(dto.url) ?? '',
    fileType: asText(dto.fileType),
    fileUrl: asText(dto.url),
  }
}
