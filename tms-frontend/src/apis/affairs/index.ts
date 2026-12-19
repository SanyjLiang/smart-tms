import { useHttp } from '@/plugins/http'
import { USE_REAL_API } from '@/config/env'
import { useUserStore } from '@/stores/user'

/**
 * J6 基础资料服务（affairs）
 *
 * 服务地址：http://114.215.193.13:10089/affairs/doc.html
 * 前端通过 vite 代理 `/affairs` 访问（见 vite.config.ts）。
 *
 * 服务需要企业上下文（后端从登录态里取 enterpriseId）。开发环境使用 Mock 登录时，
 * mock 关闭（`VITE_USE_MOCK_API=false`）即切换到本文件中的接口，
 * 开关判定见 `src/config/env.ts`。
 */

const BASE = import.meta.env.VITE_AFFAIRS_URL as string

/** 基础资料是否使用真实接口 */
export const AFFAIRS_REAL_API = USE_REAL_API

export interface AffairsPage<T> {
  pageIndex: number
  pageSize: number
  total: number
  pages: number
  rows: T[]
}

export type AffairsRow = Record<string, any>

/**
 * 拆后端统一报文
 *
 * 注意：新增/修改/删除这类写接口成功时后端返回的是
 *   {code:10000, message:'操作成功', data:null}
 * data 为空不代表失败。之前这里只要 data 为空就抛错，导致
 * 「车队添加成功却弹红色提示」，页面上还会显示「操作成功」四个字。
 * 因此先看 code，code 通过后 data 为空按「无返回数据」处理。
 */
function unwrap<T>(res: { code?: number; data?: T; message?: string }, fallback: string): T {
  if (typeof res.code === 'number' && res.code !== 10000) {
    throw new Error(res.message || fallback)
  }
  if (res.data === undefined || res.data === null) {
    // 写接口：成功但没有 data，调用方也不需要返回值
    if (res.code === 10000) return {} as T
    throw new Error(res.message || fallback)
  }
  return res.data
}

function clean<T extends object>(data: T): Partial<T> {
  return Object.fromEntries(
    Object.entries(data).filter(
      ([, value]) => value !== undefined && value !== null && value !== ''
    )
  ) as Partial<T>
}

/** ID 列表：丢掉非法值，其余按字符串原样传给后端（雪花 ID 转 number 会丢精度） */
function idList(ids: string[]): string[] {
  return ids.map(idParam).filter((id): id is string => !!id)
}

/**
 * ID 类参数（负责人、主键）统一转成「纯数字字符串」
 *
 * 原因有两个：
 * 1. 后端是 Long。之前 `Number('M001')` 得到 NaN，query 里就成了 `managerId=NaN`，
 *    Spring 直接报 `Failed to convert value of type 'java.lang.String' to required type 'java.lang.Long'`；
 * 2. 员工 ID 是雪花 ID，超过 2^53，先转 number 会丢精度。传数字字符串让后端自己转 Long 最稳。
 *
 * 不是纯数字（占位值、空值）就返回 undefined，由 `clean` 丢掉这个参数。
 */
function idParam(value: unknown): string | undefined {
  if (value === undefined || value === null) return undefined
  const text = String(value).trim()
  return /^\d+$/.test(text) ? text : undefined
}

function toActionUser() {
  const now = new Date()
  const pad = (value: number) => String(value).padStart(2, '0')
  const user = useUserStore().user
  const userId = Number(user?.id)
  return {
    updateTime: `${now.getFullYear()}-${pad(now.getMonth() + 1)}-${pad(now.getDate())} ${pad(
      now.getHours()
    )}:${pad(now.getMinutes())}:${pad(now.getSeconds())}`,
    updateUserId: Number.isFinite(userId) && userId > 0 ? userId : 1,
    updateUserName: user?.username || 'admin'
  }
}

/* ============================ 司机 ============================ */

export async function listDrivers(query: Record<string, unknown>) {
  const res = await useHttp().post<AffairsPage<AffairsRow>>('/driver/page/query', query, {
    baseURL: BASE,
    showLoading: true
  })
  const page = unwrap(res, '查询司机列表失败')
  return {
    ...page,
    rows: (page.rows ?? []).map((row) => ({
      ...row,
      id: String(row.driverId ?? row.id ?? ''),
      driverName: row.driverName,
      idCardNo: row.drivingLicense ?? row.idCardNo ?? '',
      createTime: row.createTime ?? ''
    }))
  }
}

export async function saveDriver(data: Record<string, any>, driverId?: string) {
  const payload = clean({
    driverId: idParam(driverId),
    driverName: data.driverName,
    telephone: data.telephone,
    drivingLicense: data.idCardNo,
    shorthandCode: data.shorthandCode,
    businessMode: Number(data.businessMode ?? 1),
    vehicleClass: data.vehicleClass,
    homeAddress: data.homeAddress,
    remark: data.remark
  })
  const res = driverId
    ? await useHttp().post('/driver/update', payload, { baseURL: BASE, showLoading: true })
    : await useHttp().post('/driver/save', payload, { baseURL: BASE, showLoading: true })
  return unwrap(res, driverId ? '修改司机失败' : '新增司机失败')
}

export async function deleteDrivers(ids: string[]) {
  const driverIdList = idList(ids)
  if (!driverIdList.length) return
  const res = await useHttp().post(
    '/driver/batch/delete',
    { driverIdList },
    { baseURL: BASE, showLoading: true }
  )
  if (res.code !== 10000) throw new Error(res.message || '删除司机失败')
}

/* ============================ 车辆 ============================ */

export async function listVehicles(query: Record<string, unknown>) {
  // J6 当前实现未对这些可选筛选字段判空，统一兜底，覆盖车辆列表和车队选车。
  const payload = {
    ...query,
    vehicleKeyWords: query.vehicleKeyWords ?? '',
    vehicleType: query.vehicleType ?? '',
    enterpriseIdList: query.enterpriseIdList ?? []
  }
  const res = await useHttp().post<AffairsPage<AffairsRow>>('/vehicle/page/query', payload, {
    baseURL: BASE,
    showLoading: true
  })
  const page = unwrap(res, '查询车辆列表失败')
  const allRows = page.rows ?? []
  /*
   * 过滤逻辑删除的数据
   *
   * 删除接口是「逻辑删除」（删完 deletedFlag 变 true），但 /vehicle/page/query
   * 目前没有带 deleted_flag = 0 条件，删掉的车辆还会被查出来，
   * 表现就是「提示删除成功，列表里还在」。后端补条件前先在前端兜一层。
   */
  const aliveRows = allRows.filter((row) => row.deletedFlag !== true)
  return {
    ...page,
    total: Math.max((page.total ?? allRows.length) - (allRows.length - aliveRows.length), 0),
    rows: aliveRows.map((row) => ({
      ...row,
      id: String(row.vehicleId ?? row.id ?? ''),
      plateColor:
        row.vehiclePlateColorCode === 2
          ? '黄色'
          : row.vehiclePlateColorCode === 3
            ? '绿色'
            : '蓝色',
      driverName: row.driverName ?? row.driverNames ?? '',
      bracketNo: row.bracketNo ?? '',
      createTime: row.createTime ?? ''
    }))
  }
}

export async function saveVehicle(data: Record<string, any>, vehicleId?: string) {
  const colorCode =
    data.plateColor === '黄色'
      ? 2
      : data.plateColor === '绿色'
        ? 3
        : Number(data.vehiclePlateColorCode ?? 1)
  const payload = clean({
    vehicleId: idParam(vehicleId),
    vehicleNumber: data.vehicleNumber,
    vehicleType: data.vehicleType,
    vehiclePlateColorCode: colorCode,
    businessMode: Number(data.businessMode ?? 1),
    owner: data.owner,
    ownerType: Number(data.ownerType ?? (data.owner === '个人车主' ? 1 : 2)),
    vin: data.vin,
    model: data.model,
    bracketId: idParam(data.bracketId),
    managerId: idParam(data.managerId),
    remark: data.remark
  })
  const res = vehicleId
    ? await useHttp().put('/vehicle/modify-vehicle', payload, {
        baseURL: BASE,
        showLoading: true
      })
    : await useHttp().post('/vehicle/add-vehicle', payload, {
        baseURL: BASE,
        showLoading: true
      })
  return unwrap(res, vehicleId ? '修改车辆失败' : '新增车辆失败')
}

export async function deleteVehicles(ids: string[]) {
  const vehicleIdList = idList(ids)
  if (!vehicleIdList.length) return
  const res = await useHttp().post(
    '/vehicle/batch/delete',
    { vehicleIdList },
    { baseURL: BASE, params: { vehicleIdList: vehicleIdList.join(',') }, showLoading: true }
  )
  if (res.code !== 10000) throw new Error(res.message || '删除车辆失败')
}

/* ============================ 挂车 ============================ */

export async function listTrailers(query: Record<string, unknown>) {
  const res = await useHttp().post<AffairsPage<AffairsRow>>('/trailer/page/query', query, {
    baseURL: BASE,
    showLoading: true
  })
  const page = unwrap(res, '查询挂车列表失败')
  return {
    ...page,
    rows: (page.rows ?? []).map((row) => ({
      ...row,
      id: String(row.bracketId ?? row.id ?? ''),
      bracketNo: row.bracketNo ?? '',
      owner: row.ownerName ?? row.owner ?? '',
      createTime: row.createTime ?? ''
    }))
  }
}

export async function saveTrailer(data: Record<string, any>, bracketId?: string) {
  const params = clean({
    bracketId: idParam(bracketId),
    bracketNo: data.bracketNo,
    type: data.type,
    businessMode: Number(data.businessMode ?? 1),
    managerId: idParam(data.managerId)
  })
  const res = await useHttp().post(bracketId ? '/trailer/update' : '/trailer/save', undefined, {
    baseURL: BASE,
    params,
    showLoading: true
  })
  if (res.code !== 10000)
    throw new Error(res.message || (bracketId ? '修改挂车失败' : '新增挂车失败'))
}

export async function deleteTrailers(ids: string[]) {
  const trailerIds = idList(ids)
  if (!trailerIds.length) return
  const res = await useHttp().post(
    '/trailer/batch/delete',
    { trailerIds, ...toActionUser() },
    { baseURL: BASE, showLoading: true }
  )
  if (res.code !== 10000) throw new Error(res.message || '删除挂车失败')
}

/* ============================ 车队 ============================ */

export async function listFleets(query: Record<string, unknown>) {
  const res = await useHttp().get<AffairsPage<AffairsRow>>('/team/fleet/page', query, {
    baseURL: BASE,
    showLoading: true
  })
  const page = unwrap(res, '查询车队列表失败')
  return {
    ...page,
    rows: (page.rows ?? []).map((row) => ({
      ...row,
      id: String(row.fleetId ?? row.teamId ?? row.id ?? ''),
      fleetName: row.fleetName,
      registerArea: [row.provinceName, row.cityName, row.districtName].filter(Boolean).join(''),
      createTime: row.createTime ?? ''
    }))
  }
}

export async function getFleetDetail(id: string) {
  const res = await useHttp().get<AffairsRow>(`/team/fleet/detail/${id}`, undefined, {
    baseURL: BASE,
    showLoading: true
  })
  const row = unwrap(res, '查询车队详情失败')
  return {
    ...row,
    id: String(row.fleetId ?? id),
    registerArea: [row.provinceName, row.cityName, row.districtName].filter(Boolean).join('')
  }
}

export async function saveFleet(data: Record<string, any>, fleetId?: string) {
  const payload = clean({
    fleetId: idParam(fleetId),
    fleetName: data.fleetName,
    shorthandCode: data.shorthandCode,
    captainName: data.captainName,
    captainPhone: data.captainPhone,
    captainIdCard: data.captainIdCard,
    managerId: idParam(data.managerId),
    provinceName: data.registerArea,
    remark: data.remark
  })
  const res = await useHttp().post(fleetId ? '/team/fleet/update' : '/team/fleet/add', payload, {
    baseURL: BASE,
    showLoading: true
  })
  return unwrap(res, fleetId ? '修改车队失败' : '新增车队失败')
}

export async function deleteFleets(ids: string[]) {
  const teamIds = idList(ids)
  if (!teamIds.length) return
  const res = await useHttp().post(
    '/team/modify/remove-teams',
    { teamIds },
    { baseURL: BASE, showLoading: true }
  )
  if (res.code !== 10000) throw new Error(res.message || '删除车队失败')
}

export async function listFleetDrivers(fleetId: string, query: Record<string, unknown> = {}) {
  const res = await useHttp().get<AffairsPage<AffairsRow>>(
    '/team/fleet/driver/page',
    { fleetId, pageIndex: 1, pageSize: 200, ...query },
    { baseURL: BASE, showLoading: true }
  )
  const page = unwrap(res, '查询车队司机失败')
  return {
    ...page,
    rows: (page.rows ?? []).map((row) => ({
      ...row,
      id: String(row.fleetItemId ?? row.driverId ?? ''),
      driverId: String(row.driverId ?? ''),
      idCardNo: row.drivingLicense ?? row.idCardNo ?? '',
      bindTime: row.createTime ?? ''
    }))
  }
}

export async function addFleetDrivers(fleetId: string, driverIds: Array<string | number>) {
  const res = await useHttp().post(
    '/team/fleet/driver/add',
    { fleetId, driverIdList: driverIds.map(String) },
    { baseURL: BASE, showLoading: true }
  )
  if (res.code !== 10000) throw new Error(res.message || '绑定司机失败')
}

export async function removeFleetDriver(fleetItemId: string) {
  const res = await useHttp().delete(
    '/team/fleet/driver/remove',
    { fleetItemId },
    { baseURL: BASE, showLoading: true }
  )
  if (res.code !== 10000) throw new Error(res.message || '解绑司机失败')
}

export async function listFleetVehicles(fleetId: string, query: Record<string, unknown> = {}) {
  const res = await useHttp().get<AffairsPage<AffairsRow>>(
    '/team/bind/vehicle/query-list',
    { teamId: fleetId, pageIndex: 1, pageSize: 200, ...query },
    { baseURL: BASE, showLoading: true }
  )
  const page = unwrap(res, '查询车队车辆失败')
  return {
    ...page,
    rows: (page.rows ?? []).map((row) => ({
      ...row,
      id: String(row.teamItemId ?? row.vehicleId ?? ''),
      vehicleId: String(row.vehicleId ?? ''),
      bindTime: row.bindTime ?? row.createTime ?? ''
    }))
  }
}

export async function addFleetVehicles(fleetId: string, vehicleIds: Array<string | number>) {
  const res = await useHttp().post(
    '/team/bind/vehicle/add-vehicles',
    { teamId: fleetId, vehicleIds: vehicleIds.map(String) },
    { baseURL: BASE, showLoading: true }
  )
  if (res.code !== 10000) throw new Error(res.message || '绑定车辆失败')
}

export async function removeFleetVehicles(fleetId: string, vehicleIds: Array<string | number>) {
  const res = await useHttp().post(
    '/team/bind/vehicle/remove-vehicles',
    { teamId: fleetId, vehicleIds: vehicleIds.map(String) },
    { baseURL: BASE, showLoading: true }
  )
  if (res.code !== 10000) throw new Error(res.message || '解绑车辆失败')
}

/** 车辆下拉选项 */
export interface VehicleOption {
  /** 雪花 ID 按字符串给（转 number 会丢精度） */
  value: string
  label: string
  vehicleNumber: string
}

/** 后端车辆行（字段以实际返回为准，这里做兼容读取） */
interface RawVehicle {
  vehicleId?: number
  id?: number
  vehicleNumber?: string
  plateNumber?: string
  /** 逻辑删除标记；后端列表目前不过滤，需要前端自己排除 */
  deletedFlag?: boolean
}

/**
 * 拉取车辆下拉（最多 200 条）
 * 失败不抛错，避免影响基础资料页本身
 */
export async function listVehicleOptions(): Promise<VehicleOption[]> {
  try {
    const res = await useHttp().post<{ rows?: RawVehicle[] }>(
      '/vehicle/page/query',
      {
        pageIndex: 1,
        pageSize: 200,
        // 后端实现里 enterpriseIdList / vehicleType 为空会 NPE，这里补空值兜底
        enterpriseIdList: [],
        vehicleType: '',
        vehicleKeyWords: ''
      },
      { baseURL: BASE, showLoading: false }
    )
    const rows = res.data?.rows ?? []
    return rows
      /*
       * 排除已删除车辆
       *
       * /vehicle/page/query 没有 deleted_flag = 0 条件，删掉的车（deletedFlag=true）
       * 还会被返回，之前维修/保养的车辆下拉里能看到已删除的车。
       */
      .filter((row) => row.deletedFlag !== true)
      .map((row) => {
        /*
         * 车辆 ID 是 19 位雪花 ID，必须保持字符串。
         * 之前这里写 Number(...)，2132281093465903105 会被截成 ...000，
         * 保存维修/保险时后端就查不到这台车，报「维修车辆不存在或已删除」。
         */
        const id = idParam(row.vehicleId ?? row.id)
        const number = String(row.vehicleNumber ?? row.plateNumber ?? '')
        return { value: id ?? '', label: number || `车辆#${id}`, vehicleNumber: number }
      })
      .filter((item) => !!item.value)
  } catch {
    return []
  }
}
