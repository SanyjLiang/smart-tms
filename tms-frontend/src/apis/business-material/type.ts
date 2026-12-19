/**
 * 业务资料（J3-BUSINESS-MATERIAL）类型定义
 *
 * 主键全部按「数字或数字字符串」声明：这些表的主键有的是自增小整数（4、21），
 * 有的是 19 位雪花 ID（2133148075597389826），JS 的 number 存不下雪花 ID，
 * 所以统一用 string 传给后端（Jackson 会把 "2133..." 原样转成 Long，不会截断）。
 */
export type BizId = string | number

/** 分页返回（注意：空表时后端可能不带 rows 键） */
export interface BmPage<T> {
  pageIndex: number
  pageSize: number
  total: number
  pages: number
  rows?: T[]
}

/** 通用查询参数（各域的可用字段略有差异，由页面层决定传哪些） */
export interface BmQuery {
  pageIndex?: number
  pageSize?: number
  keyword?: string
  createTimeBegin?: string
  createTimeEnd?: string
  disabledFlag?: number
}

/* ============================ 业务类型 ============================ */

export interface BusinessTypeVO {
  businessTypeId: BizId
  businessTypeName: string
  businessTypeCode: string
  /** 运输类型 1 去程 2 回程 3 短驳 */
  tripType: number
  /** 是否默认 0 否 1 是 */
  defaultFlag: number
  /** 0 启用 1 禁用 */
  disabledFlag: number
  createUserName?: string
  createTime?: string
}

export interface BusinessTypeDTO {
  businessTypeId?: BizId
  businessTypeName: string
  businessTypeCode: string
  tripType: number
  defaultFlag: number
  disabledFlag: number
}

/* ============================ 船公司 ============================ */

export interface CompanyVO {
  companyId: BizId
  companyName: string
  companyCode: string
  contact?: string
  contactPhone?: string
  remark?: string
  disabledFlag: number
  createUserName?: string
  createTime?: string
}

export type CompanyDTO = Omit<CompanyVO, 'companyId' | 'createUserName' | 'createTime'> & {
  companyId?: BizId
}

/* ============================ 报关行 ============================ */

export interface CustomsBrokerVO {
  customsBrokerId: BizId
  customsBrokerShortName: string
  customsBrokerCode: string
  customsBrokerName?: string
  province?: string
  provinceName?: string
  city?: string
  cityName?: string
  district?: string
  districtName?: string
  address?: string
  contact?: string
  contactPhone?: string
  remark?: string
  disabledFlag: number
  createUserName?: string
  createTime?: string
}

export type CustomsBrokerDTO = Omit<CustomsBrokerVO, 'customsBrokerId' | 'createUserName' | 'createTime'> & {
  customsBrokerId?: BizId
}

/* ============================ 柜型 ============================ */

export interface CabinetVO {
  cabinetId: BizId
  cabinetName: string
  /** 皮重（kg） */
  tare: number
  defaultFlag: number
  disabledFlag: number
  createUserName?: string
  createTime?: string
}

export type CabinetDTO = Omit<CabinetVO, 'cabinetId' | 'createUserName' | 'createTime'> & {
  cabinetId?: BizId
}

/* ============================ 堆场 ============================ */

export interface YardVO {
  yardId: BizId
  yardName: string
  yardCode: string
  province: string
  provinceName: string
  city: string
  cityName: string
  district: string
  districtName: string
  address?: string
  contact: string
  contactPhone: string
  disabledFlag: number
  createUserName?: string
  createTime?: string
}

export type YardDTO = Omit<YardVO, 'yardId' | 'createUserName' | 'createTime'> & {
  yardId?: BizId
}

/* ============================ 货物 ============================ */

export interface GoodsVO {
  goodsId: BizId
  goodsName: string
  /** 货物类型（字符串，如 普货 / 危险品） */
  goodsType: string
  sort?: number
  createUserName?: string
  createTime?: string
}

export type GoodsDTO = Omit<GoodsVO, 'goodsId' | 'createUserName' | 'createTime'> & {
  goodsId?: BizId
}

/* ============================ 费用项目 ============================ */

export interface CostItemVO {
  costItemId: BizId
  name: string
  seq: number
  /** 1 应付 50 应收 */
  type: number
  /** 1 运费 10 异常费用 15 油卡 100 其他 */
  category: number
  remark?: string
  createUserName?: string
  createTime?: string
}

export type CostItemDTO = Omit<CostItemVO, 'costItemId' | 'createUserName' | 'createTime'> & {
  costItemId?: BizId
}

/** 费用项目查询（后端这个接口用的是 name/type/category 过滤，不是 keyword） */
export interface CostItemQuery {
  pageIndex?: number
  pageSize?: number
  name?: string
  type?: number
  category?: number
}

/* ============================ 合同类型 ============================ */

export interface ContractTypeVO {
  contractTypeId: BizId
  name: string
  seq: number
  remark?: string
  /** 关联的合同模板 ID（int64） */
  templateId?: BizId
  /** 1 委托运输协议 5 公路运输合同 10 集装箱运输合同 */
  templateType?: number
  createUserName?: string
  createTime?: string
}

export type ContractTypeDTO = Omit<ContractTypeVO, 'contractTypeId' | 'createUserName' | 'createTime'> & {
  contractTypeId?: BizId
}

/* ============================ 合同模板 ============================ */

export interface ContractTemplateVO {
  templateId: BizId
  templateName: string
  templateContent?: string
  /** 0 启用 1 禁用 */
  disableFlag: number
  createUserName?: string
  createTime?: string
}

export type ContractTemplateDTO = Omit<ContractTemplateVO, 'templateId' | 'createUserName' | 'createTime'> & {
  templateId?: BizId
}

/** 合同模板下拉项（query-names） */
export interface ContractTemplateNameVO {
  templateId: BizId
  templateName: string
}
