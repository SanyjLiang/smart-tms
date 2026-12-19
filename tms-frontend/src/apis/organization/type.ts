/**
 * 企业办公 - 组织结构 - 员工管理
 *
 * 服务：http://47.95.240.7:10202/enterprise-office/organization/doc.html
 * 前端走 vite 代理 /organization（见 vite.config.ts），context-path 由代理保留。
 */

/** 员工（GET /employees/query 的返回行，EmployeeVO） */
export interface EmployeeVO {
  /** 员工 ID（后端是 string，雪花 ID 别转 number，会丢精度） */
  employeeId: string
  /** 登录账号 */
  loginName?: string | null
  /** 员工姓名 */
  actualName: string
  /** 部门 ID */
  departmentId?: string | null
  /** 部门名称 */
  departmentName?: string | null
  /** 手机号 */
  phone?: string | null
  /** 是否离职 */
  leaveFlag?: boolean | null
  /** 是否禁用 */
  disabledFlag?: boolean | null
}

/** 员工查询条件 */
export interface EmployeeQuery {
  /** 姓名/账号关键字 */
  keyword?: string
  /** 部门 ID */
  departmentId?: string
  /** 页码，从 1 开始 */
  pageIndex?: number
  /** 每页条数 */
  pageSize?: number
}

/** 下拉选项（页面只关心 label + value） */
export interface EmployeeOption {
  label: string
  value: string
  /** 部门名称，用于下拉里做第二行提示 */
  departmentName?: string | null
}