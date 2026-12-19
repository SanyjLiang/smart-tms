import type { OrderAddDTO, OrderDetailVO, OrderGoodsDTO, OrderPathDTO, OrderPathType } from '@/apis/order/type'
import { PATH_TYPE, TRANSPORT_TYPE } from '@/apis/order/constants'

/**
 * 订单创建页面的表单模型
 * 与 OrderAddDTO 一一对应，只是把「提交时必填」的字段放宽成可选，
 * 便于表单初始为空、校验后再组装成严格 DTO。
 */
export interface OrderGoodsForm {
  /** 货物行主键，编辑回填时存在，提交 update 时带回 */
  orderGoodsId?: number | string
  /** 货物类型字典编码 */
  goodsType?: string
  /** 货物名称 */
  goodsName?: string
  /** 货物量 */
  goodsQuantity?: number
  /** 货物单位：10 车 20 箱 30 件 40 吨 */
  goodsUnit?: number
  /** 备注 */
  remark?: string
}

/** 路线地点表单模型，字段名与 OrderPathDTO 完全一致 */
export interface OrderPathForm extends Omit<OrderPathDTO, 'type'> {
  type: OrderPathType
  /** 仅前端使用：该行地址来自哪个货主，切换货主时用于清理失效地址 */
  _shipperId?: number
  /** 仅前端使用：来源货主地址 ID，提交时会被忽略 */
  _mailAddressId?: number
}

/** 订单创建表单模型 */
export interface OrderFormModel {
  /** 编辑模式下的订单ID；新增时为空 */
  orderId?: number
  shipperId?: number
  scheduleId?: number
  businessTypeCode: number
  containerBusinessTypeId?: number
  cabinetId?: number
  splitTransportFlag: boolean
  areaId?: string
  /** 所属区域级联完整路径（省/市/区编码），仅用于编辑回显，不提交 */
  areaPath?: string[]
  taxPoint?: number
  loadTime?: string
  unloadTime?: string
  latestPackingTime?: string
  shipperContact?: string
  shipperOrderNumber?: string
  singleTripReceiveAmount?: number
  singleTripFreightAmount?: number
  remark?: string
  transportRouteId?: number
  distance?: number
  goodsList: OrderGoodsForm[]
  pathList: OrderPathForm[]
}

/** 地区级联选择回传的完整路径信息 */
export interface AreaSelectPayload {
  /** 末级地区编码 */
  code: string
  /** 各级编码，[省, 市, 区] */
  codes: string[]
  /** 各级名称，[省, 市, 区] */
  names: string[]
}

/** 保存成功回传的数据 */
export interface OrderCreateSavedPayload {
  /** 服务端返回的订单ID */
  orderId: number | string
  /** 本次提交的完整请求体 */
  payload: OrderAddDTO
}

/**
 * 创建一条空白地点行
 * @param type 地点类型
 */
export function createPath(type: OrderPathType): OrderPathForm {
  return { type }
}

/**
 * 创建一个默认表单模型
 * 四类地点各给一行，和原型保持一致；装货/卸货可继续添加
 */
export function createOrderForm(): OrderFormModel {
  return {
    shipperId: undefined,
    scheduleId: undefined,
    businessTypeCode: 1002998,
    containerBusinessTypeId: undefined,
    cabinetId: undefined,
    splitTransportFlag: false,
    areaId: undefined,
    taxPoint: undefined,
    loadTime: undefined,
    unloadTime: undefined,
    latestPackingTime: undefined,
    shipperContact: undefined,
    shipperOrderNumber: undefined,
    singleTripReceiveAmount: undefined,
    singleTripFreightAmount: undefined,
    remark: undefined,
    transportRouteId: undefined,
    distance: undefined,
    goodsList: [],
    pathList: [
      createPath(PATH_TYPE.PICKUP),
      createPath(PATH_TYPE.LOAD),
      createPath(PATH_TYPE.UNLOAD),
      createPath(PATH_TYPE.RETURN)
    ]
  }
}

/** 提交前把表单模型收敛为严格 DTO 需要的货物结构 */
export function toGoodsDTO(row: OrderGoodsForm): OrderGoodsDTO {
  return {
    orderGoodsId: row.orderGoodsId,
    goodsType: row.goodsType ?? '',
    goodsName: row.goodsName ?? '',
    goodsQuantity: Number(row.goodsQuantity ?? 0),
    goodsUnit: Number(row.goodsUnit ?? 0),
    remark: row.remark
  }
}

/**
 * 后端时间字段（可能是 ISO 带 Z）转成日期选择器需要的 'YYYY-MM-DD HH:mm:ss'
 * 已经是目标格式或为空时原样返回
 */
function toDateTime(value?: string): string | undefined {
  if (!value) return undefined
  if (/^\d{4}-\d{2}-\d{2} \d{2}:\d{2}:\d{2}$/.test(value)) return value
  const date = new Date(value)
  if (Number.isNaN(date.getTime())) return value
  const pad = (n: number) => String(n).padStart(2, '0')
  return `${date.getFullYear()}-${pad(date.getMonth() + 1)}-${pad(date.getDate())} ${pad(
    date.getHours()
  )}:${pad(date.getMinutes())}:${pad(date.getSeconds())}`
}

/**
 * 编辑详情 VO → 表单模型
 * 以新增空表单为底，按类型匹配详情行，保证提箱/还箱等占位行结构完整；
 * 普货订单移除提箱/还箱空行。
 */
export function detailToForm(vo: OrderDetailVO): OrderFormModel {
  const base = createOrderForm()
  const detailPaths = vo.pathList ?? []

  base.orderId = vo.orderId
  base.shipperId = vo.shipperId
  base.scheduleId = vo.scheduleId
  base.businessTypeCode = vo.businessTypeCode ?? TRANSPORT_TYPE.CONTAINER
  base.containerBusinessTypeId = vo.containerBusinessTypeId
  base.cabinetId = vo.cabinetId
  base.splitTransportFlag = Boolean(vo.splitTransportFlag)
  base.areaId = vo.areaId
  base.areaPath = (vo as OrderDetailVO & { areaPath?: string[] }).areaPath
  base.taxPoint = vo.taxPoint
  base.loadTime = toDateTime(vo.loadTime)
  base.unloadTime = toDateTime(vo.unloadTime)
  base.latestPackingTime = toDateTime(vo.latestPackingTime)
  base.shipperContact = vo.shipperContact
  base.shipperOrderNumber = vo.shipperOrderNumber
  base.singleTripReceiveAmount = vo.singleTripReceiveAmount
  base.singleTripFreightAmount = vo.singleTripFreightAmount
  base.remark = vo.remark
  base.transportRouteId = vo.transportRouteId
  base.distance = vo.distance

  base.goodsList = (vo.goodsList ?? []).map((goods) => ({
    orderGoodsId: goods.orderGoodsId,
    goodsType: goods.goodsType,
    goodsName: goods.goodsName,
    goodsQuantity: goods.goodsQuantity,
    goodsUnit: goods.goodsUnit,
    remark: goods.remark
  }))

  // 用详情行覆盖同类型的空占位行，保留 orderPathId 供 update 提交
  base.pathList = base.pathList.map((emptyRow) => {
    const matched = detailPaths.find((path) => path.type === emptyRow.type)
    return matched ? { ...matched, type: emptyRow.type } : emptyRow
  })

  // 普货不展示提箱/还箱
  if (base.businessTypeCode === TRANSPORT_TYPE.GENERAL) {
    base.pathList = base.pathList.filter(
      (row) => row.type !== PATH_TYPE.PICKUP && row.type !== PATH_TYPE.RETURN
    )
  }

  return base
}

/** 草稿在 localStorage 中的 key：新增与每个编辑订单分开存储 */
export function draftStorageKey(mode: 'create' | 'edit', orderId?: number): string {
  return mode === 'edit' ? `tms:draft:order-edit-${orderId}` : 'tms:draft:order-create'
}
