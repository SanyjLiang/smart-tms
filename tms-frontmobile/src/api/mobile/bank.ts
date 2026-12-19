import type { ApiResult } from '@/api/business/http'
import { unwrap, USE_MOCK } from '@/api/business/http'
import { exactIntegerResponse, int64Body } from '@/api/core/exact-json'
import api from '@/api/core/instance'

export interface BankCard {
  bankCardId?: string
  driverId?: string
  accountName?: string
  bankName?: string
  branchName?: string
  bankAccount?: string
  cardFrontImg?: string
  isDefault?: number
  isTaxpayerInfo?: number
}

const prefix = import.meta.env.VITE_C5_DRIVER_PREFIX ?? '/tms-c5-driver'
function currentDriver() {
  const user = useUserStore()
  if (user.role !== 'driver' || !user.userInfo.id || USE_MOCK)
    throw new Error('请使用司机账号连接业务服务')
  return String(user.userInfo.id)
}
export async function bankList() {
  const driver = currentDriver()
  const data = unwrap(await api.Get<ApiResult<{ list: BankCard[] }>>(`${prefix}/bankcard/list`, exactIntegerResponse))
  if (!Array.isArray(data?.list))
    throw new Error('未取得银行卡列表')
  return data.list.filter(item => String(item.driverId) === driver)
}
export async function bankDetail(bankCardId: string) {
  const driver = currentDriver()
  const data = unwrap(await api.Get<ApiResult<BankCard>>(`${prefix}/bankcard/query-one`, { ...exactIntegerResponse, params: { bankCardId } }))
  if (String(data?.driverId) !== driver || String(data.bankCardId) !== bankCardId)
    throw new Error('银行卡信息不匹配')
  return data
}
export async function saveBank(card: BankCard) {
  const driver = currentDriver()
  if (card.bankCardId && String(card.driverId) !== driver)
    throw new Error('司机信息已变更')
  const body = int64Body({ bank_id: card.bankCardId, driver_id: driver, bank_type: card.bankName, bank_name: card.bankName, bank_branch_name: card.branchName?.trim(), account_name: card.accountName?.trim(), bank_account: card.bankAccount?.trim(), bank_card_front_attachment: card.cardFrontImg, default_flag: card.isDefault, taxpayer_flag: card.isTaxpayerInfo }, ['driver_id', 'bank_id'])
  unwrap(card.bankCardId ? await api.Put<ApiResult<unknown>>(`${prefix}/modifybankcard/modify`, body) : await api.Post<ApiResult<unknown>>(`${prefix}/addbankcard/add`, body))
}
