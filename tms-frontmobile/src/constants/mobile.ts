// src/constants/mobile.ts
import type { QuickActionItem, StatusMeta, StatusTabOption } from '@/types/mobile'

/* ---------------- 运单状态 ---------------- */

/** 七个页签与手册「运单列表」完全一致，顺序即展示顺序 */
export const WAYBILL_STATUS_TABS: StatusTabOption[] = [
  { value: 'all', label: '全部' },
  { value: 'pending', label: '待接单' },
  { value: 'transporting', label: '运输中' },
  { value: 'finished', label: '运输完成' },
  { value: 'unapplied', label: '未申请' },
  { value: 'paid', label: '已支付' },
  { value: 'invalid', label: '作废' },
]

const WAYBILL_STATUS_MAP: Record<string, StatusMeta> = {
  pending: { value: 'pending', label: '待接单', color: 'warning' },
  transporting: { value: 'transporting', label: '运输中', color: 'primary' },
  finished: { value: 'finished', label: '运输完成', color: 'success' },
  unapplied: { value: 'unapplied', label: '未申请', color: 'default' },
  paid: { value: 'paid', label: '已支付', color: 'success' },
  invalid: { value: 'invalid', label: '作废', color: 'danger' },
}

/**
 * 批注：未知状态统一兜底为灰色「--」，避免后端新增枚举时卡片右侧出现空白或整卡错位。
 */
export function getWaybillStatus(value?: string | null): StatusMeta {
  return (value && WAYBILL_STATUS_MAP[value]) || { value: value ?? '', label: '--', color: 'default' }
}

/** 只有「运输中」允许装卸货/完成/在途费用（手册注意事项） */
export function isTransporting(value?: string | null): boolean {
  return value === 'transporting'
}

/* ---------------- 订单状态（员工订单列表复用同一套组件） ---------------- */

export const ORDER_STATUS_TABS: StatusTabOption[] = [
  { value: 'all', label: '全部' },
  { value: 'transporting', label: '运输中' },
  { value: 'finished', label: '已完成' },
  { value: 'cancelled', label: '已取消' },
]

const ORDER_STATUS_MAP: Record<string, StatusMeta> = {
  pending: { value: 'pending', label: '待接单', color: 'warning' },
  transporting: { value: 'transporting', label: '运输中', color: 'primary' },
  finished: { value: 'finished', label: '已完成', color: 'success' },
  cancelled: { value: 'cancelled', label: '已取消', color: 'default' },
}

export function getOrderStatus(value?: string | null): StatusMeta {
  return (value && ORDER_STATUS_MAP[value]) || { value: value ?? '', label: '--', color: 'default' }
}

/* ---------------- 审核状态（司机 / 车辆 / 挂车资料通用） ---------------- */

const AUDIT_STATUS_MAP: Record<string, StatusMeta> = {
  pending: { value: 'pending', label: '待审核', color: 'warning' },
  approved: { value: 'approved', label: '审核通过', color: 'success' },
  rejected: { value: 'rejected', label: '审核拒绝', color: 'danger' },
}

export function getAuditStatus(value?: string | null): StatusMeta {
  return (value && AUDIT_STATUS_MAP[value]) || { value: value ?? '', label: '未提交', color: 'default' }
}

/* ---------------- 首页快捷入口（按角色装配） ---------------- */

/**
 * 批注：首页四宫格的差异只在「数据」，不在「布局」。
 * 因此这里用两份配置 + 一个取配置的函数，页面无需写 v-if 分支。
 */
const STAFF_QUICK_ACTIONS: QuickActionItem[] = [
  { key: 'driver', label: '司机', icon: 'i-carbon:user-multiple', route: 'driver' },
  { key: 'vehicle', label: '车辆', icon: 'i-carbon:delivery-truck', route: 'vehicle' },
  { key: 'trailer', label: '挂车', icon: 'i-carbon:container-software', route: 'trailer' },
  { key: 'fleet', label: '车队', icon: 'i-carbon:group', route: 'fleet' },
]

const DRIVER_QUICK_ACTIONS: QuickActionItem[] = [
  { key: 'profile', label: '司机', icon: 'i-carbon:user', route: 'driver-profile' },
  // 批注：carbon 集合里没有 credit-card，用 wallet 表示银行卡
  { key: 'bank-card', label: '银行卡', icon: 'i-carbon:wallet', route: 'bank-card' },
  { key: 'vehicle', label: '车辆', icon: 'i-carbon:delivery-truck', route: 'my-vehicle' },
  { key: 'trailer', label: '挂车', icon: 'i-carbon:container-software', route: 'my-trailer' },
]

export function getHomeQuickActions(role: 'staff' | 'driver'): QuickActionItem[] {
  // 批注：返回浅拷贝，防止页面直接 push/splice 污染模块级常量。
  return (role === 'driver' ? DRIVER_QUICK_ACTIONS : STAFF_QUICK_ACTIONS).map(item => ({ ...item }))
}

/** 首页两张主功能卡（订单/运单 或 运单/上报） */
export interface HomeFeatureCard {
  key: string
  title: string
  desc: string
  route: string
  icon: string
}

const STAFF_FEATURE_CARDS: HomeFeatureCard[] = [
  { key: 'order', title: '订单', desc: '极速接单 高效流转', route: 'order', icon: 'i-carbon:list' },
  { key: 'waybill', title: '运单', desc: '全程可视 货物无忧', route: 'waybill', icon: 'i-carbon:document' },
]

const DRIVER_FEATURE_CARDS: HomeFeatureCard[] = [
  { key: 'waybill', title: '运单', desc: '全程可视 货物无忧', route: 'waybill', icon: 'i-carbon:document' },
  { key: 'fee-report', title: '上报', desc: '即时上报 处理无忧', route: 'fee-report', icon: 'i-carbon:upload' },
]

export function getHomeFeatureCards(role: 'staff' | 'driver'): HomeFeatureCard[] {
  return (role === 'driver' ? DRIVER_FEATURE_CARDS : STAFF_FEATURE_CARDS).map(item => ({ ...item }))
}
