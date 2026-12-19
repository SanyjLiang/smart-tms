/**
 * 油卡服务（J7-OILCARD）数据类型
 *
 * 服务地址：http://114.215.187.14:10003/oilcard/doc.html
 */

/** 分页返回 */
export interface OilPage<T> {
  pageIndex: number
  pageSize: number
  total: number
  pages: number
  rows: T[]
}

/** 油卡（列表行） */
export interface OilCardVO {
  oilCardId: number
  oilCardNo: string
  /** 主卡ID，0 表示本卡是主卡 */
  masterOilCardId: number
  masterOilCardNo: string
  /** 1 主卡 2 副卡 */
  type: number
  typeName: string
  enterpriseId: number
  enterpriseName: string
  brand: string
  fuelType: number
  fuelTypeName: string
  purpose: string
  /** 是否定点加油 */
  fixedPointFlag: boolean
  useTime: string
  receiveUserId: number
  receiveUserName: string
  useDriverId: number
  driverName: string
  useVehicleId: number
  vehicleNumber: string
  beginBalance: number
  balance: number
  preDistributionBalance: number
  preRechargeAmount: number
  rechargeAmount: number
  /** true 禁用 */
  disabledFlag: boolean
  createTime: string
}

/** 油卡新增/修改入参 */
export interface OilCardDTO {
  /** 雪花 ID 按字符串传，转 number 会丢精度（下同） */
  oilCardId?: number | string
  oilCardNo: string
  /** 0 或不传 = 主卡；>0 = 该主卡下的副卡（雪花 ID 用字符串） */
  masterOilCardId?: number | string
  enterpriseId?: number
  type: number
  fuelType?: number
  brand?: string
  purpose?: string
  receiveUserId?: number
  useDriverId?: number
  useVehicleId?: number
  useTime?: string
  beginBalance?: number
  balance?: number
  preDistributionBalance?: number
  preRechargeAmount?: number
  password?: string
  remark?: string
  fixedPointFlag?: boolean
  disabledFlag?: boolean
}

/** 油卡列表查询 */
export interface OilCardQuery {
  pageIndex: number
  pageSize: number
  type?: number
  keyword?: string
  fuelType?: number
  disabledFlag?: number
  masterOilCardId?: number
  enterpriseId?: number
  createTimeBegin?: string
  createTimeEnd?: string
}

/** 主卡下拉 */
export interface MasterCardNoVO {
  oilCardId: number
  oilCardNo: string
}

/** ETC（列表行） */
export interface EtcVO {
  etcId: number
  etcNo: string
  userId: number
  useVehicleId: number
  /** 0 启用 1 禁用 */
  disabledFlag: number
  createUserId: number
  createTime: string
}

/** ETC 新增（接口用 query 参数提交） */
export interface EtcDTO {
  etcNo: string
  /** 雪花 ID，按字符串传 */
  userId: number | string
  useVehicleId: number | string
  password: string
  disabledFlag: number
  remark: string
}

/** ETC 列表查询 */
export interface EtcQuery {
  pageIndex: number
  pageSize: number
  keywords?: string
  /** -1 全部 0 启用 1 禁用 */
  disabledFlag?: number
  createTimeStart?: string
  createTimeEnd?: string
}