import { fileURLToPath, URL } from 'node:url'
import { defineConfig, loadEnv } from 'vite'
import vue from '@vitejs/plugin-vue'
import vueDevTools from 'vite-plugin-vue-devtools'
import AutoImport from 'unplugin-auto-import/vite'
import Components from 'unplugin-vue-components/vite'
import { ElementPlusResolver } from 'unplugin-vue-components/resolvers'
import { mockApiPlugin } from './mock/mock-api'

// 本地https支持插件，插件启动的时候需要从Github下载文件，所以没有梯子可能无法正常工作
// import mkcert from 'vite-plugin-mkcert'

// https://vite.dev/config/
export default defineConfig(({ mode }) => {
  const env = loadEnv(mode, process.cwd(), '')
  // mock 中间件的两个开关（与 src/config/env.ts 判定一致）：
  //   VITE_USE_MOCK      是否注册中间件（登录 / 菜单 / 当前用户），默认关闭，显式 true 才开
  //   VITE_USE_MOCK_API  中间件是否应答业务接口；false 时业务路径放行给代理
  // 所以「VITE_USE_MOCK=true + VITE_USE_MOCK_API=false」= mock 登录 + 真实业务接口。
  const useMockApi = mode === 'development'
    && (process.env.VITE_USE_MOCK ?? env.VITE_USE_MOCK) === 'true'
  const useMockBusiness = (process.env.VITE_USE_MOCK_API ?? env.VITE_USE_MOCK_API) !== 'false'

  return {
    server: {
      host: '0.0.0.0',
      port: 3000,
      proxy: {
        /**
         * 真实登录服务（124.70.99.123:10201/login）
         *
         * 必须写在 '/api' 前面：vite 按对象顺序匹配，先命中的生效。
         * 前端请求的是 `/api/login/auth-login`（baseURL=/api），
         * 这里 rewrite 掉 `/api`，拼成 `<target>/login/auth-login`。
         * 关掉 mock（VITE_USE_MOCK=false）后，登录/菜单/用户信息就走这个真实服务。
         */
        '/api/login': {
          changeOrigin: true,
          target: env.VITE_LOGIN_PROXY || 'http://124.70.99.123:10201',
          rewrite: (path) => path.replace(/^\/api/, '')
        },
        '/api': {
          changeOrigin: true,
          //FIXME[TEST_CODE]:使用Apifox云MOCK,联调阶段需要修改成网关地址
          target: process.env.TMS_DEV_API_TARGET ?? env.TMS_DEV_API_TARGET ??
            env.VITE_API_PROXY_TARGET ?? 'http://39.106.163.202:10001',
          rewrite: (path) => path.replace(/^\/api/, '')
        },
        '/fixed-asset-api': {
          changeOrigin: true,
          target: process.env.TMS_DEV_FIXED_ASSET_TARGET ?? env.TMS_DEV_FIXED_ASSET_TARGET ?? 'http://127.0.0.1:60002',
          rewrite: (path) => path.replace(/^\/fixed-asset-api/, '')
        },
        '/fixed-asset-admin-api': {
          changeOrigin: true,
          target: process.env.TMS_DEV_FIXED_ASSET_ADMIN_TARGET ?? env.TMS_DEV_FIXED_ASSET_ADMIN_TARGET ?? 'http://127.0.0.1:60001',
          rewrite: (path) => path.replace(/^\/fixed-asset-admin-api/, '')
        },
        '/captcha': {
          changeOrigin: true,
          //FIXME[TEST_CODE]:联调阶段需要修改成网关地址
          target: 'http://localhost:10010',
          rewrite: (path) => path.replace(/^\/captcha/, '')
        },
        '/ai': {
          changeOrigin: true,
          //FIXME[TEST_CODE]:正式环境直接走网关地址，不走这里了
          target: 'http://localhost:10250',
          rewrite: (path) => path.replace(/^\/ai/, '')
        },
        /**
         * J6 / J7 / J8 联调环境（各自独立服务，路径前缀就是服务 context-path，不做 rewrite）
         * - /affairs  J6 基础资料（司机/车辆/车队/挂车）
         * - /maintain J7 维保（维修/维修地点/保险/审车/保养）
         * - /oilcard  J7 油卡（油卡/ETC）
         * - /notify   J7 通知消息（公告/消息）
         * - /shipper-api  J8 货主服务（两个 mock 开关都为 false 时才走这里，否则走 mock）
         */
        '/affairs': {
          changeOrigin: true,
          target: env.VITE_AFFAIRS_PROXY || 'http://114.215.193.13:10089'
        },
        '/maintain': {
          changeOrigin: true,
          target: env.VITE_MAINTAIN_PROXY || 'http://8.153.91.84:10001'
        },
        '/oilcard': {
          changeOrigin: true,
          target: env.VITE_OILCARD_PROXY || 'http://114.215.187.14:10003'
        },
        '/notify': {
          changeOrigin: true,
          target: env.VITE_NOTIFY_PROXY || 'http://114.215.187.14:10002'
        },
        /**
         * 货主代理必须叫 `/shipper-api`，不能用 `/shipper`
         * —— 前端路由本身是 `/shipper/list`、`/shipper/add`，
         * 代理前缀一旦写成 `/shipper`，页面导航会被一起转发到后端，页面变成一段 JSON。
         * 后端 context-path 是 /shipper，所以这里 rewrite 掉前缀补回来。
         */
        '/shipper-api': {
          changeOrigin: true,
          target: env.VITE_SHIPPER_PROXY || 'http://8.155.143.101:10500/shipper',
          rewrite: (path) => path.replace(/^\/shipper-api/, '')
        },
        // 企业办公-组织结构：context-path 是 /enterprise-office/organization，
        // 这里只代理到网关的 /enterprise-office，路径 /organization/... 原样带过去
        '/organization': {
          changeOrigin: true,
          target: env.VITE_ORG_PROXY || 'http://47.95.240.7:10202/enterprise-office'
        },
        /**
         * J3 业务资料（业务类型/船公司/报关行/柜型/堆场/货物/费用项目/合同类型/合同模板）
         *
         * 代理前缀不能叫 /business-material —— 页面路由里有 /business-material/goods，
         * 那样点菜单会被转发成一段 JSON（和 /shipper 的老坑一样）。
         * 后端 context-path 是 /business-material，这里 rewrite 把前缀补回去。
         *
         * 两台实例同库不同版本：
         * - /bm-api     → 121.41.122.88:11001（业务类型/柜型/堆场/报关行/船公司 正常）
         * - /bm-api-alt → 47.112.117.40:10401（合同模板 正常）
         */
        '/bm-api-alt': {
          changeOrigin: true,
          target:
            env.VITE_BUSINESS_MATERIAL_ALT_PROXY ||
            'http://47.112.117.40:10401/business-material',
          rewrite: (path) => path.replace(/^\/bm-api-alt/, '')
        },
        '/bm-api': {
          changeOrigin: true,
          target: env.VITE_BUSINESS_MATERIAL_PROXY || 'http://121.41.122.88:11001/business-material',
          rewrite: (path) => path.replace(/^\/bm-api/, '')
        }
      }
    },
    build: {
      assetsDir: 'static',
      chunkSizeWarningLimit: 2500,
      rollupOptions: {
        output: {
          manualChunks(id) {
            if (id.includes('node_modules')) {
              return id.toString().split('node_modules/')[1].split('/')[0].toString()
            }
          }
        },
        external: new RegExp('views/sample/.*')
      }
    },
    plugins: [
      //mkcert(),
      vue(),
      vueDevTools(),
      AutoImport({
        resolvers: [ElementPlusResolver()]
      }),
      Components({
        resolvers: [ElementPlusResolver()]
      }),
      ...(useMockApi ? [mockApiPlugin({ business: useMockBusiness })] : [])
    ],
    resolve: {
      alias: {
        '@': fileURLToPath(new URL('./src', import.meta.url))
      }
    }
  }
})
