import type { RoleCode } from '@/types/mobile'
import { computed } from 'vue'
import { useGlobalToast } from '@/composables/useGlobalToast'
import { useUserStore } from '@/store/userStore'

const ROLE_LABEL: Record<RoleCode, string> = {
  staff: '员工端',
  driver: '司机端',
}

export function useRole() {
  const userStore = useUserStore()

  // 批注：未登录或后端未下发角色时兜底为员工端，避免首页因 role 为空而白屏。
  const role = computed<RoleCode>(() => (userStore.role === 'driver' ? 'driver' : 'staff'))
  const isStaff = computed(() => role.value === 'staff')
  const isDriver = computed(() => role.value === 'driver')
  const roleLabel = computed(() => ROLE_LABEL[role.value])

  /** 权限码支持通配：'*:*:*' 全放行，'waybill:*' 放行 waybill:edit */
  function hasPermission(code?: string): boolean {
    if (!code)
      return true
    const list = userStore.permissions ?? []
    if (list.includes('*:*:*'))
      return true
    return list.some((item) => {
      if (item === code)
        return true
      if (item.endsWith(':*'))
        return code.startsWith(item.slice(0, -1))
      return false
    })
  }

  /** 需要交互提示时用 guard：无权限直接 toast 并返回 false */
  function guard(code?: string): boolean {
    if (hasPermission(code))
      return true
    useGlobalToast().warning('暂无操作权限')
    return false
  }

  /**
   * 动作按钮用：后端未下发权限码时（本地 mock / 联调初期）按角色放行，
   * 一旦登录接口下发了权限码，就严格按权限码判断。
   */
  function allow(code?: string): boolean {
    const list = userStore.permissions ?? []
    if (!list.length)
      return true
    return hasPermission(code)
  }

  return { role, roleLabel, isStaff, isDriver, hasPermission, guard, allow }
}
