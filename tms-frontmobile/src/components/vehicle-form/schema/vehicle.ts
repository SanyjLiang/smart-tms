import type { FormSection, VehicleFormModel } from '../types'
import {
  ENERGY_TYPE_OPTIONS,
  NATURE_OPTIONS,
  PLATE_COLOR_OPTIONS,
  TRAILER_OPTIONS,
  VEHICLE_TYPE_OPTIONS,
} from '../options'

export function isTractor(model: Pick<VehicleFormModel, 'vehicleType'>): boolean {
  const type = model.vehicleType || ''
  return type === '重型半挂牵引车' || type.includes('牵引') || type.includes('半挂')
}

export const vehicleSections: FormSection[] = [
  {
    title: '基本信息',
    fields: [
      { prop: 'districtName', label: '车籍地', type: 'input', placeholder: '请选择车籍地' },
      { prop: 'auditExpireDate', label: '车辆审验到期时间', type: 'date', placeholder: '请选择车辆审验到期时间' },
      {
        prop: 'trailerPlateNo',
        label: '绑定挂车',
        type: 'select',
        placeholder: '请选择挂车（牵引车必填）',
        options: TRAILER_OPTIONS,
        tip: '选择后保存为绑定的挂车车牌',
      },
      { prop: 'model', label: '品牌型号', type: 'input', placeholder: '请输入品牌型号' },
      { prop: 'engineNumber', label: '发动机号', type: 'input', placeholder: '请输入发动机号' },
      { prop: 'registrationCertNo', label: '机动车登记证书编号', type: 'input', placeholder: '请输入登记证书编号' },
      { prop: 'remark', label: '备注', type: 'textarea', placeholder: '请输入备注', maxlength: 140, rows: 3 },
    ],
  },
  {
    title: '行驶证',
    fields: [
      { prop: 'drivingLicenseFile', label: '行驶证正本附件', type: 'upload', limit: 1 },
      { prop: 'drivingLicenseCopyFile', label: '行驶证副本附件', type: 'upload', limit: 1 },
      { prop: 'plateNo', label: '车牌号', type: 'input', required: true, placeholder: '请输入车牌号' },
      { prop: 'plateColor', label: '车牌颜色', type: 'select', placeholder: '请选择车牌颜色', options: PLATE_COLOR_OPTIONS },
      {
        prop: 'vehicleType',
        label: '车辆类型',
        type: 'select',
        placeholder: '请选择车辆类型',
        options: VEHICLE_TYPE_OPTIONS,
        onChange: (value, model) => {
          if (!isTractor({ vehicleType: value }))
            model.trailerPlateNo = ''
        },
      },
      { prop: 'vin', label: '车辆识别代码（车架号）', type: 'input', placeholder: '请输入车辆识别代码' },
      { prop: 'issuingOrganizations', label: '发证机关', type: 'input', placeholder: '请输入发证机关' },
      { prop: 'registerDate', label: '注册日期', type: 'date', placeholder: '请选择注册日期' },
      { prop: 'issueDate', label: '发证日期', type: 'date', placeholder: '请选择发证日期' },
    ],
  },
  {
    title: '道路运输证',
    fields: [
      { prop: 'grossMass', label: '总质量（kg）', type: 'input', placeholder: '请输入总质量' },
      { prop: 'curbWeight', label: '整备质量（kg）', type: 'input', placeholder: '请输入整备质量' },
      { prop: 'vehicleTonnage', label: '核定载质量（kg）', type: 'input', placeholder: '请输入核定载质量' },
      { prop: 'tractionWeight', label: '牵引总质量（kg）', type: 'input', placeholder: '请输入牵引总质量' },
      { prop: 'gabarite', label: '外廓尺寸', type: 'input', placeholder: '如 12000×2550×3800' },
      { prop: 'energyType', label: '能源类型', type: 'select', placeholder: '请选择能源类型', options: ENERGY_TYPE_OPTIONS },
      { prop: 'owner', label: '所属人', type: 'input', placeholder: '请输入所属人' },
      { prop: 'nature', label: '使用性质', type: 'select', placeholder: '请选择使用性质', options: NATURE_OPTIONS },
      { prop: 'roadTransportFile', label: '道路运输证附件', type: 'upload', limit: 1 },
      { prop: 'roadTransportCertNo', label: '道路运输证号', type: 'input', placeholder: '请输入道路运输证号' },
      { prop: 'roadTransportLicenseNo', label: '道路运输经营许可证号', type: 'input', placeholder: '请输入经营许可证号' },
      { prop: 'roadTransportStartDate', label: '道运证有效期开始日期', type: 'date', placeholder: '请选择开始日期' },
      { prop: 'roadTransportExpireDate', label: '道运证有效期结束日期', type: 'date', placeholder: '请选择结束日期' },
    ],
  },
  {
    title: '挂靠信息',
    fields: [
      { prop: 'relyEnterpriseFile', label: '挂靠企业协议附件', type: 'upload', limit: 1 },
      { prop: 'relyEnterpriseExpireDate', label: '挂靠协议到期时间', type: 'date', placeholder: '请选择到期时间' },
    ],
  },
  {
    title: '车主信息',
    fields: [
      { prop: 'receiveUserName', label: '车主', type: 'input', placeholder: '请输入车主' },
      { prop: 'receiveBankName', label: '车主银行', type: 'input', placeholder: '请输入开户银行' },
      { prop: 'receiveBankNo', label: '车主银行账号', type: 'input', placeholder: '请输入银行账号' },
    ],
  },
]

/** 返回第一条校验错误；空字符串表示通过 */
export function validateVehicle(model: VehicleFormModel): string {
  if (!model.plateNo.trim())
    return '请输入车牌号'
  if (isTractor(model) && !model.trailerPlateNo.trim())
    return '牵引车请选择绑定挂车'

  const numbers: Array<[string, string]> = [
    ['grossMass', '总质量'],
    ['curbWeight', '整备质量'],
    ['vehicleTonnage', '核定载质量'],
    ['tractionWeight', '牵引总质量'],
  ]
  for (const [key, label] of numbers) {
    const value = String(model[key as keyof VehicleFormModel] ?? '').trim()
    if (value && !/^\d+(?:\.\d+)?$/.test(value))
      return `${label}只能输入数字`
  }
  return ''
}
