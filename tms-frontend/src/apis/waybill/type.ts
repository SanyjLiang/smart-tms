import type { PageDTO, PageQuery } from '../type'

/** 运单状态：待接单、运输中、运输完成、作废 */
export const WAYBILL_STATUS = {
  /** 待接单 */
  WAIT_RECEIVE: 10,
  /** 运输中 */
  TRANSPORTING: 20,
  /** 运输完成 */
  COMPLETED: 30,
  /** 作废 */
  CANCELLED: 50
} as const

/** 运单状态值 */
export type WaybillStatus = (typeof WAYBILL_STATUS)[keyof typeof WAYBILL_STATUS]

/** 审批状态：待审核、审核中、审核通过、审核驳回、已抄送、审核撤销 */
export const FLOW_AUDIT_STATUS = {
  /** 待审核 */
  WAITING: 1,
  /** 审核中 */
  PROCESSING: 2,
  /** 审核通过 */
  PASSED: 3,
  /** 审核驳回 */
  REJECTED: 4,
  /** 已抄送 */
  COPIED: 5,
  /** 审核撤销 */
  CANCELLED: 9
} as const

/** 审批状态值 */
export type FlowAuditStatus = (typeof FLOW_AUDIT_STATUS)[keyof typeof FLOW_AUDIT_STATUS]

/** 费用/付款状态：未申请、未支付、已支付、支付失败、作废 */
export const PAY_STATUS = {
  /** 未申请 */
  NOT_APPLIED: 0,
  /** 未支付 */
  UNPAID: 10,
  /** 已支付 */
  PAID: 20,
  /** 支付失败 */
  PAYMENT_FAILED: 25,
  /** 已作废 */
  CANCELLED: 50
} as const

/** 费用/付款状态值 */
export type PayStatus = (typeof PAY_STATUS)[keyof typeof PAY_STATUS]

/** 装卸货凭证类型：1 装货，2 卸货 */
export const LOAD_UNLOAD_TYPE = {
  /** 装货 */
  LOADING: 1,
  /** 卸货 */
  UNLOADING: 2,
  PACKING: 101,
  UNPACKING: 102
} as const

/** 装卸货凭证类型值 */
export type LoadUnloadType = (typeof LOAD_UNLOAD_TYPE)[keyof typeof LOAD_UNLOAD_TYPE]

/**
 * 运单列表项（WaybillVO）
 */
export interface WaybillVO {
  /** 运单主键 */
  waybillId: string | number
  /** 运单号 */
  waybillNumber: string
  /** 业务日期 */
  businessDate?: string
  /** 运单状态 */
  waybillStatus?: WaybillStatus
  /** 后端返回的运单状态文案 */
  waybillStatusName?: string
  /** 审批状态 */
  auditStatus?: FlowAuditStatus
  /** 订单类型 */
  orderType?: number
  /** 订单 ID */
  orderId?: string | number
  /** 订单号 */
  orderNo?: string
  /** 业务类型编码 */
  businessTypeCode?: number
  /** 货主 ID */
  shipperId?: string | number
  /** 货主名称 */
  shipperName?: string
  /** 货主简称 */
  shortName?: string
  /** 企业 ID */
  enterpriseId?: string | number
  /** 企业名称 */
  enterpriseName?: string
  /** 箱号 */
  containerNumber?: string
  /** 铅封号 */
  leadSealNumber?: string
  /** 柜型 ID */
  cabinetId?: string | number
  /** 柜型名称 */
  cabinetName?: string
  /** 运输方式 */
  transportMode?: number
  /** 结算方式 */
  settleMode?: number
  /** 结算类型：10-司机，20-车队 */
  settleType?: number
  /** 结算类型说明 */
  settleTypeDesc?: string
  /** 运输路线名称 */
  routeName?: string
  /** 车队 ID */
  fleetId?: string | number
  /** 车队名称 */
  fleetName?: string
  /** 司机 ID */
  driverId?: string | number
  /** 司机姓名 */
  driverName?: string
  /** 司机电话 */
  driverTelephone?: string
  /** 车辆 ID */
  vehicleId?: string | number
  /** 车牌号 */
  vehicleNumber?: string
  /** 装货地点 */
  placingLocation?: string
  /** 装箱地点 */
  containerLoadingAddress?: string
  /** 装货地点（后端原始字段） */
  loadingAddress?: string
  /** 卸货地点 */
  unloadingLocation?: string
  /** 卸货地点（后端原始字段） */
  unloadingAddress?: string
  /** 还箱地点 */
  containerReturnAddress?: string
  /** 提箱地点 */
  containerLocation?: string
  /** 还箱地点（前端列表字段名） */
  returnContainerLocation?: string
  /** 装货地址兼容字段 */
  loadAddress?: string
  /** 卸货地址兼容字段 */
  unloadAddress?: string
  /** 装货时间 */
  loadTime?: string
  /** 卸货时间 */
  unloadTime?: string
  /** 应收金额 */
  receiveAmount?: number
  /** 应付现金 */
  payableCashAmount?: number
  /** 应付油卡 */
  payableOilCardAmount?: number
  /** 应付金额 */
  payableAmount?: number
  /** 实付金额 */
  paidAmount?: number
  /** 税点 */
  taxPoint?: number
  /** 税金 */
  taxAmount?: number
  /** 司机工资 */
  salaryAmount?: number
  /** 在途费用 */
  inTransitExpense?: number
  /** 在途费用（前端列表字段名） */
  carCostAmount?: number
  /** 利润 */
  profitAmount?: number
  /** 装货磅重 */
  loadPoundListQuantity?: number
  /** 装货磅重（前端列表字段名） */
  loadingPoundListQuantity?: number
  /** 卸货磅重 */
  unloadPoundListQuantity?: number
  /** 卸货磅重（前端列表字段名） */
  unloadingPoundListQuantity?: number
  /** 费用/付款状态 */
  payStatus?: PayStatus
  /** 是否已提交应付结算 */
  submitPayFlag?: boolean
  /** 是否已提交应收结算 */
  submitReceiveFlag?: boolean
  /** 是否已确认收款 */
  confirmReceiveFlag?: boolean
  /** 是否分段运输 */
  splitTransportFlag?: boolean
  /** 调度 ID */
  scheduleId?: string | number
  /** 调度姓名 */
  dispatcherName?: string
  /** 调度姓名（前端列表字段名） */
  scheduleName?: string
  /** 销售 ID */
  managerId?: string | number
  /** 销售姓名 */
  salespersonName?: string
  /** 销售姓名（前端列表字段名） */
  orderManagerName?: string
  /** 客服 ID */
  customerId?: string | number
  /** 客服姓名 */
  customerServiceName?: string
  /** 创建人角色 ID */
  createUserRoleId?: string | number
  /** 创建人 */
  creatorName?: string
  /** 创建人（前端列表字段名） */
  createUserName?: string
  /** 订单创建人 */
  orderCreateUserName?: string
  /** 备注 */
  remark?: string
  /** 创建时间 */
  createTime?: string
  /** 更新时间 */
  updateTime?: string
  /** 回单附件 */
  receiptAttachment?: WaybillAttachments
}

/**
 * 运单列表查询参数
 */
export interface WaybillQuery extends PageQuery {
  /** 关键词，匹配运单号、创建人、订单号、箱号或铅封号 */
  keywords?: string
  /** 运单号，多个使用英文逗号分隔 */
  waybillNumbers?: string
  /** 运单号 */
  waybillNumber?: string
  /** 订单号 */
  orderNo?: string
  /** 货主订单号 */
  shipperOrderNumber?: string
  /** 箱号 */
  containerNumber?: string
  /** 铅封号 */
  leadSealNumber?: string
  /** 货主 ID */
  shipperId?: number
  /** 货主名称（仅本地 Mock 使用，真实接口按 shipperId 筛选） */
  shipperName?: string
  /** 车队 ID */
  fleetId?: number
  /** 柜型 ID */
  cabinetId?: number
  /** 车牌号（仅本地 Mock 使用，真实接口按 vehicleIdList 筛选） */
  vehicleNumber?: string
  /** 司机姓名（仅本地 Mock 使用，真实接口按 driverIdList 筛选） */
  driverName?: string
  /** 销售姓名（仅本地 Mock 使用） */
  salespersonName?: string
  /** 调度姓名（仅本地 Mock 使用） */
  dispatcherName?: string
  /** 客服姓名（仅本地 Mock 使用） */
  customerServiceName?: string
  /** 车辆 ID 列表 */
  vehicleIdList?: Array<string | number>
  /** 司机 ID 列表 */
  driverIdList?: Array<string | number>
  /** 销售人员 ID 列表 */
  managerIdList?: Array<string | number>
  /** 调度人员 ID 列表 */
  scheduleIdList?: Array<string | number>
  /** 客服人员 ID 列表 */
  customerIdList?: Array<string | number>
  /** 企业 ID 列表 */
  enterpriseIdList?: Array<string | number>
  /** 运单状态 */
  waybillStatus?: WaybillStatus
  /** 运单状态列表 */
  waybillStatusList?: WaybillStatus[]
  /** 费用/付款状态 */
  payStatus?: PayStatus
  /** 审核状态 */
  auditStatus?: FlowAuditStatus
  /** 是否隐藏作废运单 */
  hideCancelFlag?: boolean
  /** 异常类型编码列表 */
  exceptionTypeList?: number[]
  /** 车辆经营方式编码列表 */
  vehicleBusinessMode?: number[]
  /** 订单类型 */
  orderType?: number
  /** 结算类型 */
  settleType?: number
  /** 结算方式 */
  settleMode?: number
  /** 运输方式 */
  transportMode?: number
  /** 是否提交过收款 */
  submitReceiveFlag?: boolean
  /** 是否分段运输 */
  splitTransportFlag?: boolean
  /** 创建人角色 ID */
  createUserRoleId?: number
  /** 创建时间开始日期 */
  createTimeStart?: string
  /** 创建时间结束日期 */
  createTimeEnd?: string
  /** 业务日期开始 */
  businessStartDate?: string
  /** 业务日期结束 */
  businessEndDate?: string
  /** 提箱地点 */
  containerLocation?: string
  /** 装货地点 */
  placingLocation?: string
  /** 卸货地点 */
  unloadingLocation?: string
  /** 还箱地点 */
  returnContainerLocation?: string
}

/**
 * 运单导出参数，对应当后端 WaybillExportQuery。
 */
export interface WaybillExportParams {
  /** 企业 ID */
  enterpriseId?: number
  /** 关键词，匹配运单号、创建人、订单号、箱号、铅封号 */
  keywords?: string
  /** 运单号，多个使用英文逗号分隔 */
  waybillNumbers?: string
  /** 货主 ID */
  shipperId?: number
  /** 车辆 ID 列表 */
  vehicleIdList?: Array<string | number>
  /** 司机 ID 列表 */
  driverIdList?: Array<string | number>
  /** 销售人员 ID 列表 */
  managerIdList?: Array<string | number>
  /** 调度人员 ID 列表 */
  scheduleIdList?: Array<string | number>
  /** 客服人员 ID 列表 */
  customerIdList?: Array<string | number>
  /** 车辆经营方式编码列表 */
  vehicleBusinessMode?: number[]
  /** 异常类型编码列表 */
  exceptionTypeList?: number[]
  /** 是否隐藏作废单据 */
  hideCancelFlag?: boolean
  /** 创建时间开始日期（后端必填） */
  createTimeStart?: string
  /** 创建时间结束日期（后端必填） */
  createTimeEnd?: string
  /** 运单状态（列表页沿用，导出接口不接收） */
  waybillStatus?: WaybillStatus
  /** 费用/付款状态（列表页沿用，导出接口不接收） */
  payStatus?: PayStatus
  /** 业务日期开始（列表页沿用，导出接口不接收） */
  businessStartDate?: string
  /** 业务日期结束（列表页沿用，导出接口不接收） */
  businessEndDate?: string
}

/**
 * 后端分页响应兼容结构
 */
export interface WaybillPageResult {
  /** 当前页码 */
  pageNum?: number
  /** 当前页码兼容字段 */
  pageIndex?: number
  /** 每页条数 */
  pageSize?: number
  /** 总条数 */
  total?: number
  /** 当前页数据 */
  rows?: WaybillVO[]
  /** 当前页数据兼容字段 */
  records?: WaybillVO[]
  /** 当前页数据兼容字段 */
  list?: WaybillVO[]
}

/** 运单分页数据类型 */
export type WaybillPageDTO = PageDTO<WaybillVO>

/**
 * 运单详情（query-detail 返回结构）
 */
export interface WaybillPathVO {
  waybillPathId?: string | number
  /** 运单主键（后端原始字段类型为字符串） */
  waybillId?: string | number
  type: number
  province?: string
  provinceName?: string
  city?: string
  cityName?: string
  district?: string
  districtName?: string
  address?: string
  contactName?: string
  contactPhone?: string
  /** 经度，最多 6 位小数 */
  longitude?: number
  /** 纬度，最多 6 位小数 */
  latitude?: number
  createTime?: string
  updateTime?: string
}

export interface WaybillGoodsVO {
  goodsTypeName?: string
  goodsName?: string
  goodsUnit?: number | string
  goodsQuantity?: number
  remark?: string
}

export interface WaybillCostVO {
  costName?: string
  costType?: string
  costAmount?: number
  remark?: string
}

export interface WaybillFile {
  fileKey?: string
  fileId?: string | number
  fileName?: string
  fileUrl?: string
  url?: string
}

export type WaybillAttachments = string | (string | WaybillFile)[]

export interface WaybillDetailVO extends WaybillVO {
  routeName?: string
  deliverGoodsTime?: string
  receiveGoodsTime?: string
  pathList?: WaybillPathVO[]
  goodsList?: WaybillGoodsVO[]
  costList?: WaybillCostVO[]
  receiveCostList?: WaybillCostVO[]
  loadPoundListAttachment?: WaybillAttachments
  unloadPoundListAttachment?: WaybillAttachments
  /** 运单装卸货凭证 */
  vouchers?: WaybillVoucherVO[]
  /** 装货凭证 */
  loadingVoucher?: WaybillVoucherVO
  /** 卸货凭证 */
  unloadingVoucher?: WaybillVoucherVO
  /** 承运司机列表等扩展字段 */
  [key: string]: any
}

/**
 * 装卸货凭证（query-load-unload / query-load-unload-record-list 返回结构）
 */
export interface WaybillVoucherVO {
  /** 凭证主键 */
  voucherId?: string | number
  /** 凭证主键（后端原始字段名） */
  waybillVoucherId?: string | number
  /** 运单主键 */
  waybillId?: string | number
  /** 凭证类型，1 装货，2 卸货 */
  type?: LoadUnloadType
  /** 操作时间 */
  operateTime?: string
  /** 操作地点 */
  location?: string
  /** 经度 */
  longitude?: string | number
  /** 纬度 */
  latitude?: string | number
  /** 接口可返回访问地址、文件 Key 或附件对象 */
  attachment?: WaybillAttachments
  sceneAttachment?: WaybillAttachments
  poundListAttachment?: WaybillAttachments
  adcode?: string
  /** 磅单重量 */
  poundListQuantity?: string | number
  /** 创建人姓名 */
  createUserName?: string
  /** 创建时间 */
  createTime?: string
  [key: string]: any
}

/**
 * 新增/修改装货、卸货凭证参数
 */
export interface WaybillVoucherDTO {
  /** 运单主键 */
  waybillId: string | number
  /** 凭证类型，1 装货，2 卸货 */
  type: LoadUnloadType
  /** 附件地址 / 文件 Key */
  attachment?: string
  sceneAttachment?: string
  poundListAttachment?: string
  /** 磅单重量 */
  poundListQuantity?: number
  /** 上传时间，格式 YYYY-MM-DD HH:mm:ss */
  createTime?: string
  /** 操作地点 */
  location?: string
  /** 经度 */
  longitude?: number
  /** 纬度 */
  latitude?: number
  /** 地区编码 */
  adcode?: string
}

/**
 * 修改装卸货凭证参数（j9 `PUT /waybill/voucher/modify`）
 */
export interface WaybillVoucherModifyDTO extends Omit<WaybillVoucherDTO, 'waybillId' | 'type'> {
  /** 凭证主键 */
  waybillVoucherId: string | number
  /** 仅本地 Mock 用于定位运单，不会提交给后端 */
  waybillId?: string | number
}

/**
 * 修改箱号/铅封号参数（j9 `PUT /waybill/modify-lead-seal-container`）
 */
export interface WaybillLeadSealDTO {
  /** 运单主键 */
  waybillId: string | number
  /** 箱号（集装箱号），必填，可传空字符串 */
  containerNumber: string
  /** 铅封号，最长 1000 字符 */
  leadSealNumber: string
}

/** 运输方式：10 长途，20 短驳内部，30 短驳外部 */
export const TRANSPORT_MODE = {
  /** 长途 */
  LONG_DISTANCE: 10,
  /** 短驳内部 */
  SHORT_INTERNAL: 20,
  /** 短驳外部 */
  SHORT_EXTERNAL: 30
} as const

/** 运输方式值 */
export type TransportMode = (typeof TRANSPORT_MODE)[keyof typeof TRANSPORT_MODE]

/** 结算方式：10 到付，20 月结 */
export const SETTLE_MODE = {
  /** 到付 */
  ARRIVAL_PAY: 10,
  /** 月结 */
  MONTHLY: 20
} as const

/** 结算方式值 */
export type SettleMode = (typeof SETTLE_MODE)[keyof typeof SETTLE_MODE]

/** 结算类型：10 司机，20 车队 */
export const SETTLE_TYPE = {
  /** 司机 */
  DRIVER: 10,
  /** 车队 */
  FLEET: 20
} as const

/** 结算类型值 */
export type SettleType = (typeof SETTLE_TYPE)[keyof typeof SETTLE_TYPE]

/** 运单异常类型：10 装货地点位置异常，20 卸货地点位置异常 */
export const WAYBILL_EXCEPTION_TYPE = {
  /** 装货地点位置异常 */
  LOADING_LOCATION: 10,
  /** 卸货地点位置异常 */
  UNLOADING_LOCATION: 20
} as const

/** 运单异常类型值 */
export type WaybillExceptionType =
  (typeof WAYBILL_EXCEPTION_TYPE)[keyof typeof WAYBILL_EXCEPTION_TYPE]

/** 修改运单参数（j9 `PUT /waybill/update`） */
export interface WaybillUpdateDTO {
  /** 运单主键 */
  waybillId: string | number
  /** 结算方式：10-到付，20-月结 */
  settleMode: SettleMode
  /** 结算类型：10-司机，20-车队 */
  settleType?: SettleType
  /** 运输方式：10-长途，20-短驳内部，30-短驳外部 */
  transportMode: TransportMode
  /** 车队 ID，结算类型为车队时传 */
  fleetId?: string | number
  /** 司机 ID */
  driverId: string | number
  /** 车辆 ID */
  vehicleId: string | number
  /** 业务日期（账单月份），格式 YYYY-MM-DD */
  businessDate: string
  /** 装货时间 */
  loadTime: string
  /** 卸货时间 */
  unloadTime: string
  /** 备注 */
  remark?: string
}

/** 修改运单审核状态参数（j9 `PUT /waybill/audit/update`） */
export interface WaybillAuditUpdateDTO {
  /** 运单主键 */
  waybillId: string | number
  /** 审核状态：1-待审核，2-审核中，3-审核通过，4-审核驳回，5-已抄送，9-审核撤销 */
  auditStatus: FlowAuditStatus
}

/** 完成运输响应（j9 `PUT /waybill/finish-transport`） */
export interface FinishTransportVO {
  /** 运单主键 */
  waybillId: string | number
  /** 运单状态，30 表示运输完成 */
  waybillStatus: number
  /** 完成时间 */
  completeTime: string
}

/** 分配货物项（j9 `WaybillAddDTO.goodsFormList`） */
export interface WaybillGoodsDTO {
  /** 订单货物项 ID */
  orderGoodsId: string | number
  /** 本单货物量 */
  goodsQuantity: number
  /** 备注 */
  remark?: string
}

/** 分段运输地址（j9 `WaybillAddDTO.splitTransportForm`） */
export interface WaybillSplitTransportDTO {
  /** 省份编码 */
  province?: string
  /** 省份名称 */
  provinceName?: string
  /** 城市编码 */
  city?: string
  /** 城市名称 */
  cityName?: string
  /** 区县编码 */
  district?: string
  /** 区县名称 */
  districtName?: string
  /** 详细地址 */
  address?: string
}

/** 新增运单参数（j9 `POST /waybill/add`） */
export interface WaybillAddDTO {
  /** 订单 ID */
  orderId: string | number
  /** 收款金额 */
  receiveAmount: number
  /** 现金运费 */
  cashAmount: number
  /** 油卡费用 */
  oilCardAmount: number
  /** 分配货物列表 */
  goodsFormList: WaybillGoodsDTO[]
  /** 分段运输地址 */
  splitTransportForm?: WaybillSplitTransportDTO
  /** 运输方式：10-长途，20-短驳内部，30-短驳外部 */
  transportMode: TransportMode
  /** 业务日期（账单月份），格式 YYYY-MM-DD */
  businessDate: string
  /** 装货时间 */
  loadTime: string
  /** 卸货时间 */
  unloadTime: string
  /** 结算方式：10-到付，20-月结 */
  settleMode: SettleMode
  /** 司机 ID */
  driverId: string | number
  /** 车辆 ID */
  vehicleId: string | number
  /** 车队 ID，结算类型为车队时传 */
  fleetId?: string | number
  /** 备注 */
  remark?: string
}

/** 生成合同参数（j9 `POST /waybill/add-contract`） */
export interface WaybillContractCreateDTO {
  /** 运单主键 */
  waybillId: string | number
  /** 合同形式：1-线上签约，2-线下签约 */
  signType: 1 | 2
  /** 合同名称，最长 200 字符 */
  contractName: string
  /** 合同类型 ID */
  contractType: number
  /** 合同模板 ID */
  templateId: string | number
  /** 合同有效期 */
  expirationDate: string
  /** 备注 */
  remark?: string
  /** 线下合同附件；线上合同不传 */
  contractFile?: string
}

/** 路线地点提交参数（j9 `WaybillPathDTO`） */
export interface WaybillPathDTO {
  /** 路线地点类型：1-提箱，2-装货，3-卸货，4-还箱 */
  type: 1 | 2 | 3 | 4
  /** 省份编码 */
  province: string
  /** 省份名称 */
  provinceName: string
  /** 城市编码 */
  city: string
  /** 城市名称 */
  cityName: string
  /** 区县编码 */
  district?: string
  /** 区县名称 */
  districtName?: string
  /** 详细地址，最长 255 字符 */
  address?: string
  /** 联系人 */
  contactName?: string
  /** 联系电话 */
  contactPhone?: string
  /** 经度，范围 -180 至 180，最多 6 位小数 */
  longitude?: number
  /** 纬度，范围 -90 至 90，最多 6 位小数 */
  latitude?: number
}

/** 修改路线参数（j9 `PUT /waybill/modify-route`） */
export interface ModifyRouteDTO {
  /** 运单主键 */
  waybillId: string | number
  /** 路线名称，最长 200 字符 */
  routeName: string
  /** 运输距离，单位公里，整数 */
  distance: number
  /** 按运输顺序提交的路线地点 */
  pathList: WaybillPathDTO[]
}

/** 修改路线响应（j9 `ModifyRouteVO`） */
export interface ModifyRouteVO {
  /** 运单主键 */
  waybillId: string | number
  /** 路线名称 */
  routeName: string
  /** 运输距离，单位公里 */
  distance: number
  /** 按运输顺序排列的路线地点 */
  pathList: WaybillPathVO[]
}

/** 上传回单参数（j9 `POST /waybill/upload-receipt`） */
export interface UploadReceiptDTO {
  /** 运单主键 */
  waybillId: string | number
  /** 公共文件上传接口返回的回单附件地址 */
  receiptAttachment: string
}

/** 上传回单响应（j9 `UploadReceiptVO`） */
export interface UploadReceiptVO {
  /** 运单主键 */
  waybillId: string | number
  /** 回单附件地址 */
  receiptAttachment: string
}

/** 运单路线信息（j9 `GET /waybill/path/info`） */
export interface WaybillPathInfoVO {
  /** 运单主键 */
  waybillId?: string | number
  /** 运输距离（公里） */
  distance?: number
  /** 路线地点列表 */
  pathList?: WaybillPathVO[]
}

/** 应付费用明细修改项（j9 `WaybillCostItemDTO`） */
export interface WaybillCostItemDTO {
  /** 运单费用项 ID */
  waybillCostId: string | number
  /** 费用金额，不能小于 0 */
  costAmount: number
  /** 备注，最长 1000 字符 */
  remark?: string
}

/** 应收费用明细修改项（j9 `WaybillReceiveCostItemDTO`） */
export interface WaybillReceiveCostItemDTO {
  /** 运单应收费用项 ID */
  waybillReceiveCostId: string | number
  /** 费用金额，不能小于 0 */
  costAmount: number
  /** 备注，最长 1000 字符 */
  remark?: string
}

/** 修改运单费用参数（j9 `PUT /waybill/modify-cost`） */
export interface WaybillCostDTO {
  /** 运单主键 */
  waybillId: string | number
  /** 应付费用明细列表 */
  costItemList: WaybillCostItemDTO[]
  /** 应收费用明细列表 */
  receiveCostItemList: WaybillReceiveCostItemDTO[]
}

/** 运单费用统计（j9 `POST /waybill/count-fee-statistics`） */
export interface WaybillFeeStatisticsVO {
  /** 应收金额 */
  receiveAmount?: number
  /** 司机工资 */
  salaryAmount?: number
  /** 在途费用合计 */
  carCostAmount?: number
  /** 应付金额 */
  payableAmount?: number
  /** 利润总额 */
  profitAmount?: number
}

/** 油卡充值申请参数（j9 `POST /waybill/add-oil-card-settlement`） */
export interface WaybillOilCardSettleDTO {
  /** 运单主键 */
  waybillId: string | number
  /** 油卡副卡 ID */
  oilCardId: string | number
  /** 申请备注，最长 2000 字符 */
  remark?: string
}

/** 现金费用结算参数（j9 `POST /waybill/add-cash-settlement`） */
export interface WaybillCashSettleDTO {
  /** 运单主键 */
  waybillId: string | number
  /** 收款银行卡 ID */
  bankId: string | number
  /** 申请备注，最长 2000 字符 */
  remark?: string
}

/** 费用凭证附件（j9 `WaybillAttachmentVO`） */
export interface WaybillAttachmentVO {
  /** 附件名称 */
  fileName?: string
  /** 附件访问地址 */
  fileUrl?: string
}

/** 应付费用明细（j9 `WaybillPayableCostVO`） */
export interface WaybillPayableCostVO {
  /** 运单应付费用明细 ID */
  waybillCostId?: string | number
  /** 费用项 ID */
  costItemId?: string | number
  /** 费用类型 */
  costItemType?: number
  /** 费用项分类 */
  costItemCategory?: number
  /** 费用名称 */
  costItemName?: string
  /** 应付金额 */
  costAmount?: number
  /** 已支付金额 */
  paidCostAmount?: number
  /** 备注 */
  remark?: string
  /** 货物类型 */
  goodsType?: string
  /** 货物名称 */
  goodsName?: string
  /** 货物单位（字典编码） */
  goodsUnit?: number
  /** 货物量 */
  goodsQuantity?: number
  /** 模块类型：1-现金申请 2-油卡充值 3-现金支出 4-油费支出 5-ETC 支出 6-尿素支出 */
  moduleType?: number
  /** 凭证附件 */
  attachment?: WaybillAttachmentVO[]
  /** 运单状态：10-待接单 20-运输中 30-运输完成 50-作废 */
  waybillStatus?: number
  /** 加油升数 */
  oilConsumption?: number
}

/** 应收费用明细（j9 `WaybillReceiveCostVO`） */
export interface WaybillReceiveCostVO {
  /** 运单应收费用明细 ID */
  waybillReceiveCostId?: string | number
  /** 费用项 ID */
  costItemId?: string | number
  /** 费用类型 */
  costItemType?: number
  /** 费用项分类 */
  costItemCategory?: number
  /** 费用名称 */
  costItemName?: string
  /** 应收金额 */
  costAmount?: number
  /** 备注 */
  remark?: string
  /** 货物类型 */
  goodsType?: string
  /** 货物名称 */
  goodsName?: string
  /** 货物单位（字典编码） */
  goodsUnit?: number
  /** 货物量 */
  goodsQuantity?: number
  /** 模块类型：1-现金申请 2-油卡充值 3-现金支出 4-油费支出 5-ETC 支出 6-尿素支出 */
  moduleType?: number
  /** 凭证附件 */
  attachment?: WaybillAttachmentVO[]
  /** 运单状态：10-待接单 20-运输中 30-运输完成 50-作废 */
  waybillStatus?: number
  /** 加油升数 */
  oilConsumption?: number
}

/** 运单费用详情（j9 `GET /waybill/cost/detail/{waybillId}`） */
export interface WaybillFeeDetailVO {
  /** 运单主键 */
  waybillId?: string | number
  /** 订单 ID */
  orderId?: string | number
  /** 运单号 */
  waybillNumber?: string
  /** 订单号 */
  orderNo?: string
  /** 货主名称 */
  shipperName?: string
  /** 创建人 */
  createUserName?: string
  /** 车队名称 */
  fleetName?: string
  /** 司机姓名 */
  driverName?: string
  /** 车辆号牌 */
  vehicleNumber?: string
  /** 箱号 */
  containerNumber?: string
  /** 铅封号 */
  leadSealNumber?: string
  /** 创建时间 */
  createTime?: string
  /** 备注 */
  remark?: string
  /** 订单类型编码 */
  orderType?: number
  /** 结算类型编码：10-司机，20-车队 */
  settleType?: SettleType
  /** 是否分段运输 */
  splitTransportFlag?: boolean
  /** 是否已提交应付结算 */
  submitPayFlag?: boolean
  /** 是否已提交应收核算 */
  submitReceiveFlag?: boolean
  /** 网络货运费率 */
  nftRate?: number
  /** 网络货运企业名称 */
  nftEnterpriseName?: string
  /** 应付费用明细 */
  costList?: WaybillPayableCostVO[]
  /** 应收费用明细 */
  receiveCostList?: WaybillReceiveCostVO[]
}

/** 新增运单异常参数（j9 `POST /waybill/exception/add`） */
export interface WaybillExceptionAddDTO {
  /** 运单主键 */
  waybillId: string | number
  /** 异常类型：10-装货地点位置异常，20-卸货地点位置异常 */
  exceptionType: WaybillExceptionType
  /** 异常描述，允许为空，最长 1000 字符 */
  exceptionMessage?: string
}

/** 运单异常记录（j9 `GET /waybill/exception/query-list`） */
export interface WaybillExceptionVO {
  /** 异常 ID */
  exceptionId?: string | number
  /** 运单主键 */
  waybillId?: string | number
  /** 异常类型：10-装货地点位置异常，20-卸货地点位置异常 */
  exceptionType?: WaybillExceptionType
  /** 异常类型名称 */
  exceptionTypeName?: string
  /** 异常描述 */
  exceptionMessage?: string
  /** 触发人名称 */
  createUserName?: string
  /** 触发时间 */
  createTime?: string
}
