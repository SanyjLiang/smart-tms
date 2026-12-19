import type { PageQuery } from '../type'

/**
 * 货主列表查询参数
 */
export interface ShipperListQuery extends PageQuery {
  /** 关键字，模糊匹配货主名称/简称 */
  keyword?: string
  /** 货主简称（表头筛选，预留） */
  shortName?: string
  /** 货主名称（表头筛选，预留；后端原始字段名） */
  consignor?: string
  /** 所在地区（预留） */
  area?: string
  /** 货主类型：0 企业，1 个人（预留） */
  shipperNature?: number | null
  /** 校验状态：0 待校验，1 已校验（预留） */
  verifyFlag?: number | null
  /** 标签（预留） */
  tagType?: number | null
  /** 等级（预留） */
  grade?: number | null
  /** 业务关系（预留） */
  shipperType?: number | null
  /** 税点（预留） */
  taxPoint?: number | null
  /** 业务负责人 ID（字符串，来自组织结构服务） */
  managerId?: number | string | null
  /** 客服负责人 ID（字符串，来自组织结构服务） */
  customerServiceId?: number | string | null
  /** 审核状态：1 待审核，2 审核通过，3 审核驳回（预留） */
  auditStatus?: number | null
  /** 创建人（预留） */
  createUserName?: string
  /** 只看无业务负责人（预留） */
  onlyNoManager?: boolean
}

/**
 * 货主列表行数据
 *
 * 说明：后端 J5 当前返回 `consignor`，PUB-14 标准字段为 `shipperName`。
 * 这里统一使用 `shipperName`，由 API 层做字段适配。
 */
export interface ShipperListVO {
  /** 货主 ID */
  shipperId: number
  /** 货主名称（企业全称） */
  shipperName: string
  /** 货主简称 */
  shortName: string | null
  /** 所在地区 */
  area: string | null
  /** 货主类型：0 企业，1 个人 */
  shipperNature: number | null
  /** 校验状态：0 待校验，1 已校验 */
  verifyFlag: number | null
  /** 标签 */
  tagType: number | null
  /** 等级 */
  grade: number | null
  /** 业务关系：0 客户，1 工厂 */
  shipperType: number | null
  /** 审核状态：1 待审核，2 审核通过，3 审核驳回 */
  auditStatus: number | null
  /** 业务负责人姓名 */
  managerName: string | null
  /** 客服负责人姓名 */
  customerServiceName: string | null
  /** 税点 */
  taxPoint: number | null
  /** 最近跟进记录 */
  trackContent: string | null
  /** 最近跟进时间 */
  trackTime: string | null
  /** 创建人 */
  createUserName: string | null
  /** 创建时间 */
  createTime: string | null
}

/**
 * 货主下拉选项
 */
export interface ShipperOptionVO {
  /** 货主 ID */
  shipperId: number
  /** 货主名称（企业全称） */
  shipperName: string
  /** 货主简称 */
  shortName: string | null
}

/**
 * 货主名称下拉查询参数
 */
export interface ShipperOptionQuery {
  /** 关键字，模糊匹配货主名称/简称 */
  keyword?: string
  /** 返回条数上限，默认 20，最大 100 */
  limit?: number
}

/**
 * 货主联系人
 *
 * 对应 J5 `GET /shipper/detail/{shipperId}` 返回的 `contactList`，
 * 数据来源表 `t_shipper_contact`。
 */
export interface ShipperContactVO {
  /** 联系人 ID */
  contactId: number | null
  /** 联系人姓名，订单「客户联系人」使用该字段 */
  contactName: string
  /** 联系人电话 */
  contactPhone: string
  /** 联系人岗位 */
  position: string | null
  /** 备注 */
  remark: string | null
  /** 是否默认联系人：0 否，1 是（J5 详情当前未返回，预留） */
  defaultFlag: number | null
}

/**
 * 货主可用地址（邮寄/收货地址）
 *
 * 对应 J5 `GET /shipper/detail/{shipperId}` 返回的 `mailAddressList`，
 * 数据来源表 `t_shipper_mail_address`。
 */
export interface ShipperAddressVO {
  /** 地址 ID */
  mailAddressId: number | null
  /** 收件人 */
  receivePerson: string | null
  /** 收件人电话 */
  receivePersonPhone: string | null
  /** 省编码 */
  receiveProvinceCode: number | null
  /** 省名称 */
  receiveProvinceName: string | null
  /** 市编码 */
  receiveCityCode: number | null
  /** 市名称 */
  receiveCityName: string | null
  /** 区县编码 */
  receiveDistrictCode: number | null
  /** 区县名称 */
  receiveDistrictName: string | null
  /** 详细地址 */
  receiveAddress: string | null
  /** 是否默认地址：0 否，1 是 */
  defaultFlag: number | null
}

/**
 * 货主开票信息（详情返回，t_shipper_invoice）
 *
 * 回填到编辑表单时 `invoiceId` 必须带上，否则后端会当成新增一条。
 */
export interface ShipperInvoiceVO {
  invoiceId: number | null
  invoiceName: string | null
  invoiceNo: string | null
  invoiceBankName: string | null
  invoiceBankAccount: string | null
  invoicePhone: string | null
}

/**
 * 货主银行账户（详情返回，t_shipper_payment_way）
 */
export interface ShipperPaymentWayVO {
  paymentWayId: number | null
  accountName: string | null
  accountNumber: string | null
  bankName: string | null
  bankBranchName: string | null
  publicAccountFlag: number | null
}

/**
 * 货主详情
 */
export interface ShipperDetailVO extends ShipperListVO {
  /** 业务负责人 ID */
  managerId: number | null
  /** 客服负责人 ID */
  customerServiceId: number | null
  /** 账期（天） */
  accountPeriod: number | null
  /** 备注 */
  remark: string | null
  /** 是否需要开票：0 否，1 是 */
  makeInvoiceFlag: number | null
  /** 禁用状态：0 正常，1 禁用 */
  disableFlag: number | null
  /** 营业执照编号 */
  consignorId: string | null
  /** 营业执照图片地址 */
  consignorImage: string | null
  /** 业务关系列表：0 客户，1 工厂 */
  shipperTypeList: number[]
  /** 联系人列表 */
  contactList: ShipperContactVO[]
  /** 开票信息列表 */
  invoiceList: ShipperInvoiceVO[]
  /** 银行账户列表 */
  paymentWayList: ShipperPaymentWayVO[]
  /** 可用地址列表 */
  mailAddressList: ShipperAddressVO[]
}

/**
 * 后端原始联系人字段（t_shipper_contact）
 */
export interface ShipperRawContactVO {
  contactId?: number | null
  contactName?: string | null
  contactPhone?: string | null
  position?: string | null
  remark?: string | null
  defaultFlag?: number | null
}

/**
 * 后端原始地址字段（t_shipper_mail_address）
 */
export interface ShipperRawAddressVO {
  mailAddressId?: number | null
  receivePerson?: string | null
  receivePersonPhone?: string | null
  receiveProvinceCode?: number | null
  receiveProvinceName?: string | null
  receiveCityCode?: number | null
  receiveCityName?: string | null
  receiveDistrictCode?: number | null
  receiveDistrictName?: string | null
  receiveAddress?: string | null
  defaultFlag?: number | null
}

/**
 * 后端原始货主字段（字段名以 J5 后端为准）
 */
export interface ShipperRawVO {
  shipperId: number
  /** 后端原始货主名称字段 */
  consignor?: string | null
  /** 兼容 PUB-14 标准字段 */
  shipperName?: string | null
  shortName?: string | null
  area?: string | null
  shipperNature?: number | null
  verifyFlag?: number | null
  tagType?: number | null
  grade?: number | null
  shipperType?: number | null
  auditStatus?: number | null
  managerId?: number | null
  managerName?: string | null
  customerServiceId?: number | null
  customerServiceName?: string | null
  taxPoint?: number | null
  trackContent?: string | null
  trackTime?: string | null
  accountPeriod?: number | null
  createUserName?: string | null
  createTime?: string | null
  remark?: string | null
  makeInvoiceFlag?: number | null
  disableFlag?: number | null
  /** 业务关系列表（J5 详情返回） */
  shipperTypeList?: number[] | null
  /** 营业执照编号 */
  consignorId?: string | null
  /** 营业执照图片地址 */
  consignorImage?: string | null
  /** 联系人列表（J5 详情返回） */
  contactList?: ShipperRawContactVO[] | null
  /** 开票信息列表（J8 详情返回） */
  invoiceList?: Array<Record<string, unknown>> | null
  /** 银行账户列表（J8 详情返回） */
  paymentWayList?: Array<Record<string, unknown>> | null
  /** 可用地址列表（J5 详情返回） */
  mailAddressList?: ShipperRawAddressVO[] | null
}

/**
 * 批量操作：分配负责人 / 审核 / 跟进记录 / 校验信息
 *
 * 字段名严格对齐 J8 货主服务（http://8.155.143.101:10500/shipper/doc.html）的 DTO，
 * 后端接口一改这里就要跟着改，页面不用动。
 */

/** 分配业务负责人入参（PUT /assigntransaction，数组，每项一个货主） */
export interface AssignTransactionDTO {
  /** 货主 id */
  shipperId: number
  /** 业务负责人 id（员工 ID 从组织结构服务来，是字符串，原样传避免精度丢失） */
  managerId: number | string
}

/** 分配客服负责人入参（PUT /shipper/principal） */
export interface AssignCustomerDTO {
  /** 货主 ID 列表 */
  shipperIdList: number[]
  /** 负责人 ID 列表（同 managerId，字符串） */
  employeeIdList: Array<number | string>
  /** 负责人类型，客服固定传 1 */
  principalType: number
}

/** 批量审核入参（PUT /audit） */
export interface ShipperBatchAuditDTO {
  /** 待审核的货主 ID 集合 */
  shipperIdList: number[]
  /** 审核状态：2 审核通过，3 审核驳回 */
  auditStatus: number
  /** 审核备注，驳回时建议填原因 */
  auditRemark?: string
}

/** 校验信息入参（PUT /pdresult，数组，每项一个货主） */
export interface PdresultDTO {
  /** 货主 id */
  shipperId: number
}

/**
 * 添加跟进记录入参（POST /follow/add）
 *
 * 注意：后端 FollowAddDTO 文档里没有 shipperId 字段，但跟进记录一定挂在某个货主上，
 * 这里按 `shipperId` 传，后端补字段后即可直接用。见 README「待后端确认」。
 */
export interface FollowAddDTO {
  /** 货主 id（后端文档缺失，需补） */
  shipperId: number
  /** 跟进方式：1 微信，2 电话，3 面谈 */
  trackWay: number
  /** 被拜访人名称 */
  intervieweeName: string
  /** 跟进时间 */
  trackTime: string
  /** 跟进内容 */
  trackContent?: string
  /** 下次跟进时间 */
  nextTrackTime?: string
  /** 备注 */
  remark?: string
}

/* ==================== 新建货主（POST /Shipper/addShipper） ==================== */

/** 新建/修改货主的联系人（t_shipper_contact） */
export interface ShipperContactDTO {
  /** 联系人 ID，编辑回传才走修改，不传会当成新增 */
  contactId?: number | null
  /** 联系人姓名 */
  contactName: string
  /** 联系人电话 */
  contactPhone: string
  /** 联系人职位 */
  position?: string
  /** 备注 */
  remark?: string
}

/** 新建/修改货主的开票信息（t_shipper_invoice） */
export interface ShipperInvoiceDTO {
  /** 开票信息 ID，编辑回传才走修改 */
  invoiceId?: number | null
  /** 开票抬头 */
  invoiceName?: string
  /** 纳税人识别号 */
  invoiceNo?: string
  /** 开票银行 */
  invoiceBankName?: string
  /** 银行账号 */
  invoiceBankAccount?: string
  /** 开户行号 */
  invoiceBankNo?: string
  /** 开户行地址 */
  invoiceBankAddress?: string
  /** 开票电话 */
  invoicePhone?: string
  /** 开票地址 */
  invoiceAddress?: string
  /** 中征码 */
  loanCardNo?: string
}

/** 新建/修改货主的银行账户（t_shipper_payment_way） */
export interface ShipperPaymentWayDTO {
  /** 银行账户 ID，编辑回传才走修改 */
  paymentWayId?: number | null
  /** 是否公户：0 否，1 是 */
  publicAccountFlag?: number
  /** 开户名 */
  accountName?: string
  /** 银行账号 */
  accountNumber?: string
  /** 银行名称 */
  bankName?: string
  /** 支行名称 */
  bankBranchName?: string
}

/** 新建/修改货主的邮寄地址（t_shipper_mail_address） */
export interface ShipperMailAddressDTO {
  /** 邮寄地址 ID，编辑回传才走修改 */
  mailAddressId?: number | null
  /** 收件人 */
  receivePerson: string
  /** 收件人手机号 */
  receivePersonPhone: string
  /** 是否默认地址：0 否，1 是 */
  defaultFlag?: number
  /** 省编码 */
  receiveProvinceCode?: number | null
  /** 省名称 */
  receiveProvinceName?: string | null
  /** 市编码 */
  receiveCityCode?: number | null
  /** 市名称 */
  receiveCityName?: string | null
  /** 区县编码 */
  receiveDistrictCode?: number | null
  /** 区县名称 */
  receiveDistrictName?: string | null
  /** 详细地址 */
  receiveAddress?: string
}

/**
 * 新建货主入参（POST /Shipper/addShipper 的 `dto` 字段，JSON 字符串）
 *
 * 以 ShipperUpdateDTO 的字段为准，联系人/开票/银行账户/邮寄地址四张子表一起提交。
 * `managerId` / `customerServiceId` 来自组织结构服务，是字符串 ID，原样传。
 */
export interface ShipperCreateDTO {
  /** 货主名称（必填） */
  consignor: string
  /** 货主简称（必填） */
  shortName: string
  /** 货主类型：0 企业，1 个人（必填） */
  shipperNature: number
  /** 业务负责人 ID */
  managerId?: number | string | null
  /** 客服负责人 ID */
  customerServiceId?: number | string | null
  /** 营业执照编号（统一社会信用代码） */
  consignorId?: string
  /** 营业执照图片地址（文件随表单上传，此处为回传地址，选填） */
  consignorImage?: string
  /** 是否开票：0 否，1 是 */
  makeInvoiceFlag?: number
  /** 税点 */
  taxPoint?: number | null
  /** 是否扣税：0 否，1 是 */
  deductTaxFlag?: number
  /** 扣税比例 */
  deductTaxRatio?: number | null
  /** 所在地区 */
  area?: string
  /** 标签 */
  tagType?: number | null
  /** 等级 */
  grade?: number | null
  /** 账期（天） */
  accountPeriod?: number | null
  /** 备注 */
  remark?: string
  /** 业务关系（多选）：0 客户，1 工厂 */
  shipperTypeList?: number[]
  /** 联系人列表（至少一条） */
  contactList: ShipperContactDTO[]
  /**
   * 联系人列表（后端实际校验的字段名）
   *
   * 联调环境的 J8 服务把「至少一条联系人」的校验挂在 `contacts` 上，
   * 只传 `contactList` 会报 `[contacts]联系人信息至少一条`，所以提交时两份都给。
   */
  contacts?: ShipperContactDTO[]
  /** 开票信息 */
  invoiceList?: ShipperInvoiceDTO[]
  /** 银行账户 */
  paymentWayList?: ShipperPaymentWayDTO[]
  /** 邮寄地址 */
  mailAddressList?: ShipperMailAddressDTO[]
}

/** 新建货主时随表单一起上传的文件 */
export interface ShipperCreateFiles {
  /** 营业执照图片 */
  consignorImage?: File | null
  /** 附件，可多个 */
  attachments?: File[]
}

/**
 * 修改货主入参（PUT /operate/{shipperId}）
 *
 * 字段与新建一致（后端是 ShipperUpdateDTO），区别只在走 JSON 而不是 multipart，
 * 也支持 `?shipperId` 之外的四个子表一起改：传了 `contactId` / `invoiceId` 等才是改，
 * 不传会被当成新增（见各 VO 注释）。
 */
export type ShipperUpdateDTO = ShipperCreateDTO

/** 货主跟进记录（GET /track-query-page、/track/detail/{trackId}） */
export interface ShipperTrackVO {
  trackId: number
  shipperId: number
  /** 跟进方式：1 微信，2 电话，3 面谈 */
  trackWay: number | null
  /** 被拜访人 */
  intervieweeName: string | null
  /** 跟进内容 */
  trackContent: string | null
  /** 跟进人 */
  employeeName: string | null
  /** 跟进人部门 */
  departmentName: string | null
  /** 跟进时间 */
  trackTime: string | null
  /** 下次跟进时间 */
  nextTrackTime: string | null
  /** 备注 */
  remark: string | null
  /** 创建时间 */
  createTime: string | null
}
