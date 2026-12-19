import { fileURLToPath } from 'node:url'
import { mergeConfig, defineConfig, configDefaults } from 'vitest/config'
import viteConfig from './vite.config'

const resolvedViteConfig =
  typeof viteConfig === 'function'
    ? viteConfig({ mode: 'test', command: 'serve', isSsrBuild: false, isPreview: false })
    : viteConfig

export default mergeConfig(
  resolvedViteConfig,
  defineConfig({
    // 组件测试由 Vite 处理 Element Plus 按需引入的 CSS。
    ssr: { noExternal: [/element-plus\/es\/components\/.*\/style/] },
    test: {
      environment: 'jsdom',
      exclude: [...configDefaults.exclude, 'e2e/**'],
      root: fileURLToPath(new URL('./', import.meta.url)),
      server: {
        deps: {
          // Element Plus 的组件样式是副作用导入，交给 Vite 处理才能在测试环境里正常加载
          inline: ['element-plus']
        }
      }
    }
  })
)
