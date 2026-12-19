import type { FormSection, TrailerFormModel } from '../types'
import { NATURE_OPTIONS, PLATE_COLOR_OPTIONS, VEHICLE_TYPE_OPTIONS } from '../options'

export const trailerSections: FormSection[] = [
  {
    title: '挂车行驶证信息',
    fields: [
      { prop: 'drivingLicenseFile', label: '行驶证正本附件', type: 'upload', limit: 1 },
      { prop: 'drivingLicenseCopyFile', label: '行驶证副本附件', type: 'upload', limit: 1 },
      { prop: 'plateNo', label: '挂车车牌号', type: 'input', required: true, placeholder: '请输入挂车车牌号' },
      { prop: 'owner', label: '实际所属人', type: 'input', placeholder: '请输入实际所属人' },
      { prop: 'nature', label: '使用性质', type: 'select', placeholder: '请选择使用性质', options: NATURE_OPTIONS },
      { prop: 'vin', label: '车辆识别代号', type: 'input', placeholder: '请输入车辆识别代号' },
      { prop: 'vehicleType', label: '车辆类型', type: 'select', placeholder: '请选择车辆类型', options: VEHICLE_TYPE_OPTIONS },
      { prop: 'plateColor', label: '车牌颜色', type: 'select', placeholder: '请选择车牌颜色', options: PLATE_COLOR_OPTIONS },
      { prop: 'tonnage', label: '载重（kg）', type: 'input', placeholder: '请输入载重' },
      { prop: 'weight', label: '重量（kg）', type: 'input', placeholder: '请输入重量' },
      { prop: 'registerDate', label: '注册日期', type: 'date', placeholder: '请选择注册日期' },
      { prop: 'issueDate', label: '发证日期', type: 'date', placeholder: '请选择发证日期' },
    ],
  },
]

/** 返回第一条校验错误；空字符串表示通过 */
export function validateTrailer(model: TrailerFormModel): string {
  if (!model.plateNo.trim())
    return '请输入挂车车牌号'

  for (const [key, label] of [['tonnage', '载重'], ['weight', '重量']] as const) {
    const value = String(model[key] ?? '').trim()
    if (value && !/^\d+(?:\.\d+)?$/.test(value))
      return `${label}只能输入数字`
  }
  return ''
}
