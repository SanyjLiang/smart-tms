import { expect, describe, it } from 'vitest'
import { mount } from '@vue/test-utils'
import { createRouter, createMemoryHistory } from 'vue-router'
import { createPinia, setActivePinia } from 'pinia'
import { existsSync, readFileSync, readdirSync, statSync } from 'node:fs'
import { join } from 'node:path'
import TopBar from '@/components/layout/TopBar.vue'

/**
 * 顶栏组件与类名约定测试
 *
 * ⚠️ 为什么要有这条约定：
 * @form-create/designer 会注入一段全局样式（src/style/icon.css），内含
 *   @font-face{font-family:'fc-icon'; src:url(fonts/fc-icons.woff) format('woff')}
 *   以及 250+ 条 `.icon-xxx:before{content:'\eXXX'}` 规则（字体图标库）。
 * 类名恰好等于某个 `icon-xxx` 的元素会被命中，在元素左侧多生成一个伪元素；
 * fc-icon 的字体文件是相对路径，构建后失效、字体永远加载不出来，
 * 该字符由系统字体兜底渲染，视觉上就是一个空心方块。
 */

/** form-create 字体图标的样式文件路径 */
const DESIGNER_ICON_CSS = join(
  process.cwd(),
  'node_modules/@form-create/designer/src/style/icon.css'
)

/**
 * 依赖包不可用时的兜底清单（取自 form-create 的常用图标名）
 */
const FALLBACK_ICON_NAMES = [
  'icon-btn',
  'icon-btn-group',
  'icon-search',
  'icon-reset',
  'icon-list',
  'icon-grid',
  'icon-config',
  'icon-shortcut',
  'icon-add',
  'icon-edit',
  'icon-delete',
  'icon-close',
  'icon-ai-chat'
]

/**
 * 读取 form-create 字体图标的类名清单
 * @returns 类名数组
 */
function loadDesignerIconNames(): string[] {
  if (!existsSync(DESIGNER_ICON_CSS)) return FALLBACK_ICON_NAMES
  const css = readFileSync(DESIGNER_ICON_CSS, 'utf8')
  const names = new Set<string>()
  const re = /\.icon-[a-zA-Z0-9-]+:before\s*\{/g
  let matched = re.exec(css)
  while (matched) {
    names.add(matched[0].slice(1, matched[0].indexOf(':before')))
    matched = re.exec(css)
  }
  return names.size > 0 ? Array.from(names) : FALLBACK_ICON_NAMES
}

/**
 * 递归收集指定目录下的所有 .vue 文件
 * @param dir 目录路径
 * @returns 文件路径数组
 */
function collectVueFiles(dir: string): string[] {
  const files: string[] = []
  for (const name of readdirSync(dir)) {
    const full = join(dir, name)
    if (statSync(full).isDirectory()) {
      files.push(...collectVueFiles(full))
    } else if (name.endsWith('.vue')) {
      files.push(full)
    }
  }
  return files
}

/**
 * 取出模板里 class 属性中的每个类名
 * @param source 文件源码
 * @returns 类名数组
 */
function extractClassTokens(source: string): string[] {
  const tokens: string[] = []
  const re = /\bclass="([^"]*)"/g
  let matched = re.exec(source)
  while (matched) {
    const attr = matched[1] ?? ''
    attr
      .split(/\s+/)
      .filter(Boolean)
      .forEach((token) => tokens.push(token))
    matched = re.exec(source)
  }
  return tokens
}

describe('TopBar 顶部栏', () => {
  // 渲染出的按钮类名不得命中 form-create 的字体图标类名
  it('按钮类名不命中 form-create 字体图标类名', () => {
    setActivePinia(createPinia())
    const router = createRouter({
      history: createMemoryHistory(),
      routes: [{ path: '/', component: { template: '<div />' } }]
    })
    const wrapper = mount(TopBar, { global: { plugins: [router] } })
    const dangerous = new Set(loadDesignerIconNames())
    const offenders: string[] = []
    wrapper.findAll('button').forEach((button) => {
      button.classes().forEach((cls) => {
        if (dangerous.has(cls)) offenders.push(cls)
      })
    })
    expect(offenders).toEqual([])
  })
})

describe('类名约定', () => {
  // 整个 src 目录下的模板类名都不得命中 form-create 的字体图标类名
  it('src 下的模板类名都不命中 form-create 字体图标类名', () => {
    const dangerous = new Set(loadDesignerIconNames())
    const srcDir = join(process.cwd(), 'src')
    const offenders: string[] = []
    collectVueFiles(srcDir).forEach((file) => {
      extractClassTokens(readFileSync(file, 'utf8')).forEach((token) => {
        if (dangerous.has(token)) offenders.push(`${file} -> ${token}`)
      })
    })
    expect(offenders).toEqual([])
  })
})
