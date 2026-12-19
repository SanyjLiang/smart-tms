import { expect, describe, it } from 'vitest'
import { mount } from '@vue/test-utils'
import QrCodeCard from '@/components/dashboard/QrCodeCard.vue'

/**
 * 二维码卡片组件测试
 * 测试指令 pnpm test:unit qr-code-card
 */
describe('QrCodeCard 二维码卡片', () => {
  // 有图片地址时渲染图片
  it('有图片地址时渲染图片', () => {
    const wrapper = mount(QrCodeCard, {
      props: { items: [{ label: '移动端', src: '/qr-mobile.png' }] }
    })
    const img = wrapper.find('img')
    expect(img.exists()).toBe(true)
    expect(img.attributes('src')).toBe('/qr-mobile.png')
    expect(wrapper.text()).toContain('移动端')
  })

  // 图片地址为空时渲染占位框，不出现破图
  it('图片地址为空时渲染占位框', () => {
    const wrapper = mount(QrCodeCard, {
      props: { items: [{ label: '移动端', src: '' }, { label: '微信号' }] }
    })
    expect(wrapper.findAll('img').length).toBe(0)
    expect(wrapper.findAll('.qr-image.is-empty').length).toBe(2)
    expect(wrapper.text()).toContain('移动端')
    expect(wrapper.text()).toContain('微信号')
  })

  // 两个二维码水平排列
  it('两个二维码水平排列', () => {
    const wrapper = mount(QrCodeCard, {
      props: { items: [{ label: '移动端' }, { label: '微信号' }] }
    })
    const items = wrapper.findAll('.qr-item')
    expect(items.length).toBe(2)
    expect(wrapper.find('.qr-list').classes()).toContain('qr-list')
  })
})
