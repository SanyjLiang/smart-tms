/**
 * 运行模式总开关（唯一判定处）
 *
 * 默认走真实后端；只有显式写 `VITE_USE_MOCK=true` 才启用本地 mock：
 *
 * | VITE_USE_MOCK | VITE_USE_MOCK_API | 效果 |
 * | --- | --- | --- |
 * | 不写 / false | 不写 | 全真实：登录走 10201，业务接口走后端（默认） |
 * | true | 不写 / true | 全 mock：登录、菜单、业务接口都是本地假数据 |
 * | true | false | mock 登录 + 真实业务接口（后端登录不可用时的过渡态） |
 *
 * 生产构建（DEV=false）与单测（MODE=test）永不启用 mock。
 * 业务接口是否走真实后端，只看 `USE_REAL_API`，各模块不要再自己读 `VITE_*_REAL`。
 */

const isDev = import.meta.env.DEV
const isNotTest = import.meta.env.MODE !== 'test'

/** 本地 mock 总开关：登录 / 当前用户 / 菜单（显式开启） */
export const MOCK_ENABLED: boolean = isDev && isNotTest && import.meta.env.VITE_USE_MOCK === 'true'

/** 业务接口 mock 开关：货主等业务模块的假数据 */
export const MOCK_BUSINESS_ENABLED: boolean = MOCK_ENABLED && import.meta.env.VITE_USE_MOCK_API !== 'false'

/**
 * 业务接口是否打真实后端
 *
 * 生产构建（DEV=false）下 MOCK_BUSINESS_ENABLED 恒为 false，因此恒为 true。
 */
export const USE_REAL_API: boolean = !MOCK_BUSINESS_ENABLED
