import type { ListQuery, StatusOption } from '@/components/listpage/type'
import { createLocalTable, createNo, nowText, slicePage } from '@/utils/local-store'

/**
 * 运单本地数据层
 *
 * 字段对齐数据库 `t_waybill`（运单号 / 状态 / 铅封号 / 司机 / 车牌 / 应收应付 / 装卸货时间）。
 * TODO 后端接口就绪后改为调用 `GET /waybill/query-all`、`GET /waybill/query-one`、
 *      `PUT /waybill/modify-lead-seal`、`PUT /waybill/finish`、`PUT /waybill/void`、`DELETE /waybill/{id}`，
 *      本文件其余逻辑可删除。
 */

/** 运单状态选项（与数据库 waybill_status 一致） */
export const WAYBILL_STATUS_OPTIONS: StatusOption[] = [
  { value: 10, label: '待接单', color: 'var(--el-color-warning)' },
  { value: 20, label: '运输中', color: 'var(--el-color-primary)' },
  { value: 30, label: '运输完成', color: 'var(--el-color-success)' },
  { value: 50, label: '已作废', color: 'var(--el-color-danger)' }
]

/** 列表页状态页签 */
export const WAYBILL_TABS: StatusOption[] = [
  { value: 'all', label: '全部' },
  ...WAYBILL_STATUS_OPTIONS
]

/** 装卸货记录（详情页展示用） */
export interface WaybillVoucherVO {
  /** 凭证类型：1 装货 2 卸货 */
  type: number
  /** 上传时间 */
  createTime: string
  /** 位置 */
  location: string
  /** 磅重 */
  weight: number
}

/** 运单数据模型（对应 t_waybill 主要字段） */
export interface WaybillVO {
  /** 运单主键 */
  waybillId: string
  /** 运单号 */
  waybillNumber: string
  /** 运单状态：10 待接单 20 运输中 30 运输完成 50 作废 */
  waybillStatus: number
  /** 订单号 */
  orderNo: string
  /** 货主 */
  consignor: string
  /** 司机 */
  driverName: string
  /** 司机电话 */
  driverPhone: string
  /** 车牌号 */
  vehicleNumber: string
  /** 铅封号 */
  leadSealNumber: string
  /** 运输线路 */
  routeText: string
  /** 货物名称 */
  goodsName: string
  /** 货物量（含单位） */
  goodsQuantity: string
  /** 应收金额 */
  receiveAmount: number
  /** 应付金额 */
  payableAmount: number
  /** 装货时间 */
  loadTime: string
  /** 卸货时间 */
  unloadTime: string
  /** 完成时间 */
  completeTime: string
  /** 备注 */
  remark: string
  /** 装卸货记录 */
  vouchers: WaybillVoucherVO[]
  /** 创建时间 */
  createTime: string
}

/** 登记运单提交字段 */
export type WaybillDraft = Pick<
  WaybillVO,
  | 'orderNo'
  | 'consignor'
  | 'driverName'
  | 'driverPhone'
  | 'vehicleNumber'
  | 'routeText'
  | 'goodsName'
  | 'goodsQuantity'
  | 'receiveAmount'
  | 'payableAmount'
  | 'loadTime'
  | 'unloadTime'
  | 'remark'
>

/** 运单列表查询条件 */
export type WaybillQuery = {
  /** 运单号 */
  waybillNumber: string
  /** 司机 */
  driverName: string
  /** 车牌号 */
  vehicleNumber: string
}

/** 查询条件默认值 */
export const defaultWaybillFilters = (): WaybillQuery => ({
  waybillNumber: '',
  driverName: '',
  vehicleNumber: ''
})

/** 示例数据：仅开发环境写入 */
function seedWaybills(): WaybillVO[] {
  const drivers: Array<[string, string]> = [
    ['无忌', '13500000001'],
    ['张翠山', '13600000001'],
    ['成昆', '12600000001'],
    ['谢逊', '18900000001'],
    ['欧阳锋', '17500000001']
  ]
  const routes = [
    ['上海外高桥', '苏州工业园'],
    ['宁波北仑', '杭州钱塘'],
    ['深圳盐田', '东莞松山湖'],
    ['天津港', '石家庄正定'],
    ['广州南沙', '长沙望城']
  ] as const
  const statuses = [10, 20, 20, 30, 50]
  return Array.from({ length: 10 }, (_, index) => {
    const [driverName, driverPhone] = drivers[index % drivers.length]!
    const [from, to] = routes[index % routes.length]!
    const status = statuses[index % statuses.length]!
    const day = String(28 - index).padStart(2, '0')
    return {
      waybillId: 'YD' + String(20001 + index),
      waybillNumber: `TYD202611${day}${String(1001 + index)}`,
      waybillStatus: status,
      orderNo: `DD202611${day}${String(1001 + index)}`,
      consignor: ['速运科技', '易运科技', '中达物流', '华铁供应链'][index % 4]!,
      driverName,
      driverPhone,
      vehicleNumber: ['川GS1022', '川GS1021', '豫A88888', '豫R1234S挂', '陕A12345'][index % 5]!,
      leadSealNumber: status === 10 ? '' : `LS${String(88001 + index)}`,
      routeText: `${from} → ${to}`,
      goodsName: ['五金配件', '家用电器', '包装材料', '钢材卷板'][index % 4]!,
      goodsQuantity: `${12 + index * 2} 吨`,
      receiveAmount: 8600 + index * 420,
      payableAmount: 6800 + index * 350,
      loadTime: `2026-11-${day} 08:30:00`,
      unloadTime: `2026-11-${day} 18:00:00`,
      completeTime: status === 30 ? `2026-11-${day} 18:30:00` : '',
      remark: '',
      vouchers:
        status === 10
          ? []
          : [
              { type: 1, createTime: `2026-11-${day} 08:35:00`, location: from, weight: 12 + index * 2 },
              { type: 2, createTime: `2026-11-${day} 17:50:00`, location: to, weight: 12 + index * 2 }
            ],
      createTime: `2026-11-${day} 07:${String(20 + index).padStart(2, '0')}:00`
    }
  })
}

const table = createLocalTable<WaybillVO>('tms:waybill:v1', seedWaybills)

/**
 * 分页查询运单
 * @param query 列表查询条件（含状态页签、分页）
 */
export async function listWaybills(query: ListQuery<WaybillQuery>) {
  const waybillNumber = query.filters.waybillNumber.trim().toUpperCase()
  const driverName = query.filters.driverName.trim()
  const vehicleNumber = query.filters.vehicleNumber.trim().toUpperCase()
  const status = query.status
  const rows = table
    .all()
    .filter(
      (item) =>
        (!waybillNumber || item.waybillNumber.toUpperCase().includes(waybillNumber)) &&
        (!driverName || item.driverName.includes(driverName)) &&
        (!vehicleNumber || item.vehicleNumber.toUpperCase().includes(vehicleNumber)) &&
        (status === undefined || status === 'all' || item.waybillStatus === status)
    )
    .sort((a, b) => b.createTime.localeCompare(a.createTime))
  return slicePage(rows, query.pageIndex, query.pageSize)
}

/**
 * 读取运单详情
 * @param waybillId 运单主键
 */
export function getWaybill(waybillId: string) {
  return table.all().find((item) => item.waybillId === waybillId)
}

/**
 * 登记运单
 * @param draft 表单数据
 */
export async function createWaybill(draft: WaybillDraft) {
  const waybillNumber = createNo('TYD')
  table.insert({
    ...draft,
    waybillId: createNo('YD'),
    waybillNumber,
    waybillStatus: 10,
    leadSealNumber: '',
    completeTime: '',
    vouchers: [],
    createTime: nowText()
  })
  return waybillNumber
}

/**
 * 修改运单基础信息
 * @param waybillId 运单主键
 * @param draft 表单数据
 */
export async function updateWaybill(waybillId: string, draft: WaybillDraft) {
  const current = getWaybill(waybillId)
  if (!current) throw new Error('运单不存在或已被删除')
  table.update({ ...current, ...draft }, 'waybillId')
}

/**
 * 修改铅封号
 * @param waybillId 运单主键
 * @param leadSealNumber 铅封号
 */
export async function updateLeadSeal(waybillId: string, leadSealNumber: string) {
  const current = getWaybill(waybillId)
  if (!current) throw new Error('运单不存在或已被删除')
  table.update({ ...current, leadSealNumber }, 'waybillId')
}

/**
 * 变更运单状态（完成 / 作废）
 * @param waybillId 运单主键
 * @param waybillStatus 目标状态：30 运输完成 50 作废
 */
export async function changeWaybillStatus(waybillId: string, waybillStatus: number) {
  const current = getWaybill(waybillId)
  if (!current) throw new Error('运单不存在或已被删除')
  table.update(
    {
      ...current,
      waybillStatus,
      completeTime: waybillStatus === 30 ? nowText() : current.completeTime
    },
    'waybillId'
  )
}

/**
 * 批量删除运单
 * @param waybillIds 运单主键集合
 */
export async function removeWaybills(waybillIds: string[]) {
  table.remove(waybillIds, 'waybillId')
}

/** 恢复示例数据（供开发调试使用） */
export function resetWaybills() {
  table.reset()
}
