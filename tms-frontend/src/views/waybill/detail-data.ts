import type { WaybillVoucher } from '@/components/detail/type'
import loadingVoucherImage from '@/assets/waybill/loading-voucher.png'
import unloadingVoucherImage from '@/assets/waybill/unloading-voucher.png'
import { dispatchRecords } from '@/apis/order/dispatch-records'

export const waybillStatusMeta = {
  waiting: { label: '待接单', type: 'info' },
  transporting: { label: '运输中', type: 'primary' },
  completed: { label: '运输完成', type: 'success' }
} as const

interface WaybillGoods {
  id: string
  name: string
  category: string
  quantity: number
  unit: string
  remark?: string
}

interface WaybillStop {
  type: 'loading' | 'unloading'
  address: string
  contactName?: string
  contactPhone?: string
  expectedTime?: string
  actualTime?: string
}

export interface WaybillDetail {
  waybillId: string
  waybillNumber: string
  status: keyof typeof waybillStatusMeta
  orderNo: string
  shipperName: string
  /** 货主简称 */
  shortName?: string
  /** 业务时间 */
  businessDate?: string
  /** 列表筛选用 ID */
  shipperId?: number
  driverId?: number
  vehicleId?: number
  fleetId?: number
  cabinetId?: number
  scheduleId?: number
  managerId?: number
  customerId?: number
  transportMode: string
  /** 运输方式编码 */
  transportModeCode?: number
  /** 结算方式编码 */
  settleMode?: number
  fleetName?: string
  driverName: string
  vehicleNumber: string
  containerNumber?: string
  leadSealNumber?: string
  cabinetName?: string
  /** 金额类字段 */
  payableCashAmount?: number
  payableOilCardAmount?: number
  payableAmount?: number
  receiveAmount?: number
  taxPoint?: number
  taxAmount?: number
  salaryAmount?: number
  carCostAmount?: number
  profitAmount?: number
  /** 磅重 */
  loadPoundListQuantity?: number
  unloadPoundListQuantity?: number
  /** 地点 */
  containerLocation?: string
  placingLocation?: string
  unloadingLocation?: string
  returnContainerLocation?: string
  /** 人员 */
  scheduleName?: string
  orderManagerName?: string
  orderCreateUserName?: string
  createUserName?: string
  /** 创建人角色 ID */
  createUserRoleId?: number
  /** 回单 */
  receiptAttachment?: string
  /** 费用/付款状态 */
  payStatus?: number
  createTime: string
  remark?: string
  goods: WaybillGoods[]
  stops: WaybillStop[]
  loadingVoucher?: WaybillVoucher
  unloadingVoucher?: WaybillVoucher
}

/** 扩充的模拟运单数量：加上默认两条，足够触发 3 页分页 */
const GENERATED_WAYBILL_COUNT = 40

const SHIPPER_POOL = [
  { shipperId: 1001, shortName: '精密机械', shipperName: '洛阳精密机械有限公司' },
  { shipperId: 1002, shortName: '快通物流', shipperName: '快通物流科技（洛阳）有限公司' },
  { shipperId: 1003, shortName: '易运科技', shipperName: '易运科技股份有限公司' },
  { shipperId: 1004, shortName: '速运科技', shipperName: '速运科技（河南）有限公司' },
  { shipperId: 1005, shortName: '恒达物流', shipperName: '恒达物流集团有限公司' }
]

const DRIVER_POOL = [
  { driverId: 3001, driverName: '张无忌' },
  { driverId: 3002, driverName: '谢逊' },
  { driverId: 3003, driverName: '成昆' },
  { driverId: 3004, driverName: '张翠山' },
  { driverId: 3005, driverName: '欧锋' },
  { driverId: 3006, driverName: '张三丰' }
]

const VEHICLE_POOL = [
  { vehicleId: 4001, vehicleNumber: '豫C·K9632S' },
  { vehicleId: 4002, vehicleNumber: '豫CN478S' },
  { vehicleId: 4003, vehicleNumber: '豫CA233S' },
  { vehicleId: 4004, vehicleNumber: '豫C8763S' },
  { vehicleId: 4005, vehicleNumber: '豫C·K96328' }
]

const FLEET_POOL = [
  { fleetId: 5001, fleetName: '淄博宏运车队' },
  { fleetId: 5002, fleetName: '洛阳畅通车队' },
  { fleetId: 5003, fleetName: '郑州安达车队' }
]

const CABINET_POOL = [
  { cabinetId: 9001, cabinetName: '20GP' },
  { cabinetId: 9002, cabinetName: '40HQ' },
  { cabinetId: 9003, cabinetName: '45HQ' },
  { cabinetId: 9004, cabinetName: '40GP' }
]

const LOCATION_POOL = [
  {
    container: '洛阳市涧西区工业园',
    placing: '河南省洛阳市涧西区武汉路街道',
    unloading: '河南省洛阳市洛龙区古城街道',
    returning: '洛阳市瀍河区还箱堆场'
  },
  {
    container: '郑州市经开区物流园',
    placing: '河南省郑州市经开区经北六路',
    unloading: '河南省新乡市牧野区工业大道',
    returning: '郑州市中牟县还箱点'
  },
  {
    container: '西安国际港务区',
    placing: '陕西省西安市灞桥区港务大道',
    unloading: '陕西省咸阳市秦都区世纪大道',
    returning: '西安市未央区还箱堆场'
  }
]

const PEOPLE_POOL = [
  {
    scheduleId: 6001,
    scheduleName: '李四',
    managerId: 7001,
    orderManagerName: '王五',
    customerId: 8001,
    orderCreateUserName: '赵六',
    createUserName: '钱七'
  },
  {
    scheduleId: 6002,
    scheduleName: '孙八',
    managerId: 7002,
    orderManagerName: '周九',
    customerId: 8002,
    orderCreateUserName: '吴十',
    createUserName: '郑一'
  },
  {
    scheduleId: 6003,
    scheduleName: '冯二',
    managerId: 7003,
    orderManagerName: '陈三',
    customerId: 8003,
    orderCreateUserName: '褚四',
    createUserName: '卫五'
  }
]

/**
 * mock 模式下筛选下拉的选项，取自同一批模拟数据，
 * 保证选中值一定能筛到模拟运单（真实模式仍走后端接口）。
 */
export const mockWaybillFilterOptions = {
  shippers: SHIPPER_POOL.map((item) => ({ value: item.shipperId, label: item.shortName })),
  drivers: DRIVER_POOL.map((item) => ({ value: item.driverId, label: item.driverName })),
  vehicles: VEHICLE_POOL.map((item) => ({ value: item.vehicleId, label: item.vehicleNumber })),
  fleets: FLEET_POOL.map((item) => ({ value: item.fleetId, label: item.fleetName })),
  cabinets: CABINET_POOL.map((item) => ({ value: item.cabinetId, label: item.cabinetName })),
  schedules: PEOPLE_POOL.map((item) => ({ value: item.scheduleId, label: item.scheduleName })),
  sales: PEOPLE_POOL.map((item) => ({ value: item.managerId, label: item.orderManagerName })),
  customers: PEOPLE_POOL.map((item) => ({
    value: item.customerId,
    label: item.orderCreateUserName
  })),
  roles: [{ value: 1, label: '管理员' }]
}

/** 生成模拟运单：字段覆盖列表全部列，便于查看分页和列展示 */
function createGeneratedWaybill(index: number): WaybillDetail {
  const seq = index + 1
  const month = String((index % 3) + 1).padStart(2, '0')
  const day = String((index % 26) + 1).padStart(2, '0')
  const hour = String(8 + (index % 10)).padStart(2, '0')
  const minute = String((index * 7) % 60).padStart(2, '0')
  const shipper = SHIPPER_POOL[index % SHIPPER_POOL.length]!
  const driver = DRIVER_POOL[index % DRIVER_POOL.length]!
  const vehicle = VEHICLE_POOL[index % VEHICLE_POOL.length]!
  const fleet = FLEET_POOL[index % FLEET_POOL.length]!
  const cabinet = CABINET_POOL[index % CABINET_POOL.length]!
  const location = LOCATION_POOL[index % LOCATION_POOL.length]!
  const people = PEOPLE_POOL[index % PEOPLE_POOL.length]!
  const status: WaybillDetail['status'] =
    index % 3 === 0 ? 'transporting' : index % 3 === 1 ? 'completed' : 'waiting'
  const receiveAmount = 12000 + index * 731.5
  const payableAmount = Math.round(receiveAmount * 0.72 * 100) / 100
  const taxPoint = 9
  const taxAmount = Math.round(receiveAmount * 0.09 * 100) / 100
  const salaryAmount = Math.round(payableAmount * 0.36 * 100) / 100
  const carCostAmount = Math.round(payableAmount * 0.12 * 100) / 100
  const profitAmount = Math.round((receiveAmount - payableAmount - taxAmount) * 100) / 100
  const loadingAddress = `${location.placing}${seq}号`
  const unloadingAddress = `${location.unloading}${seq}号`
  return {
    waybillId: String(2000 + index),
    waybillNumber: `TYD2026${month}${String(300000 + index).padStart(6, '0')}`,
    status,
    orderNo: `TDD2026${month}${String(100000 + index).padStart(6, '0')}`,
    shipperId: shipper.shipperId,
    shipperName: shipper.shipperName,
    shortName: shipper.shortName,
    businessDate: `2026-${month}-${day}`,
    driverId: driver.driverId,
    driverName: driver.driverName,
    vehicleId: vehicle.vehicleId,
    vehicleNumber: vehicle.vehicleNumber,
    fleetId: fleet.fleetId,
    fleetName: fleet.fleetName,
    cabinetId: cabinet.cabinetId,
    cabinetName: cabinet.cabinetName,
    containerNumber: `TCLU${String(1000000 + index * 37)}`,
    leadSealNumber: `SEAL-${String(100000 + index * 13)}`,
    transportMode: index % 2 === 0 ? '集装箱运输' : '普货运输',
    transportModeCode: index % 2 === 0 ? 10 : 20,
    settleMode: index % 2 === 0 ? 10 : 20,
    payableCashAmount: Math.round(payableAmount * 0.6 * 100) / 100,
    payableOilCardAmount: Math.round(payableAmount * 0.4 * 100) / 100,
    payableAmount,
    receiveAmount,
    taxPoint,
    taxAmount,
    salaryAmount,
    carCostAmount,
    profitAmount,
    loadPoundListQuantity: 18000 + index * 37,
    unloadPoundListQuantity: 17900 + index * 35,
    containerLocation: location.container,
    placingLocation: loadingAddress,
    unloadingLocation: unloadingAddress,
    returnContainerLocation: location.returning,
    ...people,
    createUserRoleId: 1,
    createTime: `2026-${month}-${day} ${hour}:${minute}:00`,
    receiptAttachment: status === 'completed' ? unloadingVoucherImage : undefined,
    payStatus: status === 'completed' ? 20 : index % 3 === 0 ? 10 : 0,
    remark: `模拟运单 ${seq}`,
    goods: [
      {
        id: `g-${seq}-1`,
        name: '机械配件',
        category: '设备配件',
        quantity: 10 + (index % 5),
        unit: '箱'
      }
    ],
    stops: [
      {
        type: 'loading',
        address: loadingAddress,
        contactName: '张先生',
        contactPhone: '135****0001',
        expectedTime: `2026-${month}-${day} 09:00:00`
      },
      {
        type: 'unloading',
        address: unloadingAddress,
        contactName: '李女士',
        contactPhone: '175****0002',
        expectedTime: `2026-${month}-${day} 18:00:00`
      }
    ]
  }
}

// 第一批使用本地模拟数据，运单 ID 与移动端联测样例一致。
const BASE_WAYBILLS: WaybillDetail[] = [
  {
    waybillId: '1',
    waybillNumber: 'TYD202603250021',
    status: 'transporting',
    orderNo: 'DD202611281001',
    shipperId: 1001,
    shipperName: '洛阳精密机械有限公司',
    shortName: '精密机械',
    businessDate: '2026-03-24',
    driverId: 3001,
    fleetId: 5001,
    vehicleId: 4001,
    cabinetId: 9002,
    cabinetName: '40HQ',
    settleMode: 20,
    transportMode: '集装箱运输',
    transportModeCode: 10,
    fleetName: '淄博宏运车队',
    driverName: '张无忌',
    vehicleNumber: '豫C·K9632S',
    containerNumber: 'TCLU1234567',
    leadSealNumber: 'SEAL-0086231',
    payableCashAmount: 4800,
    payableOilCardAmount: 2000,
    payableAmount: 39800,
    receiveAmount: 48800,
    taxPoint: 9,
    taxAmount: 4392,
    salaryAmount: 12000,
    carCostAmount: 3200,
    profitAmount: 4970.65,
    loadPoundListQuantity: 18620,
    unloadPoundListQuantity: 18540,
    containerLocation: '洛阳市涧西区工业园',
    placingLocation: '河南省洛阳市涧西区武汉路街道',
    unloadingLocation: '河南省洛阳市洛龙区古城街道',
    returnContainerLocation: '洛阳市瀍河区还箱堆场',
    scheduleId: 6001,
    scheduleName: '李四',
    managerId: 7001,
    orderManagerName: '王五',
    customerId: 8001,
    orderCreateUserName: '赵六',
    createUserName: '张无忌',
    createUserRoleId: 1,
    payStatus: 0,
    createTime: '2026-03-24 15:25:46',
    remark: '客户要求上午到厂，注意时效。',
    goods: [
      { id: 'goods-1', name: '机械配件', category: '设备配件', quantity: 12, unit: '箱' },
      {
        id: 'goods-2',
        name: '轴承组件',
        category: '设备配件',
        quantity: 6,
        unit: '托',
        remark: '防潮'
      }
    ],
    stops: [
      {
        type: 'loading',
        address: '河南省洛阳市涧西区武汉路街道',
        contactName: '张先生',
        contactPhone: '135****0001',
        expectedTime: '2026-03-25 09:00:00',
        actualTime: '2026-03-25 09:15:00'
      },
      {
        type: 'unloading',
        address: '河南省洛阳市洛龙区古城街道',
        contactName: '李女士',
        contactPhone: '175****0002',
        expectedTime: '2026-03-26 18:00:00'
      }
    ],
    loadingVoucher: {
      submitter: '张无忌',
      submittedAt: '2026-03-25 09:20:00',
      images: [{ name: '装货确认单', url: loadingVoucherImage }]
    }
  },
  {
    waybillId: '2',
    waybillNumber: 'TYD202603250009',
    status: 'completed',
    orderNo: 'DD202611261003',
    shipperId: 1001,
    shipperName: '洛阳精密机械有限公司',
    shortName: '精密机械',
    businessDate: '2026-03-24',
    driverId: 3005,
    fleetId: 5001,
    vehicleId: 4005,
    cabinetId: 9001,
    cabinetName: '20GP',
    settleMode: 10,
    transportMode: '普货运输',
    transportModeCode: 20,
    payableCashAmount: 3600,
    payableOilCardAmount: 1500,
    payableAmount: 28500,
    receiveAmount: 36000,
    taxPoint: 9,
    taxAmount: 3240,
    salaryAmount: 9200,
    carCostAmount: 2600,
    profitAmount: 4260,
    loadPoundListQuantity: 16200,
    unloadPoundListQuantity: 16120,
    containerLocation: '郑州市经开区物流园',
    placingLocation: '河南省洛阳市涧西区武汉路街道河南柴油机重工有限责任公司',
    unloadingLocation: '河南省洛阳市洛龙区古城街道洛阳轴承控股有限公司（关林路店）',
    returnContainerLocation: '郑州市中牟县还箱点',
    scheduleId: 6002,
    scheduleName: '孙八',
    managerId: 7002,
    orderManagerName: '周九',
    customerId: 8002,
    orderCreateUserName: '吴十',
    createUserName: '欧锋',
    createUserRoleId: 1,
    receiptAttachment: unloadingVoucherImage,
    payStatus: 20,
    driverName: '欧锋',
    vehicleNumber: '豫C·K96328',
    createTime: '2026-03-24 10:12:00',
    goods: [],
    stops: [
      {
        type: 'loading',
        address: '河南省洛阳市涧西区武汉路街道河南柴油机重工有限责任公司',
        expectedTime: '2026-03-25 08:00:00',
        actualTime: '2026-03-25 08:05:00'
      },
      {
        type: 'unloading',
        address: '河南省洛阳市洛龙区古城街道洛阳轴承控股有限公司（关林路店）',
        expectedTime: '2026-03-26 12:00:00',
        actualTime: '2026-03-26 11:40:00'
      }
    ],
    loadingVoucher: {
      submitter: '欧锋',
      submittedAt: '2026-03-25 08:10:00',
      images: [{ name: '装货确认单', url: loadingVoucherImage }]
    },
    unloadingVoucher: {
      submitter: '欧锋',
      submittedAt: '2026-03-26 11:45:00',
      images: [{ name: '签收回单', url: unloadingVoucherImage }]
    }
  }
]

/** 列表用模拟数据：默认两条 + 自动生成的 40 条，保证分页有多页可翻 */
export const waybills: WaybillDetail[] = [
  ...BASE_WAYBILLS,
  ...Array.from({ length: GENERATED_WAYBILL_COUNT }, (_, index) => createGeneratedWaybill(index))
]

export const waybillList = waybills.map(
  ({ waybillId, waybillNumber, orderNo, shipperName, vehicleNumber, status }) => ({
    waybillId,
    waybillNumber,
    orderNo,
    shipperName,
    vehicleNumber,
    status: waybillStatusMeta[status]
  })
)

export function getWaybillDetail(waybillId: string): WaybillDetail | undefined {
  const record = dispatchRecords
    .all()
    .find(({ waybill }) => String(waybill.waybillId) === waybillId)
  if (!record) return waybills.find((waybill) => waybill.waybillId === waybillId)
  const { waybill, goods } = record
  const transportModes: Record<number, string> = { 10: '长途', 20: '短驳内部', 30: '短驳外部' }
  return {
    waybillId,
    waybillNumber: waybill.waybillNumber,
    status: 'waiting',
    orderNo: waybill.orderNo ?? '',
    shipperName: waybill.shipperName ?? '',
    transportMode: transportModes[waybill.transportMode ?? 0] ?? '',
    fleetName: waybill.fleetName,
    driverName: waybill.driverName ?? '',
    vehicleNumber: waybill.vehicleNumber ?? '',
    createTime: waybill.createTime ?? '',
    remark: waybill.remark,
    goods: goods.map((item) => ({
      id: String(item.orderGoodsId),
      name: item.name,
      unit: item.unit,
      category: '—',
      quantity: item.goodsQuantity,
      remark: item.remark
    })),
    stops: [
      { type: 'loading', address: waybill.placingLocation ?? '', expectedTime: waybill.loadTime },
      {
        type: 'unloading',
        address: waybill.unloadingLocation ?? '',
        expectedTime: waybill.unloadTime
      }
    ]
  }
}
