import type { ListQuery, StatusOption } from '@/components/listpage/type'
import { createLocalTable, createNo, nowText, slicePage } from '@/utils/local-store'

/**
 * 货主资料本地数据层
 *
 * 字段对齐数据库 `t_shipper`（货主名称 / 简称 / 性质 / 税点 / 账期 / 审核状态等）。
 * TODO 后端接口就绪后改为调用 `GET /shipper/query-all`、`POST /shipper/add`、`PUT /shipper/modify`、
 *      `DELETE /shipper/{id}`、`PUT /shipper/audit`，本文件其余逻辑可删除。
 */

/** 货主性质选项 */
export const SHIPPER_NATURES = [
  { value: 0, label: '企业' },
  { value: 1, label: '个人' }
] as const

/** 审核状态标签（用于表格徽标） */
export const SHIPPER_AUDIT_OPTIONS: StatusOption[] = [
  { value: 1, label: '待审核', color: 'var(--el-color-warning)' },
  { value: 2, label: '审核通过', color: 'var(--el-color-success)' },
  { value: 3, label: '审核驳回', color: 'var(--el-color-danger)' }
]

/** 列表页状态页签 */
export const SHIPPER_TABS: StatusOption[] = [{ value: 'all', label: '全部' }, ...SHIPPER_AUDIT_OPTIONS]

/** 货主数据模型（对应 t_shipper 主要字段） */
export interface ShipperVO {
  /** 货主主键 */
  shipperId: string
  /** 货主名称（企业全称） */
  consignor: string
  /** 货主简称 */
  shortName: string
  /** 往来单位性质：0 企业 1 个人 */
  shipperNature: number
  /** 往来机构电话 */
  shipperPhone: string
  /** 统一社会信用代码 */
  consignorId: string
  /** 法人 */
  legalPersonName: string
  /** 法人电话 */
  legalPersonPhone: string
  /** 所在地区 */
  area: string
  /** 详细地址 */
  address: string
  /** 业务负责人 */
  managerName: string
  /** 客服负责人 */
  customerServiceName: string
  /** 账期（天） */
  accountPeriod: number
  /** 税点（%） */
  taxPoint: number
  /** 是否需要开票：0 否 1 是 */
  makeInvoiceFlag: number
  /** 审核状态：1 待审核 2 审核通过 3 审核驳回 */
  auditStatus: number
  /** 审核备注 */
  auditRemark: string
  /** 备注 */
  remark: string
  /** 创建人 */
  createUserName: string
  /** 创建时间 */
  createTime: string
}

/** 货主新增/编辑提交字段 */
export type ShipperDraft = Omit<ShipperVO, 'shipperId' | 'auditStatus' | 'auditRemark' | 'createUserName' | 'createTime'>

/** 货主列表查询条件 */
export type ShipperQuery = {
  /** 关键字：货主名称 / 简称 / 创建人 */
  keyword: string
  /** 所在地区 */
  area: string
}

/** 查询条件默认值 */
export const defaultShipperFilters = (): ShipperQuery => ({ keyword: '', area: '' })

/** 示例数据：仅开发环境写入，方便脱离后端验证页面与路由 */
function seedShippers(): ShipperVO[] {
  const base: Array<[string, string, string, string, string, number]> = [
    ['速运科技有限公司', '速运科技', '华东', '张伟', '李娜', 2],
    ['易运科技有限公司', '易运科技', '华南', '王强', '赵敏', 2],
    ['中达物流股份有限公司', '中达物流', '华北', '刘洋', '孙悦', 1],
    ['华铁供应链管理有限公司', '华铁供应链', '华中', '陈刚', '周琳', 2],
    ['顺通货运代理有限公司', '顺通货运', '西南', '杨帆', '吴静', 1],
    ['远达国际物流有限公司', '远达国际', '华东', '黄磊', '徐蕾', 3],
    ['海鑫仓储服务有限公司', '海鑫仓储', '东北', '马超', '', 1],
    ['路港多式联运有限公司', '路港联运', '西北', '孙浩', '何芳', 2]
  ]
  return base.map(([consignor, shortName, area, managerName, customerServiceName, auditStatus], index) => ({
    shipperId: 'HZ' + String(10001 + index),
    consignor,
    shortName,
    shipperNature: 0,
    shipperPhone: '0' + String(21 + index) + '-6' + String(8800000 + index * 137),
    consignorId: '91310000MA1FL' + String(100 + index) + 'X',
    legalPersonName: managerName,
    legalPersonPhone: '138' + String(10000000 + index * 12345).slice(0, 8),
    area,
    address: `${area}示例路 ${index + 18} 号`,
    managerName,
    customerServiceName,
    accountPeriod: [30, 30, 45, 60, 30, 60, 15, 45][index] ?? 30,
    taxPoint: [9, 9, 6, 9, 6, 13, 9, 6][index] ?? 9,
    makeInvoiceFlag: index % 3 === 0 ? 0 : 1,
    auditStatus,
    auditRemark: auditStatus === 3 ? '统一社会信用代码与营业执照不一致' : '',
    remark: index === 0 ? '长期合作客户，月结 30 天' : '',
    createUserName: '系统管理员',
    createTime: `2026-11-${String(28 - index).padStart(2, '0')} 09:${String(10 + index).padStart(2, '0')}:00`
  }))
}

const table = createLocalTable<ShipperVO>('tms:shipper:v1', seedShippers)

/**
 * 分页查询货主
 * @param query 列表查询条件（含状态页签、分页）
 */
export async function listShippers(query: ListQuery<ShipperQuery>) {
  const keyword = query.filters.keyword.trim().toLowerCase()
  const area = query.filters.area.trim()
  const status = query.status
  const rows = table
    .all()
    .filter((item) => {
      const hitKeyword =
        !keyword ||
        item.consignor.toLowerCase().includes(keyword) ||
        item.shortName.toLowerCase().includes(keyword) ||
        item.createUserName.toLowerCase().includes(keyword)
      const hitArea = !area || item.area === area
      const hitStatus = status === undefined || status === 'all' || item.auditStatus === status
      return hitKeyword && hitArea && hitStatus
    })
    .sort((a, b) => b.createTime.localeCompare(a.createTime))
  return slicePage(rows, query.pageIndex, query.pageSize)
}

/**
 * 读取货主详情
 * @param shipperId 货主主键
 */
export function getShipper(shipperId: string) {
  return table.all().find((item) => item.shipperId === shipperId)
}

/**
 * 新增 / 编辑货主
 * @param draft 表单数据
 * @param shipperId 传主键为编辑，不传为新增
 */
export async function saveShipper(draft: ShipperDraft, shipperId?: string) {
  if (shipperId) {
    const current = getShipper(shipperId)
    if (!current) throw new Error('货主不存在或已被删除')
    table.update({ ...current, ...draft }, 'shipperId')
    return shipperId
  }
  const created: ShipperVO = {
    ...draft,
    shipperId: createNo('HZ'),
    auditStatus: 1,
    auditRemark: '',
    createUserName: '当前用户',
    createTime: nowText()
  }
  table.insert(created)
  return created.shipperId
}

/**
 * 审核货主
 * @param shipperId 货主主键
 * @param auditStatus 2 通过 / 3 驳回
 * @param auditRemark 审核备注
 */
export async function auditShipper(shipperId: string, auditStatus: number, auditRemark = '') {
  const current = getShipper(shipperId)
  if (!current) throw new Error('货主不存在或已被删除')
  table.update({ ...current, auditStatus, auditRemark }, 'shipperId')
}

/**
 * 批量删除货主
 * @param shipperIds 货主主键集合
 */
export async function removeShippers(shipperIds: string[]) {
  table.remove(shipperIds, 'shipperId')
}

/** 恢复示例数据（供开发调试使用） */
export function resetShippers() {
  table.reset()
}
