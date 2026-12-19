// src/types/mobile.ts
// 批注：移动端公共类型集中在此文件，页面、组件、接口层共用，避免各页重复声明字段。

/** 角色：员工端 / 司机端，与手册「两种身份」一一对应 */
export type RoleCode = 'staff' | 'driver'

/** 分页请求参数：对齐《整合版》第 167 行约定（pageIndex 从 1 开始、pageSize） */
export interface PageQuery {
  pageIndex: number
  pageSize: number
}

/** 分页返回：对齐《整合版》约定（rows / total），后端字段差异在 api 层适配 */
export interface PageResult<T> {
  rows: T[]
  total: number
}

/** 统一响应信封：成功码 10000，与框架登录页判断保持一致 */
export interface ApiEnvelope<T> {
  code: number
  msg?: string
  data: T
}

/** 标签颜色：直接取 wd-tag 的 type 值，组件层无需再做映射表 */
export type TagColor
  = | 'default'
    | 'primary'
    | 'success'
    | 'warning'
    | 'danger'
    | 'volcano'
    | 'lightblue'
    | 'cyan'
    | 'pink'
    | 'purple'

/** 状态展示：业务传 value/label/color，公共组件只负责展示（《整合版》第 177 行） */
export interface StatusMeta {
  value: string
  label: string
  color?: TagColor
}

/** 状态筛选页签：在 StatusMeta 上增加计数与禁用 */
export interface StatusTabOption extends StatusMeta {
  count?: number
  disabled?: boolean
}

/** 快捷入口项：QuickActionGrid 的唯一输入 */
export interface QuickActionItem {
  key: string
  label: string
  /** unocss 图标类名，例如 i-carbon:delivery-truck；空则降级为文字圆点 */
  icon?: string
  /** 路由 name（@wot-ui/router），由页面决定点击后去哪 */
  route?: string
  badge?: number | string
  disabled?: boolean
}

/** 卡片摘要字段：RecordCard 的一行 */
export interface RecordField {
  label: string
  value?: string | number | null
  /** 关键字段（金额、车牌）加强显示 */
  highlight?: boolean
  /** 值过长时单行省略（默认 true） */
  ellipsis?: boolean
}

/** 卡片操作：页面算好可见性再传，组件不判权限、不发请求 */
export interface RecordAction {
  key: string
  label: string
  type?: 'default' | 'primary' | 'danger'
  disabled?: boolean
  visible?: boolean
}

/** 卡片右上角状态 */
export interface RecordStatus {
  label: string
  color?: TagColor
}

/** 底部导航项：useTabbar 的数据源 */
export interface TabbarItemMeta {
  name: string
  title: string
  icon: string
  badge?: number | string
}

/** 费用记录（首页「费用列表」板块） */
export interface FeeRow {
  id: string
  feeType: string
  amount: number
  waybillNo?: string
  createdAt?: string
}

/** 通知公告（首页「通知公告」板块） */
export interface NoticeRow {
  id: string
  title: string
  publishDate?: string
}

/** 运单列表行 */
export interface WaybillRow {
  id: string
  waybillNo: string
  /** 运单状态 value，字典见 constants/mobile.ts */
  status: string
  plateNo?: string
  driverName?: string
  driverPhone?: string
  loadAddress?: string
  unloadAddress?: string
  vehicleId?: string
  amount?: number
}

/** 车辆列表行 */
export interface VehicleRow {
  id: string
  plateNo: string
  trailerPlateNo?: string
  vehicleType?: string
  ownerName?: string
  driverName?: string
  auditStatus?: string
}

/** 挂车列表行 */
export interface TrailerRow {
  id: string
  plateNo: string
  trailerType?: string
  ownerName?: string
  auditStatus?: string
}
