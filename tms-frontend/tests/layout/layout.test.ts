import { expect, describe, it, beforeEach } from 'vitest'
import {
  MENU_ICON_MAP,
  GLOBAL_ICON_MAP,
  DEFAULT_MENU_ICON,
  resolveMenuIcon
} from '@/components/layout/icons'
import { getStorage, setStorage, removeStorage } from '@/utils/storage'

/**
 * 菜单图标解析与本地存储封装测试
 * 测试指令 pnpm test:unit layout
 */
describe('菜单图标解析', () => {
  // 已收录的后端图标名能解析出对应的图标组件
  it('解析已收录的后端图标名', () => {
    expect(resolveMenuIcon('CopyOutlined')).toBe(MENU_ICON_MAP.CopyOutlined)
    expect(resolveMenuIcon('CarOutlined')).toBe(MENU_ICON_MAP.CarOutlined)
  })

  // IconXxx 命名（后端 / Apifox mock 在用）能解析出对应图标
  it('解析 IconXxx 命名的图标名', () => {
    expect(resolveMenuIcon('IconSetting')).toBe(GLOBAL_ICON_MAP.IconSetting)
    expect(resolveMenuIcon('IconUser')).toBe(GLOBAL_ICON_MAP.IconUser)
    // 不能再回退到默认图标
    expect(resolveMenuIcon('IconSetting')).not.toBe(DEFAULT_MENU_ICON)
  })

  // 两套命名指向同一个 Element Plus 图标
  it('两套命名指向同一个 Element Plus 图标', () => {
    expect(resolveMenuIcon('IconSetting')).toBe(resolveMenuIcon('SettingOutlined'))
    expect(resolveMenuIcon('IconBell')).toBe(resolveMenuIcon('SoundOutlined'))
    expect(resolveMenuIcon('IconDataAnalysis')).toBe(resolveMenuIcon('AreaChartOutlined'))
  })

  // 未收录的图标名回退到默认图标
  it('未收录的图标名回退到默认图标', () => {
    expect(resolveMenuIcon('NotExistIcon')).toBe(DEFAULT_MENU_ICON)
  })

  // 默认兜底图标不是四宫格网格图标（Menu），避免与设计效果不符
  it('默认兜底图标不是四宫格网格图标', () => {
    expect(DEFAULT_MENU_ICON).not.toBe(MENU_ICON_MAP.Menu)
    expect(DEFAULT_MENU_ICON).not.toBe(GLOBAL_ICON_MAP.IconMenu)
  })

  // 缺失图标名回退到默认图标
  it('缺失图标名回退到默认图标', () => {
    expect(resolveMenuIcon()).toBe(DEFAULT_MENU_ICON)
    expect(resolveMenuIcon('')).toBe(DEFAULT_MENU_ICON)
  })
})

describe('本地存储封装', () => {
  beforeEach(() => {
    removeStorage('demo')
  })

  // 写入后能原样读出
  it('写入后能原样读出', () => {
    setStorage('demo', { a: 1, b: ['x'] })
    expect(getStorage('demo', null)).toEqual({ a: 1, b: ['x'] })
  })

  // 键不存在时返回默认值
  it('键不存在时返回默认值', () => {
    expect(getStorage('demo', 'fallback')).toBe('fallback')
  })

  // 数据损坏时返回默认值
  it('数据损坏时返回默认值', () => {
    window.localStorage.setItem('tms:demo', '{不是合法JSON')
    expect(getStorage('demo', 'fallback')).toBe('fallback')
  })

  // 移除后读不到数据
  it('移除后读不到数据', () => {
    setStorage('demo', 'value')
    removeStorage('demo')
    expect(getStorage('demo', 'fallback')).toBe('fallback')
  })
})
