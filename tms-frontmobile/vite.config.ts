import type { Plugin } from 'vite'
import Uni from '@uni-helper/plugin-uni'
import { isMpWeixin } from '@uni-helper/uni-env'
import UniHelperComponents from '@uni-helper/vite-plugin-uni-components'
import UniHelperLayouts from '@uni-helper/vite-plugin-uni-layouts'
import UniHelperManifest from '@uni-helper/vite-plugin-uni-manifest'
import UniHelperPages from '@uni-helper/vite-plugin-uni-pages'
import Optimization from '@uni-ku/bundle-optimizer'
import UniKuRoot from '@uni-ku/root'
import { UniEchartsResolver } from 'uni-echarts/resolver'
import { UniEcharts } from 'uni-echarts/vite'
import UnoCSS from 'unocss/vite'
import AutoImport from 'unplugin-auto-import/vite'
import { defineConfig, loadEnv } from 'vite'
import { loginMockPlugin } from './mock/login-mock'
import { WotResolver } from './src/resolver'

/**
 * uni-app 的 `static` 目录由它自己的拷贝逻辑处理，不经过 Vite 的资源管线，
 * 所以 index.html 里的 `static/xxx` 不会被自动补上 `base` 前缀。
 * 这里在 Vite 处理完 HTML 之后，统一补一次，保证部署到二级目录时 favicon 等路径正确。
 */
function htmlStaticBase(): Plugin {
  let base = '/'
  return {
    name: 'html-static-base',
    configResolved(config) {
      base = config.base
    },
    transformIndexHtml: {
      order: 'post',
      handler: html => html.replace(/(href|src)="(static\/)/g, `$1="${base}$2`),
    },
  }
}

// https://vitejs.dev/config/
export default defineConfig(({ mode }) => {
  const env = loadEnv(mode, process.cwd(), '')
  // 显式 VITE_USE_MOCK=true 才启用登录/业务 mock；默认走真实后端
  const useMock = env.VITE_USE_MOCK === 'true'
  // 后端网关地址：默认本地 10001，可用 VITE_PROXY_TARGET 覆盖（如云服务器地址）
  const proxyTarget = env.VITE_PROXY_TARGET || 'http://localhost:10001'
  console.log(`[tms-mobile] mock=${useMock ? 'on' : 'off'} proxy=${proxyTarget}`)

  return {
  base: '/h5/',
  server: {
    port: 3001,
    strictPort: true,
    proxy: {
      '/api': { target: proxyTarget, changeOrigin: true, rewrite: path => path.replace(/^\/api/, '') },
    },
  },
  optimizeDeps: {
    exclude: ['@wot-ui/ui', 'uni-echarts'],
  },
  plugins: [
    // 本地开发登录 mock：VITE_USE_MOCK=false 时关闭，改走真实登录接口
    ...(useMock ? [loginMockPlugin()] : []),
    htmlStaticBase(),
    {
      name: 'mobile-oidc-callback',
      configureServer(server) {
        server.middlewares.use((req, res, next) => {
          const url = new URL(req.url || '/', 'http://localhost')
          if (url.pathname !== '/signin-callback')
            return next()
          res.writeHead(302, { Location: `/h5/pages/auth/logincallbak${url.search}`, 'Cache-Control': 'no-store' })
          res.end()
        })
      },
    },
    // https://github.com/uni-helper/vite-plugin-uni-manifest
    UniHelperManifest(),
    // https://github.com/uni-helper/vite-plugin-uni-pages
    UniHelperPages({
      dts: 'src/uni-pages.d.ts',
      subPackages: [
        'src/subPages',
      ],
      /**
       * 排除的页面，相对于 dir 和 subPackages
       * @default []
       */
      exclude: ['**/components/**/*.*'],
    }),
    // https://github.com/uni-helper/vite-plugin-uni-layouts
    UniHelperLayouts(),
    // https://github.com/uni-helper/vite-plugin-uni-components
    UniHelperComponents({
      resolvers: [WotResolver(), UniEchartsResolver()],
      dts: 'src/components.d.ts',
      dirs: ['src/components', 'src/business'],
      directoryAsNamespace: true,
    }),
    // https://github.com/uni-ku/root
    UniKuRoot(),
    // https://uni-echarts.xiaohe.ink
    UniEcharts(),
    // https://uni-helper.cn/plugin-uni
    Uni(),
    // https://github.com/uni-ku/bundle-optimizer
    Optimization({
      enable: isMpWeixin,
      logger: false,
    }),
    // https://github.com/antfu/unplugin-auto-import
    AutoImport({
      imports: ['vue', '@vueuse/core', 'pinia', 'uni-app', {
        from: '@wot-ui/router',
        imports: ['createRouter', 'useRouter', 'useRoute'],
      }, {
        from: '@wot-ui/ui',
        imports: ['useToast', 'useDialog', 'useNotify', 'CommonUtil'],
      }, {
        from: 'alova/client',
        imports: ['usePagination', 'useRequest'],
      }],
      dts: 'src/auto-imports.d.ts',
      dirs: ['src/composables', 'src/store', 'src/utils', 'src/api'],
      vueTemplate: true,
    }),
    // https://github.com/antfu/unocss
    // see unocss.config.ts for config
    UnoCSS(),
  ],
  css: {
    preprocessorOptions: {
      scss: {
        api: 'modern-compiler',
        silenceDeprecations: ['legacy-js-api'],
      },
    },
  },
  }
})
