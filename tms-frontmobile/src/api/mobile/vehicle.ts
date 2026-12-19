import type { BackendPage } from '@/api/business/http'
import type { TrailerFormModel, VehicleFormModel } from '@/components/vehicle-form/types'
import type { PageQuery } from '@/types/mobile'
import { callApi, clone, paginate } from '@/api/business/http'
import { commonGet } from '@/api/core/endpoint-probe'
import { exactIntegerResponse, int64Body } from '@/api/core/exact-json'
import alovaInstance from '@/api/core/instance'

/**
 * 车辆 / 挂车接口（契约对齐 `D:\API\c2.openapi.json`）。
 *
 * 开发期沿用项目既有约定：`VITE_USE_MOCK !== 'false'` 时走本地种子数据，
 * 这样不依赖尚未部署的 c2 mock 也能联调 UI；联调时把 `VITE_USE_MOCK` 设为
 * false 即切到真实 `/vehicle`、`/bracket` 接口。
 */

export interface VehicleListItem {
  id: string
  plateNo: string
  trailerPlateNo?: string
  vehicleType?: string
  ownerName?: string
  driverName?: string
  auditStatus?: string
}

export interface TrailerListItem {
  id: string
  plateNo: string
  trailerType?: string
  ownerName?: string
  auditStatus?: string
}

export interface TrailerSelectOption {
  label: string
  value: string
}

interface C2Envelope<T> {
  code: number
  message?: string
  msg?: string
  data: T
}

async function unwrap<T>(request: PromiseLike<C2Envelope<T>>): Promise<T> {
  const res = await request
  if (res.code !== 10000)
    throw new Error(res.message || res.msg || '请求失败')
  return res.data
}

const VEHICLE_STORAGE_KEY = 'tms.c2.vehicle.form.v1'
const TRAILER_STORAGE_KEY = 'tms.c2.trailer.form.v1'

const VEHICLE_SEEDS: VehicleFormModel[] = [
  {
    ...createVehicleSeed('v1001', '晋A88888', '晋A12345挂'),
    vehicleType: '重型半挂牵引车',
    owner: '张师傅',
    plateColor: '黄色',
    energyType: '柴油',
    nature: '货运',
    registerDate: '2023-03-12',
    issueDate: '2023-03-15',
    grossMass: '25000',
    curbWeight: '9800',
    vehicleTonnage: '18000',
    tractionWeight: '35000',
    vin: 'LZGJL4V40PX000001',
    engineNumber: 'WP13.480E50',
    issuingOrganizations: '山西省太原市公安局交通警察支队',
    auditStatus: 'approved',
  },
  {
    ...createVehicleSeed('v1002', '晋A66666', ''),
    vehicleType: '中型厢式货车',
    owner: '李师傅',
    plateColor: '蓝色',
    energyType: '纯电动',
    nature: '货运',
    registerDate: '2024-06-01',
    issueDate: '2024-06-03',
    grossMass: '12000',
    curbWeight: '6200',
    vehicleTonnage: '5800',
    vin: 'LFNA4LCA1RX000002',
    engineNumber: 'TZ180XS',
    issuingOrganizations: '山西省太原市公安局交通警察支队',
    auditStatus: 'pending',
  },
]

const TRAILER_SEEDS: TrailerFormModel[] = [
  {
    ...createTrailerSeed('t1001', '晋A12345挂', '张师傅'),
    vehicleType: '挂车',
    plateColor: '黄色',
    nature: '货运',
    tonnage: '30000',
    weight: '9500',
    vin: 'LA99FRZ30P0000001',
    registerDate: '2023-04-01',
    issueDate: '2023-04-03',
    auditStatus: 'approved',
  },
  {
    ...createTrailerSeed('t1002', '晋A67890挂', '李师傅'),
    vehicleType: '挂车',
    plateColor: '黄色',
    nature: '货运',
    tonnage: '28000',
    weight: '8800',
    vin: 'LA99FRZ30P0000002',
    registerDate: '2022-09-18',
    issueDate: '2022-09-20',
    auditStatus: 'approved',
  },
]

function createVehicleSeed(id: string, plateNo: string, trailerPlateNo: string): VehicleFormModel {
  return {
    id,
    districtName: '山西省/太原市/小店区',
    auditExpireDate: '2027-03-12',
    trailerId: '',
    trailerPlateNo,
    model: '陕汽德龙 X5000',
    engineNumber: '',
    registrationCertNo: '',
    remark: '',
    drivingLicenseFile: '',
    drivingLicenseCopyFile: '',
    plateNo,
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

function createTrailerSeed(id: string, plateNo: string, owner: string): TrailerFormModel {
  return {
    id,
    plateNo,
    owner,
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
    shorthandCode: plateNo,
    businessMode: '1',
    managerId: '',
    auditStatus: '',
  }
}

function readModels<T>(key: string, seeds: T[]): T[] {
  try {
    const raw = uni.getStorageSync(key) as unknown
    if (raw) {
      const parsed = typeof raw === 'string' ? JSON.parse(raw) : raw
      if (Array.isArray(parsed) && parsed.length)
        return parsed as T[]
    }
  }
  catch {
    // 本地缓存损坏时回落到种子
  }
  writeModels(key, seeds)
  return clone(seeds)
}

function writeModels<T>(key: string, rows: T[]) {
  try {
    uni.setStorageSync(key, clone(rows))
  }
  catch {
    // 存储不可用时仅保留本次内存数据
  }
}

function auditFromNumber(value: unknown): string {
  const status = Number(value)
  if (status === 2)
    return 'approved'
  if (status === 3)
    return 'rejected'
  return 'pending'
}

function auditFromAny(value: unknown): string {
  if (value === 'pending' || value === 'approved' || value === 'rejected')
    return value
  return value == null || value === '' ? '' : auditFromNumber(value)
}

function plateColorToCode(color: string): number {
  return ({ 蓝色: 1, 黄色: 2, 绿色: 3, 白色: 4, 黑色: 5 } as Record<string, number>)[color] || 2
}

function plateColorFromCode(code: unknown): string {
  const map: Record<string, string> = { 1: '蓝色', 2: '黄色', 3: '绿色', 4: '白色', 5: '黑色' }
  return map[String(code)] || '黄色'
}

function plateColorFromAny(value: unknown): string {
  if (value == null || value === '')
    return '黄色'
  const text = String(value)
  if (['1', '2', '3', '4', '5'].includes(text))
    return plateColorFromCode(text)
  if (['蓝色', '黄色', '绿色', '白色', '黑色'].includes(text))
    return text
  return '黄色'
}

function vehicleListItem(model: VehicleFormModel): VehicleListItem {
  return {
    id: model.id,
    plateNo: model.plateNo,
    trailerPlateNo: model.trailerPlateNo,
    vehicleType: model.vehicleType,
    ownerName: model.owner,
    driverName: model.driverName,
    auditStatus: model.auditStatus || 'pending',
  }
}

function trailerListItem(model: TrailerFormModel): TrailerListItem {
  return {
    id: model.id,
    plateNo: model.plateNo,
    trailerType: model.vehicleType,
    ownerName: model.owner,
    auditStatus: model.auditStatus || 'pending',
  }
}

function matchKeyword(text: string, keyword?: string): boolean {
  return !keyword || text.includes(keyword)
}

/* ---------------- 车辆 ---------------- */

export function fetchVehiclePage(query: PageQuery & { keyword?: string, auditStatus?: number }): Promise<{ rows: VehicleListItem[], total: number }> {
  return callApi(
    () => {
      const rows = readModels(VEHICLE_STORAGE_KEY, VEHICLE_SEEDS)
        .filter(item => matchKeyword(`${item.plateNo}${item.trailerPlateNo}${item.owner}`, query.keyword)
          && (query.auditStatus == null || item.auditStatus === auditFromNumber(query.auditStatus)))
        .map(vehicleListItem)
      const page = paginate(rows, query.pageIndex, query.pageSize)
      return { rows: page.list, total: page.total }
    },
    async () => {
      const data = await unwrap(alovaInstance.Get<C2Envelope<any>>('/vehicle', {
        ...exactIntegerResponse,
        params: {
          pageIndex: query.pageIndex,
          pageSize: query.pageSize,
          keywords: query.keyword,
          auditStatus: query.auditStatus,
        },
      }))
      return {
        rows: (data?.rows ?? []).map((item: any) => ({
          id: String(item.vehicleId ?? ''),
          plateNo: item.vehicleCard ?? '',
          trailerPlateNo: item.trailerCard ?? '',
          vehicleType: item.vehicleType ?? '',
          ownerName: item.ownerName ?? '',
          driverName: item.driverName ?? '',
          auditStatus: auditFromAny(item.auditStatus),
        })),
        total: Number(data?.total ?? 0),
      }
    },
  )
}

export function fetchVehicleDetail(id: string): Promise<VehicleFormModel> {
  return callApi(
    () => {
      const hit = readModels(VEHICLE_STORAGE_KEY, VEHICLE_SEEDS).find(item => item.id === id)
      if (!hit)
        throw new Error('车辆不存在')
      return clone(hit)
    },
    async () => {
      const data = await unwrap(alovaInstance.Get<C2Envelope<any>>('/vehicle/query-one', { ...exactIntegerResponse, params: { vehicleId: id } }))
      return fromVehicleDto(data)
    },
  )
}

export function saveVehicle(model: VehicleFormModel): Promise<string> {
  return callApi(
    () => {
      const rows = readModels(VEHICLE_STORAGE_KEY, VEHICLE_SEEDS)
      const id = model.id || `v${Date.now()}`
      const record: VehicleFormModel = {
        ...clone(model),
        id,
        auditStatus: model.auditStatus || 'pending',
      }
      const index = rows.findIndex(item => item.id === id)
      if (index >= 0)
        rows[index] = record
      else rows.unshift(record)
      writeModels(VEHICLE_STORAGE_KEY, rows)
      return id
    },
    async () => {
      const payload = toVehicleDto(model)
      if (model.id) {
        await unwrap(alovaInstance.Put<C2Envelope<number>>('/vehicle', int64Body({ ...payload, vehicleId: model.id }, ['vehicleId'])))
        return model.id
      }
      const created = await unwrap(alovaInstance.Post<C2Envelope<number>>('/vehicle', payload, exactIntegerResponse))
      return String(created)
    },
  )
}

export function deleteVehicleById(id: string): Promise<void> {
  return callApi(
    () => {
      const rows = readModels(VEHICLE_STORAGE_KEY, VEHICLE_SEEDS).filter(item => item.id !== id)
      writeModels(VEHICLE_STORAGE_KEY, rows)
    },
    async () => {
      await unwrap(alovaInstance.Delete<C2Envelope<boolean>>('/vehicle/remove-vehicle', {
        data: [Number(id)],
      }))
    },
  )
}

/* ---------------- 挂车 ---------------- */

export function fetchTrailerPage(query: PageQuery & { keyword?: string }): Promise<{ rows: TrailerListItem[], total: number }> {
  return callApi(
    () => {
      const rows = readModels(TRAILER_STORAGE_KEY, TRAILER_SEEDS)
        .filter(item => matchKeyword(`${item.plateNo}${item.owner}`, query.keyword))
        .map(trailerListItem)
      const page = paginate(rows, query.pageIndex, query.pageSize)
      return { rows: page.list, total: page.total }
    },
    async () => {
      const data = await unwrap(alovaInstance.Get<C2Envelope<any>>('/bracket/list', {
        ...exactIntegerResponse,
        params: {
          pageIndex: query.pageIndex,
          pageSize: query.pageSize,
          keyWords: query.keyword,
        },
      }))
      return {
        rows: (data?.rows ?? []).map((item: any) => ({
          id: String(item.bracketId ?? ''),
          plateNo: item.bracketNo ?? '',
          trailerType: item.type ?? '',
          ownerName: item.ownerName ?? item.managerName ?? '',
          auditStatus: auditFromAny(item.auditStatus),
        })),
        total: Number(data?.total ?? 0),
      }
    },
  )
}

export function fetchTrailerDetail(id: string): Promise<TrailerFormModel> {
  return callApi(
    () => {
      const hit = readModels(TRAILER_STORAGE_KEY, TRAILER_SEEDS).find(item => item.id === id)
      if (!hit)
        throw new Error('挂车不存在')
      return clone(hit)
    },
    async () => {
      const data = await unwrap(alovaInstance.Get<C2Envelope<any>>('/bracket/query-by-id', { ...exactIntegerResponse, params: { bracketId: id } }))
      return fromTrailerDto(data)
    },
  )
}

export function saveTrailer(model: TrailerFormModel): Promise<string> {
  return callApi(
    () => {
      const rows = readModels(TRAILER_STORAGE_KEY, TRAILER_SEEDS)
      const id = model.id || `t${Date.now()}`
      const record: TrailerFormModel = {
        ...clone(model),
        id,
        shorthandCode: model.shorthandCode || model.plateNo,
        auditStatus: model.auditStatus || 'pending',
      }
      const index = rows.findIndex(item => item.id === id)
      if (index >= 0)
        rows[index] = record
      else rows.unshift(record)
      writeModels(TRAILER_STORAGE_KEY, rows)
      return id
    },
    async () => {
      const payload = toTrailerDto(model)
      if (model.id) {
        await unwrap(alovaInstance.Put<C2Envelope<string>>('/bracket/modify', { ...payload, bracketId: model.id }))
        return model.id
      }
      return unwrap(alovaInstance.Post<C2Envelope<string>>('/bracket/add', payload))
    },
  )
}

export function deleteTrailerById(id: string): Promise<void> {
  return callApi(
    () => {
      const rows = readModels(TRAILER_STORAGE_KEY, TRAILER_SEEDS).filter(item => item.id !== id)
      writeModels(TRAILER_STORAGE_KEY, rows)
    },
    async () => {
      await unwrap(alovaInstance.Delete<C2Envelope<string>>('/bracket/remove', {
        params: { bracketId: id },
      }))
    },
  )
}

/** 「绑定挂车」可选项：只返回审核通过且可用的挂车 */
export function fetchTrailerOptions(): Promise<TrailerSelectOption[]> {
  return callApi(
    () => readModels(TRAILER_STORAGE_KEY, TRAILER_SEEDS)
      .filter(item => item.auditStatus === 'approved' || !item.auditStatus)
      .map(item => ({ label: item.plateNo, value: item.plateNo })),
    async () => {
      // 按 C8 规范走 data-selection/query-trailer
      const res = await commonGet<BackendPage<any>>('trailerNames', { pageIndex: 1, pageSize: 100 })
      const rows = res?.data?.rows ?? []
      return rows.map((item: any) => ({
        label: item.bracketNo ?? item.trailerNo ?? item.plateNo ?? '',
        value: item.bracketNo ?? item.trailerNo ?? item.plateNo ?? '',
      }))
    },
  )
}

export function auditVehicle(id: string, auditStatus: 2 | 3, auditRemark: string) {
  return callApi(() => {
    const rows = readModels(VEHICLE_STORAGE_KEY, VEHICLE_SEEDS)
    const row = rows.find(item => item.id === id)
    if (row?.auditStatus !== 'pending')
      throw new Error('车辆审核状态已变更，请刷新列表')
    row.auditStatus = auditFromNumber(auditStatus)
    writeModels(VEHICLE_STORAGE_KEY, rows)
  }, async () => {
    const data = await unwrap(alovaInstance.Put<C2Envelope<boolean>>('/vehicle/audit', int64Body({
      vehicleIdList: [id],
      auditStatus,
      auditRemark,
    }, ['vehicleIdList'])))
    if (data !== true)
      throw new Error('车辆证件审核失败')
  })
}

export function auditTrailer(id: string, auditStatus: 2 | 3, auditRemark: string) {
  return callApi(() => {
    const rows = readModels(TRAILER_STORAGE_KEY, TRAILER_SEEDS)
    const row = rows.find(item => item.id === id)
    if (row?.auditStatus !== 'pending')
      throw new Error('挂车审核状态已变更，请刷新列表')
    row.auditStatus = auditFromNumber(auditStatus)
    writeModels(TRAILER_STORAGE_KEY, rows)
  }, async () => {
    await unwrap(alovaInstance.Put<C2Envelope<unknown>>('/bracket/audit', { bracketId: id, auditStatus, auditRemark }))
  })
}

/* ---------------- DTO 映射 ---------------- */

function fromVehicleDto(dto: any): VehicleFormModel {
  const model = createVehicleSeed(String(dto?.vehicleId ?? dto?.vehicle_id ?? ''), dto?.vehicleNumber ?? dto?.vehicle_number ?? '', dto?.bracketId ?? dto?.bracket_id ?? '')
  return {
    ...model,
    id: String(dto?.vehicleId ?? dto?.vehicle_id ?? ''),
    districtName: dto?.districtName ?? dto?.district_name ?? '',
    auditExpireDate: dto?.vehicleAuditExpireDate ?? dto?.vehicle_audit_expire_date ?? '',
    trailerId: dto?.bracketId ?? dto?.bracket_id ?? '',
    trailerPlateNo: dto?.bracketNo ?? dto?.bracketId ?? dto?.bracket_id ?? '',
    model: dto?.model ?? '',
    engineNumber: dto?.engineNumber ?? dto?.engine_number ?? '',
    registrationCertNo: dto?.vehicleRegistrationCertificateNo ?? dto?.vehicle_registration_certificate_no ?? '',
    remark: dto?.remark ?? '',
    drivingLicenseFile: dto?.drivingLicenseAttachment ?? dto?.driving_license_attachment ?? '',
    drivingLicenseCopyFile: dto?.drivingLicenseEctypeAttachment ?? dto?.driving_license_ectype_attachment ?? '',
    plateNo: dto?.vehicleNumber ?? dto?.vehicle_number ?? '',
    plateColor: plateColorFromAny(dto?.vehiclePlateColorCode ?? dto?.vehicle_plate_color_code),
    vehicleType: dto?.vehicleType ?? dto?.vehicle_type ?? '',
    vin: dto?.vin ?? '',
    issuingOrganizations: dto?.issuingOrganizations ?? dto?.issuing_organizations ?? '',
    registerDate: dto?.registerDate ?? dto?.register_date ?? '',
    issueDate: dto?.issueDate ?? dto?.issue_date ?? '',
    grossMass: dto?.grossMass ?? dto?.gross_mass ?? '',
    curbWeight: dto?.curbWeight ?? dto?.curb_weight ?? '',
    vehicleTonnage: dto?.vehicleTonnage ?? dto?.vehicle_tonnage ?? '',
    tractionWeight: dto?.tractionWeight ?? dto?.traction_weight ?? '',
    gabarite: dto?.gabarite ?? '',
    energyType: dto?.vehicleEnergyType ?? dto?.vehicle_energy_type ?? '',
    owner: dto?.owner ?? '',
    nature: dto?.nature ?? '',
    roadTransportFile: dto?.roadTransportCertificateAttachment ?? dto?.road_transport_certificate_attachment ?? '',
    roadTransportCertNo: dto?.roadTransportCertificateNumber ?? dto?.road_transport_certificate_number ?? '',
    roadTransportLicenseNo: dto?.roadTransportBusinessLicenseNumber ?? dto?.road_transport_business_license_number ?? '',
    roadTransportStartDate: dto?.roadTransportCertificateStartDate ?? dto?.road_transport_certificate_start_date ?? '',
    roadTransportExpireDate: dto?.roadTransportCertificateExpireDate ?? dto?.road_transport_certificate_expire_date ?? '',
    relyEnterpriseFile: dto?.relyEnterpriseAttachment ?? dto?.rely_enterprise_attachment ?? '',
    relyEnterpriseExpireDate: dto?.relyEnterpriseExpireDate ?? dto?.rely_enterprise_expire_date ?? '',
    receiveUserName: dto?.receiveUserName ?? dto?.receive_user_name ?? '',
    receiveBankName: dto?.receiveBankName ?? dto?.receive_bank_name ?? '',
    receiveBankNo: dto?.receiveBankNo ?? dto?.receive_bank_no ?? '',
    shorthand: dto?.shorthand ?? '',
    businessMode: String(dto?.businessMode ?? dto?.business_mode ?? '1'),
    driverName: dto?.driverName ?? dto?.driver_name ?? '',
    managerId: dto?.managerId ?? dto?.manager_id ?? '',
    auditStatus: auditFromAny(dto?.auditStatus ?? dto?.audit_status),
  }
}

/**
 * 把「表单里的字符串」转成后端要的 Long 可选字段。
 *
 * 移动端表单没有「车队长」这类字段，模型里 `managerId` 默认是空串 `''`；
 * 后端参数是 `Long`，收到空串/NaN 会直接报
 * `Method parameter 'managerId': Failed to convert value ... For input string: "NaN"`。
 * 所以空值一律不出现在 JSON 里，只有纯数字才转成 Number。
 */
function optionalLong(value: unknown): number | undefined {
  const text = String(value ?? '').trim()
  if (!text || !/^\d+$/.test(text))
    return undefined
  return Number(text)
}

function toVehicleDto(model: VehicleFormModel): Record<string, any> {
  const bracketId = optionalLong(model.trailerId)
  const managerId = optionalLong(model.managerId)
  return {
    districtName: model.districtName,
    shorthand: model.shorthand,
    businessMode: Number(model.businessMode || 1),
    driverName: model.driverName,
    vehicleAuditExpireDate: model.auditExpireDate,
    // 空值不发，避免后端 Long 转换失败（原先是 '' / 车牌 直接塞进去）
    ...(bracketId !== undefined ? { bracketId } : {}),
    ...(managerId !== undefined ? { managerId } : {}),
    model: model.model,
    engineNumber: model.engineNumber,
    vehicleRegistrationCertificateNo: model.registrationCertNo,
    remark: model.remark,
    drivingLicenseAttachment: model.drivingLicenseFile,
    drivingLicenseEctypeAttachment: model.drivingLicenseCopyFile,
    vehicleNumber: model.plateNo,
    vehiclePlateColorCode: String(plateColorToCode(model.plateColor)),
    vehicleType: model.vehicleType,
    vin: model.vin,
    issuingOrganizations: model.issuingOrganizations,
    registerDate: model.registerDate,
    issueDate: model.issueDate,
    grossMass: model.grossMass,
    curbWeight: model.curbWeight,
    vehicleTonnage: model.vehicleTonnage,
    tractionWeight: model.tractionWeight,
    gabarite: model.gabarite,
    vehicleEnergyType: model.energyType,
    owner: model.owner,
    nature: model.nature,
    roadTransportCertificateAttachment: model.roadTransportFile,
    roadTransportCertificateNumber: model.roadTransportCertNo,
    roadTransportBusinessLicenseNumber: model.roadTransportLicenseNo,
    roadTransportCertificateStartDate: model.roadTransportStartDate,
    roadTransportCertificateExpireDate: model.roadTransportExpireDate,
    relyEnterpriseAttachment: model.relyEnterpriseFile,
    relyEnterpriseExpireDate: model.relyEnterpriseExpireDate,
    receiveUserName: model.receiveUserName,
    receiveBankName: model.receiveBankName,
    receiveBankNo: model.receiveBankNo,
  }
}

function fromTrailerDto(dto: any): TrailerFormModel {
  return {
    id: String(dto?.bracketId ?? ''),
    plateNo: dto?.bracketNo ?? '',
    owner: dto?.owner ?? '',
    nature: dto?.nature ?? '',
    vin: dto?.vin ?? '',
    vehicleType: dto?.type ?? '',
    plateColor: plateColorFromCode(dto?.plateColorCode),
    tonnage: dto?.tonnage != null ? String(dto.tonnage) : '',
    weight: dto?.weight != null ? String(dto.weight) : '',
    registerDate: dto?.registerTime ?? '',
    issueDate: dto?.issueTime ?? '',
    drivingLicenseFile: dto?.drivingLicensePic || dto?.drivingLicenseAttachment || '',
    drivingLicenseCopyFile: dto?.drivingLicenseEctypePic || dto?.drivingLicenseEctypeAttachment || '',
    shorthandCode: dto?.shorthandCode ?? '',
    businessMode: String(dto?.businessMode ?? '1'),
    managerId: dto?.managerId != null ? String(dto.managerId) : '',
    auditStatus: auditFromAny(dto?.auditStatus),
  }
}

function toTrailerDto(model: TrailerFormModel): Record<string, any> {
  const managerId = optionalLong(model.managerId)
  return {
    shorthandCode: model.shorthandCode || model.plateNo,
    businessMode: Number(model.businessMode || 1),
    // 空值不发：后端是 Long，收到 '' 会报 Failed to convert value ... "NaN"
    ...(managerId !== undefined ? { managerId } : {}),
    drivingLicensePic: model.drivingLicenseFile,
    drivingLicenseEctypePic: model.drivingLicenseCopyFile,
    bracketNo: model.plateNo,
    owner: model.owner,
    nature: model.nature,
    vin: model.vin,
    type: model.vehicleType,
    plateColorCode: plateColorToCode(model.plateColor),
    tonnage: model.tonnage ? Number(model.tonnage) : undefined,
    weight: model.weight ? Number(model.weight) : undefined,
    registerTime: model.registerDate,
    issueTime: model.issueDate,
  }
}
