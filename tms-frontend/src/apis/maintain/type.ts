/**
 * 维保服务（J7-MAINTAIN）数据类型
 *
 * 服务地址：http://8.153.91.84:10001/maintain/doc.html
 * 统一响应体：{ code, message, data }，code=10000 为成功。
 */

/** 分页返回 */
export interface MaintainPage<T> {
  pageIndex: number
  pageSize: number
  total: number
  pages: number
  rows: T[]
}

/** 维修内容明细（新增/修改时提交） */
export interface RepairContentDTO {
  /** 维修内容 */
  repairContent: string
  /** 维修费用 */
  repairAmount?: number
}

/** 维修记录（列表行） */
export interface RepairVO {
  repairId: number
  /** 维修类型：1 车辆 2 挂车 */
  moduleType: number
  /** 维修对象ID（车辆ID/挂车ID） */
  moduleId: number
  /** 维修对象名称（车牌号/托架号） */
  moduleName: string
  repairPlantId: number
  repairPlantName: string
  repairPerson: string
  /** 维修时间 yyyy-MM-dd */
  repairDate: string
  contents: Array<RepairContentDTO & { repairContentId?: number; repairId?: number }>
  /** 维修配件附件（图片 URL） */
  attachment: string
  remark: string
  createUserName: string
  createTime: string
}

/** 维修新增/修改入参 */
export interface RepairDTO {
  /** 雪花 ID 按字符串传，转 number 会丢精度（下同） */
  repairId?: number | string
  moduleType: number
  moduleId: number | string
  repairPlantId: number | string
  repairPerson: string
  repairDate: string
  contents: RepairContentDTO[]
  attachment?: string
  remark?: string
}

/** 维修列表查询 */
export interface RepairQuery {
  pageIndex: number
  pageSize: number
  createTimeStart?: string
  createTimeEnd?: string
}

/** 维修地点（列表行） */
export interface RepairPlantVO {
  repairPlantId: number
  repairPlantName: string
  contactName: string
  contactPhone: string
  addressArea: string
  addressDetail: string
  remark: string
  /** 0 启用 1 禁用 */
  disabledFlag: number
  createTime: string
}

/** 维修地点新增/修改入参 */
export interface RepairPlantDTO {
  repairPlantId?: number | string
  repairPlantName: string
  contactName?: string
  contactPhone?: string
  addressArea?: string
  addressDetail?: string
  remark?: string
  disabledFlag?: number
}

/** 维修地点查询（注意：分页字段是 pageNum，与其他模块不一致） */
export interface RepairPlantQuery {
  searchWord?: string
  disabledFlag?: number
  pageNum: number
  pageSize: number
}

/** 保险（列表行） */
export interface InsuranceVO {
  insuranceId: number
  policyNumber: string
  insuranceCompanyCode: string
  insuranceCompanyName: string
  /** 1商业险 2交强险 3超赔险 4雇主责任险 5车船税 6驾乘险 */
  insuranceType: number
  insuranceTypeName: string
  /** 保险对象类型：1车辆 2挂车 */
  moduleType: number
  moduleTypeName: string
  moduleId: number
  moduleName: string
  insuranceAmount: number
  policyInsuranceAmount: number
  effectDate: string
  expireDate: string
  enrollDate: string
  attachment: string
  remark: string
  createUserName: string
  createTime: string
}

/** 保险新增/修改入参 */
export interface InsuranceDTO {
  insuranceId?: number | string
  moduleType: number
  moduleId: number | string
  insuranceCompanyCode: string
  policyNumber: string
  insuranceType: number
  insuranceAmount: number
  policyInsuranceAmount: number
  effectDate: string
  expireDate: string
  enrollDate: string
  attachment?: string
  remark?: string
}

/** 保险列表查询 */
export interface InsuranceQuery {
  policyNumber?: string
  insuranceType?: number
  moduleType?: number
  insuranceCompanyCode?: string
  expireDateStart?: string
  expireDateEnd?: string
  pageIndex: number
  pageSize: number
}

/** 审车（列表行） */
export interface ReviewVO {
  reviewId: number
  vehicleId: number
  vehicleNumber: string
  reviewPerson: string
  reviewAmount: number
  reviewPlant: string
  remark: string
  reviewDate: string
  createUserName: string
  createTime: string
}

/** 审车新增/修改入参 */
export interface ReviewDTO {
  reviewId?: number | string
  vehicleId: number | string
  reviewPerson?: string
  reviewAmount?: number
  reviewPlant?: string
  remark?: string
  reviewDate: string
}

/** 审车列表查询 */
export interface ReviewQuery {
  pageIndex: number
  pageSize: number
  vehicleId?: number
  reviewPerson?: string
  reviewPlant?: string
  reviewDateStart?: string
  reviewDateEnd?: string
}

/** 保养（列表行） */
export interface MaintenanceVO {
  maintenanceId: number
  vehicleId: number
  vehicleNumber: string
  maintenancePerson: string
  maintenancePlant: string
  remark: string
  mileage: number
  maintenanceDate: string
  nextMaintenanceDate: string
  nextMaintenanceMileage: number
  maintenanceContent: string
  createUserName: string
  createTime: string
}

/** 保养内容明细 */
export interface MaintenanceContentDTO {
  maintenanceContent: string
  maintenanceAmount?: number
}

/** 保养新增/修改入参 */
export interface MaintenanceDTO {
  maintenanceId?: number | string
  vehicleId: number | string
  maintenancePerson?: string
  maintenancePlant?: string
  remark?: string
  mileage?: number
  maintenanceDate: string
  nextMaintenanceDate?: string
  nextMaintenanceMileage?: number
  maintenanceContent?: string
  contents?: MaintenanceContentDTO[]
}

/** 保养列表查询 */
export interface MaintenanceQuery {
  pageIndex: number
  pageSize: number
  vehicleNumber?: string
  maintenancePerson?: string
  maintenancePlant?: string
  maintenanceContent?: string
  maintenanceDateStart?: string
  maintenanceDateEnd?: string
  nextMaintenanceDateStart?: string
  nextMaintenanceDateEnd?: string
  mileageStart?: number
  mileageEnd?: number
  nextMaintenanceMileageStart?: number
  nextMaintenanceMileageEnd?: number
  remark?: string
  createTimeStart?: string
  createTimeEnd?: string
}