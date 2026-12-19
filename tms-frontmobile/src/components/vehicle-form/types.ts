/**
 * 车辆 / 挂车表单的配置模型。
 *
 * 页面只负责「数据」，字段顺序、标签、控件类型都在 schema 里声明；
 * 这样车辆与挂车可以共用同一套 field/section 渲染组件。
 */

export type FormFieldType = 'input' | 'textarea' | 'select' | 'date' | 'upload'

export interface FormOption {
  label: string
  value: string
}

export interface FormField {
  prop: string
  label: string
  type: FormFieldType
  required?: boolean
  placeholder?: string
  maxlength?: number
  rows?: number
  tip?: string
  options?: FormOption[]
  /** 上传字段最大数量，默认 1 */
  limit?: number
  /** 字段变化后写回其他字段，例如选择车辆类型后清空/补齐绑定挂车 */
  onChange?: (value: string, model: Record<string, any>) => void
}

export interface FormSection {
  title: string
  fields: FormField[]
}

export interface VehicleFormModel {
  id: string
  districtName: string
  auditExpireDate: string
  trailerId: string
  trailerPlateNo: string
  model: string
  engineNumber: string
  registrationCertNo: string
  remark: string
  drivingLicenseFile: string
  drivingLicenseCopyFile: string
  plateNo: string
  plateColor: string
  vehicleType: string
  vin: string
  issuingOrganizations: string
  registerDate: string
  issueDate: string
  grossMass: string
  curbWeight: string
  vehicleTonnage: string
  tractionWeight: string
  gabarite: string
  energyType: string
  owner: string
  nature: string
  roadTransportFile: string
  roadTransportCertNo: string
  roadTransportLicenseNo: string
  roadTransportStartDate: string
  roadTransportExpireDate: string
  relyEnterpriseFile: string
  relyEnterpriseExpireDate: string
  receiveUserName: string
  receiveBankName: string
  receiveBankNo: string
  /** 以下字段原型未展示，编辑时原样带回，避免保存时被清空 */
  shorthand: string
  businessMode: string
  driverName: string
  managerId: string
  auditStatus: string
}

export interface TrailerFormModel {
  id: string
  plateNo: string
  owner: string
  nature: string
  vin: string
  vehicleType: string
  plateColor: string
  tonnage: string
  weight: string
  registerDate: string
  issueDate: string
  drivingLicenseFile: string
  drivingLicenseCopyFile: string
  shorthandCode: string
  businessMode: string
  managerId: string
  auditStatus: string
}

export function createVehicleModel(): VehicleFormModel {
  return {
    id: '',
    districtName: '',
    auditExpireDate: '',
    trailerId: '',
    trailerPlateNo: '',
    model: '',
    engineNumber: '',
    registrationCertNo: '',
    remark: '',
    drivingLicenseFile: '',
    drivingLicenseCopyFile: '',
    plateNo: '',
    plateColor: '黄色',
    vehicleType: '',
    vin: '',
    issuingOrganizations: '',
    registerDate: '',
    issueDate: '',
    grossMass: '',
    curbWeight: '',
    vehicleTonnage: '',
    tractionWeight: '',
    gabarite: '',
    energyType: '',
    owner: '',
    nature: '',
    roadTransportFile: '',
    roadTransportCertNo: '',
    roadTransportLicenseNo: '',
    roadTransportStartDate: '',
    roadTransportExpireDate: '',
    relyEnterpriseFile: '',
    relyEnterpriseExpireDate: '',
    receiveUserName: '',
    receiveBankName: '',
    receiveBankNo: '',
    shorthand: '',
    businessMode: '1',
    driverName: '',
    managerId: '',
    auditStatus: '',
  }
}

export function createTrailerModel(): TrailerFormModel {
  return {
    id: '',
    plateNo: '',
    owner: '',
    nature: '',
    vin: '',
    vehicleType: '',
    plateColor: '黄色',
    tonnage: '',
    weight: '',
    registerDate: '',
    issueDate: '',
    drivingLicenseFile: '',
    drivingLicenseCopyFile: '',
    shorthandCode: '',
    businessMode: '1',
    managerId: '',
    auditStatus: '',
  }
}
