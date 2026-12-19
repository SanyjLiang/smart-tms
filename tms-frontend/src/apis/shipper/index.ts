import { useHttp, type RequestCallback } from '@/plugins/http'
import { USE_REAL_API } from '@/config/env'
import { DataUpType } from '@/apis/http'
import type { CustomAxiosRequestConfig } from '@/apis/http'
import type { PageDTO } from '../type'
import type {
  AssignCustomerDTO,
  AssignTransactionDTO,
  FollowAddDTO,
  PdresultDTO,
  ShipperAddressVO,
  ShipperBatchAuditDTO,
  ShipperContactVO,
  ShipperCreateDTO,
  ShipperCreateFiles,
  ShipperDetailVO,
  ShipperListQuery,
  ShipperListVO,
  ShipperOptionQuery,
  ShipperOptionVO,
  ShipperRawAddressVO,
  ShipperRawContactVO,
  ShipperRawVO,
  ShipperTrackVO,
  ShipperUpdateDTO
} from './type'

/**
 * 货主服务（J8 shipper）请求前缀
 *
 * - `USE_REAL_API=true`（即 `.env.development.local` 里两个 mock 开关都为 false）：
 *   通过统一网关 `/api/shipper` 注入用户与企业上下文
 *   （不能直接使用 `/shipper`，会和前端页面路由冲突）
 * - 否则：走 `/api/shipper/*`，由 `mock/mock-api.ts` 按同一套路径与字段应答
 *
 * 两条路走的路径、方法、请求体完全一致，切换只改环境变量。
 */
/** 真实接口的 baseURL（mock 时用默认的 /api） */
const baseConfig: CustomAxiosRequestConfig = {
  baseURL: USE_REAL_API ? import.meta.env.VITE_SHIPPER_URL || '/api/shipper' : '/api'
}

/**
 * 拼接请求路径：真实接口用后端原始路径，mock 时加 /shipper 前缀对齐
 */
function path(api: string): string {
  return USE_REAL_API ? api : '/shipper' + api
}

/**
 * 统一读取货主名称。
 *
 * 后端字段是 `consignor`，PUB-14 标准字段为 `shipperName`。
 * 页面和组件只使用 `shipperName`，字段差异在这里消化。
 */
function readShipperName(raw: ShipperRawVO): string {
  return (raw.shipperName ?? raw.consignor ?? '').trim()
}

/**
 * 统一处理可空文本
 */
function readNullableText(value?: string | null): string | null {
  if (value === undefined || value === null) return null
  const text = value.trim()
  return text.length > 0 ? text : null
}

/**
 * 后端原始数据 → 货主列表行
 */
function toShipperListVO(raw: ShipperRawVO): ShipperListVO {
  return {
    shipperId: raw.shipperId,
    shipperName: readShipperName(raw),
    shortName: readNullableText(raw.shortName),
    area: readNullableText(raw.area),
    shipperNature: raw.shipperNature ?? null,
    verifyFlag: raw.verifyFlag ?? null,
    tagType: raw.tagType ?? null,
    grade: raw.grade ?? null,
    shipperType: raw.shipperType ?? null,
    auditStatus: raw.auditStatus ?? null,
    managerName: readNullableText(raw.managerName),
    customerServiceName: readNullableText(raw.customerServiceName),
    taxPoint: raw.taxPoint ?? null,
    trackContent: readNullableText(raw.trackContent),
    trackTime: readNullableText(raw.trackTime),
    createUserName: readNullableText(raw.createUserName),
    createTime: readNullableText(raw.createTime)
  }
}

/**
 * 后端原始数据 → 货主下拉选项
 */
function toShipperOptionVO(raw: ShipperRawVO): ShipperOptionVO {
  return {
    shipperId: raw.shipperId,
    shipperName: readShipperName(raw),
    shortName: readNullableText(raw.shortName)
  }
}

/**
 * 后端原始数据 → 货主联系人
 */
function toShipperContactVO(raw: ShipperRawContactVO): ShipperContactVO {
  return {
    contactId: raw.contactId ?? null,
    contactName: readNullableText(raw.contactName) ?? '',
    contactPhone: readNullableText(raw.contactPhone) ?? '',
    position: readNullableText(raw.position),
    remark: readNullableText(raw.remark),
    defaultFlag: raw.defaultFlag ?? null
  }
}

/**
 * 后端原始数据 → 货主可用地址
 */
function toShipperAddressVO(raw: ShipperRawAddressVO): ShipperAddressVO {
  return {
    mailAddressId: raw.mailAddressId ?? null,
    receivePerson: readNullableText(raw.receivePerson),
    receivePersonPhone: readNullableText(raw.receivePersonPhone),
    receiveProvinceCode: raw.receiveProvinceCode ?? null,
    receiveProvinceName: readNullableText(raw.receiveProvinceName),
    receiveCityCode: raw.receiveCityCode ?? null,
    receiveCityName: readNullableText(raw.receiveCityName),
    receiveDistrictCode: raw.receiveDistrictCode ?? null,
    receiveDistrictName: readNullableText(raw.receiveDistrictName),
    receiveAddress: readNullableText(raw.receiveAddress),
    defaultFlag: raw.defaultFlag ?? null
  }
}

/**
 * 后端原始数据 → 货主详情
 */
function toShipperDetailVO(raw: ShipperRawVO): ShipperDetailVO {
  return {
    ...toShipperListVO(raw),
    managerId: raw.managerId ?? null,
    customerServiceId: raw.customerServiceId ?? null,
    accountPeriod: raw.accountPeriod ?? null,
    remark: readNullableText(raw.remark),
    makeInvoiceFlag: raw.makeInvoiceFlag ?? null,
    disableFlag: raw.disableFlag ?? null,
    consignorId: readNullableText(raw.consignorId),
    consignorImage: readNullableText(raw.consignorImage),
    shipperTypeList: (raw.shipperTypeList ?? []).filter(
      (item): item is number => typeof item === 'number'
    ),
    contactList: (raw.contactList ?? []).map(toShipperContactVO),
    invoiceList: (raw.invoiceList ?? []).map((item) => ({
      invoiceId: (item.invoiceId as number) ?? null,
      invoiceName: readNullableText(item.invoiceName as string | undefined),
      invoiceNo: readNullableText(item.invoiceNo as string | undefined),
      invoiceBankName: readNullableText(item.invoiceBankName as string | undefined),
      invoiceBankAccount: readNullableText(item.invoiceBankAccount as string | undefined),
      invoicePhone: readNullableText(item.invoicePhone as string | undefined)
    })),
    paymentWayList: (raw.paymentWayList ?? []).map((item) => ({
      paymentWayId: (item.paymentWayId as number) ?? null,
      accountName: readNullableText(item.accountName as string | undefined),
      accountNumber: readNullableText(item.accountNumber as string | undefined),
      bankName: readNullableText(item.bankName as string | undefined),
      bankBranchName: readNullableText(item.bankBranchName as string | undefined),
      publicAccountFlag: (item.publicAccountFlag as number) ?? null
    })),
    mailAddressList: (raw.mailAddressList ?? []).map(toShipperAddressVO)
  }
}

/**
 * 去掉空查询条件，避免把空串传给后端
 */
function cleanQuery<T extends object>(query: T): Partial<T> {
  return Object.fromEntries(
    Object.entries(query).filter(
      ([, value]) => value !== undefined && value !== null && value !== ''
    )
  ) as Partial<T>
}

/**
 * 分页查询货主列表（GET /Shipper/Manage/GetShipperList）
 */
export const listShippers = async (
  data: ShipperListQuery,
  success: RequestCallback,
  fail: RequestCallback
) => {
  try {
    const http = useHttp()
    const res = await http.get<PageDTO<ShipperRawVO>>(
      path('/Shipper/Manage/GetShipperList'),
      cleanQuery({
        ...data,
        keyword: data.keyword?.trim() || undefined
      }),
      { ...baseConfig, showLoading: true }
    )
    if (res.data) {
      success({
        ...res.data,
        rows: (res.data.rows ?? []).map(toShipperListVO)
      })
      return
    }
    fail(res)
  } catch (err) {
    fail(err)
  }
}

/**
 * 获取货主名称下拉选项（GET /Shipper/Manage/GetShipperNames）
 */
export const getShipperOptions = async (
  data: ShipperOptionQuery = {}
): Promise<ShipperOptionVO[]> => {
  const http = useHttp()
  const res = await http.get<ShipperRawVO[]>(
    path('/Shipper/Manage/GetShipperNames'),
    { limit: 20, ...data },
    { ...baseConfig, showLoading: false }
  )
  if (res.data) {
    return res.data.map(toShipperOptionVO)
  }
  throw new Error(res.message || '获取货主下拉列表失败')
}

/**
 * 获取货主详情（GET /detail/{shipperId}）
 */
export const getShipperDetail = async (shipperId: number): Promise<ShipperDetailVO> => {
  const http = useHttp()
  const res = await http.get<ShipperRawVO>(path(`/detail/${shipperId}`), undefined, {
    ...baseConfig,
    showLoading: true
  })
  if (res.data) {
    return toShipperDetailVO(res.data)
  }
  throw new Error(res.message || '获取货主详情失败')
}

/* ==================== 新建货主 ==================== */

/**
 * 去掉空字符串字段，避免后端把 "" 当成有值
 */
function omitEmptyStrings<T extends object>(data: T): Partial<T> {
  return Object.fromEntries(
    Object.entries(data).filter(([, value]) => value !== '' && value !== undefined)
  ) as Partial<T>
}

/**
 * 新建货主（POST /Shipper/addShipper）
 *
 * 后端接口是 multipart/form-data：
 * - `dto`：货主信息的 JSON 字符串（必填）
 * - `consignorImageFile`：营业执照图片（选填）
 * - `attachmentFiles`：附件，可多个（选填）
 *
 * 因为带文件，这里自己拼 FormData（`postWithFile` 会把数组拍平成字符串）。
 */
export const createShipper = async (
  data: ShipperCreateDTO,
  files: ShipperCreateFiles = {}
): Promise<void> => {
  const http = useHttp()
  const form = new FormData()

  // 子表里也去掉空串，后端 DTO 校验更宽松一点
  //
  // `contacts` 与 `contactList` 是同一个联系人列表的两个字段名：
  // 联调环境的 J8 服务里校验注解挂在 `contacts` 上（报错就是 `[contacts]联系人信息至少一条`），
  // 而文档和详情接口返回的是 `contactList`。两份都带上，后端改字段名也不会再打回。
  const contacts = data.contactList.map((item) => omitEmptyStrings(item))
  const dto = {
    ...omitEmptyStrings(data),
    contactList: contacts,
    contacts,
    invoiceList: data.invoiceList?.map((item) => omitEmptyStrings(item)),
    paymentWayList: data.paymentWayList?.map((item) => omitEmptyStrings(item)),
    mailAddressList: data.mailAddressList?.map((item) => omitEmptyStrings(item))
  }
  form.append('dto', JSON.stringify(dto))

  if (files.consignorImage) {
    form.append('consignorImageFile', files.consignorImage)
  }
  files.attachments?.forEach((file) => form.append('attachmentFiles', file))

  const res = await http.post(path('/Shipper/addShipper'), form, {
    ...baseConfig,
    upType: DataUpType.file,
    showLoading: true
  })
  if (res.code !== 10000 && res.code !== undefined) {
    throw new Error(res.message || '新建货主失败')
  }
}

/**
 * 修改货主（PUT /operate/{shipperId}）
 *
 * 与新建的区别：这里是 application/json，且四个子表里的
 * `contactId` / `invoiceId` / `paymentWayId` / `mailAddressId` 要回传，
 * 不回传后端会当成新增一条。
 */
export const updateShipper = async (
  shipperId: number,
  data: ShipperUpdateDTO
): Promise<void> => {
  const http = useHttp()
  // 修改和新增共用同一个 DTO，联系人同样要带 `contacts`（见 createShipper 的说明）
  const body = {
    ...omitEmptyStrings(data),
    contacts: data.contactList?.map((item) => omitEmptyStrings(item))
  }
  const res = await http.put(path(`/operate/${shipperId}`), body, {
    ...baseConfig,
    showLoading: true
  })
  if (res.code !== 10000) {
    throw new Error(res.message || '保存货主失败')
  }
}

/**
 * 批量删除货主（DELETE /delete?shipperIds=1&shipperIds=2）
 *
 * 后端按重复的 query 参数收数组，axios 默认会序列化成 `shipperIds[]=1`，
 * 所以这里自己拼 query，避开参数序列化差异。
 */
export const deleteShippers = async (shipperIds: number[]): Promise<number> => {
  const http = useHttp()
  const query = shipperIds.map((id) => `shipperIds=${id}`).join('&')
  const res = await http.delete(path(`/delete?${query}`), undefined, {
    ...baseConfig,
    showLoading: true
  })
  if (res.code !== 10000) {
    throw new Error(res.message || '删除货主失败')
  }
  return shipperIds.length
}

/**
 * 导出货主（GET /export）
 *
 * 后端返回的是文件下载地址（JsonVOString），不是文件流：
 * 真实模式拿到地址后直接打开；mock 模式返回 data URL，由页面触发下载。
 */
export const exportShippers = async (): Promise<string> => {
  const http = useHttp()
  const res = await http.get<string>(path('/export'), undefined, {
    ...baseConfig,
    showLoading: true
  })
  if (res.data) return res.data
  throw new Error(res.message || '导出货主失败')
}

/* ==================== 批量操作：分配负责人 / 审核 / 跟进 / 校验 ==================== */

/**
 * 分配业务负责人（PUT /assigntransaction）
 *
 * 后端一次收一个数组，每个元素只能带一个 shipperId，所以这里按货主拆开。
 * 后端没有返回条数，成功即视为选中的货主全部生效。
 */
export const assignManager = async (
  shipperIds: number[],
  managerId: number | string
): Promise<number> => {
  const http = useHttp()
  const body: AssignTransactionDTO[] = shipperIds.map((shipperId) => ({ shipperId, managerId }))
  const res = await http.put(path('/assigntransaction'), body, {
    ...baseConfig,
    showLoading: true
  })
  if (res.code === 10000) return shipperIds.length
  throw new Error(res.message || '分配业务负责人失败')
}

/**
 * 分配客服负责人（PUT /shipper/principal，支持批量）
 *
 * principalType 固定 1（客服），后端按这个值区分业务负责人还是客服负责人。
 */
export const assignCustomerService = async (
  shipperIds: number[],
  employeeId: number | string
): Promise<number> => {
  const http = useHttp()
  const body: AssignCustomerDTO = {
    shipperIdList: shipperIds,
    employeeIdList: [employeeId],
    principalType: 1
  }
  const res = await http.put(path('/shipper/principal'), body, {
    ...baseConfig,
    showLoading: true
  })
  if (res.code === 10000) return shipperIds.length
  throw new Error(res.message || '分配客服负责人失败')
}

/**
 * 批量审核（PUT /audit）
 */
export const batchAuditShippers = async (
  data: Omit<ShipperBatchAuditDTO, 'shipperIdList'> & { shipperIds: number[] }
): Promise<number> => {
  const http = useHttp()
  const body: ShipperBatchAuditDTO = {
    shipperIdList: data.shipperIds,
    auditStatus: data.auditStatus,
    auditRemark: data.auditRemark
  }
  const res = await http.put(path('/audit'), body, {
    ...baseConfig,
    showLoading: true
  })
  if (res.code === 10000) return data.shipperIds.length
  throw new Error(res.message || '批量审核失败')
}

/**
 * 添加跟进记录（POST /follow/add）
 *
 * 后端接口是「单条」，一次只能挂一个货主（DTO 里的 shipperId 见 type.ts 注释），
 * 页面选了多个货主时在这里串行写入。
 */
export const addShipperTrack = async (
  shipperIds: number[],
  track: Omit<FollowAddDTO, 'shipperId'>
): Promise<number> => {
  const http = useHttp()
  let done = 0
  for (const shipperId of shipperIds) {
    const body: FollowAddDTO = { ...track, shipperId }
    const res = await http.post(path('/follow/add'), body, {
      ...baseConfig,
      showLoading: true
    })
    if (res.code !== 10000) {
      throw new Error(res.message || `给货主 ${shipperId} 添加跟进记录失败`)
    }
    done++
  }
  return done
}

/**
 * 查询某个货主的跟进记录（GET /track-query-page）
 */
export const listShipperTracks = async (
  shipperId: number,
  pageSize = 50
): Promise<ShipperTrackVO[]> => {
  const http = useHttp()
  const res = await http.get<PageDTO<ShipperTrackVO>>(
    path('/track-query-page'),
    { shipperId, pageIndex: 1, pageSize },
    { ...baseConfig, showLoading: false }
  )
  if (res.data) return res.data.rows ?? []
  throw new Error(res.message || '获取跟进记录失败')
}

/**
 * 校验信息（PUT /pdresult）
 *
 * 后端只返回成功条数，不回缺项清单：校验规则在后端，
 * 校验不通过的货主 verifyFlag 仍为 0，页面据此提示「哪些还没通过」。
 */
export const verifyShippers = async (shipperIds: number[]): Promise<number> => {
  const http = useHttp()
  const body: PdresultDTO[] = shipperIds.map((shipperId) => ({ shipperId }))
  const res = await http.put(path('/pdresult'), body, {
    ...baseConfig,
    showLoading: true
  })
  if (res.code === 10000) return shipperIds.length
  throw new Error(res.message || '校验失败')
}
