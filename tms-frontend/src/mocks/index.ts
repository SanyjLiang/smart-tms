/**
 * 前端本地 Mock 模式开关
 *
 * 真正的判定逻辑在 `src/config/env.ts`，这里只做转出，保持 `@/mocks` 的旧引用可用。
 *
 * 规则：
 * - 开发环境默认关闭（走真实后端）；
 * - 需要本地假数据时，在 `.env.development.local` 写 `VITE_USE_MOCK=true`；
 * - 单元测试（vitest，MODE=test）不启用，避免影响 HTTP 相关用例；
 * - 生产构建永不启用；
 */
import { MOCK_BUSINESS_ENABLED, MOCK_ENABLED } from '@/config/env'

export { MOCK_BUSINESS_ENABLED, MOCK_ENABLED }

if (MOCK_ENABLED && import.meta.env.DEV) {
  // 控制台常驻提示，避免联调时误以为接口已经通了
  console.warn(
    '[mock] 前端运行在本地 Mock 模式：登录 / 当前用户 / 菜单为假数据。' +
      (MOCK_BUSINESS_ENABLED
        ? '业务接口同样走本地假数据；要连后端请同时设置 VITE_USE_MOCK=false 和 VITE_USE_MOCK_API=false。'
        : '业务接口已切真实后端。')
  )
}

export default MOCK_ENABLED