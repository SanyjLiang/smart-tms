import { createLocalTable, type LocalTable } from '@/utils/local-store'

/**
 * 车队数据层（演示用 localStorage）
 *
 * 三张关联表用 `fleetId` 串起来，等同于后端的车队-司机 / 车队-车辆 / 车队-银行卡中间表。
 * TODO 接口就绪后替换为 /team/fleet/*（联调环境已提供车队、绑定车辆相关接口，司机绑定待确认）
 */

/** 车队 */
export interface FleetRow {
  id: string
  shorthandCode: string
  fleetName: string
  captainName: string
  captainPhone: string
  captainIdCard: string
  managerName: string
  registerArea: string
  auditStatus: number
  remark: string
  createUserName?: string
  createTime: string
}

/** 车队-司机绑定 */
export interface FleetDriverRow {
  id: string
  fleetId: string
  driverId: string
  driverName: string
  telephone: string
  idCardNo: string
  bindTime: string
}

/** 车队-车辆绑定 */
export interface FleetVehicleRow {
  id: string
  fleetId: string
  vehicleId?: string
  vehicleNumber: string
  driverName: string
  bindTime: string
}

/** 车队-银行卡 */
export interface FleetBankRow {
  id: string
  fleetId: string
  bankType: number
  accountName: string
  bankAccount: string
  bankBranchName: string
  defaultFlag: number
  bindTime: string
}

/** 银行类型 */
export const BANK_TYPE_OPTIONS = [
  { value: 1, label: '工商银行' },
  { value: 2, label: '建设银行' },
  { value: 3, label: '农业银行' },
  { value: 4, label: '中国银行' },
  { value: 5, label: '交通银行' },
  { value: 6, label: '其他' }
]

/** 银行类型文案 */
export const bankTypeText = (value: unknown) =>
  BANK_TYPE_OPTIONS.find((item) => item.value === Number(value))?.label ?? '—'

function fleetSeed(): FleetRow[] {
  return [
    {
      id: 'FLEET001',
      shorthandCode: 'HYSD',
      fleetName: '杭州运顺车队',
      captainName: '无忌',
      captainPhone: '13800138001',
      captainIdCard: '330106199001011234',
      managerName: '杨逍',
      registerArea: '浙江省杭州市余杭区',
      auditStatus: 2,
      remark: '自有车队，主营华东干线',
      createTime: '2026-11-02 09:10:00'
    },
    {
      id: 'FLEET002',
      shorthandCode: 'NBGQ',
      fleetName: '宁波港区车队',
      captainName: '张翠山',
      captainPhone: '13800138002',
      captainIdCard: '330206199203054321',
      managerName: '殷素素',
      registerArea: '浙江省宁波市北仑区',
      auditStatus: 2,
      remark: '港口短驳为主',
      createTime: '2026-11-05 14:20:00'
    },
    {
      id: 'FLEET003',
      shorthandCode: 'ZZTY',
      fleetName: '郑州天运车队',
      captainName: '成昆',
      captainPhone: '13800138003',
      captainIdCard: '410105198812127777',
      managerName: '谢逊',
      registerArea: '河南省郑州市管城区',
      auditStatus: 1,
      remark: '新签车队，待审核',
      createTime: '2026-11-20 10:00:00'
    }
  ]
}

function driverSeed(): FleetDriverRow[] {
  return [
    {
      id: 'FD001',
      fleetId: 'FLEET001',
      driverId: 'D1001',
      driverName: '无忌',
      telephone: '13800138001',
      idCardNo: '330106199001011234',
      bindTime: '2026-11-02 09:30:00'
    },
    {
      id: 'FD002',
      fleetId: 'FLEET001',
      driverId: 'D1002',
      driverName: '杨逍',
      telephone: '13800138004',
      idCardNo: '330106199105061111',
      bindTime: '2026-11-06 11:00:00'
    },
    {
      id: 'FD003',
      fleetId: 'FLEET002',
      driverId: 'D1003',
      driverName: '张翠山',
      telephone: '13800138002',
      idCardNo: '330206199203054321',
      bindTime: '2026-11-05 15:00:00'
    }
  ]
}

function vehicleSeed(): FleetVehicleRow[] {
  return [
    {
      id: 'FV001',
      fleetId: 'FLEET001',
      vehicleNumber: '川GS1022',
      driverName: '无忌',
      bindTime: '2026-11-02 09:40:00'
    },
    {
      id: 'FV002',
      fleetId: 'FLEET002',
      vehicleNumber: '豫A88888',
      driverName: '张翠山',
      bindTime: '2026-11-05 15:30:00'
    }
  ]
}

function bankSeed(): FleetBankRow[] {
  return [
    {
      id: 'FB001',
      fleetId: 'FLEET001',
      bankType: 1,
      accountName: '杭州运顺车队',
      bankAccount: '6222021001099988888',
      bankBranchName: '工商银行杭州余杭支行',
      defaultFlag: 1,
      bindTime: '2026-11-02 10:00:00'
    }
  ]
}

export const fleetTable = createLocalTable<FleetRow>('tms:fleet:v1', fleetSeed)
export const fleetDriverTable: LocalTable<FleetDriverRow> = createLocalTable(
  'tms:fleet-driver:v1',
  driverSeed
)
export const fleetVehicleTable: LocalTable<FleetVehicleRow> = createLocalTable(
  'tms:fleet-vehicle:v1',
  vehicleSeed
)
export const fleetBankTable: LocalTable<FleetBankRow> = createLocalTable(
  'tms:fleet-bank:v1',
  bankSeed
)
