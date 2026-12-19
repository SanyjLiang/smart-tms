import type { RegionOption } from '@/components/region/type'

// 地区编码取自本项目的 t_area 初始化脚本，仅保留演示所需的分支。
export const demoRegionOptions: RegionOption[] = [
  {
    value: '320000',
    label: '江苏省',
    children: [
      {
        value: '320100',
        label: '南京市',
        children: [
          { value: '320106', label: '鼓楼区' },
          { value: '320115', label: '江宁区' }
        ]
      },
      {
        value: '320500',
        label: '苏州市',
        children: [{ value: '320506', label: '吴中区' }]
      }
    ]
  },
  {
    value: '330000',
    label: '浙江省',
    children: [
      {
        value: '330100',
        label: '杭州市',
        children: [{ value: '330106', label: '西湖区' }]
      }
    ]
  }
]
