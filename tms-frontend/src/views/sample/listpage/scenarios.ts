import type { ListColumn, ListQuery, StatusOption } from '@/components/listpage/type'
import type { MyFormItemAttr } from '@/components/myform/type'

export interface ExampleRow {
  id: number
  code: string
  name: string
  detail: string
  status: string
  amount: number
}
type Model = { keyword: string }
interface Scenario {
  key: string
  title: string
  columns: ListColumn[]
  fields: MyFormItemAttr[]
  options: StatusOption[]
  tabs?: StatusOption[]
  paginated: boolean
  records: ExampleRow[]
}
function build(
  key: string,
  title: string,
  labels: [string, string, string],
  names: string[],
  details: string[],
  states: string[],
  count: number
): Scenario {
  const report = key === 'report'
  const options = states.map((label, i) => ({
    value: String(i),
    label,
    color: i ? '#a45a10' : '#167343'
  }))
  const records = Array.from({ length: count }, (_, i) => ({
    id: i + 1,
    code: report
      ? i + 1 + '月'
      : key === 'vehicle'
        ? '粤B·' + String(12001 + i)
        : (key === 'oil' ? 'YK' : 'HZ') + String(1001 + i),
    name: names[i % names.length]! + (key === 'shipper' ? String(i + 1).padStart(2, '0') : ''),
    detail: details[i % details.length]!,
    status: String(i % states.length),
    amount: (i + 1) * 3
  }))
  const columns: ListColumn[] = [
    { prop: 'code', label: labels[0], filter: { type: 'text' } },
    { prop: 'name', label: labels[1], filter: { type: 'text' } },
    { prop: 'detail', label: labels[2] },
    report
      ? { prop: 'amount', label: '新增客户数', 'min-width': 190, filter: { type: 'range' } }
      : { prop: 'status', label: '状态', filter: { type: 'select', options } }
  ]
  return {
    key,
    title,
    columns,
    records,
    options,
    paginated: !report,
    fields: [
      {
        type: 'input',
        prop: 'keyword',
        label: '关键字',
        fprops: { placeholder: labels[0] + ' / ' + labels[1], clearable: true }
      }
    ],
    tabs:
      key === 'oil'
        ? [
            { value: 'all', label: '全部', count },
            ...options.map((opt) => ({
              ...opt,
              count: records.filter((r) => r.status === opt.value).length
            }))
          ]
        : undefined
  }
}
export const scenarios = [
  build(
    'shipper',
    '货主列表',
    ['货主编号', '货主名称', '所属地区'],
    ['远帆物流', '南港贸易', '新桥供应链'],
    ['深圳', '广州', '珠海'],
    ['合作中', '已停用'],
    36
  ),
  build(
    'vehicle',
    '车辆列表',
    ['车牌号', '车辆类型', '所属车队'],
    ['集装箱牵引车', '厢式货车'],
    ['港区车队', '城配车队'],
    ['运营中', '维保中'],
    28
  ),
  build(
    'oil',
    '油卡列表',
    ['油卡编号', '卡种', '关联车辆'],
    ['主卡', '副卡'],
    ['粤B·12001', '粤B·12002', '粤B·12003'],
    ['使用中', '已停用'],
    32
  ),
  build(
    'report',
    '无分页报表',
    ['统计月份', '销售小组', '区域'],
    ['销售一组', '销售二组'],
    ['华南', '华东'],
    ['汇总'],
    12
  )
]
export function queryExample(s: Scenario, q: ListQuery<Model>) {
  const keyword = q.filters.keyword.trim().toLowerCase()
  const matches = s.records.filter(
    (row) =>
      (!keyword || (row.code + ' ' + row.name).toLowerCase().includes(keyword)) &&
      (q.status === undefined || q.status === 'all' || row.status === q.status) &&
      Object.entries(q.headers).every(([key, value]) =>
        typeof value === 'object' && !Array.isArray(value)
          ? Number(row[key as keyof ExampleRow]) >= (value.min ?? -Infinity) &&
            Number(row[key as keyof ExampleRow]) <= (value.max ?? Infinity)
          : key === 'status'
            ? row.status === value
            : String(row[key as keyof ExampleRow] ?? '')
                .toLowerCase()
                .includes(String(value).toLowerCase())
      )
  )
  const n = q.pageSize,
    start = ((q.pageIndex ?? 1) - 1) * (n ?? 0)
  return {
    total: matches.length,
    rows: n === undefined ? matches : matches.slice(start, start + n)
  }
}
