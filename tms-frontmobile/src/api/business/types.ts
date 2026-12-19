/**
 * 移动端业务 DTO / 枚举 / 视图模型。
 *
 * 分三层，别混用：
 * 1. **后端 DTO**（本文件 `*DTO`）：逐字对齐 `c1.openapi.json`，字段名、大小写、
 *    snake_case、int64 类型都保持后端原样，只在这一层做「契约」。
 * 2. **视图模型**（`Waybill` / `WaybillDetail` / `WaybillVoucher` / `FlowTodo` …）：
 *    页面与组件只认这一层，id 一律 string、附件一律 FileVO[]、字段一律驼峰。
 * 3. **映射**：DTO → 视图模型只允许在 `./adapters.ts` 里做（评审结论：
 *    「要改名就做一层显式 DTO 映射，并且只读」）。
 */

/* ==========================================================================
 * 一、后端 DTO（c1.openapi.json / 移动端 44 接口）
 * ========================================================================== */

/**
 * 文件（`FileInfoDTO`，来自 `POST /file/upload` 的 `data`）。
 *
 * 注意：后端返回的访问地址字段叫 `url`，不是 `fileUrl`；入库用的是 `fileKey`。
 */
export interface FileInfoDTO {
  fileId: number | string
  fileName?: string
  fileSize?: number
  fileKey: string
  fileType?: string
  /** 文件访问地址（后端字段名就是 url） */
  url?: string
}

/** 运单列表行（`WaybillListDTO`，`GET /waybill/query-all` 的 `data.rows`） */
export interface WaybillListDTO {
  waybillId: number | string
  /** 运单号（形如 TYD202610220005，前端一律按 string 处理） */
  waybillNumber: string
  /** 货主简称 */
  shortName?: string
  vehicleNumber?: string
  /** 运单状态（10待接单 20运输中 30运输完成 50作废） */
  waybillStatus: number
  completeTime?: string
  remark?: string
  // ---- 以下为后端列表 DTO 待补齐字段（评审 P0/P1），mock 已按此形态提供 ----
  /** 接单时间 */
  acceptTime?: string
  /** 发车时间；为空表示已接单未发车（方案 B） */
  departTime?: string
  /** 后端下发的可执行动作；未下发时前端按状态 + 角色兜底 */
  allowedActions?: string[]
  driverId?: string
  driverName?: string
  driverTelephone?: string
  vehicleId?: string
  orderNo?: string
  leadSealNumber?: string
  containerNumber?: string
  fleetName?: string
  placingLocation?: string
  unloadingLocation?: string
  loadTime?: string
  unloadTime?: string
  createTime?: string
}

/** 货物（`GoodsInfoDTO`） */
export interface GoodsInfoDTO {
  goodsType?: string
  goodsName?: string
  goodsUnit?: number
  /** 货物量（后端用 string 传输） */
  goodsQuantity?: string
}

/** 线路（`PathInfoDTO`）：后端把装/卸地点拼成两条，用 handleType 区分 */
export interface PathInfoDTO {
  /** 操作类型（1装货 2卸货，与 DB handle_type 同义） */
  handleType?: number
  loadAddress?: string
  unloadAddress?: string
  contactName?: string
  /** 联系人电话（c5 契约 / t_waybill_path.contact_phone；后端补齐前为空） */
  contactPhone?: string
}

/** 装卸货记录（`GoodsHandleRecordDTO`，`GET /waybill/goodsrecord/query-all`） */
export interface GoodsHandleRecordDTO {
  waybillId?: number | string
  /** 装卸货类型（1装货 2卸货） */
  handleType?: number
  handleTime?: string
  /** 磅单重量（后端用 string 传输） */
  poundListQuantity?: string
  voucherNumber?: number
  sceneNumber?: number
  poundListNumber?: number
  /**
   * 装卸货记录 ID。
   *
   * 后端当前**没有下发**（评审 P0-3），`PUT /waybill/modify-load-unload` 却要它；
   * 这里按「若后端补上就该叫这个名字」预留，缺失时前端只读。
   */
  waybillVoucherId?: string
  /** 装卸货记录 ID（`GET /waybill/goodsrecord/query-one` 的 waybillPathId） */
  waybillPathId?: string
}

/** 装卸货记录详情（`GoodsHandleRecordDetailDTO`）：图片字段是单个 string，不是数组 */
export interface GoodsHandleRecordDetailDTO extends GoodsHandleRecordDTO {
  /** 凭证图片（后端单个字符串，可能是 fileKey 或逗号分隔的多张，见 adapters） */
  voucherAttachment?: string
  sceneAttachment?: string
  poundListAttachment?: string
}

/** 运单详情（`WaybillDTO`，`GET /waybill/query-one`） */
export interface WaybillDTO {
  waybillId?: number | string
  /** 运单号（文档声明 integer 是错的，评审 P1 已指出；前端按 string 兜底） */
  waybillNumber?: number | string
  waybillStatus?: number
  leadSealNumber?: string
  /** 订单号（后端字段名就是 order_No） */
  order_No?: string
  fleetName?: string
  driverName?: string
  vehicleNumber?: string
  /** 应付金额（后端用 string 传输） */
  payableAmount?: string
  remark?: string
  goodsInfoList?: GoodsInfoDTO[]
  pathInfoList?: PathInfoDTO[]
  goodsHandleRecordList?: GoodsHandleRecordDTO[]
  // ---- 待后端补齐（评审 P0/P1），前端已按此形态映射 ----
  acceptTime?: string
  departTime?: string
  allowedActions?: string[]
  driverTelephone?: string
  vehicleId?: string
  driverId?: string
  fleetId?: string
  shipperName?: string
  shortName?: string
  containerNumber?: string
  businessTypeCode?: number
  loadTime?: string
  unloadTime?: string
  createTime?: string
  completeTime?: string
}

/** 运单费用项（旧文档 `WaybillCostItemDTO`，仅作历史字段兼容） */
export interface WaybillCostItemDTO {
  costItemId: string
  costItemName?: string
  costAmount?: number
  /** 费用项类型（1应付 50应收） */
  costItemType?: number
}

/** 运单应付费用（C8 `WaybillCostDTO`，`query-cost` 的 `costList[]`） */
export interface WaybillCostDTO {
  waybillCostId?: string
  waybillId?: string
  costItemId?: string
  costItemName?: string
  /** 费用项类型（1应付 50应收） */
  costItemType?: number
  costAmount?: number
  /** 已支付（已充值）金额 */
  paidCostAmount?: number
  remark?: string
  createTime?: string
  updateTime?: string
}

/** 运单应收费用（C8 `WaybillReceiveCostDTO`，`query-cost` 的 `receiveCostList[]`） */
export interface WaybillReceiveCostDTO {
  waybillReceiveCostId?: string
  waybillId?: string
  costItemId?: string
  costItemName?: string
  costItemType?: number
  costAmount?: number
  remark?: string
  createTime?: string
  updateTime?: string
}

/** 运单费用（C8 `WaybillCostSummaryDTO`，`GET /app/platform/waybill/query-cost`） */
export interface WaybillFeeDTO {
  waybillId?: string
  waybillNumber?: string
  shipperId?: string
  shortName?: string
  vehicleId?: string
  vehicleNumber?: string
  waybillStatus?: number
  /** 应收费用列表 */
  receiveCostList?: WaybillReceiveCostDTO[]
  /** 应付费用列表（C8 字段名是 `costList`，历史文档叫 `payableCostList`） */
  costList?: WaybillCostDTO[]
  payableCostList?: WaybillCostItemDTO[]
  receiveAmount?: number
  payableAmount?: number
  paidAmount?: number
  profitAmount?: number
}

/** 修改运单费用（C8 `WaybillCostUpdateDTO`，`POST /app/platform/waybill/modify-cost`） */
export interface WaybillCostUpdateDTO {
  waybillId: string
  /** 应付费用修改项（按 `waybillCostId` 定位） */
  costItemList?: Array<{ waybillCostId: string, costAmount: number, remark?: string }>
  /** 应收费用修改项（按 `waybillReceiveCostId` 定位） */
  receiveCostItemList?: Array<{ waybillReceiveCostId: string, costAmount: number, remark?: string }>
}

/** 新增装卸货（`WaybillLoadUnloadAddDTO`，`POST /waybill/add-load-unload`） */
export interface WaybillLoadUnloadAddDTO {
  /** 运单号（注意：新增用运单号定位，修改才用记录 ID） */
  waybillNumber: string
  /** 装卸类型（1装货 2卸货） */
  type: number
  /** 凭证图片（array<string>，与上传接口一致） */
  attachment?: string[]
  sceneAttachment?: string[]
  poundListAttachment?: string[]
  location?: string
  latitude?: number
  longitude?: number
  /** 本次装卸货的磅重 */
  weight?: number
  /** 上传时间（YYYY-MM-DD HH:mm:ss） */
  createTime?: string
}

/** 修改装卸货（`WaybillLoadUnloadModifyDTO`，`PUT /waybill/modify-load-unload`） */
export interface WaybillLoadUnloadModifyDTO {
  waybillVoucherId: string
  attachment?: string[]
  sceneAttachment?: string[]
  poundListAttachment?: string[]
  location?: string
  latitude?: number
  longitude?: number
  weight?: number
  createTime?: string
}

export interface WaybillVoucherAddBody {
  waybillId: string
  type: number
  attachment: string
  sceneAttachment?: string
  poundListAttachment?: string
  poundWeight?: number
  location?: string
  longitude?: string
  latitude?: string
  operateTime: string
}

export interface WaybillVoucherModifyBody extends WaybillVoucherAddBody {
  voucherId: string
}

/** 铅封号（`WaybillSealDTO`，`PUT /waybill/modify-lead-seal`） */
export interface WaybillSealDTO {
  waybillNumber?: string
  leadSealNumber?: string
}

/** 完成运单（`WaybillCompleteDTO`，`PUT /waybill/finish`） */
export interface WaybillCompleteDTO {
  waybillId: string
  completeTime: string
}

/** 作废运单（`WaybillVoidDTO`，`PUT /waybill/void`） */
export interface WaybillVoidDTO {
  waybillNumber?: string
  voidReason?: string
}

/** 应付结算（C8 `PayableSettlementDTO`，`POST /app/platform/waybill/payable-settlement`） */
export interface PayableSettleDTO {
  waybillId: string
  /** 收款银行名称 */
  bankName: string
  /** 收款账户名称（开户名） */
  accountName: string
  /** 收款银行账号 */
  bankAccount: string
  /** 备注，最多 140 字 */
  remark?: string
}

/** 油卡充值（C8 `OilCardRechargeDTO`，`POST /app/platform/waybill/oil-card-recharge`） */
export interface OilCardRechargeDTO {
  waybillId: string
  oilCardId: string
  /** 备注，最多 140 字 */
  remark?: string
}

/** 司机银行卡（C8 `DriverBankNameVO`，`GET /app/common/data-selection/query-driver-bank`） */
export interface DriverBankDTO {
  bankId?: string
  bankName?: string
}

/** 在途费用类目（`CostCategoryDTO`，`GET /cost/query-categories`） */
export interface CostCategoryDTO {
  categoryId: string
  /** 费用类型（10现金 20油卡 30ETC 40尿素） */
  costType?: number
  categoryName?: string
  /** 支付方式（1现金 2油卡 3ETC卡） */
  payMode?: number
  sort?: number
}

/** 油卡（`OilCardDTO`，`GET /oil/query-card-names`） */
export interface OilCardDTO {
  oilCardId: string
  oilCardNo?: string
  brand?: string
  /** 油卡名称（专卡/副卡） */
  displayName?: string
  type?: number
  /** 燃料类型（1柴油 2汽油） */
  fuelType?: number
  balance?: number
  driverId?: string
}

/** 待办审批行（`WaitFlowDTO`，`GET /flow/list`、`GET /flow/all`）——后端整段 snake_case */
export interface WaitFlowDTO {
  initiator_id?: number | string
  actual_name?: string
  /** 审批类型/流程名（运单调度审核 / 油卡充值审核 / 付款审核 / 收款审核） */
  flow_name?: string
  waybill_number?: string
  /** 货主简称 */
  short_name?: string
  driver_name?: string
  vehicle_number?: string
  /** 当前节点名（评审：这是节点名，不是处理人） */
  current_task_name?: string
  create_time?: string
}

/** 数据选择（`DataSelectionNameDTO`，司机/车辆/挂车名称列表） */
export interface DataSelectionNameDTO {
  id: string
  name: string
}

/** 字典项（`DictionaryValueDTO`，`GET /data-selection/dictionary/query-all`） */
export interface DictionaryValueDTO {
  dictValueId?: string
  valueCode?: string
  valueName?: string
}

/** 意见反馈（`FeedbackDTO`） */
export interface FeedbackDTO {
  content?: string
  contact?: string
}

/* ==========================================================================
 * 二、视图模型（组件 / 页面只认这一层）
 * ========================================================================== */

/** 文件（视图模型）：`fileKey` 入库、`fileUrl` 展示 */
export interface FileVO {
  fileId?: number | string
  fileName?: string
  fileSize?: number
  fileType?: string
  /** 提交时后端需要 fileKey */
  fileKey: string
  /** 展示地址（后端 FileInfoDTO.url 映射而来） */
  fileUrl?: string
}

/** 运单状态（WaybillStatusEnum，与后端 waybillStatus 码值一致） */
export const WAYBILL_STATUS = {
  WAIT_RECEIVE: 10,
  TRANSPORT: 20,
  COMPLETE: 30,
  CANCEL: 50,
} as const
export type WaybillStatus = (typeof WAYBILL_STATUS)[keyof typeof WAYBILL_STATUS]

/** 审批状态（FlowAuditStatusEnum） */
export const FLOW_AUDIT_STATUS = {
  WAIT: 1,
  PROCESSING: 2,
  PASS: 3,
  REJECT: 4,
  CC: 5,
  CANCEL: 9,
} as const
export type FlowAuditStatus = (typeof FLOW_AUDIT_STATUS)[keyof typeof FLOW_AUDIT_STATUS]

/** 流程类型（FLOW_TYPE_ENUM）：对应功能清单「审批列表」的运单/油卡/应付/应收 */
export const FLOW_TYPE = {
  WAYBILL: 1,
  OIL_CARD: 2,
  PAY: 3,
  RECEIVE: 4,
} as const
export type FlowType = (typeof FLOW_TYPE)[keyof typeof FLOW_TYPE]

/** 费用/付款状态（PayOrderStatusEnum），运单列表「未申请 / 已支付」页签用它 */
export const PAY_STATUS = {
  NO_APPLY: 0,
  NO_PAY: 10,
  PAID: 20,
  PAID_FAIL: 25,
  CANCEL: 50,
} as const
export type PayStatus = (typeof PAY_STATUS)[keyof typeof PAY_STATUS]

/** 路线类型（PathTypeEnum） */
export const PATH_TYPE = {
  CONTAINER: 1,
  PLACING: 2,
  UNLOADING: 3,
  RETURN_CONTAINER: 4,
} as const
export type PathType = (typeof PATH_TYPE)[keyof typeof PATH_TYPE]

/** 货物单位（GoodsUnitTypeEnum） */
export const GOODS_UNIT = {
  CAR: 10,
  BOX: 20,
  ITEM: 30,
  TON: 40,
} as const
export type GoodsUnit = (typeof GOODS_UNIT)[keyof typeof GOODS_UNIT]

/** 自有车费用类型（CarCostCategoryTypeEnum） */
export const COST_TYPE = {
  CASH: 10,
  OIL: 20,
  ETC: 30,
  UREA: 40,
} as const
export type CostType = (typeof COST_TYPE)[keyof typeof COST_TYPE]

/** 费用项支付方式（CarCostCategoryPayModeEnum） */
export const PAY_MODE = {
  CASH: 1,
  OIL_CARD: 2,
  ETC_CARD: 3,
} as const
export type PayMode = (typeof PAY_MODE)[keyof typeof PAY_MODE]

/** 燃料类型（OilCardFuelTypeEnum） */
export const FUEL_TYPE = {
  DIESEL: 1,
  GASOLINE: 2,
} as const
export type FuelType = (typeof FUEL_TYPE)[keyof typeof FUEL_TYPE]

/** 自有车模块类型（CarCostModuleTypeEnum），在途费用 6 个页签 */
export const MODULE_TYPE = {
  CASH_RECEIVE: 1,
  OIL_CARD_RECEIVE: 2,
  CASH_PAY: 3,
  OIL_PAY: 4,
  ETC_PAY: 5,
  UREA_PAY: 6,
} as const
export type ModuleType = (typeof MODULE_TYPE)[keyof typeof MODULE_TYPE]

/** 凭证类型（WaybillVoucherTypeEnum）：接口只开放 1装货 2卸货（101/102 数据库有、接口没开） */
export const VOUCHER_TYPE = {
  LOAD: 1,
  UNLOAD: 2,
  LOAD_CONTAINER: 101,
  UNLOAD_CONTAINER: 102,
} as const
export type VoucherType = (typeof VOUCHER_TYPE)[keyof typeof VOUCHER_TYPE]

/** 费用场景：4 个上报 + 2 个申请（与后端接口一一对应） */
export type ExpenseScene = 'cash' | 'oil' | 'etc' | 'urea' | 'advance' | 'oilRecharge'

/** 场景元信息 */
export interface ExpenseSceneMeta {
  key: ExpenseScene
  label: string
  /** report=费用上报，apply=费用申请 */
  kind: 'report' | 'apply'
  /** 费用类型（仅 report 场景有） */
  costType?: CostType
  /** C4 费用申请或上报路径 */
  endpoint: string
  /** 对应的移动端页面路由 name（每个功能点独立页面） */
  page: string
  /** 当前场景是否要求凭证 */
  attachmentRequired: boolean
  icon: string
  desc: string
}

/** 货物（视图模型） */
export interface WaybillGoods {
  waybillGoodsId?: string
  goodsType?: string
  goodsTypeName?: string
  goodsName?: string
  goodsUnit?: GoodsUnit
  goodsUnitName?: string
  /** 货物量（后端 string，映射后统一 string，展示层自行格式化） */
  goodsQuantity?: number | string
  remark?: string
}

/** 路线（视图模型）：type 1提箱 2装货 3卸货 4还箱 */
export interface OrderPath {
  orderPathId?: string
  type: PathType
  provinceName?: string
  cityName?: string
  districtName?: string
  address?: string
  contactName?: string
  contactPhone?: string
}

/**
 * 装卸货记录 / 凭证（视图模型）。
 *
 * 与后端的关系：
 * - `GET /waybill/goodsrecord/query-all` 只给数量（voucherNumber/sceneNumber/poundListNumber），
 *   所以「记录列表」里三组附件是空数组，用数量字段渲染摘要；
 * - `GET /waybill/goodsrecord/query-one?waybillId=&waybillPathId=` 才给图片字符串，
 *   由 `fetchLoadUnloadRecord` 懒加载后回填三组附件。
 */
export interface WaybillVoucher {
  waybillVoucherId?: string
  /** 记录 ID（后端 query-one / modify 的定位键；缺失时该记录只读） */
  waybillPathId?: string
  type: VoucherType
  /** 后端 handleType（与 type 同义，列表里只给这个） */
  handleType?: number
  /** 装卸货时间 */
  handleTime?: string
  /** 装卸货凭证 */
  attachment: FileVO[]
  /** 人车合影 */
  sceneAttachment: FileVO[]
  /** 磅单 */
  poundListAttachment: FileVO[]
  /** 磅重 */
  poundListQuantity?: number
  /** 三组图片数量（列表接口下发的口径，用于摘要渲染） */
  voucherNumber?: number
  sceneNumber?: number
  poundListNumber?: number
  location?: string
  longitude?: number
  latitude?: number
  createTime?: string
}

/** 运单详情（视图模型） */
export interface WaybillDetail {
  waybillId: string
  waybillNumber: string
  waybillStatus: WaybillStatus
  auditStatus?: FlowAuditStatus
  orderType?: number
  orderId?: string
  /** 订单号（后端 order_No 映射而来） */
  orderNo?: string
  businessTypeCode?: number
  loadTime?: string
  unloadTime?: string
  shipperId?: string
  shipperName?: string
  shortName?: string
  enterpriseId?: string
  enterpriseName?: string
  containerNumber?: string
  leadSealNumber?: string
  transportMode?: number
  settleTypeDesc?: string
  driverId?: string
  driverName?: string
  driverTelephone?: string
  vehicleId?: string
  vehicleNumber?: string
  /** 应付金额（后端 string，映射后保留 string） */
  payableAmount?: number | string
  fleetId?: string
  fleetName?: string
  fleetCaptainPhone?: string
  deliverGoodsTime?: string
  receiveGoodsTime?: string
  remark?: string
  createTime?: string
  completeTime?: string
  /** 接单时间 */
  acceptTime?: string
  /** 发车时间（方案 B：为空表示已接单未发车） */
  departTime?: string
  /** 付款状态：0未申请 10未支付 20已支付 */
  payStatus?: PayStatus
  /** 后端下发的可执行动作；未下发时前端按状态 + 角色兜底 */
  allowedActions?: string[]
  goodsList: WaybillGoods[]
  pathList: OrderPath[]
  /** 装卸货记录（数量口径；图片按记录懒加载） */
  voucherVOList: WaybillVoucher[]
}

/** 运单列表项（视图模型） */
export interface Waybill {
  waybillId: string
  waybillNumber: string
  waybillStatus: WaybillStatus
  auditStatus?: FlowAuditStatus
  orderNo?: string
  loadTime?: string
  unloadTime?: string
  shortName?: string
  containerNumber?: string
  leadSealNumber?: string
  driverId?: string
  driverName?: string
  driverTelephone?: string
  vehicleId?: string
  vehicleNumber?: string
  fleetName?: string
  /** 装货地点（后端列表 DTO 未下发，评审 P2；mock 保留用于演示） */
  placingLocation?: string
  /** 卸货地点（同上） */
  unloadingLocation?: string
  /** 费用状态，用于「未申请 / 已支付」页签（后端列表 DTO 未下发，评审 P2） */
  payStatus?: PayStatus
  /** 接单时间 */
  acceptTime?: string
  /** 发车时间；为空表示已接单未发车（方案 B） */
  departTime?: string
  /** 后端下发的可执行动作；未下发时前端按状态 + 角色兜底 */
  allowedActions?: string[]
  remark?: string
  createTime?: string
  completeTime?: string
}

/**
 * 运单列表查询。
 *
 * 后端 `GET /waybill/query-all` 只支持 waybillNumber / shipperId / waybillStatus + 分页；
 * `waybillStatusList`、`payStatus`、`keywords` 是前端口径，由 api 层做客户端过滤（见 waybill.ts）。
 */
export interface WaybillQueryForm {
  keywords?: string
  waybillNumber?: string
  shipperId?: string
  waybillStatus?: WaybillStatus
  waybillStatusList?: WaybillStatus[]
  payStatus?: PayStatus
  pageNum: number
  pageSize: number
}

/** 运单费用（视图模型，来自 `WaybillCostSummaryDTO`）——费用页复用，金额统一 number */
export interface WaybillFee {
  waybillId: string
  waybillNumber?: string
  shipperId?: string
  shortName?: string
  vehicleId?: string
  vehicleNumber?: string
  waybillStatus?: WaybillStatus
  /** 应收明细 */
  receiveCostList: WaybillCostItem[]
  /** 应付明细 */
  payableCostList: WaybillCostItem[]
  receiveAmount: number
  payableAmount: number
  /** 已支付金额 */
  paidAmount?: number
  /** 利润金额 */
  profitAmount?: number
}

/** 运单费用项（视图模型） */
export interface WaybillCostItem {
  costItemId: string
  /** 应付费用记录 ID（C8 `waybillCostId`）：费用修改按它定位 */
  waybillCostId?: string
  /** 应收费用记录 ID（C8 `waybillReceiveCostId`）：费用修改按它定位 */
  waybillReceiveCostId?: string
  costItemName?: string
  costAmount: number
  /** 费用项类型（1应付 50应收） */
  costItemType?: number
  /** 已支付（已充值）金额 */
  paidCostAmount?: number
  remark?: string
}

/** 费用分类（视图模型，来自 `CostCategoryDTO`） */
export interface CarCostCategory {
  categoryId: string
  categoryName: string
  costType: CostType
  /** 1现金 2油卡 3ETC卡 */
  payMode: PayMode
  sort?: number
}

/** 在途费用记录（视图模型）——后端无对应接口（评审 P0-2），仅 mock 使用 */
export interface CarCostTabulation {
  tabulationId: string
  waybillId?: string
  waybillNumber?: string
  vehicleId?: string
  vehicleNumber?: string
  driverName?: string
  moduleId?: string
  moduleType: ModuleType
  costType?: CostType
  categoryId?: string
  categoryName?: string
  oilCardId?: string
  amount: number
  attachment?: FileVO[]
  remark?: string
  auditStatus: FlowAuditStatus
  auditRemark?: string
  createTime?: string
}

/** 费用上报/申请提交表单 */
export interface CarCostForm {
  scene: ExpenseScene
  payMode?: number
  waybillId?: string
  waybillNumber?: string
  vehicleId?: string
  costType?: CostType
  categoryId?: string
  fuelType?: FuelType
  oilConsumption?: number
  oilCardId?: string
  /** 油卡号（后端 `FuelRechargeDTO.oilCardNo` 要的是卡号，不是 ID） */
  oilCardNo?: string
  amount: number
  attachment?: FileVO[]
  remark?: string
  /** 费用时间（前端选择，后端按创建时间排序时使用） */
  createTime?: string
}

/** 流程任务（视图模型）：后端无审批详情/任务接口（评审 P0-1），仅 mock 使用 */
export interface FlowTask {
  taskId: string
  taskName: string
  /** 1开始 2审核 3网关 4抄送 */
  taskType: number
  handlerNames?: string
  /** 实际处理人（已处理时） */
  auditRecordHandlerNames?: string
  handlerIds?: string
  auditStatus?: FlowAuditStatus
  auditRemark?: string
  finishTime?: string
  handleFlag?: boolean
  commentList?: Array<{ commentId: string, comment: string, creatorName: string, createTime: string }>
}

/** 审批实例详情（视图模型）：后端无对应接口（评审 P0-1），仅 mock 使用 */
export interface FlowInstanceDetail {
  instanceId: string
  flowType: FlowType
  flowTypeName: string
  auditStatus: FlowAuditStatus
  businessCode?: string
  remark?: string
  createTime?: string
  finishTime?: string
  currentTaskName?: string
  currentHandlerNames?: string
  canAudit: boolean
  canCancel: boolean
  tasks: FlowTask[]
  businessFields: Array<{ label: string, value?: string | number | null }>
  businessFiles: FileVO[]
}

/**
 * 待我审批 / 全部审批行（视图模型）。
 *
 * 只能由 `WaitFlowDTO` 映射而来：后端当前只给 9 个字段，
 * 卡片原型要的「状态、金额、油卡号、客户简称、实例 ID、处理人」都还没有（评审 P0-1），
 * 缺失字段在视图模型里是可选的，卡片按「有就渲染」处理。
 */
export interface FlowTodo {
  /** 列表 key（后端无实例 ID，用发起人+运单号+时间拼一个稳定 key） */
  rowKey: string
  summary?: { label: string, value: string }[]
  /** 审批实例 ID */
  instanceId?: string
  flowType: FlowType
  /** 审批类型文案（`flow_name`），如「运单调度审核」 */
  flowTypeName: string
  /** 提交人（`actual_name`） */
  applyUserName?: string
  /** 运单号（`waybill_number`） */
  businessCode?: string
  waybillNumber?: string
  shortName?: string
  driverName?: string
  vehicleNumber?: string
  /** 当前节点名（`current_task_name`，注意不是处理人） */
  currentTaskName?: string
  /** 当前处理人：后端未下发 */
  currentHandler?: string
  /** 金额（付款/充值/收款）：后端未下发 */
  amount?: number
  /** 油卡号：后端未下发 */
  oilCardNo?: string
  /** 客户简称（收款审核）：后端未下发 */
  customerShortName?: string
  createTime?: string
  auditStatus?: FlowAuditStatus
  /** 当前登录人能否审核：后端未下发，页面按「列表接口视为待办」兜底 */
  canAudit?: boolean
}

/** 当前登录身份 */
export type AppRole = 'staff' | 'driver'

/** 字典值（后端字典字段可能序列化成数组，也可能就是个字符串） */
export interface DictValue {
  valueCode?: string
  valueName?: string
}

/** 油卡（视图模型，来自 `OilCardDTO`） */
export interface OilCard {
  oilCardId: string
  oilCardNo: string
  /** 品牌（可能是字符串，也可能是字典值数组，见 `dictValueLabel`） */
  brand?: string | DictValue[]
  /** 油卡名称（专卡/副卡） */
  displayName?: string
  /** 卡类型 */
  type?: number
  /** 当前余额 */
  balance?: number
  /** 燃料类型：1 柴油（专卡） / 2 汽油（普卡） */
  fuelType?: FuelType
  /** 持卡司机 ID */
  driverId?: string
}
