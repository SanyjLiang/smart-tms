import type { Plugin } from 'vite'
import type { IncomingMessage, ServerResponse } from 'node:http'

/**
 * 开发环境本地 Mock API
 *
 * 仅当 VITE_USE_MOCK_API=true 时启用，用于在真实网关未启动时：
 * 1. 允许 admin / 123456 登录
 * 2. 返回货主菜单
 * 3. 提供货主列表、下拉、详情数据
 *
 * 关闭方式：把 .env.development.local 里的 VITE_USE_MOCK_API 改成 false，
 * 或直接删除该文件，然后重启 dev server。
 */

const MOCK_ACCOUNTS = new Set(['admin', 'caiwu', 'kefu', 'diaodu', 'xiaoshou'])
const MOCK_PASSWORD = '123456'

const AREAS = ['华东', '华南', '华北', '西南', '东北']
const MANAGERS = ['张波', '李敏', '王强', '赵敏', '陈晨']
const CUSTOMER_SERVICES = ['刘洋', '周静', '孙悦', '吴磊', '郑爽']
const PREFIXES = ['速运', '顺丰', '京东', '中通', '圆通', '韵达', '申通', '德邦', '安能', '百世']

/**
 * 员工名单（组织结构服务 GET /employees/query 的 mock）
 *
 * employeeId 用字符串，和真实服务一致（雪花 ID 转 number 会丢精度）。
 * 10–14 当作销售，20–24 当作客服，和货主示例数据的 managerId / customerServiceId 对得上。
 */
const MOCK_EMPLOYEES = [
  ...MANAGERS.map((name, index) => ({
    employeeId: String(10 + index),
    actualName: name,
    loginName: `sales${index + 1}`,
    departmentName: '销售部',
    leaveFlag: false,
    disabledFlag: false
  })),
  ...CUSTOMER_SERVICES.map((name, index) => ({
    employeeId: String(20 + index),
    actualName: name,
    loginName: `cs${index + 1}`,
    departmentName: '客服部',
    leaveFlag: false,
    disabledFlag: false
  }))
]

/** 按 employeeId 找员工姓名（写接口回写 managerName / customerServiceName 用） */
function employeeName(id: number | string): string {
  return MOCK_EMPLOYEES.find((item) => item.employeeId === String(id))?.actualName ?? ''
}

interface MockShipper {
  shipperId: number
  consignor: string
  shortName: string | null
  area: string
  shipperNature: number
  verifyFlag: number
  tagType: number
  grade: number
  shipperType: number
  auditStatus: number
  managerId: number
  managerName: string
  customerServiceId: number
  customerServiceName: string
  taxPoint: number
  trackContent: string
  trackTime: string
  accountPeriod: number
  createUserName: string
  createTime: string
  remark: string | null
  makeInvoiceFlag: number
  disableFlag: number
  contactList: Array<{
    contactId: number
    contactName: string
    contactPhone: string
    position: string
    remark: string
    defaultFlag: number
  }>
  /** 开票信息（编辑回填用，真实服务 detail 会返回） */
  invoiceList?: Array<Record<string, any>>
  /** 银行账户（编辑回填用） */
  paymentWayList?: Array<Record<string, any>>
  mailAddressList: Array<{
    mailAddressId: number
    receivePerson: string
    receivePersonPhone: string
    receiveProvinceCode: number
    receiveProvinceName: string
    receiveCityCode: number
    receiveCityName: string
    receiveDistrictCode: number
    receiveDistrictName: string
    receiveAddress: string
    defaultFlag: number
  }>
}

const shippers: MockShipper[] = Array.from({ length: 25 }, (_, index) => {
  const seq = index + 1
  const prefix = PREFIXES[index % PREFIXES.length]
  return {
    shipperId: 1000 + seq,
    consignor: `${prefix}科技${seq}有限公司`,
    shortName: index % 5 === 0 ? null : `${prefix}${seq}`,
    area: AREAS[index % AREAS.length],
    shipperNature: index % 3 === 0 ? 1 : 0,
    verifyFlag: index % 4 === 0 ? 0 : 1,
    tagType: (index % 3) + 1,
    grade: (index % 3) + 1,
    shipperType: index % 2,
    auditStatus: (index % 3) + 1,
    managerId: 10 + (index % 5),
    managerName: index % 5 === 0 ? '' : MANAGERS[index % MANAGERS.length],
    customerServiceId: 20 + (index % 5),
    customerServiceName: CUSTOMER_SERVICES[index % CUSTOMER_SERVICES.length],
    taxPoint: index % 2 === 0 ? 9 : 6,
    trackContent: index % 2 === 0 ? '已电话沟通，等待确认报价' : '客户已确认，安排后续跟进',
    trackTime: `2026-11-${String((index % 28) + 1).padStart(2, '0')} 09:30:00`,
    accountPeriod: (index % 4) * 30,
    createUserName: 'admin',
    createTime: `2026-11-${String((index % 28) + 1).padStart(2, '0')} 10:00:00`,
    remark: index % 3 === 0 ? '重点客户' : null,
    makeInvoiceFlag: index % 2,
    disableFlag: 0,
    contactList: [
      {
        contactId: 5000 + seq * 10 + 1,
        contactName: `${MANAGERS[index % MANAGERS.length]}${seq}`,
        contactPhone: `138${String(10000000 + index * 12345).slice(0, 8)}`,
        position: index % 2 === 0 ? '物流经理' : '采购主管',
        remark: '',
        defaultFlag: 1
      },
      {
        contactId: 5000 + seq * 10 + 2,
        contactName: `${CUSTOMER_SERVICES[index % CUSTOMER_SERVICES.length]}${seq}`,
        contactPhone: `139${String(20000000 + index * 23456).slice(0, 8)}`,
        position: '收货人',
        remark: '',
        defaultFlag: 0
      }
    ],
    mailAddressList: [
      {
        mailAddressId: 6000 + seq * 10 + 1,
        receivePerson: `${MANAGERS[index % MANAGERS.length]}${seq}`,
        receivePersonPhone: `138${String(10000000 + index * 12345).slice(0, 8)}`,
        receiveProvinceCode: 310000,
        receiveProvinceName: '上海市',
        receiveCityCode: 310100,
        receiveCityName: '上海市',
        receiveDistrictCode: 310115,
        receiveDistrictName: '浦东新区',
        receiveAddress: `外高桥保税区示例路 ${seq} 号`,
        defaultFlag: 1
      },
      {
        mailAddressId: 6000 + seq * 10 + 2,
        receivePerson: `${CUSTOMER_SERVICES[index % CUSTOMER_SERVICES.length]}${seq}`,
        receivePersonPhone: `139${String(20000000 + index * 23456).slice(0, 8)}`,
        receiveProvinceCode: 330000,
        receiveProvinceName: '浙江省',
        receiveCityCode: 330100,
        receiveCityName: '杭州市',
        receiveDistrictCode: 330110,
        receiveDistrictName: '余杭区',
        receiveAddress: `仁和街道示例仓库 ${seq} 号`,
        defaultFlag: 0
      }
    ],
    invoiceList: [
      {
        invoiceId: 7000 + seq * 10 + 1,
        invoiceName: `${prefix}科技${seq}有限公司`,
        invoiceNo: `91330100MA2${String(100000 + index).slice(0, 6)}X`,
        invoiceBankName: '招商银行',
        invoiceBankAccount: `6222020000${String(10000000 + index * 7).slice(0, 8)}`,
        invoicePhone: `0571-88${String(100000 + index).slice(0, 6)}`
      }
    ],
    paymentWayList: [
      {
        paymentWayId: 8000 + seq * 10 + 1,
        accountName: `${prefix}科技${seq}有限公司`,
        accountNumber: `6222020000${String(20000000 + index * 9).slice(0, 8)}`,
        bankName: '招商银行',
        bankBranchName: '杭州分行营业部',
        publicAccountFlag: 1
      }
    ]
  }
})

function ok<T>(data: T, message = 'success') {
  return {
    code: 10000,
    message,
    data
  }
}

function fail(message: string) {
  return {
    code: 9999,
    message,
    data: null
  }
}

function sendJson(res: ServerResponse, body: unknown, statusCode = 200) {
  res.statusCode = statusCode
  res.setHeader('Content-Type', 'application/json;charset=utf-8')
  res.end(JSON.stringify(body))
}

function readBody(req: IncomingMessage): Promise<string> {
  return new Promise((resolve, reject) => {
    let body = ''
    req.on('data', (chunk) => {
      body += chunk
    })
    req.on('end', () => resolve(body))
    req.on('error', reject)
  })
}

/** 解析 JSON 请求体（解析失败按空对象处理，避免 mock 直接 500） */
function parseJsonBody(text: string): Record<string, any> {
  if (!text) return {}
  try {
    return JSON.parse(text)
  } catch {
    return {}
  }
}

/**
 * 解析新建货主的请求体
 *
 * 真实接口是 multipart/form-data，货主信息在 `dto` 字段里是一个 JSON 字符串；
 * 为了调试方便，这里也接受直接发 JSON 的请求。
 */
function parseCreateDto(text: string): Record<string, any> {
  if (!text) return {}
  if (text.trimStart().startsWith('{')) return parseJsonBody(text)
  // 浏览器 FormData 发的是 name="dto"，部分客户端发 name=dto，两种都认
  const match = text.match(/name="?dto"?[\s\S]*?\r\n\r\n([\s\S]*?)\r\n--/)
  return match ? parseJsonBody(match[1].trim()) : {}
}

/** 审核状态文案（导出用） */
const AUDIT_STATUS_TEXT: Record<number, string> = {
  1: '待审核',
  2: '审核通过',
  3: '审核驳回'
}

/**
 * 把修改货主的 dto 合并进已有的 mock 记录
 *
 * 子表规则和真实服务一致：带 id 的更新，不带 id 的当成新增；
 * dto 里没传的字段保持原值。
 */
function applyShipperDto(target: MockShipper, dto: Record<string, any>) {
  if (dto.consignor !== undefined) target.consignor = String(dto.consignor)
  if (dto.shortName !== undefined) target.shortName = dto.shortName ? String(dto.shortName) : null
  if (dto.area !== undefined) target.area = String(dto.area ?? '')
  if (dto.shipperNature !== undefined) target.shipperNature = Number(dto.shipperNature)
  if (dto.tagType !== undefined) target.tagType = Number(dto.tagType)
  if (dto.grade !== undefined) target.grade = Number(dto.grade)
  if (dto.taxPoint !== undefined) target.taxPoint = Number(dto.taxPoint)
  if (dto.accountPeriod !== undefined) target.accountPeriod = Number(dto.accountPeriod)
  if (dto.remark !== undefined) target.remark = dto.remark ? String(dto.remark) : null
  if (dto.makeInvoiceFlag !== undefined) target.makeInvoiceFlag = Number(dto.makeInvoiceFlag)
  if (dto.managerId !== undefined) {
    target.managerId = Number(dto.managerId)
    target.managerName = employeeName(dto.managerId)
  }
  if (dto.customerServiceId !== undefined) {
    target.customerServiceId = Number(dto.customerServiceId)
    target.customerServiceName = employeeName(dto.customerServiceId)
  }
  if (Array.isArray(dto.shipperTypeList) && dto.shipperTypeList.length) {
    target.shipperType = Number(dto.shipperTypeList[0])
  }

  if (Array.isArray(dto.contactList)) {
    target.contactList = dto.contactList.map((contact: any, index: number) => ({
      contactId: Number(contact.contactId ?? target.shipperId * 100 + index + 1),
      contactName: String(contact.contactName ?? ''),
      contactPhone: String(contact.contactPhone ?? ''),
      position: String(contact.position ?? ''),
      remark: String(contact.remark ?? ''),
      defaultFlag: index === 0 ? 1 : 0
    }))
  }
  if (Array.isArray(dto.invoiceList)) {
    target.invoiceList = dto.invoiceList.map((invoice: any, index: number) => ({
      invoiceId: Number(invoice.invoiceId ?? target.shipperId * 100 + index + 1),
      invoiceName: String(invoice.invoiceName ?? ''),
      invoiceNo: String(invoice.invoiceNo ?? ''),
      invoiceBankName: String(invoice.invoiceBankName ?? ''),
      invoiceBankAccount: String(invoice.invoiceBankAccount ?? ''),
      invoicePhone: String(invoice.invoicePhone ?? '')
    }))
  }
  if (Array.isArray(dto.paymentWayList)) {
    target.paymentWayList = dto.paymentWayList.map((way: any, index: number) => ({
      paymentWayId: Number(way.paymentWayId ?? target.shipperId * 100 + index + 1),
      accountName: String(way.accountName ?? ''),
      accountNumber: String(way.accountNumber ?? ''),
      bankName: String(way.bankName ?? ''),
      bankBranchName: String(way.bankBranchName ?? ''),
      publicAccountFlag: Number(way.publicAccountFlag ?? 0)
    }))
  }
  if (Array.isArray(dto.mailAddressList)) {
    target.mailAddressList = dto.mailAddressList.map((address: any, index: number) => ({
      mailAddressId: Number(address.mailAddressId ?? target.shipperId * 100 + index + 1),
      receivePerson: String(address.receivePerson ?? ''),
      receivePersonPhone: String(address.receivePersonPhone ?? ''),
      receiveProvinceCode: Number(address.receiveProvinceCode ?? 0),
      receiveProvinceName: String(address.receiveProvinceName ?? ''),
      receiveCityCode: Number(address.receiveCityCode ?? 0),
      receiveCityName: String(address.receiveCityName ?? ''),
      receiveDistrictCode: Number(address.receiveDistrictCode ?? 0),
      receiveDistrictName: String(address.receiveDistrictName ?? ''),
      receiveAddress: String(address.receiveAddress ?? ''),
      defaultFlag: Number(address.defaultFlag ?? (index === 0 ? 1 : 0))
    }))
  }
}

/** 把新建货主的 dto 组装成一条 mock 货主记录（新货主固定「待校验 / 待审核」） */
function buildShipperFromDto(dto: Record<string, any>): MockShipper {
  const shipperId = shippers.reduce((max, item) => Math.max(max, item.shipperId), 1000) + 1
  const contacts: any[] = Array.isArray(dto.contactList) ? dto.contactList : []
  const addresses: any[] = Array.isArray(dto.mailAddressList) ? dto.mailAddressList : []
  return {
    shipperId,
    consignor: String(dto.consignor ?? ''),
    shortName: dto.shortName ? String(dto.shortName) : null,
    area: dto.area ? String(dto.area) : '',
    shipperNature: Number(dto.shipperNature ?? 0),
    verifyFlag: 0,
    tagType: Number(dto.tagType ?? 1),
    grade: Number(dto.grade ?? 2),
    shipperType:
      Array.isArray(dto.shipperTypeList) && dto.shipperTypeList.length
        ? Number(dto.shipperTypeList[0])
        : 0,
    auditStatus: 1,
    managerId: Number(dto.managerId ?? 0),
    managerName: employeeName(dto.managerId ?? ''),
    customerServiceId: Number(dto.customerServiceId ?? 0),
    customerServiceName: employeeName(dto.customerServiceId ?? ''),
    taxPoint: Number(dto.taxPoint ?? 0),
    trackContent: '',
    trackTime: '',
    accountPeriod: Number(dto.accountPeriod ?? 0),
    createUserName: 'admin',
    createTime: nowText(),
    remark: dto.remark ? String(dto.remark) : null,
    makeInvoiceFlag: Number(dto.makeInvoiceFlag ?? 0),
    disableFlag: 0,
    contactList: contacts.map((contact, index) => ({
      contactId: shipperId * 100 + index + 1,
      contactName: String(contact.contactName ?? ''),
      contactPhone: String(contact.contactPhone ?? ''),
      position: String(contact.position ?? ''),
      remark: String(contact.remark ?? ''),
      defaultFlag: index === 0 ? 1 : 0
    })),
    mailAddressList: addresses.map((address, index) => ({
      mailAddressId: shipperId * 100 + index + 1,
      receivePerson: String(address.receivePerson ?? ''),
      receivePersonPhone: String(address.receivePersonPhone ?? ''),
      receiveProvinceCode: Number(address.receiveProvinceCode ?? 0),
      receiveProvinceName: String(address.receiveProvinceName ?? ''),
      receiveCityCode: Number(address.receiveCityCode ?? 0),
      receiveCityName: String(address.receiveCityName ?? ''),
      receiveDistrictCode: Number(address.receiveDistrictCode ?? 0),
      receiveDistrictName: String(address.receiveDistrictName ?? ''),
      receiveAddress: String(address.receiveAddress ?? ''),
      defaultFlag: Number(address.defaultFlag ?? (index === 0 ? 1 : 0))
    }))
  }
}

/** 货主跟进记录（内存态，重启 dev server 会清空），字段对齐 J8 TraceReviewVO */
interface MockTrack {
  trackId: number
  shipperId: number
  trackWay: number
  intervieweeName: string
  trackContent: string
  employeeName: string
  departmentName: string
  trackTime: string
  nextTrackTime: string | null
  remark: string | null
  createTime: string
}

const shipperTracks: MockTrack[] = []
let trackSeq = 1

/** 当前时间，YYYY-MM-DD HH:mm:ss */
function nowText() {
  const now = new Date()
  const pad = (value: number) => String(value).padStart(2, '0')
  return `${now.getFullYear()}-${pad(now.getMonth() + 1)}-${pad(now.getDate())} ${pad(now.getHours())}:${pad(now.getMinutes())}:${pad(now.getSeconds())}`
}

/**
 * 校验单条货主信息的完整性
 *
 * 对应原型「校验信息」：把缺项一次性列出来，让业务同学补，
 * 不是阻断式校验，所以只返回问题清单。
 */
function verifyShipper(item: MockShipper) {
  const problems: string[] = []
  if (!item.consignor?.trim()) problems.push('货主名称为空')
  if (!item.shortName?.trim()) problems.push('货主简称为空')
  if (!item.area?.trim()) problems.push('所在地区为空')
  if (!item.managerName?.trim()) problems.push('未分配业务负责人')
  if (!item.customerServiceName?.trim()) problems.push('未分配客服负责人')
  if (!item.contactList?.length) problems.push('没有联系人')
  else if (!item.contactList.some((contact) => contact.defaultFlag === 1)) {
    problems.push('没有默认联系人')
  }
  if (!item.mailAddressList?.length) problems.push('没有可用地址')
  if (item.taxPoint === null || item.taxPoint === undefined) problems.push('税点为空')
  if (item.accountPeriod === null || item.accountPeriod === undefined) problems.push('账期为空')
  return problems
}

function createMenus() {
  return [
    {
      id: 'shipper',
      text: '货主管理',
      icon: 'IconTickets',
      children: [
        {
          id: 'shipper-add',
          text: '新建货主',
          icon: 'IconPlus',
          href: '/shipper/add'
        },
        {
          id: 'shipper-list',
          text: '货主管理',
          icon: 'IconTickets',
          href: '/shipper/list'
        }
      ]
    }
  ]
}

function filterShippers(keyword: string, onlyNoManager = false) {
  let list = shippers
  if (onlyNoManager) {
    list = list.filter((item) => !item.managerName)
  }
  const text = keyword.trim()
  if (!text) return list
  return list.filter(
    (item) => item.consignor.includes(text) || (item.shortName ?? '').includes(text)
  )
}

/** 业务接口的路径前缀：关掉 VITE_USE_MOCK_API 后这些不再由中间件应答，直接放行给代理 */
const BUSINESS_PREFIXES = ['/api/shipper', '/api/organization']

/**
 * 本地 mock 中间件
 *
 * @param options.business 是否应答业务接口（对应 VITE_USE_MOCK_API）。
 *   false 时只保留登录 / 当前用户 / 菜单，业务路径 `next()` 交给 vite 代理，
 *   这样可以做到「mock 登录 + 真实业务接口」。
 */
export function mockApiPlugin(options: { business?: boolean } = {}): Plugin {
  const mockBusiness = options.business !== false
  return {
    name: 'tms-dev-mock-api',
    apply: 'serve',
    configureServer(server) {
      server.middlewares.use(async (req, res, next) => {
        const url = new URL(req.url ?? '/', 'http://localhost')
        const pathname = url.pathname
        const method = req.method?.toUpperCase()

        // 业务 mock 关闭：业务路径不拦截，交给后面的代理规则
        if (!mockBusiness && BUSINESS_PREFIXES.some((prefix) => pathname.startsWith(prefix))) {
          next()
          return
        }

        try {
          // 登录
          if (method === 'POST' && pathname === '/api/login/auth-login') {
            const body = await readBody(req)
            const params = new URLSearchParams(body)
            const username = params.get('username') ?? ''
            const password = params.get('password') ?? ''
            if (MOCK_ACCOUNTS.has(username) && password === MOCK_PASSWORD) {
              sendJson(
                res,
                ok({
                  token: `mock-token-${username}`,
                  refreshToken: `mock-refresh-${username}`,
                  tokenHead: 'Bearer '
                })
              )
            } else {
              sendJson(res, fail('账号或密码错误'))
            }
            return
          }

          // 当前用户
          if (method === 'GET' && pathname === '/api/login/current-user') {
            sendJson(
              res,
              ok({
                id: '1',
                username: 'admin',
                avatar: '',
                roles: ['admin']
              })
            )
            return
          }

          // 菜单
          if (method === 'GET' && pathname === '/api/login/get-menus') {
            sendJson(res, ok(createMenus()))
            return
          }

          // 刷新 token
          if (method === 'POST' && pathname === '/api/login/refresh-token') {
            sendJson(
              res,
              ok({
                token: 'mock-token-admin',
                refreshToken: 'mock-refresh-admin',
                tokenHead: 'Bearer '
              })
            )
            return
          }

          // 员工列表（组织结构服务 GET /employees/query）
          if (method === 'GET' && pathname === '/api/organization/employees/query') {
            const keyword = (url.searchParams.get('keyword') ?? '').trim()
            const pageIndex = Number(url.searchParams.get('pageIndex') ?? 1)
            const pageSize = Number(url.searchParams.get('pageSize') ?? 20)
            const filtered = keyword
              ? MOCK_EMPLOYEES.filter(
                  (item) =>
                    item.actualName.includes(keyword) || (item.loginName ?? '').includes(keyword)
                )
              : MOCK_EMPLOYEES
            const start = (pageIndex - 1) * pageSize
            sendJson(
              res,
              ok({
                pageIndex,
                pageSize,
                total: filtered.length,
                pages: Math.ceil(filtered.length / pageSize),
                rows: filtered.slice(start, start + pageSize)
              })
            )
            return
          }

          // 新建货主（POST /Shipper/addShipper，multipart: dto + consignorImageFile + attachmentFiles）
          if (method === 'POST' && pathname === '/api/shipper/Shipper/addShipper') {
            const dto = parseCreateDto(await readBody(req))
            if (!dto.consignor || !dto.shortName || dto.shipperNature === undefined) {
              sendJson(res, fail('货主名称、货主简称、货主类型不能为空'))
              return
            }
            if (shippers.some((item) => item.consignor === dto.consignor)) {
              sendJson(res, fail('货主名称已存在'))
              return
            }
            shippers.unshift(buildShipperFromDto(dto))
            sendJson(res, ok(null))
            return
          }

          // 修改货主（PUT /operate/{shipperId}，JSON）
          const operateMatch = pathname.match(/^\/api\/shipper\/operate\/(\d+)$/)
          if (method === 'PUT' && operateMatch) {
            const shipperId = Number(operateMatch[1])
            const target = shippers.find((item) => item.shipperId === shipperId)
            if (!target) {
              sendJson(res, fail('货主不存在'))
              return
            }
            const dto = parseJsonBody(await readBody(req))
            applyShipperDto(target, dto)
            sendJson(res, ok(null))
            return
          }

          // 批量删除（DELETE /delete?shipperIds=1&shipperIds=2）
          if (method === 'DELETE' && pathname === '/api/shipper/delete') {
            const ids = url.searchParams.getAll('shipperIds').map((id) => Number(id))
            if (ids.length === 0) {
              sendJson(res, fail('[shipperIds]参数值缺失'))
              return
            }
            let removed = 0
            ids.forEach((id) => {
              const index = shippers.findIndex((item) => item.shipperId === id)
              if (index >= 0) {
                shippers.splice(index, 1)
                removed++
              }
            })
            sendJson(res, ok(removed))
            return
          }

          // 导出（GET /export）：真实服务回下载地址，这里回 data URL 让浏览器直接下载
          if (method === 'GET' && pathname === '/api/shipper/export') {
            const header = ['货主名称', '货主简称', '所在地区', '业务负责人', '客服负责人', '审核状态', '创建时间']
            const lines = shippers.map((item) =>
              [
                item.consignor,
                item.shortName ?? '',
                item.area,
                item.managerName,
                item.customerServiceName,
                AUDIT_STATUS_TEXT[item.auditStatus] ?? '',
                item.createTime
              ]
                .map((cell) => `"${String(cell).replace(/"/g, '""')}"`)
                .join(',')
            )
            const csv = '\uFEFF' + [header.join(','), ...lines].join('\r\n')
            sendJson(res, ok(`data:text/csv;charset=utf-8,${encodeURIComponent(csv)}`))
            return
          }

          // 货主列表（GET /Shipper/Manage/GetShipperList）
          if (method === 'GET' && pathname === '/api/shipper/Shipper/Manage/GetShipperList') {
            const keyword = url.searchParams.get('keyword') ?? ''
            const onlyNoManager = url.searchParams.get('onlyNoManager') === 'true'
            const pageIndex = Number(url.searchParams.get('pageIndex') ?? 1)
            const pageSize = Number(url.searchParams.get('pageSize') ?? 10)
            const shortName = (url.searchParams.get('shortName') ?? '').trim()
            const consignor = (url.searchParams.get('consignor') ?? '').trim()
            const area = (url.searchParams.get('area') ?? '').trim()
            const createUserName = (url.searchParams.get('createUserName') ?? '').trim()
            const shipperNature = url.searchParams.get('shipperNature')
            const verifyFlag = url.searchParams.get('verifyFlag')
            const tagType = url.searchParams.get('tagType')
            const grade = url.searchParams.get('grade')
            const shipperType = url.searchParams.get('shipperType')
            const managerId = url.searchParams.get('managerId')
            const customerServiceId = url.searchParams.get('customerServiceId')
            const auditStatus = url.searchParams.get('auditStatus')

            let filtered = filterShippers(keyword, onlyNoManager)
            if (shortName) {
              filtered = filtered.filter((item) => (item.shortName ?? '').includes(shortName))
            }
            if (consignor) {
              filtered = filtered.filter((item) => item.consignor.includes(consignor))
            }
            if (area) {
              filtered = filtered.filter((item) => item.area === area)
            }
            if (createUserName) {
              filtered = filtered.filter((item) => item.createUserName.includes(createUserName))
            }
            if (shipperNature) {
              filtered = filtered.filter((item) => String(item.shipperNature) === shipperNature)
            }
            if (verifyFlag) {
              filtered = filtered.filter((item) => String(item.verifyFlag) === verifyFlag)
            }
            if (tagType) {
              filtered = filtered.filter((item) => String(item.tagType) === tagType)
            }
            if (grade) {
              filtered = filtered.filter((item) => String(item.grade) === grade)
            }
            if (shipperType) {
              filtered = filtered.filter((item) => String(item.shipperType) === shipperType)
            }
            if (managerId) {
              filtered = filtered.filter((item) => String(item.managerId) === managerId)
            }
            if (customerServiceId) {
              filtered = filtered.filter(
                (item) => String(item.customerServiceId) === customerServiceId
              )
            }
            if (auditStatus) {
              filtered = filtered.filter((item) => String(item.auditStatus) === auditStatus)
            }

            const start = (pageIndex - 1) * pageSize
            sendJson(
              res,
              ok({
                pageIndex,
                pageSize,
                total: filtered.length,
                pages: Math.ceil(filtered.length / pageSize),
                rows: filtered.slice(start, start + pageSize)
              })
            )
            return
          }

          // 货主名称下拉（GET /Shipper/Manage/GetShipperNames）
          if (method === 'GET' && pathname === '/api/shipper/Shipper/Manage/GetShipperNames') {
            const keyword = url.searchParams.get('keyword') ?? ''
            const limit = Number(url.searchParams.get('limit') ?? 20)
            const rows = filterShippers(keyword)
              .slice(0, limit)
              .map((item) => ({
                shipperId: item.shipperId,
                consignor: item.consignor,
                shortName: item.shortName
              }))
            sendJson(res, ok(rows))
            return
          }

          // 货主详情
          const detailMatch = pathname.match(/^\/api\/shipper\/detail\/(\d+)$/)
          if (method === 'GET' && detailMatch) {
            const shipperId = Number(detailMatch[1])
            const shipper = shippers.find((item) => item.shipperId === shipperId)
            sendJson(res, shipper ? ok(shipper) : fail('货主不存在'))
            return
          }

          // 分配业务负责人（PUT /assigntransaction，body 是 [{shipperId, managerId}]）
          if (method === 'PUT' && pathname === '/api/shipper/assigntransaction') {
            const body = parseJsonBody(await readBody(req))
            const list: Array<{ shipperId: number; managerId: number }> = Array.isArray(body)
              ? body
              : []
            if (!list.length) {
              sendJson(res, fail('请先选择货主'))
              return
            }
            for (const item of list) {
              const shipper = shippers.find((row) => row.shipperId === Number(item.shipperId))
              if (!shipper) continue
              if (!item.managerId) {
                sendJson(res, fail('请选择业务负责人'))
                return
              }
              shipper.managerId = Number(item.managerId)
              shipper.managerName = employeeName(item.managerId)
            }
            sendJson(res, ok(list.length))
            return
          }

          // 分配客服负责人（PUT /shipper/principal，body 是 AssignCustomerDTO）
          if (method === 'PUT' && pathname === '/api/shipper/shipper/principal') {
            const body = parseJsonBody(await readBody(req))
            const ids: number[] = body.shipperIdList ?? []
            const employeeId = Number((body.employeeIdList ?? [])[0])
            if (!ids.length) {
              sendJson(res, fail('请先选择货主'))
              return
            }
            if (!employeeId) {
              sendJson(res, fail('请选择客服负责人'))
              return
            }
            ids.forEach((id) => {
              const shipper = shippers.find((item) => item.shipperId === Number(id))
              if (!shipper) return
              shipper.customerServiceId = employeeId
              shipper.customerServiceName = employeeName(employeeId)
            })
            sendJson(res, ok(ids.length))
            return
          }

          // 批量审核（PUT /audit，body 是 ShipperBatchAuditDTO）
          if (method === 'PUT' && pathname === '/api/shipper/audit') {
            const body = parseJsonBody(await readBody(req))
            const ids: number[] = body.shipperIdList ?? []
            const auditStatus = Number(body.auditStatus)
            if (!ids.length) {
              sendJson(res, fail('请先选择货主'))
              return
            }
            if (![2, 3].includes(auditStatus)) {
              sendJson(res, fail('审核结果只能是「审核通过」或「审核驳回」'))
              return
            }
            const invalid = ids.filter((id) => {
              const shipper = shippers.find((item) => item.shipperId === Number(id))
              return !shipper || shipper.auditStatus !== 1
            })
            if (invalid.length) {
              sendJson(res, fail('只能审核待审核的货主，请重新选择'))
              return
            }
            ids.forEach((id) => {
              const shipper = shippers.find((item) => item.shipperId === Number(id))
              if (!shipper) return
              shipper.auditStatus = auditStatus
              if (body.auditRemark) shipper.remark = String(body.auditRemark)
            })
            sendJson(res, ok(ids.length))
            return
          }

          // 校验信息（PUT /pdresult，body 是 [{shipperId}]）
          // 真实后端只回成功条数，这里同样只回条数；校验通过置 verifyFlag=1
          if (method === 'PUT' && pathname === '/api/shipper/pdresult') {
            const body = parseJsonBody(await readBody(req))
            const list: Array<{ shipperId: number }> = Array.isArray(body) ? body : []
            if (!list.length) {
              sendJson(res, fail('请先选择货主'))
              return
            }
            let passed = 0
            list.forEach((item) => {
              const shipper = shippers.find((row) => row.shipperId === Number(item.shipperId))
              if (!shipper) return
              if (verifyShipper(shipper).length === 0) {
                shipper.verifyFlag = 1
                passed++
              }
            })
            sendJson(res, ok(passed))
            return
          }

          // 添加跟进记录（POST /follow/add，body 是 FollowAddDTO）
          if (method === 'POST' && pathname === '/api/shipper/follow/add') {
            const body = parseJsonBody(await readBody(req))
            const shipperId = Number(body.shipperId)
            const shipper = shippers.find((item) => item.shipperId === shipperId)
            if (!shipper) {
              sendJson(res, fail('货主不存在'))
              return
            }
            if (!body.intervieweeName || !body.trackTime || !body.trackWay) {
              sendJson(res, fail('跟进方式、被拜访人、跟进时间为必填项'))
              return
            }
            const trackTime = String(body.trackTime)
            shipperTracks.unshift({
              trackId: trackSeq++,
              shipperId,
              trackWay: Number(body.trackWay),
              intervieweeName: String(body.intervieweeName),
              trackContent: String(body.trackContent ?? ''),
              employeeName: 'admin',
              departmentName: '销售部',
              trackTime,
              nextTrackTime: body.nextTrackTime ? String(body.nextTrackTime) : null,
              remark: body.remark ? String(body.remark) : null,
              createTime: nowText()
            })
            shipper.trackContent = String(body.trackContent ?? '')
            shipper.trackTime = trackTime
            sendJson(res, ok(trackSeq))
            return
          }

          // 跟进记录分页查询（GET /track-query-page）
          if (method === 'GET' && pathname === '/api/shipper/track-query-page') {
            const shipperId = Number(url.searchParams.get('shipperId') ?? 0)
            const pageIndex = Number(url.searchParams.get('pageIndex') ?? 1)
            const pageSize = Number(url.searchParams.get('pageSize') ?? 10)
            const filtered = shipperTracks.filter((item) => item.shipperId === shipperId)
            const start = (pageIndex - 1) * pageSize
            sendJson(
              res,
              ok({
                pageIndex,
                pageSize,
                total: filtered.length,
                pages: Math.ceil(filtered.length / pageSize),
                rows: filtered.slice(start, start + pageSize)
              })
            )
            return
          }

          next()
        } catch (error) {
          console.error('[tms-dev-mock-api]', error)
          sendJson(res, fail('Mock API 处理失败'), 500)
        }
      })
    }
  }
}
