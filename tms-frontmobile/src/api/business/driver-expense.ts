import type { CarCostForm, CarCostTabulation, ModuleType } from './types'
import { int64Body } from '@/api/core/exact-json'
import { FLOW_AUDIT_STATUS } from './types'

export function driverExpenseBody(form: CarCostForm, driverId: string) {
  const { waybillId, vehicleId, oilCardId, categoryId, payMode, amount, remark } = form
  const attachment = form.attachment?.[0]?.fileKey
  const common = { waybillId, vehicleId, amount, remark }
  switch (form.scene) {
    case 'advance':
      return int64Body({ ...common, attachment }, ['vehicleId', 'waybillId'])
    case 'oilRecharge':
      return int64Body({ ...common, oilCardId, voucher: attachment }, ['vehicleId', 'waybillId', 'oilCardId'])
    case 'cash':
      return { ...common, driverId, costCategoryId: categoryId, costDate: form.createTime?.slice(0, 10), attachment }
    case 'oil':
      return { ...common, driverId, oilCardId, payMode: String(payMode), oilConsumption: form.oilConsumption, attachment }
    case 'etc':
      return { ...common, categoryId, payMode, attachment }
    case 'urea':
      return { ...common, categoryId, oilCardId, payMode, attachment }
  }
}

export interface DriverCostRow {
  costId: number | string
  costType: ModuleType
  costTypeName: string
  auditStatus: 1 | 2 | 3
  waybillId?: number | string
  waybillNo?: string
  vehicleId?: number | string
  plateNumber?: string
  amount: number
  createTime: string
}

export function mapDriverCost(row: DriverCostRow): CarCostTabulation {
  const statuses = { 1: FLOW_AUDIT_STATUS.WAIT, 2: FLOW_AUDIT_STATUS.PASS, 3: FLOW_AUDIT_STATUS.REJECT }
  return {
    tabulationId: String(row.costId),
    moduleId: String(row.costId),
    moduleType: row.costType,
    categoryName: row.costTypeName,
    auditStatus: statuses[row.auditStatus],
    waybillId: row.waybillId && String(row.waybillId) !== '0' ? String(row.waybillId) : undefined,
    waybillNumber: row.waybillNo,
    vehicleId: row.vehicleId == null ? undefined : String(row.vehicleId),
    vehicleNumber: row.plateNumber,
    amount: Number(row.amount),
    createTime: row.createTime,
  }
}
