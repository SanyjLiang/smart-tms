import { expect, describe, it, beforeEach } from 'vitest'
import { mount } from '@vue/test-utils'
import { createRouter, createMemoryHistory } from 'vue-router'
import { Setting, User } from '@element-plus/icons-vue'
import SidebarMenu from '@/components/layout/SidebarMenu.vue'
import { DEFAULT_MENU_ICON } from '@/components/layout/icons'

/**
 * 侧边菜单组件测试
 * 测试指令 pnpm test:unit sidebar-menu
 */

/**
 * 取出图标组件渲染出来的 path 数据，用于比对
 * @param icon Element Plus 图标组件
 * @returns path 的 d 属性值
 */
function iconPath(icon: any): string {
  const wrapper = mount(icon)
  return wrapper.find('path').attributes('d') ?? ''
}

/** 后端 / Apifox mock 实际返回的菜单数据（icon 为 IconXxx 命名） */
const mockMenus = [
  {
    id: 1,
    text: '系统管理',
    icon: 'IconSetting',
    children: [
      { id: 11, text: '系统管理1', href: '/un-1', icon: 'IconSetting', pid: 1 },
      { id: 12, text: '系统管理2', href: '/un-2', icon: 'IconSetting', pid: 1 }
    ]
  },
  {
    id: 2,
    text: '用户管理',
    icon: 'IconUser',
    children: [
      { id: 21, text: '用户管理1', href: '/un-11', icon: 'IconUser', pid: 2 }
    ]
  }
]

describe('SidebarMenu 侧边菜单', () => {
  let router: any

  beforeEach(async () => {
    router = createRouter({
      history: createMemoryHistory(),
      routes: [{ path: '/', component: { template: '<div />' } }]
    })
    await router.push('/')
    await router.isReady()
  })

  // 菜单文字正常渲染
  it('渲染菜单名称与层级', () => {
    const wrapper = mount(SidebarMenu, {
      props: { menus: mockMenus as any, activePath: '/un-1' },
      global: { plugins: [router] }
    })
    expect(wrapper.text()).toContain('系统管理')
    expect(wrapper.text()).toContain('用户管理')
  })

  // IconXxx 命名的菜单图标能渲染出正确的图形，不会退化成默认图标
  it('IconXxx 命名的菜单图标渲染出正确图形', () => {
    const wrapper = mount(SidebarMenu, {
      props: { menus: mockMenus as any, activePath: '/un-1' },
      global: { plugins: [router] }
    })
    const html = wrapper.html()
    // 应包含设置图标的图形，且不应出现默认图标（四宫格）的图形
    expect(html).toContain(iconPath(Setting))
    expect(html).not.toContain(iconPath(DEFAULT_MENU_ICON as any))
    // 用户管理用用户图标
    expect(html).toContain(iconPath(User))
  })

  // 选中菜单项时抛出路由地址
  it('选中菜单项时抛出对应的路由地址', async () => {
    const wrapper = mount(SidebarMenu, {
      props: { menus: mockMenus as any, activePath: '/un-1' },
      global: { plugins: [router] }
    })
    const item = wrapper.findAll('.el-menu-item').find((el) => el.text() === '系统管理1')
    expect(item).toBeTruthy()
    await item!.trigger('click')
    expect(wrapper.emitted('select')?.[0]).toEqual(['/un-1'])
  })
})
