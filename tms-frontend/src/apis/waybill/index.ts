import { useHttp } from '@/plugins/http'
import { MOCK_BUSINESS_ENABLED } from '@/mocks'
import { dispatchRecords } from '@/apis/order/dispatch-records'
import { getWaybillDetail as findMockWaybill, waybills } from '@/views/waybill/detail-data'
import { WAYBILL_STATUS } from './type'
import { readMockVouchers, removeMockVoucher, saveMockVoucher } from './mock-vouchers'
import type {
  FinishTransportVO,
  LoadUnloadType,
  ModifyRouteDTO,
  ModifyRouteVO,
  UploadReceiptDTO,
  UploadReceiptVO,
  WaybillAddDTO,
  WaybillAuditUpdateDTO,
  WaybillCashSettleDTO,
  WaybillContractCreateDTO,
  WaybillCostDTO,
  WaybillDetailVO,
  WaybillExceptionAddDTO,
  WaybillExceptionVO,
  WaybillExportParams,
  WaybillFeeDetailVO,
  WaybillFeeStatisticsVO,
  WaybillLeadSealDTO,
  WaybillOilCardSettleDTO,
  WaybillPageDTO,
  WaybillPageResult,
  WaybillPathInfoVO,
  WaybillQuery,
  WaybillUpdateDTO,
  WaybillVoucherDTO,
  WaybillVoucherModifyDTO,
  WaybillVoucherVO,
  WaybillVO
} from './type'

/** 运单模块基础地址 */
const baseUrl = '/j9-transport/waybill'

export function toWaybillDetailVO(item: (typeof waybills)[number]): WaybillDetailVO {
  return {
    waybillId: item.waybillId,
    waybillNumber: item.waybillNumber,
    orderNo: item.orderNo,
    shipperId: item.shipperId,
    shipperName: item.shipperName,
    shortName: item.shortName,
    fleetId: item.fleetId,
    fleetName: item.fleetName,
    driverId: item.driverId,
    driverName: item.driverName,
    vehicleId: item.vehicleId,
    vehicleNumber: item.vehicleNumber,
    containerNumber: item.containerNumber,
    leadSealNumber:
      localStorage.getItem(`tms:waybill-seal:${item.waybillId}`) ?? item.leadSealNumber,
    cabinetId: item.cabinetId,
    cabinetName: item.cabinetName,
    settleMode: item.settleMode,
    transportMode: item.transportModeCode,
    payableCashAmount: item.payableCashAmount,
    payableOilCardAmount: item.payableOilCardAmount,
    payableAmount: item.payableAmount,
    receiveAmount: item.receiveAmount,
    taxPoint: item.taxPoint,
    taxAmount: item.taxAmount,
    salaryAmount: item.salaryAmount,
    carCostAmount: item.carCostAmount,
    profitAmount: item.profitAmount,
    loadPoundListQuantity: item.loadPoundListQuantity,
    unloadPoundListQuantity: item.unloadPoundListQuantity,
    containerLocation: item.containerLocation,
    returnContainerLocation: item.returnContainerLocation,
    scheduleId: item.scheduleId,
    scheduleName: item.scheduleName,
    managerId: item.managerId,
    orderManagerName: item.orderManagerName,
    customerId: item.customerId,
    orderCreateUserName: item.orderCreateUserName,
    createUserName: item.createUserName,
    createUserRoleId: item.createUserRoleId,
    receiptAttachment: item.receiptAttachment,
    payStatus: item.payStatus as WaybillVO['payStatus'],
    createTime: item.createTime,
    businessDate: item.businessDate ?? item.createTime?.slice(0, 10),
    remark: item.remark,
    waybillStatus:
      item.status === 'completed'
        ? WAYBILL_STATUS.COMPLETED
        : item.status === 'waiting'
          ? WAYBILL_STATUS.WAIT_RECEIVE
          : WAYBILL_STATUS.TRANSPORTING,
    placingLocation:
      item.placingLocation ?? item.stops.find((stop) => stop.type === 'loading')?.address,
    unloadingLocation:
      item.unloadingLocation ?? item.stops.find((stop) => stop.type === 'unloading')?.address,
    loadTime: item.stops.find((stop) => stop.type === 'loading')?.expectedTime,
    unloadTime: item.stops.find((stop) => stop.type === 'unloading')?.expectedTime,
    deliverGoodsTime: item.stops.find((stop) => stop.type === 'loading')?.actualTime,
    receiveGoodsTime: item.stops.find((stop) => stop.type === 'unloading')?.actualTime,
    pathList: item.stops.map((stop) => ({
      type: stop.type === 'loading' ? 2 : 3,
      address: stop.address,
      contactName: stop.contactName,
      contactPhone: stop.contactPhone
    })),
    goodsList: item.goods.map((goods) => ({
      goodsTypeName: goods.category,
      goodsName: goods.name,
      goodsQuantity: goods.quantity,
      goodsUnit: goods.unit,
      remark: goods.remark
    }))
  }
}

/**
 * 将后端常见的分页结构统一转换为管理端表格使用的 PageDTO。
 * @param data 后端分页响应
 * @param query 当前查询条件
 * @returns 统一分页结果
 */
export function normalizeWaybillPage(
  data: WaybillPageResult | undefined,
  query: WaybillQuery
): WaybillPageDTO {
  const rows = data?.rows ?? data?.records ?? data?.list ?? []
  return {
    pageIndex: data?.pageIndex ?? data?.pageNum ?? query.pageIndex,
    pageSize: data?.pageSize ?? query.pageSize,
    total: data?.total ?? rows.length,
    rows,
    pages: Math.ceil((data?.total ?? rows.length) / Math.max(1, data?.pageSize ?? query.pageSize))
  }
}

/**
 * 将管理端查询条件转换为 j9 `WaybillPageQuery`。
 *
 * 列表与费用统计共用同一套筛选条件：分页字段为 pageIndex；创建时间用 startTime/endTime；
 * 人员/车辆按 ID 列表筛选，不接收姓名、车牌号等文本条件。
 * @param query 管理端查询条件
 * @returns j9 运单分页查询参数
 */
function toWaybillPageQuery(query: WaybillQuery) {
  return {
    pageIndex: query.pageIndex,
    pageSize: query.pageSize,
    keywords: query.keywords?.trim() || undefined,
    waybillNumbers: query.waybillNumbers?.trim() || undefined,
    waybillNumber: query.waybillNumber?.trim() || undefined,
    orderNo: query.orderNo?.trim() || undefined,
    shipperOrderNumber: query.shipperOrderNumber?.trim() || undefined,
    containerNumber: query.containerNumber?.trim() || undefined,
    leadSealNumber: query.leadSealNumber?.trim() || undefined,
    shipperId: query.shipperId,
    fleetId: query.fleetId,
    cabinetId: query.cabinetId,
    vehicleIdList: query.vehicleIdList,
    driverIdList: query.driverIdList,
    managerIdList: query.managerIdList,
    scheduleIdList: query.scheduleIdList,
    customerIdList: query.customerIdList,
    enterpriseIdList: query.enterpriseIdList,
    waybillStatus: query.waybillStatus,
    waybillStatusList: query.waybillStatusList,
    payStatus: query.payStatus,
    auditStatus: query.auditStatus,
    hideCancelFlag: query.hideCancelFlag,
    exceptionTypeList: query.exceptionTypeList,
    vehicleBusinessMode: query.vehicleBusinessMode,
    orderType: query.orderType,
    settleType: query.settleType,
    settleMode: query.settleMode,
    transportMode: query.transportMode,
    submitReceiveFlag: query.submitReceiveFlag,
    splitTransportFlag: query.splitTransportFlag,
    createUserRoleId: query.createUserRoleId,
    startTime: query.createTimeStart || undefined,
    endTime: query.createTimeEnd || undefined,
    businessStartDate: query.businessStartDate || undefined,
    businessEndDate: query.businessEndDate || undefined,
    containerLocation: query.containerLocation?.trim() || undefined,
    placingLocation: query.placingLocation?.trim() || undefined,
    unloadingLocation: query.unloadingLocation?.trim() || undefined,
    returnContainerLocation: query.returnContainerLocation?.trim() || undefined
  }
}

/**
 * 分页查询运单列表。
 * @param query 管理端查询条件
 * @returns 统一分页结果
 */
export async function listWaybills(query: WaybillQuery): Promise<WaybillPageDTO> {
  if (MOCK_BUSINESS_ENABLED) {
    const matches = (value: string | undefined, filter: string | undefined) =>
      !filter?.trim() || (value ?? '').toLowerCase().includes(filter.trim().toLowerCase())
    const sameId = (value: unknown, target: unknown) =>
      target == null || String(value ?? '') === String(target)
    const includesId = (list: Array<string | number> | undefined, value: unknown) =>
      !list?.length || list.some((item) => String(item) === String(value ?? ''))
    const scheduled = dispatchRecords.all().map(({ waybill }) => waybill)
    const rows = [...scheduled, ...waybills.map(toWaybillDetailVO)].filter(
      (row) =>
        matches(row.waybillNumber, query.waybillNumber ?? query.waybillNumbers) &&
        matches(row.orderNo, query.orderNo) &&
        matches(row.shipperName, query.shipperName) &&
        matches(row.driverName, query.driverName) &&
        matches(row.vehicleNumber, query.vehicleNumber) &&
        matches(row.containerNumber, query.containerNumber) &&
        matches(row.leadSealNumber, query.leadSealNumber) &&
        matches(row.containerLocation, query.containerLocation) &&
        matches(row.placingLocation, query.placingLocation) &&
        matches(row.unloadingLocation, query.unloadingLocation) &&
        matches(row.returnContainerLocation, query.returnContainerLocation) &&
        matches([row.waybillNumber, row.orderNo, row.shipperName].join(' '), query.keywords) &&
        sameId(row.shipperId, query.shipperId) &&
        sameId(row.fleetId, query.fleetId) &&
        sameId(row.cabinetId, query.cabinetId) &&
        sameId(row.createUserRoleId, query.createUserRoleId) &&
        includesId(query.vehicleIdList, row.vehicleId) &&
        includesId(query.driverIdList, row.driverId) &&
        includesId(query.managerIdList, row.managerId) &&
        includesId(query.scheduleIdList, row.scheduleId) &&
        includesId(query.customerIdList, row.customerId) &&
        (!query.settleMode || row.settleMode === query.settleMode) &&
        (!query.transportMode || row.transportMode === query.transportMode) &&
        (!query.createTimeStart ||
          (row.createTime ?? '').slice(0, 10) >= query.createTimeStart.slice(0, 10)) &&
        (!query.createTimeEnd ||
          (row.createTime ?? '').slice(0, 10) <= query.createTimeEnd.slice(0, 10)) &&
        (!query.businessStartDate ||
          (row.businessDate ?? '').slice(0, 10) >= query.businessStartDate.slice(0, 10)) &&
        (!query.businessEndDate ||
          (row.businessDate ?? '').slice(0, 10) <= query.businessEndDate.slice(0, 10)) &&
        (query.waybillStatus == null || row.waybillStatus === query.waybillStatus) &&
        (!query.waybillStatusList?.length ||
          query.waybillStatusList.includes(row.waybillStatus!)) &&
        (query.payStatus == null || row.payStatus === query.payStatus)
    )
    const start = (query.pageIndex - 1) * query.pageSize
    return normalizeWaybillPage(
      { rows: rows.slice(start, start + query.pageSize), total: rows.length },
      query
    )
  }
  const http = useHttp()
  const res = await http.post<WaybillPageResult>(baseUrl + '/query', toWaybillPageQuery(query))
  if (!res.data) {
    throw new Error(res.message || '运单列表加载失败')
  }
  return normalizeWaybillPage(res.data, query)
}

/**
 * 获取运单详情。
 * @param waybillId 运单主键
 * @returns 运单详情
 */
export async function getWaybillDetail(waybillId: string | number): Promise<WaybillDetailVO> {
  if (MOCK_BUSINESS_ENABLED) {
    const scheduled = dispatchRecords
      .all()
      .find(({ waybill }) => String(waybill.waybillId) === String(waybillId))
    if (scheduled) {
      return {
        ...scheduled.waybill,
        leadSealNumber:
          localStorage.getItem('tms:waybill-seal:' + waybillId) ?? scheduled.waybill.leadSealNumber,
        goodsList: scheduled.goods.map((item) => ({
          goodsName: item.name,
          goodsQuantity: item.goodsQuantity,
          goodsUnit: item.unit,
          remark: item.remark
        }))
      }
    }
    const item = findMockWaybill(String(waybillId))
    if (!item) throw new Error('运单不存在')
    return toWaybillDetailVO(item)
  }
  const http = useHttp()
  // j9 运单管理：GET /waybill/query-detail/{waybillId}，返回路线/货物/费用等完整详情
  const res = await http.get<WaybillDetailVO>(`${baseUrl}/query-detail/${waybillId}`)
  if (!res.data) {
    throw new Error(res.message || '运单详情加载失败')
  }
  return res.data
}

/**
 * 获取装卸货记录列表。
 * @param waybillId 运单主键
 * @param type 装卸货类型，1 装货，2 卸货
 * @returns 装卸货记录
 */
export async function listLoadUnloadRecords(
  waybillId: string | number,
  type?: LoadUnloadType
): Promise<WaybillVoucherVO[]> {
  if (MOCK_BUSINESS_ENABLED) {
    const records = readMockVouchers(String(waybillId))
    return type == null ? records : records.filter((record) => Number(record.type) === type)
  }
  const http = useHttp()
  // j9 运单凭证：按运单 ID 一次取回全部凭证，再按 type 在本地过滤
  const res = await http.get<WaybillVoucherVO[]>(
    `${baseUrl}/voucher/get-voucher-list-by-waybill-id/${waybillId}`
  )
  const records = normalizeVoucherList(res.data)
  return type == null ? records : records.filter((record) => Number(record.type) === Number(type))
}

/**
 * 获取单条装卸货记录详情。
 * @param voucherId 装卸货凭证主键
 * @returns 装卸货记录
 */
export async function getLoadUnloadRecord(
  voucherId: string | number
): Promise<WaybillVoucherVO | undefined> {
  if (MOCK_BUSINESS_ENABLED) {
    const ids = [
      ...waybills.map((item) => item.waybillId),
      ...dispatchRecords.all().map(({ waybill }) => String(waybill.waybillId))
    ]
    return ids
      .flatMap(readMockVouchers)
      .find((record) => String(record.waybillVoucherId ?? record.voucherId) === String(voucherId))
  }
  const http = useHttp()
  // j9 运单凭证详情：GET /waybill/voucher/detail/{waybillVoucherId}
  const res = await http.get<WaybillVoucherVO>(`${baseUrl}/voucher/detail/${voucherId}`)
  return res.data ?? undefined
}

/**
 * 新增装货/卸货记录。
 * @param data 凭证信息
 */
export async function addLoadingVoucher(data: WaybillVoucherDTO): Promise<void> {
  if (MOCK_BUSINESS_ENABLED) return saveMockVoucher(data)
  const http = useHttp()
  // j9 运单凭证：POST /waybill/voucher/add
  const res = await http.post(baseUrl + '/voucher/add', data, { showLoading: true })
  if (res.code !== 10000 || res.data === false) throw new Error('新增凭证失败')
}

/**
 * 修改装货/卸货记录。
 * @param data 凭证信息，必须包含 waybillVoucherId
 */
export async function modifyLoadingVoucher(data: WaybillVoucherModifyDTO): Promise<void> {
  if (MOCK_BUSINESS_ENABLED) {
    return saveMockVoucher(data, data.waybillVoucherId)
  }
  const http = useHttp()
  // j9 运单凭证：PUT /waybill/voucher/modify；waybillId 仅本地 Mock 使用
  const payload = { ...data }
  delete payload.waybillId
  const res = await http.put(baseUrl + '/voucher/modify', payload, { showLoading: true })
  if (res.code !== 10000 || res.data === false) throw new Error('修改凭证失败')
}

/**
 * 修改运单箱号/铅封号。
 * @param data 运单主键、箱号与铅封号
 */
export async function modifyLeadSealNumber(data: WaybillLeadSealDTO): Promise<void> {
  if (MOCK_BUSINESS_ENABLED) {
    if (!findMockWaybill(String(data.waybillId))) throw new Error('运单不存在')
    localStorage.setItem('tms:waybill-seal:' + data.waybillId, data.leadSealNumber)
    return
  }
  const http = useHttp()
  // j9 运单管理：PUT /waybill/modify-lead-seal-container
  const res = await http.put(baseUrl + '/modify-lead-seal-container', data, { showLoading: true })
  if (res.code !== 10000 || res.data === false) throw new Error('修改铅封号失败')
}

/*
 * 以下为 j9 运单操作类接口（修改 / 作废 / 完成运输 / 审核 / 新增 / 合同 / 路线 /
 * 回单 / 费用 / 异常）。除删除凭证外未提供本地 Mock 实现，开启 Mock 时仍会请求真实后端。
 */

/**
 * 删除装卸货凭证。
 * j9 `DELETE /waybill/voucher/remove/{id}`
 * @param voucherId 凭证主键（waybillVoucherId）
 * @returns 是否删除成功
 */
export async function removeLoadingVoucher(voucherId: string | number): Promise<boolean> {
  if (MOCK_BUSINESS_ENABLED) return removeMockVoucher(voucherId)
  const http = useHttp()
  const res = await http.delete<boolean>(`${baseUrl}/voucher/remove/${voucherId}`, undefined, {
    showLoading: true
  })
  if (res.code !== 10000) throw new Error(res.message || '删除凭证失败')
  return res.data !== false
}

/**
 * 修改运单基础信息。
 * j9 `PUT /waybill/update`
 * @param data 运单修改参数
 * @returns 后端提示信息
 */
export async function updateWaybill(data: WaybillUpdateDTO): Promise<string> {
  const http = useHttp()
  const res = await http.put<string>(baseUrl + '/update', data, { showLoading: true })
  if (res.code !== 10000) throw new Error(res.message || '修改运单失败')
  return res.data ?? ''
}

/**
 * 作废运单。
 * j9 `PUT /waybill/modify-cancel-status/{waybillId}`
 * @param waybillId 运单主键
 * @returns 后端提示信息
 */
export async function cancelWaybill(waybillId: string | number): Promise<string> {
  const http = useHttp()
  const res = await http.put<string>(`${baseUrl}/modify-cancel-status/${waybillId}`, undefined, {
    showLoading: true
  })
  if (res.code !== 10000) throw new Error(res.message || '作废运单失败')
  return res.data ?? ''
}

/**
 * 完成运输。
 * j9 `PUT /waybill/finish-transport`
 * @param waybillId 运单主键
 * @returns 运单完成后的状态与完成时间
 */
export async function finishWaybillTransport(
  waybillId: string | number
): Promise<FinishTransportVO> {
  const http = useHttp()
  const res = await http.put<FinishTransportVO>(
    baseUrl + '/finish-transport',
    { waybillId },
    { showLoading: true }
  )
  if (res.code !== 10000 || !res.data) throw new Error(res.message || '完成运输失败')
  return res.data
}

/**
 * 修改运单审核状态。
 * j9 `PUT /waybill/audit/update`
 * @param data 运单主键与目标审核状态
 * @returns 后端提示信息
 */
export async function updateWaybillAuditStatus(data: WaybillAuditUpdateDTO): Promise<string> {
  const http = useHttp()
  const res = await http.put<string>(baseUrl + '/audit/update', data, { showLoading: true })
  if (res.code !== 10000) throw new Error(res.message || '修改审核状态失败')
  return res.data ?? ''
}

/**
 * 新增运单（按订单分配货物生成运单）。
 * j9 `POST /waybill/add`
 * @param data 新增运单参数
 * @returns 后端返回的结果信息
 */
export async function addWaybill(data: WaybillAddDTO): Promise<string> {
  const http = useHttp()
  const res = await http.post<string>(baseUrl + '/add', data, { showLoading: true })
  if (res.code !== 10000) throw new Error(res.message || '新增运单失败')
  return res.data ?? ''
}

/**
 * 为运单生成合同。
 * j9 `POST /waybill/add-contract`
 * @param data 合同参数
 * @returns 合同主键
 */
export async function createWaybillContract(data: WaybillContractCreateDTO): Promise<number> {
  const http = useHttp()
  const res = await http.post<number>(baseUrl + '/add-contract', data, { showLoading: true })
  if (res.code !== 10000 || res.data == null) throw new Error(res.message || '生成合同失败')
  return Number(res.data)
}

/**
 * 修改运单路线。
 * j9 `PUT /waybill/modify-route`
 * @param data 路线名称、距离与按顺序排列的地点
 * @returns 修改后的路线信息
 */
export async function modifyWaybillRoute(data: ModifyRouteDTO): Promise<ModifyRouteVO> {
  const http = useHttp()
  const res = await http.put<ModifyRouteVO>(baseUrl + '/modify-route', data, {
    showLoading: true
  })
  if (res.code !== 10000 || !res.data) throw new Error(res.message || '修改路线失败')
  return res.data
}

/**
 * 上传运单回单。
 * j9 `POST /waybill/upload-receipt`
 * @param data 运单主键与回单附件地址
 * @returns 运单主键与回单附件地址
 */
export async function uploadWaybillReceipt(data: UploadReceiptDTO): Promise<UploadReceiptVO> {
  const http = useHttp()
  const res = await http.post<UploadReceiptVO>(baseUrl + '/upload-receipt', data, {
    showLoading: true
  })
  if (res.code !== 10000 || !res.data) throw new Error(res.message || '上传回单失败')
  return res.data
}

/**
 * 获取运单路线信息（距离与路线地点列表）。
 * j9 `GET /waybill/path/info`
 * @param waybillId 运单主键
 * @returns 运单路线信息
 */
export async function getWaybillPathInfo(waybillId: string | number): Promise<WaybillPathInfoVO> {
  const http = useHttp()
  const res = await http.get<WaybillPathInfoVO>(baseUrl + '/path/info', { waybillId })
  if (res.code !== 10000 || !res.data) throw new Error(res.message || '运单路线加载失败')
  return res.data
}

/**
 * 获取运单费用详情（应付 / 应收明细）。
 * j9 `GET /waybill/cost/detail/{waybillId}`
 * @param waybillId 运单主键
 * @returns 运单费用详情
 */
export async function getWaybillCostDetail(
  waybillId: string | number
): Promise<WaybillFeeDetailVO> {
  const http = useHttp()
  const res = await http.get<WaybillFeeDetailVO>(`${baseUrl}/cost/detail/${waybillId}`)
  if (res.code !== 10000 || !res.data) throw new Error(res.message || '运单费用加载失败')
  return res.data
}

/**
 * 修改运单费用（应付 / 应收明细金额与备注）。
 * j9 `PUT /waybill/modify-cost`
 * @param data 运单费用参数
 * @returns 后端提示信息
 */
export async function modifyWaybillCost(data: WaybillCostDTO): Promise<string> {
  const http = useHttp()
  const res = await http.put<string>(baseUrl + '/modify-cost', data, { showLoading: true })
  if (res.code !== 10000) throw new Error(res.message || '修改费用失败')
  return res.data ?? ''
}

/**
 * 按列表筛选条件统计运单费用。
 * j9 `POST /waybill/count-fee-statistics`
 * @param query 与运单列表一致的筛选条件
 * @returns 应收、应付、工资、在途费用与利润合计
 */
export async function countWaybillFeeStatistics(
  query: WaybillQuery
): Promise<WaybillFeeStatisticsVO> {
  const http = useHttp()
  const res = await http.post<WaybillFeeStatisticsVO>(
    baseUrl + '/count-fee-statistics',
    toWaybillPageQuery(query),
    { showLoading: true }
  )
  if (res.code !== 10000 || !res.data) throw new Error(res.message || '运单费用统计失败')
  return res.data
}

/**
 * 提交油卡充值申请。
 * j9 `POST /waybill/add-oil-card-settlement`
 * @param data 运单主键、油卡副卡与备注
 * @returns 后端提示信息
 */
export async function addOilCardSettlement(data: WaybillOilCardSettleDTO): Promise<string> {
  const http = useHttp()
  const res = await http.post<string>(baseUrl + '/add-oil-card-settlement', data, {
    showLoading: true
  })
  if (res.code !== 10000) throw new Error(res.message || '油卡充值申请失败')
  return res.data ?? ''
}

/**
 * 提交应付结算（现金费用结算）。
 * j9 `POST /waybill/add-cash-settlement`
 * @param data 运单主键、收款银行卡与备注
 * @returns 后端提示信息
 */
export async function addCashSettlement(data: WaybillCashSettleDTO): Promise<string> {
  const http = useHttp()
  const res = await http.post<string>(baseUrl + '/add-cash-settlement', data, {
    showLoading: true
  })
  if (res.code !== 10000) throw new Error(res.message || '现金费用结算失败')
  return res.data ?? ''
}

/**
 * 新增运单异常。
 * j9 `POST /waybill/exception/add`
 * @param data 运单主键、异常类型与描述
 * @returns 异常记录主键
 */
export async function addWaybillException(data: WaybillExceptionAddDTO): Promise<number> {
  const http = useHttp()
  const res = await http.post<number>(baseUrl + '/exception/add', data, { showLoading: true })
  if (res.code !== 10000 || res.data == null) throw new Error(res.message || '新增运单异常失败')
  return Number(res.data)
}

/**
 * 获取指定运单的异常列表。
 * j9 `GET /waybill/exception/query-list`
 * @param waybillId 运单主键
 * @returns 运单异常记录
 */
export async function listWaybillExceptions(
  waybillId: string | number
): Promise<WaybillExceptionVO[]> {
  const http = useHttp()
  const res = await http.get<WaybillExceptionVO[]>(baseUrl + '/exception/query-list', {
    waybillId
  })
  if (res.code !== 10000) throw new Error(res.message || '运单异常列表加载失败')
  return res.data ?? []
}

/**
 * 兼容数组和分页结构，统一返回装卸货记录数组。
 * @param data 后端响应数据
 * @returns 装卸货记录
 */
export function normalizeVoucherList(data: unknown): WaybillVoucherVO[] {
  if (Array.isArray(data)) return data as WaybillVoucherVO[]
  if (!data || typeof data !== 'object') return []
  const page = data as { rows?: unknown; records?: unknown; list?: unknown }
  const rows = page.rows ?? page.records ?? page.list
  return Array.isArray(rows) ? (rows as WaybillVoucherVO[]) : []
}

/**
 * 导出当前筛选条件下的运单。
 * 接口地址沿用运单模块的 `/waybill/export` 约定，如后端路径不同只需改此处。
 * @param params 与列表一致的筛选条件
 * @returns 导出文件
 */
export async function exportWaybills(
  params: WaybillExportParams = {}
): Promise<{ blob: Blob; filename?: string }> {
  if (!params.createTimeStart || !params.createTimeEnd) {
    throw new Error('请选择创建日期后再导出')
  }
  const start = Date.parse(`${params.createTimeStart}T00:00:00`)
  const end = Date.parse(`${params.createTimeEnd}T00:00:00`)
  if (!Number.isFinite(start) || !Number.isFinite(end) || end < start) {
    throw new Error('创建日期范围无效')
  }
  if ((end - start) / 86_400_000 > 100) {
    throw new Error('导出创建日期范围不能超过100天')
  }
  if (MOCK_BUSINESS_ENABLED) {
    const { rows = [] } = await listWaybills({
      ...params,
      pageIndex: 1,
      pageSize: Number.MAX_SAFE_INTEGER
    })
    const { utils, write } = await import('xlsx')
    const workbook = utils.book_new()
    const sheet = utils.json_to_sheet(
      rows.map((row) => ({
        运单号: row.waybillNumber,
        订单号: row.orderNo,
        货主: row.shipperName,
        司机: row.driverName,
        车辆: row.vehicleNumber,
        装货地点: row.placingLocation,
        卸货地点: row.unloadingLocation,
        创建时间: row.createTime
      }))
    )
    utils.book_append_sheet(workbook, sheet, '运单')
    const content: ArrayBuffer = write(workbook, { bookType: 'xlsx', type: 'array' })
    return {
      blob: new Blob([content], {
        type: 'application/vnd.openxmlformats-officedocument.spreadsheetml.sheet'
      }),
      filename: '运单列表.xlsx'
    }
  }
  const http = useHttp()
  // j9 `WaybillExportQuery` 只接收下列字段：创建时间为必填，不含运输/付款状态条件。
  const exportQuery = {
    enterpriseId: params.enterpriseId,
    keywords: params.keywords,
    waybillNumbers: params.waybillNumbers,
    shipperId: params.shipperId,
    vehicleIdList: params.vehicleIdList,
    driverIdList: params.driverIdList,
    managerIdList: params.managerIdList,
    scheduleIdList: params.scheduleIdList,
    customerIdList: params.customerIdList,
    vehicleBusinessMode: params.vehicleBusinessMode,
    exceptionTypeList: params.exceptionTypeList,
    createTimeStart: params.createTimeStart,
    createTimeEnd: params.createTimeEnd,
    hideCancelFlag: params.hideCancelFlag
  }
  const response = await http.getFile(baseUrl + '/export', exportQuery, {
    responseType: 'blob',
    showLoading: true,
    // ID 列表按 a=1&a=2 序列化，Spring 才能绑定为 List
    paramsSerializer: { indexes: null }
  })
  const blob = response?.data instanceof Blob ? response.data : undefined
  if (!blob) throw new Error('导出接口未返回有效文件')
  // 后端异常时可能仍以 200 + application/json 返回错误信息
  if (blob.type.includes('application/json')) {
    throw new Error((await readBlobMessage(blob)) || '导出失败')
  }
  return {
    blob,
    filename: filenameFromDisposition(response?.headers?.['content-disposition'])
  }
}

/**
 * 读取 Blob 中的后端错误提示。
 * @param blob 响应体
 * @returns 错误提示
 */
async function readBlobMessage(blob: Blob): Promise<string | undefined> {
  try {
    const data = JSON.parse(await blob.text())
    return data?.message || data?.msg
  } catch {
    return undefined
  }
}

/**
 * 从 Content-Disposition 响应头解析文件名。
 * @param value 响应头值
 * @returns 文件名
 */
export function filenameFromDisposition(value?: string): string | undefined {
  if (!value) return undefined
  const encoded = /filename\*=UTF-8''([^;]+)/i.exec(value)
  if (encoded?.[1]) {
    const filename = encoded[1].trim().replace(/^"|"$/g, '')
    try {
      return decodeURIComponent(filename)
    } catch {
      return filename
    }
  }
  const plain = /filename="?([^";]+)"?/i.exec(value)
  return plain?.[1]?.trim() || undefined
}
