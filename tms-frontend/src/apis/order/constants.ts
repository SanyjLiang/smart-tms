/** 运输类型（businessTypeCode），与接口文档枚举一致 */
export const TRANSPORT_TYPE = {
  /** 集装箱运输 */
  CONTAINER: 1002998,
  /** 普货运输 */
  GENERAL: 1002996
} as const

/** 运输类型下拉选项 */
export const TRANSPORT_TYPE_OPTIONS = [
  { value: TRANSPORT_TYPE.CONTAINER, label: '集装箱运输' },
  { value: TRANSPORT_TYPE.GENERAL, label: '普货运输' }
]

/** 路线地点类型（t_order_path.type） */
export const PATH_TYPE = {
  /** 提箱 */
  PICKUP: 1,
  /** 装货 */
  LOAD: 2,
  /** 卸货 */
  UNLOAD: 3,
  /** 还箱 */
  RETURN: 4
} as const

/** 地点类型对应的界面文案 */
export const PATH_TYPE_LABEL: Record<number, string> = {
  [PATH_TYPE.PICKUP]: '提箱地点',
  [PATH_TYPE.LOAD]: '装货地点',
  [PATH_TYPE.UNLOAD]: '卸货地点',
  [PATH_TYPE.RETURN]: '还箱地点'
}

/** 货物单位（goodsUnit），与 OrderGoodsDTO 枚举一致 */
export const GOODS_UNIT = {
  /** 车 */
  TRUCK: 10,
  /** 箱 */
  BOX: 20,
  /** 件 */
  PIECE: 30,
  /** 吨 */
  TON: 40
} as const

/** 货物单位下拉选项 */
export const GOODS_UNIT_OPTIONS = [
  { value: GOODS_UNIT.TRUCK, label: '车' },
  { value: GOODS_UNIT.BOX, label: '箱' },
  { value: GOODS_UNIT.PIECE, label: '件' },
  { value: GOODS_UNIT.TON, label: '吨' }
]

/**
 * 货物类型字典项（前端常量）
 * FIXME[GOODS_TYPE_DICT]：接口只说明 goodsType 是「货物类型字典编码」，未给出字典 code，
 * 这里先用常量兜底；拿到字典编码后改为 DictSelect 的 code 属性即可，页面无需改动。
 */
export const GOODS_TYPE_ITEMS = [
  { id: '1', label: '普货', code: '0100' },
  { id: '2', label: '冷藏货物', code: '0200' },
  { id: '3', label: '危险品', code: '0300' },
  { id: '4', label: '大件货物', code: '0400' }
]

/** 日期时间提交格式，与后端 date-time 字段保持一致 */
export const DATE_TIME_FORMAT = 'YYYY-MM-DD HH:mm:ss'
