import { reactive, ref } from 'vue'
import { DRIVER_OPTIONS, SHIPPER_OPTIONS, VEHICLE_OPTIONS } from '@/apis/finance/constants'
import {
  SELECTION_API_ENABLED,
  fetchCostCategoryNames,
  fetchDriverNames,
  fetchEmployeeNames,
  fetchOilCardNames,
  fetchShipperNames,
  fetchVehicleNames,
  toDriverOptions,
  toShipperOptions,
  toTextOptions,
  toVehicleOptions
} from './index'
import type { SelectionOption } from './type'

/**
 * 下拉选项仓库
 *
 * 默认使用本地兜底选项（与演示数据一致），`VITE_SELECTION_API=true` 时在页面挂载后
 * 调另一个组的「数据选择」接口覆盖；接口失败/无 token 时保持本地选项，不影响页面使用。
 */

/** 本地兜底：费用类目名称（与 store 示例数据一致） */
const FALLBACK_CATEGORIES = [
  '停车费',
  '过路费',
  '洗车费',
  '维修费',
  '柴油加油费',
  '汽油加油费',
  '现金加油',
  'ETC通行费',
  'ETC服务费',
  '车用尿素液',
  '尿素加注服务'
]

/** 本地兜底：司机油卡（与 store 示例数据一致） */
const FALLBACK_OIL_CARDS = ['6100123456', '6100123450', '6100123451', '6100123452', '6100123453']

/** 本地兜底：人员 */
const FALLBACK_EMPLOYEES = ['admin', 'caiwu', 'diaodu', 'kefu', 'xiaoshou']

/** 本地兜底：银行卡 */
const FALLBACK_BANKS = ['中国工商银行成都分行', '中国银行成都分行', '中国建设银行成都分行']

/** 选项数组（原地替换，页面可直接引用） */
export const driverOptions = reactive<SelectionOption[]>(DRIVER_OPTIONS.map((item) => ({ ...item })))
export const vehicleOptions = reactive<SelectionOption[]>(VEHICLE_OPTIONS.map((item) => ({ ...item })))
export const shipperOptions = reactive<SelectionOption[]>(SHIPPER_OPTIONS.map((item) => ({ ...item })))
export const categoryOptions = reactive<SelectionOption[]>(toTextOptions(FALLBACK_CATEGORIES))
export const oilCardOptions = reactive<SelectionOption[]>(toTextOptions(FALLBACK_OIL_CARDS))
export const employeeOptions = reactive<SelectionOption[]>(toTextOptions(FALLBACK_EMPLOYEES))
export const bankOptions = reactive<SelectionOption[]>(toTextOptions(FALLBACK_BANKS))

/** 是否已成功从接口加载（页面可用于展示数据来源） */
export const selectionLoaded = ref(false)

let loading: Promise<void> | null = null

/** 用接口结果覆盖选项；空结果不覆盖，避免把兜底清空 */
function replace(target: SelectionOption[], next: SelectionOption[]) {
  if (!next.length) return
  target.splice(0, target.length, ...next)
}

/** 加载全部下拉选项（单例，失败静默回退） */
export function loadSelectionOptions(force = false): Promise<void> {
  if (!SELECTION_API_ENABLED) return Promise.resolve()
  if (!force && loading) return loading
  loading = Promise.allSettled([
    fetchDriverNames().then((rows) => replace(driverOptions, toDriverOptions(rows))),
    fetchVehicleNames().then((rows) => replace(vehicleOptions, toVehicleOptions(rows))),
    fetchShipperNames().then((rows) => replace(shipperOptions, toShipperOptions(rows))),
    fetchCostCategoryNames().then((rows) => replace(categoryOptions, toTextOptions(rows))),
    fetchOilCardNames().then((rows) => replace(oilCardOptions, toTextOptions(rows))),
    fetchEmployeeNames().then((rows) => replace(employeeOptions, toTextOptions(rows)))
  ])
    .then((results) => {
      selectionLoaded.value = results.some((item) => item.status === 'fulfilled')
    })
    .catch(() => {
      selectionLoaded.value = false
    })
    .finally(() => {
      loading = null
    })
  return loading
}
