import { useHttp } from '@/plugins/http'
import { USE_REAL_API } from '@/config/env'
import type { CustomAxiosRequestConfig } from '@/apis/http'
import type { PageDTO } from '@/apis/type'
import type { EmployeeOption, EmployeeQuery, EmployeeVO } from './type'

/**
 * 是否打真实组织结构服务
 *
 * 和货主模块共用 src/config/env.ts 的 USE_REAL_API：货主要真实数据就必须有真实登录，
 * 员工列表自然也得走真实服务，否则两边对不上。
 */


/** 真实接口 baseURL（mock 时用默认的 /api） */
const baseConfig: CustomAxiosRequestConfig = {
  baseURL: USE_REAL_API ? import.meta.env.VITE_ORGANIZATION_URL || '/organization' : '/api'
}

/** 拼接路径：真实接口用后端原始路径，mock 时加 /organization 前缀对齐 */
function path(api: string): string {
  return USE_REAL_API ? api : '/organization' + api
}

/**
 * 获取员工下拉列表（GET /employees/query）
 *
 * 只取在职且启用的员工；默认拉 200 条，够下拉用，不做远程搜索。
 * 后端不返回条数限制时按页取一次即可，避免每敲一个字打一次接口。
 */
export const getEmployeeOptions = async (data: EmployeeQuery = {}): Promise<EmployeeOption[]> => {
  const http = useHttp()
  const res = await http.get<PageDTO<EmployeeVO>>(
    path('/employees/query'),
    {
      pageIndex: 1,
      pageSize: 200,
      leaveFlag: false,
      disabledFlag: false,
      ...data
    },
    { ...baseConfig, showLoading: false }
  )
  if (!res.data) {
    throw new Error(res.message || '获取员工列表失败')
  }
  return (res.data.rows ?? [])
    .filter((item) => item.employeeId && item.actualName)
    .map((item) => ({
      label: item.actualName,
      value: String(item.employeeId),
      departmentName: item.departmentName ?? null
    }))
}